#pragma once

#include "mid_def.h"


/**
 * @brief  ·äÃùÆ÷ ³õÊ¼»¯
 * @param beep beep handle
 * @retval status.
 */
int Beep_Init(beep_t *beep ,GPIO_TypeDef *port ,uint16_t pin);

/**
 * @brief  ·äÃùÆ÷ Ãù½Ğ
 * @param beep beep handle
 * @retval status.
 */
int Beep_Cba(beep_t *beep ,uint32_t us ,uint32_t t);
