#include "courier.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>

typedef struct
{
    int value;
} DummyMsg;

static void dummy_handler(void *user_data, void *msg)
{
    (void)user_data;
    (void)msg;
}

int main(void)
{
    CourierActor actor = {0};
    CourierActorMsgDef defs[] = {
        {"/courier_test_actor_init_validation", sizeof(DummyMsg), dummy_handler, (mqd_t)-1},
    };

    errno = 0;
    assert(courier_actor_init(NULL, "dummy", defs, 1, NULL) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_actor_init(&actor, NULL, defs, 1, NULL) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_actor_init(&actor, "dummy", NULL, 1, NULL) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_actor_init(&actor, "dummy", defs, 0, NULL) == -1);
    assert(errno == EINVAL);

    /* Positive control to ensure init/close still functions. */
    assert(courier_actor_init(&actor, "dummy", defs, 1, NULL) == 0);
    courier_actor_close(&actor);

    printf("[test_actor_init_validation] PASS\n");
    return 0;
}
