#include "key_drv.h"
#include "key_mid.h"


/**
 * @brief  按键初始化 初始化
 * @param key Key handle
 * @retval status.
 */
int Key_Init(key_t *key ,GPIO_TypeDef *port ,uint16_t pin)
{
    if (!key) return -1;
    key->dev.gpio.port = port;
    key->dev.gpio.pin = pin;

    if (Key_Drv_Check(key)) return -1;

    return Key_Drv_Init(key);
}

/**
 * @brief  按键 读取
 * @param key Key handle
 * @retval status.
 */
int Key_Get(key_t *key)
{
    if (Key_Drv_Check(key)) return -1;

    return Key_Drv_Get(key);
}

/**
 * @brief  按键 读取
 * @param key Key handle
 * @retval status.
 */
int Key_Read(key_t *key ,__user uint8_t *state)
{
    if (Key_Drv_Check(key)) return -1;

    return Key_Drv_Read(key ,state);
}



