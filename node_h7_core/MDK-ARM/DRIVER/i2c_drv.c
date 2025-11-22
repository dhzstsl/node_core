#include "i2c_drv.h"

/**
  * @brief  i2c 模拟初始化
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Init(i2c_drv_t *i2c)
{
    if (!i2c) return -1;
    if (GPIO_OBJ_CHECK_ERROR(i2c->scl) || \
        GPIO_OBJ_CHECK_ERROR(i2c->sda)) return -1;

    GPIO_OBJ_INIT(i2c->scl ,BSRR);
    GPIO_OBJ_INIT(i2c->sda ,BSRR);
    return 0;
}

/**
  * @brief  i2c SCL 控制接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Scl_Control(i2c_drv_t *i2c, uint8_t stat)
{
    if (!i2c) return -1;
    if (GPIO_OBJ_CHECK_ERROR(i2c->scl) || \
        GPIO_OBJ_CHECK_ERROR(i2c->sda)) return -1;

    if (stat) {
        GPIO_OBJ_SET(i2c->scl);
    }else {
        GPIO_OBJ_RESET(i2c->scl);
    }
    return 0;
}

/**
  * @brief  i2c SDA 控制接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Sda_Control(i2c_drv_t *i2c, uint8_t stat)
{
    if (!i2c) return -1;
    if (GPIO_OBJ_CHECK_ERROR(i2c->scl) || \
        GPIO_OBJ_CHECK_ERROR(i2c->sda)) return -1;

    if (stat) {
        GPIO_OBJ_SET(i2c->sda);
    }else {
        GPIO_OBJ_RESET(i2c->sda);
    }
    return 0;
}

/**
  * @brief  i2c SDA 读取接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Sda_Read(i2c_drv_t *i2c, __user uint8_t *stat)
{
    if (!i2c || !stat) return -1;
    if (GPIO_OBJ_CHECK_ERROR(i2c->scl) || \
        GPIO_OBJ_CHECK_ERROR(i2c->sda)) return -1;

    *stat = GPIO_OBJ_READ(i2c->sda);
    return 0;
}

/**
  * @brief  i2c SDA 读取接口
  * @param hadc i2c handle
  * @retval status.
  */
__user int I2c_Drv_Sda_Get(i2c_drv_t *i2c)
{
    if (!i2c) return -1;
    if (GPIO_OBJ_CHECK_ERROR(i2c->scl) || \
        GPIO_OBJ_CHECK_ERROR(i2c->sda)) return -1;
    
    return GPIO_OBJ_READ(i2c->sda);
}








