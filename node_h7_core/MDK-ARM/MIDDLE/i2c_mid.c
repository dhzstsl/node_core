#include "i2c_mid.h"
#include "mid_queue.h"
#include "i2c_drv.h"

#define OPN_CHECK(__FUNC__)     if (__FUNC__ != 0) return I2C_HAL_ERROR;
#define ARG_CHECK(__I2C__)      do { \
                                        i2c_state_t e_code = I2c_Hal_Check(__I2C__); \
                                        if (e_code!= I2C_NORMAL) return e_code;    \
                                    }while (0)     

// 驱动层API
i2c_ctl_api_t api = {
    .init = I2c_Drv_Init,
    .scl_ctl = I2c_Drv_Scl_Control,
    .sda_ctl = I2c_Drv_Sda_Control,
    .sda_get = I2c_Drv_Sda_Get,
    .sda_read = I2c_Drv_Sda_Read
} ;

/**
 * @brief  检查i2c硬件是否正确
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Hal_Check(i2c_dev_t *i2c)
{
    if ( !i2c ) return I2C_ARG_ERROR;
    i2c_state_t e_code = I2C_NORMAL;
    if ( !i2c->hal.scl.gpio.port ) {
        e_code |= I2C_SCL_PORT_ERROR;
        e_code |= HAL_ERROR;
    }
    if ( !i2c->hal.scl.gpio.pin ) {
        e_code |= I2C_SCL_PIN_ERROR;
        e_code |= HAL_ERROR;
    }

    if ( !i2c->hal.sda.gpio.port ) {
        e_code |= I2C_SDA_PORT_ERROR;
        e_code |= HAL_ERROR;
    }
    if ( !i2c->hal.sda.gpio.pin ) {
        e_code |= I2C_SDA_PIN_ERROR;
        e_code |= HAL_ERROR;
    }
    return e_code;
}

/**
 * @brief  i2c初始化
 * @param i2c handle
 * @param qbyte_len 字节缓存大小
 * @param qack_len 应答缓存大小
 * @retval status.
 */
i2c_state_t I2c_Init(i2c_dev_t *i2c , uint8_t qbyte_len ,uint8_t qack_len)
{
    i2c_state_t e_code = I2C_NORMAL;

    // 申请队列
    i2c->qbyte = Queue_Create(qbyte_len);
    i2c->qack = Queue_Create(qack_len);

    // 判断队列创建是否成功
    if ( !i2c->qbyte || !i2c->qack ) {
        e_code |= I2C_QUEUE_ERROR;
    }
    // 绑定API
    i2c->api = &api;

    // 驱动初始化
    if (i2c->api->init(&i2c->hal) != 0){
        e_code |= I2C_HAL_ERROR;
    }
    // 检查硬件
    e_code |= I2c_Hal_Check(i2c);

    i2c->api->scl_ctl(&i2c->hal ,1);
    i2c->api->sda_ctl(&i2c->hal ,1);

    // 检查队列
    return e_code;
}

