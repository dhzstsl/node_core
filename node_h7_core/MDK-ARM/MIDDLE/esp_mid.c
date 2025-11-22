#include "uart_mid.h"
#include "esp_mid.h"

static void esp_rx_cb (uint8_t rx_data ,void *dev)
{
    extern uart_dev_t debug;
    Uart_Snd_Byte(&debug ,rx_data);
}

static void esp_idle_cb (void *dev)
{
    ;
}

/**
 * @brief  WIFI模组 初始化
 * @param uart handle
 * @param ndrv 串口号
 * @param en_port en引脚端口
 * @param en_pin en引脚
 * @param qlen 队列长度
 * @retval status.
 */
uart_state_t Esp_Init(esp_t *esp ,uint8_t ndrv ,GPIO_TypeDef *en_port ,uint16_t en_pin ,uint32_t qlen)  
{
    if ( !esp || (ndrv > 8 && ndrv < 1) || !en_port || !en_pin ) return UART_ARG_ERROR;

    uart_init_t esp_init;
    esp_init.ndrv = 3;  // USART3
    esp_init.arg.baud_rate = 115200;
    esp_init.arg.parity = UART_PARITY_NONE;
    esp_init.arg.stop_bit = UART_STOPBITS_1;
    esp_init.priority.rx[0] = 1;
    esp_init.priority.idle[0] = 1;
    esp_init.priority.rx[1] = 1;
    esp_init.priority.idle[1] = 1;
    esp_init._int.rx = 1;
    esp_init._int.idle = 0;
    esp_init.callback.rx = esp_rx_cb;
    esp_init.callback.idle = esp_idle_cb;

    esp->en.gpio.port = en_port;
    esp->en.gpio.pin = en_pin;
    GPIO_OBJ_INIT(esp->en ,BSRR);   // 初始化en引脚
    if (GPIO_OBJ_CHECK_ERROR(esp->en)) return UART_ARG_ERROR;  // 检查en参数
    GPIO_OBJ_SET(esp->en);
    return Uart_Init(&esp->uart ,&esp_init ,qlen);
}






