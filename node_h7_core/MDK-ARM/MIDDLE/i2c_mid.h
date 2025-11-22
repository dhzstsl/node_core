#pragma once

#include "mid_def.h"

#define I2C_STATE_BIT(x)    (0x0001 << x)

#define I2C_STATES \
                    X(SDA_PIN_ERROR     ,I2C_STATE_BIT(0) ,"SDA引脚错误") \
                    X(SDA_PORT_ERROR    ,I2C_STATE_BIT(1) ,"SDA端口错误") \
                    X(SCL_PIN_ERROR     ,I2C_STATE_BIT(2) ,"SCL引脚错误") \
                    X(SCL_PORT_ERROR    ,I2C_STATE_BIT(3) ,"SCL端口错误") \
                    X(HAL_ERROR         ,I2C_STATE_BIT(4) ,"硬件错误") \
                    X(QUEUE_ERROR       ,I2C_STATE_BIT(5) ,"队列错误") \
                    X(ARG_ERROR         ,I2C_STATE_BIT(6) ,"参数错误") \
                    X(ADDR_ERROR        ,I2C_STATE_BIT(7) ,"地址错误") \
                    X(REG_ERROR         ,I2C_STATE_BIT(8) ,"寄存器错误") \
                    X(WRITE_ERROR       ,I2C_STATE_BIT(9) ,"写入错误") \
                    X(READ_ERROR        ,I2C_STATE_BIT(10),"读取错误") \
                    X(DEV_BUSY          ,I2C_STATE_BIT(11),"设备忙") \
                    X(NORMAL            ,0                ,"正常") \

typedef enum {
#define X(name ,value ,desc) I2C_##name=value ,
    I2C_STATES
#undef X
} i2c_state_t;

/**
 * @brief  检查i2c硬件是否正确
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Hal_Check(i2c_dev_t *i2c);

/**
 * @brief  i2c初始化
 * @param i2c handle
 * @param qbyte_len 字节缓存大小
 * @param qack_len 应答缓存大小
 * @retval status.
 */
i2c_state_t I2c_Init(i2c_dev_t *i2c , uint8_t qbyte_len ,uint8_t qack_len);

/**
 * @brief  i2c生成起始信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Start_Generate(i2c_dev_t *i2c);

/**
 * @brief  i2c生成停止信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Stop_Generate(i2c_dev_t *i2c);

/**
 * @brief  i2c发送一个字节
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Send_Byte(i2c_dev_t *i2c , uint8_t byte);

/**
 * @brief  i2c接收一个字节
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Receive_Byte(i2c_dev_t *i2c , __user uint8_t *byte);

/**
 * @brief  i2c发送一个应答信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Send_Ack(i2c_dev_t *i2c , uint8_t ack);

/**
 * @brief  i2c接收一个应答信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Receive_Ack(i2c_dev_t *i2c , __user uint8_t *ack);

/**
 * @brief  i2c写入设备
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Write(i2c_dev_t *i2c , uint8_t reg ,__user uint8_t *data ,uint32_t len ,__user uint8_t *pokn);

/**
 * @brief  i2c读取设备
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Read(i2c_dev_t *i2c , uint8_t reg ,__user uint8_t *data ,uint32_t len ,__user uint8_t *pokn);


/**
 * @brief  应答错误处理
 * @param i2c handle
 * @retval status.
 */
void I2c_Ack_Error_Handle(i2c_dev_t *i2c);
