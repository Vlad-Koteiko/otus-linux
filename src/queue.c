
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include "common.h"

int queue_enqueue(struct msgpool_ctx *ctx, struct msg *m)
{
    struct msg_queue *q = &ctx->queue;

    spin_lock(&q->lock);

    if (q->count >= MSG_QUEUE_MAX) {
        spin_unlock(&q->lock);
        return MP_NOMEN;
    }

    q->slots[q->tail] = m;
    q->tail = (q->tail + 1) % MSG_QUEUE_MAX;
    q->count++;

    spin_unlock(&q->lock);
    return MP_OK;
}

struct msg *queue_dequeue(struct msgpool_ctx *ctx)
{
    struct msg_queue *q = &ctx->queue;
    struct msg *m = NULL;

    spin_lock(&q->lock);

    if (q->count > 0) {
        m = q->slots[q->head];
        q->head = (q->head + 1) % MSG_QUEUE_MAX;
        q->count--;
    }

    spin_unlock(&q->lock);
    return m;
}

int queue_flush(struct msgpool_ctx *ctx)
{
    struct msg *m;
    int cnt = 0;

    while ((m = queue_dequeue(ctx)) != NULL) {
        msg_free(ctx, m);
        cnt++;
    }

    return cnt;
}
