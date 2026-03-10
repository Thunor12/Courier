#include "courier.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>

int main(void)
{
    const char *qname = "/courier_test_queue_errors";
    int payload = 7;

    errno = 0;
    assert(courier_queue_open_reader(NULL, sizeof(payload), 4) == (mqd_t)-1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_queue_open_reader(qname, 0, 4) == (mqd_t)-1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_send_to(NULL, &payload, sizeof(payload)) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_send_to(qname, NULL, sizeof(payload)) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_send_to(qname, &payload, 0) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_send_mq((mqd_t)-1, &payload, sizeof(payload)) == -1);
    assert(errno == EINVAL);

    errno = 0;
    assert(courier_send_mq((mqd_t)-1, NULL, sizeof(payload)) == -1);
    assert(errno == EINVAL);

    /* Basic sanity: valid queue path still works after negative checks. */
    mqd_t reader = courier_queue_open_reader(qname, sizeof(payload), 4);
    assert(reader != (mqd_t)-1);
    assert(courier_queue_close(reader) == 0);
    assert(courier_queue_unlink(qname) == 0);

    printf("[test_queue_errors] PASS\n");
    return 0;
}
