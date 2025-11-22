#include "mid_queue.h"
#include "mid_def.h"

/**
 * @brief  创建队列
 * @param size 队列大小
 * @retval status.
 */
mid_queue_t * Queue_Create(uint32_t size)
{
    if ( !size ) return NULL;
    
    mid_queue_t *queue = (mid_queue_t *)malloc( sizeof(mid_queue_t) + size );

    if ( !queue ) return NULL;

    queue->size = size;
    queue->front = 0;
    queue->rear = 0;
    
    return queue;
}

/**
 * @brief  判断队列是否已满
 * @param queue handle
 * @retval status.
 */
qstate_t Queue_Is_Full(mid_queue_t *q)
{
    if ( !q ) return QSTATE_ARG_ERROR;

    if ( ((q->front + 1) % q->size) == q->rear  ) {
        return QSTATE_IS_FULL;
    }

    return QSTATE_IS_NOEMAL;
}

/**
 * @brief  判断队列是否已空
 * @param queue handle
 * @retval status.
 */
qstate_t Queue_Is_Empty(mid_queue_t *q)
{
    if ( !q ) return QSTATE_ARG_ERROR;

    if ( q->rear == q->front ) {
        return QSTATE_IS_EMPTY;
    }

    return QSTATE_IS_NOEMAL;
}

/**
 * @brief  入队
 * @param q queue handle 
 * @param data enqueue data
 * @retval status.
 */
qstate_t Queue_Enqueue(mid_queue_t *q ,uint8_t data)
{
    qstate_t e_code = Queue_Is_Full(q);
    if (e_code != QSTATE_IS_NOEMAL) {
        return e_code;
    }

    q->data[q->front] = data;
    q->front = ((q->front + 1) % q->size);

    return QSTATE_IS_NOEMAL;
}

/**
 * @brief  出队
 * @param q queue handle 
 * @param data dequeue data
 * @retval status.
 */
qstate_t Queue_Dequeue(mid_queue_t *q ,__user uint8_t *data)
{
    qstate_t e_code = Queue_Is_Empty(q);
    if ( !data ) {
        e_code = QSTATE_ARG_ERROR;
    }
    if (e_code != QSTATE_IS_NOEMAL) {
        return e_code;
    }

    *data = q->data[q->rear];
    q->rear = ((q->rear + 1) % q->size);

    return QSTATE_IS_NOEMAL;
}

/**
 * @brief  清空队列
 * @param q queue handle 
 * @retval status.
 */
void Queue_Clear(mid_queue_t *q)
{
    q->front = 0;
    q->rear = 0;
}

/**
 * @brief  入队
 * @param q queue handle 
 * @param data enqueue array
 * @param len array length
 * @param ens operation status
 * @retval en number.
 */
__user uint32_t Queue_Enqueues(mid_queue_t *q ,__user uint8_t *data ,uint32_t len ,__user qstate_t *ens)
{
    qstate_t e_code = QSTATE_IS_NOEMAL;
    for (uint32_t cnt = 0; cnt < len; cnt++)
    {
        e_code = Queue_Enqueue(q ,data[cnt]);
        if ( e_code != QSTATE_IS_NOEMAL ) {
            if (ens)*ens = e_code;
            return cnt;
        }
    }
    return len;
}

/**
 * @brief  出队
 * @param q queue handle 
 * @param data dequeue array
 * @param len array length
 * @param ens operation status
 * @retval de number.
 */
__user uint32_t Queue_Dequeues(mid_queue_t *q ,__user uint8_t *data ,uint32_t len ,__user qstate_t *des)
{
    qstate_t e_code = QSTATE_IS_NOEMAL;
    for (uint32_t cnt = 0; cnt < len; cnt++)
    {
        e_code = Queue_Dequeue(q ,&data[cnt]);
        if ( e_code != QSTATE_IS_NOEMAL ) {
            if (des)*des = e_code;
            return cnt;
        }
    }
    return len;
}

/**
 * @brief  删除队列
 * @param q queue handle 
 * @retval status.
 */
qstate_t Queue_Delete(mid_queue_t *q)
{
    if (!q) return QSTATE_ARG_ERROR;

    free(q);
    return QSTATE_IS_NOEMAL;
}

