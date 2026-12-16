#ifndef DPINGER_RECOVERY_H
#define DPINGER_RECOVERY_H

#define INITIAL_RECOVERY_CHECKS 10U
#define MAX_RECOVERY_CHECKS 160U
#define STABLE_CHECKS 600U

// Zero-initialize once per monitored host. A zero requirement means no recent failures.
struct recovery {
    unsigned int required;
    unsigned int healthy;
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
            state->required = INITIAL_RECOVERY_CHECKS;
        else if (state->healthy && state->required < MAX_RECOVERY_CHECKS)
            state->required *= 2;

        state->healthy = 0;
        state->alarm_on = 1;
    }
    else if (state->required)
    {
        state->healthy++;
        if (state->healthy >= state->required)
            state->alarm_on = 0;
        if (state->healthy >= STABLE_CHECKS)
        {
            state->required = 0;
            state->healthy = 0;
        }
    }

    return previous != state->alarm_on;
}

#endif
