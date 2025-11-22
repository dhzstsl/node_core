#pragma once

#include "drv_def.h"

#define UART_HAL_BIT(x)    (0x0001 << x)

#define UART_HALS \
                    X(NORMAL        , 0                 ,"正常") \
                    X(ARG_ERROR         ,-1                 ,"参数错误") \
                    X(HAL_ERROR     ,-2                 ,"硬件错误") \
                    X(PARITY_NO     ,UART_PARITY_NONE   ,"无校验位") \
                    X(PARITY_ODD    ,UART_PARITY_ODD    ,"奇校验位") \
                    X(PARITY_EVE    ,UART_PARITY_EVEN   ,"偶校验位") \
                    X(STOP_BIT_1    ,UART_STOPBITS_1    ,"1位停止位") \
                    X(STOP_BIT_1_5  ,UART_STOPBITS_1_5  ,"1.5位停止位") \
                    X(STOP_BIT_2    ,UART_STOPBITS_2    ,"2位停止位") \



typedef enum {
#define X(name ,value ,desc) UART_HAL_##name=value ,
    UART_HALS
#undef X
} uart_hal_t;

/**
 * @brief  Uart 初始化
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Init(uart_drv_t *uart);

/**
 * @brief  Uart 发送一个字节
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Send_Byte(uart_drv_t *uart ,__user uint8_t data);

/**
 * @brief  Uart 发送字节流
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Send_Stream(uart_drv_t *uart ,__user uint8_t *data ,uint32_t len);


/**
 * @brief  Uart 更改波特率
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Baud_Rate(uart_drv_t *uart ,uint32_t baud);

/**
 * @brief  Uart 更改校验位
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Parity(uart_drv_t *uart ,uint32_t parity);

/**
 * @brief  Uart 更改停止位
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Stop_Bit(uart_drv_t *uart ,uint32_t stop_bit);
