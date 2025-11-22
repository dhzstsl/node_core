#include "rgb_drv.h"
#include "rgb_mid.h"


#pragma once

#include "mid_def.h"


/**
 * @brief  rgb 初始化
 * @param rgb handle
 * @retval status.
 */
int Rgb_Init(rgb_t *rgb ,io_dev_t rgbs[3])
{
    if (!rgb || !rgbs)return -1;
    rgb->red = rgbs[0];
    rgb->green = rgbs[1];
    rgb->blue = rgbs[2];
    return Rgb_Drv_Init(rgb);
}

/**
 * @brief  rgb 读取
 * @param rgb rgb handle
 * @retval status.
 */
rgb_color_t Rgb_Get(rgb_t *rgb)
{
    if (!rgb)return RGB_Error;
    return Rgb_Drv_Get(rgb);
}

/**
 * @brief  rgb 读取
 * @param rgb handle
 * @retval status.
 */
int Rgb_Read(rgb_t *rgb ,__user rgb_color_t *state)
{
    if (!rgb)return -1;
    return Rgb_Drv_Read(rgb ,state);
}

/**
 * @brief  rgb 控制
 * @param rgb handle
 * @retval status.
 */
int Rgb_Control(rgb_t *rgb ,rgb_color_t color)
{
    if (!rgb)return -1;
    color &= (0x07);    // 清除无关位
    return Rgb_Drv_Control(rgb ,color);
}








