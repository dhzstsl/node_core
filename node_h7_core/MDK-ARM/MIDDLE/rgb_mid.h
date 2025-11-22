#pragma once 

#include "mid_def.h"
#include "rgb_clr_def.h"

/**
 * @brief  rgb 初始化
 * @param rgb handle
 * @retval status.
 */
int Rgb_Init(rgb_t *rgb ,io_dev_t rgbs[3]);

/**
 * @brief  rgb 读取
 * @param rgb rgb handle
 * @retval status.
 */
rgb_color_t Rgb_Get(rgb_t *rgb);

/**
 * @brief  rgb 读取
 * @param rgb handle
 * @retval status.
 */
int Rgb_Read(rgb_t *rgb ,__user rgb_color_t *state);

/**
 * @brief  rgb 控制
 * @param rgb handle
 * @retval status.
 */
int Rgb_Control(rgb_t *rgb ,rgb_color_t color);




