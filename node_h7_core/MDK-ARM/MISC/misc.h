#pragma once 

#include "config.h"
#include "cJSON.h"

/**
 * @brief  debug 初始化
 * @param qlen 接收缓存大小
 * @retval status.
 */
int Debug_Init(uint32_t qlen);


extern uart_dev_t debug;
