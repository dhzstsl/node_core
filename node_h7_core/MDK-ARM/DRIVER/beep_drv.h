#pragma once

#include "drv_def.h"


/**
  * @brief  ·äÃùÆ÷ ³õÊ¼»¯
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Init(beep_t *beep);

/**
  * @brief  ·äÃùÆ÷ ¾ä±ú¼ì²é
  * @param  beep handle
  * @retval status.
  */
int Beep_Check(beep_t *beep);

/**
  * @brief  ·äÃùÆ÷ ÖÃ¸ß
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_On(beep_t *beep);

/**
  * @brief  ·äÃùÆ÷ ÖÃµÍ
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Off(beep_t *beep);

/**
  * @brief  ·äÃùÆ÷ ¶ÁÈ¡
  * @param  beep handle
  * @retval status.
  */
int Beep_Drv_Read(beep_t *beep ,__user uint8_t *stat);

/**
  * @brief  ·äÃùÆ÷ ¶ÁÈ¡
  * @param  beep handle
  * @retval status.
  */
__user int Beep_Drv_Get(beep_t *beep);





