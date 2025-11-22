#include "key_drv.h"

/**
  * @brief  按键 初始化
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Init(key_t *key)
{
    if (!key) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(key->dev) ) return -1;

    GPIO_OBJ_INIT(key->dev ,BSRR);
    return 0;
}

/**
  * @brief  按键 检查
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Check(key_t *key)
{
    if (!key) return -1;
    return GPIO_OBJ_CHECK_ERROR(key->dev);
}

/**
  * @brief  按键 读取
  * @param  key handle
  * @retval status.
  */
int Key_Drv_Read(key_t *key ,__user uint8_t *stat)
{
    if (!key || !stat) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(key->dev) ) return -1;
    *stat = GPIO_OBJ_READ(key->dev);
    return 0;
}

/**
  * @brief  按键 读取
  * @param  key handle
  * @retval status.
  */
__user int Key_Drv_Get(key_t *key)
{
    if (!key) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(key->dev) ) return -1;
    return GPIO_OBJ_READ(key->dev);
}


