#include "uart_mid.h"
#include "uart_drv.h"
#include "mid_queue.h"

static uart_ctl_api_t api = {
    .init = Uart_Drv_Init ,
    .snd_byte = Uart_Drv_Send_Byte ,
    .snd_stream = Uart_Drv_Send_Stream ,
    .fix_baud = Uart_Drv_Fix_Baud_Rate ,
    .fix_parity = Uart_Drv_Fix_Parity ,
    .fix_stop_bit = Uart_Drv_Fix_Stop_Bit
} ;

/**
 * @brief  将初始化配置映射到设备
 * @param uart handle
 * @param qlen 队列长度
 * @retval status.
 */
static uart_state_t Init_To_Dev(uart_dev_t *uart ,uart_init_t *init)
{
    if (!uart || !init) return UART_ARG_ERROR;
    // 设备号
    uart->hal.init.ndrv = init->ndrv;
    // 初始化参数
    uart->hal.init.baud_rate = init->arg.baud_rate;
    uart->hal.init.parity = init->arg.parity;
    uart->hal.init.stop_bit = init->arg.stop_bit;
    // 中断状态
    uart->hal.init.idle_int = init->_int.idle;
    uart->hal.init.rx_int = init->_int.rx;
    // 中断优先级
    uart->hal.init.priority.idle[0] = init->priority.idle[0];
    uart->hal.init.priority.idle[1] = init->priority.idle[1];
    uart->hal.init.priority.rx[0] = init->priority.rx[0];
    uart->hal.init.priority.rx[1] = init->priority.rx[1];
    // 中断回调
    uart->hal.init.callback.rx = init->callback.rx;
    uart->hal.init.callback.idle = init->callback.idle;
    return UART_NORMAL;
}

/**
 * @brief  Uart 初始化
 * @param uart handle
 * @param qlen 队列长度
 * @retval status.
 */
uart_state_t Uart_Init(uart_dev_t *uart ,uart_init_t *init ,uint32_t qlen)
{
    uart_state_t e_code = UART_NORMAL;

    // 初始化参数
    if ( init ) {
        if (Init_To_Dev(uart ,init) != UART_NORMAL) {
            return UART_ARG_ERROR;
        }
    }

    // 绑定API
    uart->api = &api;

    // 硬件初始化
    if (uart->api->init(&uart->hal) != UART_HAL_NORMAL){
        e_code |= UART_HAL_ERROR;
    }

    // 创建队列
    uart->qdata = Queue_Create(qlen);

    if (!uart->qdata) {
        e_code |= UART_QUEUE_ERROR;
    }

    return e_code;
}

/**
 * @brief  Uart 发送字节
 * @param uart handle
 * @param data 字节
 * @retval status.
 */
uart_state_t Uart_Snd_Byte(uart_dev_t *uart ,uint8_t data)
{
    return (uart->api->snd_byte(&uart->hal ,data) == UART_HAL_NORMAL) ? UART_NORMAL : UART_HAL_ERROR;
}

/**
 * @brief  Uart 发送字节流
 * @param uart handle
 * @param stream 字节流
 * @param len 长度
 * @retval status.
 */
uart_state_t Uart_Snd_Stream(uart_dev_t *uart ,__user uint8_t *stream ,uint32_t len)
{
    return (uart->api->snd_stream(&uart->hal ,stream ,len) == 0) ? UART_NORMAL : UART_HAL_ERROR;
}

/**
 * @brief  Uart 发送字符串
 * @param uart handle
 * @param string 字符串
 * @retval status.
 */
uart_state_t Uart_Snd_String(uart_dev_t *uart ,__user const char *string)
{
    if ( !uart ) {
        printf( " uart arg error \r\n " );
    }
    if ( !string )  
    {
        printf( " string arg error \r\n " );
    }
    return (uart->api->snd_stream(&uart->hal ,(uint8_t *)string ,strlen(string) + 1) == UART_HAL_NORMAL) ? UART_NORMAL : UART_HAL_ERROR;
}

/**
 * @brief  Uart 设置波特率
 * @param uart handle
 * @param baud 波特率
 * @retval status.
 */
uart_state_t Uart_Set_Baud(uart_dev_t *uart ,uint32_t baud)
{
    return (uart->api->fix_baud(&uart->hal ,baud) == UART_HAL_NORMAL) ? UART_NORMAL : UART_HAL_ERROR;
}

/**
 * @brief  Uart 设置校验位
 * @param uart handle
 * @param parity   PARITY_NO
 *                 PARITY_ODD
 *                 PARITY_EVE
 * @retval status.
 */
uart_state_t Uart_Set_Parity(uart_dev_t *uart ,uint32_t parity)
{
    return (uart->api->fix_parity(&uart->hal ,parity) == UART_HAL_NORMAL) ? UART_NORMAL : UART_HAL_ERROR;
}

/**
 * @brief  Uart 设置停止位
 * @param uart handle
 * @param stop_bit  STOP_BIT_1 
 *                  STOP_BIT_1_5 
 *                  STOP_BIT_2
 * @retval status.
 */
uart_state_t Uart_Set_Stop_Bit(uart_dev_t *uart ,uint32_t stop_bit)
{
    return (uart->api->fix_stop_bit(&uart->hal ,stop_bit) == UART_HAL_NORMAL) ? UART_NORMAL : UART_HAL_ERROR;
}




