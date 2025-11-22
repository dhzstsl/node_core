#pragma once 

#include "drv_def.h"


/**
  * @brief  i2c 模拟初始化
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Init(i2c_drv_t *i2c);

/**
  * @brief  i2c SCL 控制接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Scl_Control(i2c_drv_t *i2c, uint8_t stat);

/**
  * @brief  i2c SDA 控制接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Sda_Control(i2c_drv_t *i2c, uint8_t stat);

/**
  * @brief  i2c SCL 读取接口
  * @param hadc i2c handle
  * @retval status.
  */
int I2c_Drv_Sda_Read(i2c_drv_t *i2c, __user uint8_t *stat);

/**
  * @brief  i2c SCL 读取接口
  * @param hadc i2c handle
  * @retval status.
  */
__user int I2c_Drv_Sda_Get(i2c_drv_t *i2c);





