#pragma once

#include "mid_def.h"

#define QUEUE_STATES \
            X(ARG_ERROR ,-1   ,"参数错误") \
            X(IS_FULL   ,-2   ,"队列已满") \
            X(IS_EMPTY  ,-3   ,"队列已空") \
            X(IS_NOEMAL ,0    ,"正常") \

typedef enum{
#define X(name ,value ,desc) QSTATE_##name=value ,
    QUEUE_STATES
#undef X
} qstate_t;

/**
 * @brief  创建队列
 * @param size 队列大小
 * @retval status.
 */
mid_queue_t *Queue_Create(uint32_t size);

/**
 * @brief  判断队列是否已满
 * @param queue handle
 * @retval status.
 */
qstate_t Queue_Is_Full(mid_queue_t *q);

/**
 * @brief  判断队列是否已空
 * @param queue handle
 * @retval status.
 */
qstate_t Queue_Is_Empty(mid_queue_t *q);

/**
 * @brief  入队
 * @param q queue handle 
 * @param data enqueue data
 * @retval status.
 */
qstate_t Queue_Enqueue(mid_queue_t *q ,uint8_t data);

/**
 * @brief  出队
 * @param q queue handle 
 * @param data dequeue data
 * @retval status.
 */
qstate_t Queue_Dequeue(mid_queue_t *q ,__user uint8_t *data);

/**
 * @brief  清空队列
 * @param q queue handle 
 * @retval status.
 */
void Queue_Clear(mid_queue_t *q);

/**
 * @brief  入队
 * @param q queue handle 
 * @param data enqueue array
 * @param len array length
 * @param ens operation status
 * @retval status.
 */
__user uint32_t Queue_Enqueues(mid_queue_t *q ,__user uint8_t *data ,uint32_t len ,__user qstate_t *ens);

/**
 * @brief  出队
 * @param q queue handle 
 * @param data dequeue array
 * @param len array length
 * @param ens operation status
 * @retval status.
 */
__user uint32_t Queue_Dequeues(mid_queue_t *q ,__user uint8_t *data ,uint32_t len ,__user qstate_t *des);

/**
 * @brief  删除队列
 * @param q queue handle 
 * @retval status.
 */
qstate_t Queue_Delete(mid_queue_t *q);
