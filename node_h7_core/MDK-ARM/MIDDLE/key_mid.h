#pragma once

#include "mid_def.h"

#define KEY_DOWN    0
#define KEY_UP      1

/**
 * @brief  按键初始化 初始化
 * @param key key handle
 * @retval status.
 */
int Key_Init(key_t *key ,GPIO_TypeDef *port ,uint16_t pin);

/**
 * @brief  按键 读取
 * @param key key handle
 * @retval status.
 */
int Key_Get(key_t *key);

/**
 * @brief  按键 读取
 * @param key key handle
 * @retval status.
 */
int Key_Read(key_t *key ,__user uint8_t *state);
