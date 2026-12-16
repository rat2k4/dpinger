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
    struct recovery host = {0};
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

    for (unsigned int i = 0; i < 5; i++)
    {
        assert(recovery_update(&host, 1));
        healthy(&host, i == 0 ? 79 : 159);
        assert(recovery_update(&host, 0));
    }
    healthy(&host, 439);
    assert(host.required == 160);
    healthy(&host, 1);
    assert(recovery_update(&host, 1));
    healthy(&host, 9);
    assert(recovery_update(&host, 0));
    assert(!host.alarm_on);
    return 0;
}
