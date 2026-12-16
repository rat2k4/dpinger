#ifndef DPINGER_RECOVERY_H
#define DPINGER_RECOVERY_H

#include <math.h>
#include <stdint.h>

#define DEFAULT_ALERT_INTERVAL_MS 1000UL
#define DEFAULT_HOLD_PERIODS 10UL
#define MAX_RECOVERY_MULTIPLIER 16U
#define PENALTY_HALF_LIFE_MS 1800000.0

// Holds are measured in alert checks.
struct recovery {
    uint64_t base;
    uint64_t interval_ms;
    uint64_t required;
    uint64_t healthy;
    double penalty;  // Extra checks for the next outage, before healthy-time decay.
    unsigned int alarm_on;
};

// An omitted or zero hold selects the default adaptive recovery period.
static struct recovery
recovery_init(uint64_t interval_ms, uint64_t hold_ms)
{
    struct recovery host = {0};
    host.interval_ms = interval_ms;
    host.base = hold_ms ? 1 + (hold_ms - 1) / interval_ms : DEFAULT_HOLD_PERIODS;
    return host;
}

// Return nonzero only when the host changes alarm state.
static int
recovery_update(struct recovery *state, int failed)
{
    unsigned int previous = state->alarm_on;

    if (failed)
    {
        if (!state->alarm_on || state->healthy)
        {
            // Evaluate decay once per episode. Keep fractional checks across relapses.
            double elapsed = (double)state->healthy * (double)state->interval_ms;
            double extra = state->penalty * exp2(-elapsed / PENALTY_HALF_LIFE_MS);
            double base = (double)state->base;
            state->required = state->base + (uint64_t)(extra + 0.5);

            // Double the unrounded hold for an immediate relapse, capped at 16x.
            state->penalty = fmin(base + 2.0 * extra, base * (MAX_RECOVERY_MULTIPLIER - 1));
        }
        state->healthy = 0;
        state->alarm_on = 1;
    }
    else if (state->required)
    {
        state->healthy++;
        if (state->healthy >= state->required)
            state->alarm_on = 0;
    }

    return previous != state->alarm_on;
}

#endif
