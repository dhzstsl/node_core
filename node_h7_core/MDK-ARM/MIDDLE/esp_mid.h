#pragma once

#include "mid_def.h"

typedef struct 
{
    uart_dev_t uart;
    io_dev_t en;
} esp_t;

/**
 * @brief  WIFI模组 初始化
 * @param uart handle
 * @param ndrv 串口号
 * @param en_port en引脚端口
 * @param en_pin en引脚
 * @param qlen 队列长度
 * @retval status.
 */
uart_state_t Esp_Init(esp_t *esp ,uint8_t ndrv ,GPIO_TypeDef *en_port ,uint16_t en_pin ,uint32_t qlen) ; 



