#include "courier.h"

#include <assert.h>
#include <stdio.h>
#include <unistd.h>

#define Q_MULTI_A "/courier_test_actor_multi_a"
#define Q_MULTI_B "/courier_test_actor_multi_b"

typedef struct
{
    int value;
} MsgA;

typedef struct
{
    int value;
} MsgB;

typedef struct
{
    int a_count;
    int b_count;
    int a_sum;
    int b_sum;
} ActorState;

static void handle_a(void *user_data, void *msg)
{
    ActorState *st = (ActorState *)user_data;
    MsgA *m = (MsgA *)msg;
    st->a_count++;
    st->a_sum += m->value;
}

static void handle_b(void *user_data, void *msg)
{
    ActorState *st = (ActorState *)user_data;
    MsgB *m = (MsgB *)msg;
    st->b_count++;
    st->b_sum += m->value;
}

int main(void)
{
    ActorState st = {0};
    CourierActorMsgDef defs[] = {
        {Q_MULTI_A, sizeof(MsgA), handle_a, (mqd_t)-1},
        {Q_MULTI_B, sizeof(MsgB), handle_b, (mqd_t)-1},
    };
    CourierActor actor = {
        .name = "multi",
        .msgs = defs,
        .nb_msgs = 2,
        .user_data = &st,
    };

    assert(courier_actor_init(&actor, actor.name, defs, 2, &st) == 0);

    for(int i = 1; i <= 3; i++)
    {
        MsgA msg = {.value = i};
        assert(courier_send_to(Q_MULTI_A, &msg, sizeof(msg)) == 0);
    }

    for(int i = 10; i <= 14; i++)
    {
        MsgB msg = {.value = i};
        assert(courier_send_to(Q_MULTI_B, &msg, sizeof(msg)) == 0);
    }

    /* Wait up to 2 seconds for async handler dispatch. */
    for(int i = 0; i < 200; i++)
    {
        if((st.a_count == 3) && (st.b_count == 5))
        {
            break;
        }
        usleep(10 * 1000);
    }

    assert(st.a_count == 3);
    assert(st.b_count == 5);
    assert(st.a_sum == (1 + 2 + 3));
    assert(st.b_sum == (10 + 11 + 12 + 13 + 14));

    courier_actor_close(&actor);

    printf("[test_actor_multi_msg] PASS\n");
    return 0;
}
