#include <assert.h>
#include "recovery.h"

static void
healthy(struct recovery *host, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++)
        assert(!recovery_update(host, 0));
}

int
main(void)
{
    struct recovery host = recovery_init(DEFAULT_ALERT_INTERVAL_MS, 0);
    assert(host.base == 10 && host.interval_ms == 1000);
    assert(recovery_init(2000, 0).base == 10);
    healthy(&host, 1000);
    assert(recovery_update(&host, 1));
    for (int i = 0; i < 1000; i++)
        assert(!recovery_update(&host, 1));
    healthy(&host, 9);
    assert(host.alarm_on && recovery_update(&host, 0));
    assert(!host.alarm_on);

    // Relapse after clear, then again during recovery.
    assert(recovery_update(&host, 1));
    healthy(&host, 19);
    assert(!recovery_update(&host, 1));
    healthy(&host, 39);
    assert(recovery_update(&host, 0));

    // The 40 healthy seconds during recovery already reduced the next hold.
    assert(recovery_update(&host, 1));
    assert(host.required == 78);
    healthy(&host, 1);
    assert(!recovery_update(&host, 1));
    assert(host.penalty == 150);
    healthy(&host, 1);
    assert(!recovery_update(&host, 1));
    assert(host.required == 160);
    healthy(&host, 159);
    assert(recovery_update(&host, 0));
    healthy(&host, 1800 - 160);
    struct recovery half = host;
    assert(recovery_update(&half, 1));
    assert(half.required == 85);
    healthy(&host, 1800);
    assert(recovery_update(&host, 1));
    assert(host.required == 48);
    healthy(&host, 47);
    assert(recovery_update(&host, 0));
    healthy(&host, 18000);
    assert(recovery_update(&host, 1));
    assert(host.required == 10);

    // No reset at the old ten-minute threshold.
    for (unsigned int gap = 599; gap <= 601; gap++)
    {
        struct recovery periodic = recovery_init(DEFAULT_ALERT_INTERVAL_MS, 0);
        const unsigned int holds[] = {10, 18, 31, 51, 82, 129, 129};
        for (unsigned int i = 0; i < sizeof(holds) / sizeof(holds[0]); i++)
        {
            assert(recovery_update(&periodic, 1));
            assert(periodic.required == holds[i]);
            healthy(&periodic, holds[i] - 1);
            assert(recovery_update(&periodic, 0));
            healthy(&periodic, gap - holds[i]);
        }
    }

    // A two-second interval still gives a 30-minute half-life.
    struct recovery custom = recovery_init(2000, 5000);
    assert(recovery_update(&custom, 1));
    healthy(&custom, 2);
    assert(recovery_update(&custom, 0));
    healthy(&custom, 897);
    assert(recovery_update(&custom, 1));
    assert(custom.required == 5);
    assert(custom.penalty == 6);
    return 0;
}
