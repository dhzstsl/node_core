#include "relay_drv.h"

/**
  * @brief  ¼ÌµçÆ÷ ³õÊ¼»¯
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Init(relay_t *relay)
{
    if (!relay) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(relay->dev) ) return -1;

    GPIO_OBJ_INIT(relay->dev ,BSRR);
    return 0;
}

/**
  * @brief  ¼ÌµçÆ÷ ¼ì²é
  * @param  relay handle
  * @retval status.
  */
int Relay_Check(relay_t *relay)
{
    if (!relay) return -1;
    return GPIO_OBJ_CHECK_ERROR(relay->dev);
}

/**
  * @brief  ¼ÌµçÆ÷ ¿ªÆô
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_On(relay_t *relay)
{
    if ( !relay ) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(relay->dev) ) return -1;
    GPIO_OBJ_SET(relay->dev);
    return 0; 
}

/**
  * @brief  ¼ÌµçÆ÷ ¹Ø±Õ
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Off(relay_t *relay)
{
    if ( !relay ) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(relay->dev) ) return -1;
    GPIO_OBJ_RESET(relay->dev);
    return 0;
}

/**
  * @brief  ¼ÌµçÆ÷ ¶ÁÈ¡
  * @param  relay handle
  * @retval status.
  */
int Relay_Drv_Read(relay_t *relay ,__user uint8_t *stat)
{
    if (!relay || !stat) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(relay->dev) ) return -1;
    *stat = GPIO_OBJ_READ(relay->dev);
    return 0;
}

/**
  * @brief  ¼ÌµçÆ÷ ¶ÁÈ¡
  * @param  relay handle
  * @retval status.
  */
__user int Relay_Drv_Get(relay_t *relay)
{
    if (!relay) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(relay->dev) ) return -1;
    
    return GPIO_OBJ_READ(relay->dev);
}






