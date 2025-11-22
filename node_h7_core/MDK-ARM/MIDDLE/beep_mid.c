#include "beep_drv.h"
#include "beep_mid.h"

/**
 * @brief  ·äÃùÆ÷ ³õÊ¼»¯
 * @param beep beep handle
 * @retval status.
 */
int Beep_Init(beep_t *beep ,GPIO_TypeDef *port ,uint16_t pin)
{
    if ( !beep || !port || !pin ) return -1;

    beep->dev.gpio.port = port;
    beep->dev.gpio.pin = pin;

    if ( Beep_Check(beep) ) return -1;

    return Beep_Drv_Init(beep);
}

/**
 * @brief  ·äÃùÆ÷ Ãù½Ğ
 * @param beep beep handle
 * @retval status.
 */
int Beep_Cba(beep_t *beep ,uint32_t us ,uint32_t t)
{
    if (!beep) return -1;
    for (uint32_t j = 0 ; j < t ; j ++){
        for (uint32_t i = 0; i < (us*2) ; i++)
        {
            if ( i < us ) {
                Beep_Drv_Off(beep);
            }else {
                Beep_Drv_On(beep);
            }
        }
        HAL_Delay(1);
    }
    return 0;
}