/**
 * @brief  i2c生成起始信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Start_Generate(i2c_dev_t *i2c)
{
    ARG_CHECK(i2c);
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,0));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));
    return I2C_NORMAL;
}

/**
 * @brief  i2c生成停止信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Stop_Generate(i2c_dev_t *i2c)
{
    ARG_CHECK(i2c);
    
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,0));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,1));
    return I2C_NORMAL;
}

/**
 * @brief  i2c发送一个字节
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Send_Byte(i2c_dev_t *i2c , uint8_t byte)
{
    ARG_CHECK(i2c);

    for (uint8_t i = 0; i < 8; i++)
    {
        OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,byte & (0x80 >> i)));
        OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
        OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));
    }
    return I2C_NORMAL;
}

/**
 * @brief  i2c接收一个字节
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Receive_Byte(i2c_dev_t *i2c , __user uint8_t *byte)
{
    ARG_CHECK(i2c);
    i2c->hal.read_reg = 0x00;

    // 释放信号线
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,1));
    for (uint8_t i = 0; i < 8; i++)
    {
        OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
        i2c->hal.read_reg <<= 1;
        if ( i2c->api->sda_get(&i2c->hal)) {
            i2c->hal.read_reg += 0x01;
        }
        OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));
    }
    // 将最新的字节存入寄存器
    if (byte)*byte = i2c->hal.read_reg;
    // 将字节存入队列
    if (Queue_Enqueue( i2c->qbyte ,i2c->hal.read_reg ) != QSTATE_IS_NOEMAL)
    {
        return I2C_QUEUE_ERROR;
    }
    return I2C_NORMAL;
}

/**
 * @brief  i2c发送一个应答信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Send_Ack(i2c_dev_t *i2c , uint8_t ack)
{
    ARG_CHECK(i2c);
    
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,ack));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));

    return I2C_NORMAL;
}

/**
 * @brief  i2c接收一个应答信号
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Receive_Ack(i2c_dev_t *i2c , __user uint8_t *ack)
{
    ARG_CHECK(i2c);
    
    OPN_CHECK(i2c->api->sda_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,1));
    OPN_CHECK(i2c->api->sda_read(&i2c->hal ,&i2c->hal.ack_reg));
    // 将最新的ack存入寄存器
    if (ack)*ack = i2c->hal.ack_reg;
    OPN_CHECK(i2c->api->scl_ctl(&i2c->hal ,0));

    // 将ack存入队列
    if (Queue_Enqueue( i2c->qack ,i2c->hal.ack_reg ) != QSTATE_IS_NOEMAL)
    {
        return I2C_QUEUE_ERROR;
    }

    return I2C_NORMAL;
}

/**
 * @brief  i2c写入设备
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Write(i2c_dev_t *i2c , uint8_t reg ,__user uint8_t *data ,uint32_t len ,__user uint8_t *pokn)
{
    ARG_CHECK(i2c);
    OPN_CHECK(I2c_Start_Generate(i2c));
    uint8_t ack;
    // 发送从机地址
    if (I2c_Send_Byte(i2c, i2c->hal.dev_addr) != I2C_NORMAL || \
    I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL ){
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return (i2c_state_t)(I2C_ADDR_ERROR | I2C_HAL_ERROR);
    }

    if (ack) {
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return I2C_ADDR_ERROR;
    }

    // 发送寄存器地址
    if (I2c_Send_Byte(i2c, reg) != I2C_NORMAL || \
    I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL ){
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return (i2c_state_t)(I2C_REG_ERROR | I2C_HAL_ERROR);
    }

    if (ack) {
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return I2C_REG_ERROR;
    }

    for (uint32_t i = 0; i < len; i++)
    {
        if (I2c_Send_Byte(i2c, data[i]) != I2C_NORMAL  || \
            I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL) {
            I2c_Stop_Generate(i2c);
            if (pokn) *pokn = i;
            return (i2c_state_t)(I2C_WRITE_ERROR | I2C_HAL_ERROR);
        }
        if (ack) {
            I2c_Stop_Generate(i2c);
            if (pokn) *pokn = 0;
            return I2C_WRITE_ERROR;
        }
    }

    if (pokn) *pokn = len;
    I2c_Stop_Generate(i2c);
    return I2C_NORMAL;
}

/**
 * @brief  i2c读取设备
 * @param i2c handle
 * @retval status.
 */
i2c_state_t I2c_Read(i2c_dev_t *i2c , uint8_t reg ,__user uint8_t *data ,uint32_t len ,__user uint8_t *pokn)
{
    ARG_CHECK(i2c);
    OPN_CHECK(I2c_Start_Generate(i2c));
    uint8_t ack;
    // 发送从机地址
    if (I2c_Send_Byte(i2c, i2c->hal.dev_addr) != I2C_NORMAL || \
    I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL ){
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return (i2c_state_t)(I2C_ADDR_ERROR | I2C_HAL_ERROR);
    }

    if (ack) {
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return I2C_ADDR_ERROR;
    }

    // 发送寄存器地址
    if (I2c_Send_Byte(i2c, reg) != I2C_NORMAL || \
    I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL ){
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return (i2c_state_t)(I2C_REG_ERROR | I2C_HAL_ERROR);
    }

    if (ack) {
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return I2C_REG_ERROR;
    }

    // 重复起始信号
    OPN_CHECK(I2c_Start_Generate(i2c));

    // 发送从机读地址
    if (I2c_Send_Byte(i2c, i2c->hal.dev_addr | 0x01) != I2C_NORMAL || \
    I2c_Receive_Ack(i2c ,&ack) != I2C_NORMAL ){
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return (i2c_state_t)(I2C_ADDR_ERROR | I2C_HAL_ERROR);
    }

    if (ack) {
        I2c_Stop_Generate(i2c);
        if (pokn) *pokn = 0;
        return I2C_ADDR_ERROR;
    }

    // 读取数据
    for (uint32_t i = 0; i < len; i++)
    {
        if (i < (len) - 1) {
            if ( I2c_Receive_Byte(i2c ,&data[i]) != I2C_NORMAL || \
                I2c_Send_Ack(i2c ,0) != I2C_NORMAL){
                    I2c_Stop_Generate(i2c);
                    if (pokn) *pokn = i;
                    return (i2c_state_t)(I2C_READ_ERROR | I2C_HAL_ERROR);
                }
        }else {
            if ( I2c_Receive_Byte(i2c ,&data[i]) != I2C_NORMAL || \
                I2c_Send_Ack(i2c ,1) != I2C_NORMAL){
                    I2c_Stop_Generate(i2c);
                    if (pokn) *pokn = i;
                    return (i2c_state_t)(I2C_READ_ERROR | I2C_HAL_ERROR);
                }
        }
    }

    if (pokn) *pokn = len;
    I2c_Stop_Generate(i2c);
    return I2C_NORMAL;
}

/**
 * @brief  应答错误处理
 * @param i2c handle
 * @retval status.
 */
void I2c_Ack_Error_Handle(i2c_dev_t *i2c)
{
    if (!i2c) return ;
    if (I2c_Hal_Check(i2c) != I2C_NORMAL || !i2c->qack) return;
    // 停止信号
    I2c_Stop_Generate(i2c);
    Queue_Clear(i2c->qack);
}





