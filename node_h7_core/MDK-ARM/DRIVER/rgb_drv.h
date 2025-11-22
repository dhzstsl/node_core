#pragma once

#include "rgb_clr_def.h"
#include "drv_def.h"

/**
  * @brief  RGB灯 初始化
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Init(rgb_t *rgb);

/**
  * @brief  RGB灯 控制
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Control(rgb_t *rgb ,rgb_color_t color);

/**
  * @brief  RGB灯 读取
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Read(rgb_t *rgb ,__user rgb_color_t *stat);

/**
  * @brief  RGB灯 读取
  * @param  rgb handle
  * @retval status.
  */
__user rgb_color_t Rgb_Drv_Get(rgb_t *rgb);






