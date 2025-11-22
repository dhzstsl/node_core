#include "rgb_drv.h"

/**
  * @brief  RGBµÆ ³õÊ¼»¯
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Init(rgb_t *rgb)
{
    if ( !rgb ) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(rgb->red) || \
    GPIO_OBJ_CHECK_ERROR(rgb->green) || \
    GPIO_OBJ_CHECK_ERROR(rgb->blue) ) return -1;

    GPIO_OBJ_INIT(rgb->red ,BSRR);
    GPIO_OBJ_INIT(rgb->green ,BSRR);
    GPIO_OBJ_INIT(rgb->blue ,BSRR);
    return 0;
}

/**
  * @brief  RGBµÆ ¿ØÖÆ
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Control(rgb_t *rgb ,rgb_color_t color)
{
    if ( !rgb ) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(rgb->red) || \
    GPIO_OBJ_CHECK_ERROR(rgb->green) || \
    GPIO_OBJ_CHECK_ERROR(rgb->blue) ) return -1;

    if ( !RGB_IS_RED(color) ) {
        GPIO_OBJ_SET(rgb->red);
    }else {
        GPIO_OBJ_RESET(rgb->red);
    }

    if ( !RGB_IS_GREEN(color) ) {
        GPIO_OBJ_SET(rgb->green);
    }else {
        GPIO_OBJ_RESET(rgb->green);
    }

    if ( !RGB_IS_BLUE(color) ) {
        GPIO_OBJ_SET(rgb->blue);
    }else {
        GPIO_OBJ_RESET(rgb->blue);
    }
    return 0;
}

/**
  * @brief  RGBµÆ ¶ÁÈ¡
  * @param  rgb handle
  * @retval status.
  */
int Rgb_Drv_Read(rgb_t *rgb ,__user rgb_color_t *stat)
{
    if ( !rgb || !stat ) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(rgb->red) || \
        GPIO_OBJ_CHECK_ERROR(rgb->green) || \
        GPIO_OBJ_CHECK_ERROR(rgb->blue) ) return -1;

    *stat = RGB_Black;

    if ( !GPIO_OBJ_READ(rgb->red) ) {
        *stat |= RGB_Red;
    }

    if ( !GPIO_OBJ_READ(rgb->green) ) {
        *stat |= RGB_Green;
    }

    if ( !GPIO_OBJ_READ(rgb->blue) ) {
        *stat |= RGB_Blue;
    }

    return 0;
}

/**
  * @brief  RGBµÆ ¶ÁÈ¡
  * @param  rgb handle
  * @retval status.
  */
__user rgb_color_t Rgb_Drv_Get(rgb_t *rgb)
{
    if ( !rgb) return RGB_Error;
    if ( GPIO_OBJ_CHECK_ERROR(rgb->red) || \
        GPIO_OBJ_CHECK_ERROR(rgb->green) || \
        GPIO_OBJ_CHECK_ERROR(rgb->blue) ) return RGB_Error;

    __user rgb_color_t stat;

    if ( !GPIO_OBJ_READ(rgb->red) ) {
        stat |= RGB_Red;
    }

    if ( !GPIO_OBJ_READ(rgb->green) ) {
        stat |= RGB_Green;
    }

    if ( !GPIO_OBJ_READ(rgb->blue) ) {
        stat |= RGB_Blue;
    }

    return stat;
}

