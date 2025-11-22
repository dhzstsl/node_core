#include "relay_drv.h"
#include "relay_mid.h"

/**
 * @brief  继电器初始化 初始化
 * @param relay handle
 * @retval status.
 */
int Relay_Init(relay_t *relay ,GPIO_TypeDef *port ,uint16_t pin)
{
    if ( !relay ) return -1;

    relay->dev.gpio.port = port;
    relay->dev.gpio.pin = pin;

    if ( Relay_Check(relay) ) return -1;

    return Relay_Drv_Init(relay);
}

/**
 * @brief  继电器 读取
 * @param relay handle
 * @retval status.
 */
int Relay_Get(relay_t *relay)
{
    if ( Relay_Check(relay) ) return -1;

    return Relay_Get(relay);
}

/**
 * @brief  继电器 读取
 * @param relay handle
 * @retval status.
 */
int Relay_Read(relay_t *relay ,__user uint8_t *state)
{
    if (!state || !relay) return -1;

    if ( Relay_Check(relay) ) return -1;

    return Relay_Drv_Read(relay ,state);
}


/**
 * @brief  继电器 控制
 * @param relay handle
 * @retval status.
 */
int Relay_Control(relay_t *relay ,uint8_t state)
{
    if (!state || !relay) return -1;

    if ( Relay_Check(relay) ) return -1;

    return state ? Relay_Drv_On(relay) : Relay_Drv_Off(relay);
}

