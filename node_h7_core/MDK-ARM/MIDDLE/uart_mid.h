#pragma once

#include "mid_def.h"

#define UART_STATE_BIT(x)    (0x0001 << x)

#define UART_STATES \
                    X(HAL_ERROR         ,UART_STATE_BIT(0) ,"硬件错误") \
                    X(QUEUE_ERROR       ,UART_STATE_BIT(1) ,"队列错误") \
                    X(ARG_ERROR         ,UART_STATE_BIT(2) ,"参数错误") \
                    X(NORMAL            ,0                 ,"正常") \



typedef enum {
#define X(name ,value ,desc) UART_##name=value ,
    UART_STATES
#undef X
} uart_state_t;


/**
 * @brief  Uart 初始化
 * @param uart handle
 * @param qlen 队列长度
 * @retval status.
 */
uart_state_t Uart_Init(uart_dev_t *uart ,uart_init_t *init ,uint32_t qlen);

/**
 * @brief  Uart 发送字节
 * @param uart handle
 * @param data 字节
 * @retval status.
 */
uart_state_t Uart_Snd_Byte( uart_dev_t *uart ,uint8_t data);

/**
 * @brief  Uart 发送字节流
 * @param uart handle
 * @param stream 字节流
 * @param len 长度
 * @retval status.
 */
uart_state_t Uart_Snd_Stream( uart_dev_t *uart ,__user uint8_t *stream ,uint32_t len);

/**
 * @brief  Uart 发送字符串
 * @param uart handle
 * @param string 字符串
 * @retval status.
 */
uart_state_t Uart_Snd_String( uart_dev_t *uart ,__user const char *string);

/**
 * @brief  Uart 设置波特率
 * @param uart handle
 * @param baud 波特率
 * @retval status.
 */
uart_state_t Uart_Set_Baud( uart_dev_t *uart ,uint32_t baud);

/**
 * @brief  Uart 设置校验位
 * @param uart handle
 * @param parity   PARITY_NO
 *                 PARITY_ODD
 *                 PARITY_EVE
 * @retval status.
 */
uart_state_t Uart_Set_Parity( uart_dev_t *uart ,uint32_t parity);

/**
 * @brief  Uart 设置停止位
 * @param uart handle
 * @param stop_bit  STOP_BIT_1 
 *                  STOP_BIT_1_5 
 *                  STOP_BIT_2
 * @retval status.
 */
uart_state_t Uart_Set_Stop_Bit( uart_dev_t *uart ,uint32_t stop_bit);


