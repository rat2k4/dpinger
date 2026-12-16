#ifndef DPINGER_RECOVERY_H
#define DPINGER_RECOVERY_H

#include <stdint.h>

#define MAX_RECOVERY_MULTIPLIER 16U
#define STABLE_MULTIPLIER 60U

// Initialize base to the initial hold in checks. A zero requirement means no recent failures.
struct recovery {
    uint64_t base;
    uint64_t required;
    uint64_t healthy;
    unsigned int alarm_on;
};

// Return nonzero only when the host changes alarm state.
static int
recovery_update(struct recovery *state, int failed)
{
    unsigned int previous = state->alarm_on;

    if (failed)
    {
        if (!state->required)
            state->required = state->base;
        else if (state->healthy && state->required < state->base * MAX_RECOVERY_MULTIPLIER)
            state->required *= 2;

        state->healthy = 0;
        state->alarm_on = 1;
    }
    else if (state->required)
    {
        state->healthy++;
        if (state->healthy >= state->required)
            state->alarm_on = 0;
        if (state->healthy >= state->base * STABLE_MULTIPLIER)
        {
            state->required = 0;
            state->healthy = 0;
        }
    }

    return previous != state->alarm_on;
}

#endif
