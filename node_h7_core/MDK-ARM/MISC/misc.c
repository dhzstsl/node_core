#include "misc.h"
#include "uart_mid.h"

uart_dev_t debug;

/**
 * @brief  debug 接收回调
 * @retval status.
 */
static void debug_rx_cb (uint8_t rx_data ,void *dev)
{
    Uart_Drv_Send_Byte((uart_drv_t *)dev , rx_data);
}

/**
 * @brief  debug 空闲回调
 * @retval status.
 */
static void debug_idle_cb (void *dev)
{
    printf("uart1_idle_cb\r\n");
}


/**
 * @brief  printf 重映射
 * @retval status.
 */
int fputc(int ch ,FILE *f)
{
    Uart_Snd_Byte(&debug ,(uint8_t )ch);
    return ch;
}

/**
 * @brief  debug 初始化
 * @param qlen 接收缓存大小
 * @retval status.
 */
int Debug_Init(uint32_t qlen)
{
    // 串口
    uart_init_t init;
    init.ndrv = 1;
    init.arg.baud_rate = 115200;
    init.arg.parity = UART_PARITY_NONE;
    init.arg.stop_bit = UART_STOPBITS_1;
    init._int.rx = 0;                           // 关闭接收中断
    init._int.idle = 0;                         // 关闭空闲中断
    init.priority.rx[0] = 1;
    init.priority.rx[1] = 1;
    init.priority.idle[0] = 1;
    init.priority.idle[1] = 1;
    init.callback.rx = debug_rx_cb;
    init.callback.idle = debug_idle_cb;
    return (int)Uart_Init(&debug ,&init ,qlen);
}







