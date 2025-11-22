#pragma once 

#include "drv_def.h"

#define KEY_DOWN    0
#define KEY_UP      1

/**
  * @brief  按键 初始化
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Init(key_t *key);

/**
  * @brief  按键 检查
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Check(key_t *key);

/**
  * @brief  按键 读取
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Read(key_t *key ,__user uint8_t *stat);

/**
  * @brief  按键 读取
  * @param  key handle
  * @retval status.
  */
__user int Key_Drv_Get(key_t *key);

