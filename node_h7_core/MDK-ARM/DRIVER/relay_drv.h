#pragma once

#include "drv_def.h"

/**
  * @brief  继电器 初始化
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Init(relay_t *relay);

/**
  * @brief  继电器 检查
  * @param  relay handle
  * @retval status.
  */
int Relay_Check(relay_t *relay);

/**
  * @brief  继电器 开启
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_On(relay_t *relay);

/**
  * @brief  继电器 关闭
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Off(relay_t *relay);

/**
  * @brief  继电器 读取
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Read(relay_t *relay ,__user uint8_t *stat);

/**
  * @brief  继电器 读取
  * @param  relay handle
  * @retval status.
  */
__user int Relay_Drv_Get(relay_t *relay);


