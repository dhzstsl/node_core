#pragma once

#include "mid_def.h"


/**
 * @brief  继电器初始化 初始化
 * @param relay handle
 * @retval status.
 */
int Relay_Init(relay_t *relay ,GPIO_TypeDef *port ,uint16_t pin);

/**
 * @brief  继电器 读取
 * @param relay handle
 * @retval status.
 */
int Relay_Get(relay_t *relay);

/**
 * @brief  继电器 读取
 * @param relay handle
 * @retval status.
 */
int Relay_Read(relay_t *relay ,__user uint8_t *state);

/**
 * @brief  继电器 控制
 * @param relay handle
 * @retval status.
 */
int Relay_Control(relay_t *relay ,uint8_t state);

