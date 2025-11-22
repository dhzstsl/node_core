#include "beep_drv.h"
  
/**
  * @brief  ·äÃùÆ÷ ³õÊ¼»¯
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Init(beep_t *beep)
{
    if (!beep) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(beep->dev) ) return -1;

    GPIO_OBJ_INIT(beep->dev ,BSRR);
    return 0;
}

/**
  * @brief  ·äÃùÆ÷ ¾ä±ú¼ì²é
  * @param  beep handle
  * @retval status.
  */
int Beep_Check(beep_t *beep)
{
    if (!beep) return -1;
    return GPIO_OBJ_CHECK_ERROR(beep->dev);
}

/**
  * @brief  ·äÃùÆ÷ ÖÃ¸ß
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_On(beep_t *beep)
{
    if (!beep) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(beep->dev) ) return -1;
    GPIO_OBJ_SET(beep->dev);
    return 0; 
}

/**
  * @brief  ·äÃùÆ÷ ÖÃµÍ
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Off(beep_t *beep)
{
    if (!beep) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(beep->dev) ) return -1;
    GPIO_OBJ_RESET(beep->dev);
    return 0;
}

/**
  * @brief  ·äÃùÆ÷ ¶ÁÈ¡
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Read(beep_t *beep ,__user uint8_t *stat)
{
    if (!beep || !stat) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(beep->dev) ) return -1;
    *stat = GPIO_OBJ_READ(beep->dev);
    return 0;
}

/**
  * @brief  ·äÃùÆ÷ ¶ÁÈ¡
  * @param  beep handle
  * @retval status.
  */
__user int Beep_Drv_Get(beep_t *beep)
{
    if (!beep) return -1;
    if ( GPIO_OBJ_CHECK_ERROR(beep->dev) ) return -1;
    
    return GPIO_OBJ_READ(beep->dev);
}

