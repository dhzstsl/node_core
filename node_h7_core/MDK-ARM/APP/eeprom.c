#include "eeprom.h"
#include "i2c_mid.h"
#include "mid_queue.h"



/**
 * @brief  eeprorm 初始化
 * @param i2c handle
 * @param dev_addr 设备地址
 * @param a1_lv A1引脚电平
 * @param qbyte_s 数据缓存
 * @param qack_s 应答缓存
 * @retval status.
 */
i2c_state_t Eeprom_Init(i2c_dev_t *i2c_dev ,uint8_t dev_addr ,uint8_t a1_lv , uint32_t  qbyte_s , uint32_t qack_s )
{
    if (!i2c_dev) return I2C_ARG_ERROR;
    // I2C初始化
    i2c_dev->hal.scl.gpio.port = GPIOB;
    i2c_dev->hal.scl.gpio.pin = GPIO_PIN_8;

    i2c_dev->hal.sda.gpio.port = GPIOB;
    i2c_dev->hal.sda.gpio.pin = GPIO_PIN_9;
    i2c_dev->hal.dev_addr = dev_addr;
    if ( a1_lv ) {
        i2c_dev->hal.dev_addr |= (1 << 2);
    }else{
        i2c_dev->hal.dev_addr &= ~(1 << 2);
    }
    return I2c_Init(i2c_dev ,qbyte_s ,qack_s);
}
 
/**
 * @brief  检查 eeprorm 是否忙
 * @param i2c handle
 * @param addr 设备地址 ,为NULL则使用初始化地址,否则使用该设备地址
 * @retval status: I2C_ADDR_ERROR , true , false
 */
int Eeprom_Is_Busy(i2c_dev_t *i2c_dev ,uint8_t addr)
{
    I2c_Start_Generate(i2c_dev);

    if (I2c_Send_Byte(i2c_dev  ,addr ? addr : i2c_dev->hal.dev_addr) != I2C_NORMAL || \
        I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg) != I2C_NORMAL)
    {
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_ADDR_ERROR;
    }else {
        I2c_Stop_Generate(i2c_dev);
        if ( i2c_dev->hal.ack_reg ) {
            return (int)true;
        }else {
            return (int)false;
        }
    }
}

/**
 * @brief  eeprorm 写入
 * @note 写入存储器,当设备忙且opn_mod为EEP_OPN_BLOCK时,会阻塞等待设备完成工作后写入,当opn_mod为EEP_OPN_UNBLOCK时会直接退出
 * @param i2c handle
 * @param reg 寄存器地址 0-0x1FFFF
 * @param data 写入的用户地址,不可为NULL
 * @param len 写入的长度
 * @param wokn 实际写入数量指针,该参数可以为NULL
 * @param opn_mod 操作模式
 *  @arg EEP_OPN_BLOCK      阻塞操作模式
 *  @arg EEP_OPN_UNBLOCK    非阻塞操作模式
 * @retval status.
 */
i2c_state_t Eeprom_Write(i2c_dev_t *i2c_dev, uint32_t reg ,uint8_t *data ,uint32_t len, uint32_t *wokn ,int opn_mod)
{
    uint8_t addr = (i2c_dev->hal.dev_addr | ((reg & (0x01 << 16)) ? (0x01 << 1):0x00));

    int stat = Eeprom_Is_Busy(i2c_dev ,addr);
    if ( stat == (int)I2C_ADDR_ERROR ){
        return I2C_ADDR_ERROR;
    }else if (stat == (int)true){
        if (opn_mod == EEP_OPN_UNBLOCK) return I2C_DEV_BUSY;
        while ( 1 ) {
            switch ( Eeprom_Is_Busy(i2c_dev ,addr) ){
                case I2C_ADDR_ERROR: return I2C_ADDR_ERROR;
                case (int)true : continue;
                case (int)false: break;
            } 
        } 
    }

    // 起始信号
    I2c_Start_Generate(i2c_dev);

    // 发送设备地址
    I2c_Send_Byte(i2c_dev , addr);
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        printf("device address error:%02X\r\n" ,i2c_dev->hal.dev_addr);
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_ADDR_ERROR;
    }

    // 发送寄存器地址高位
    I2c_Send_Byte(i2c_dev , (uint8_t)(reg >> 8));
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        printf("high address error:%02X\r\n" ,(uint8_t)(reg >> 8));
        I2c_Ack_Error_Handle(i2c_dev);        
        return I2C_REG_ERROR;
    }

    // 发送寄存器地址低位
    I2c_Send_Byte(i2c_dev ,(uint8_t)reg);
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        printf("low address error:%02X\r\n" ,(uint8_t)(reg));
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_REG_ERROR;
    }

    for(uint32_t i = 0 ; i < len ; i ++)
    {
        I2c_Send_Byte(i2c_dev ,data[i]);
        I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
        if (i2c_dev->hal.ack_reg) {
            I2c_Ack_Error_Handle(i2c_dev);
            if (wokn) *wokn = i;
            return I2C_WRITE_ERROR;
        }
    }
    if (wokn) *wokn = len;
    // 停止信号
    I2c_Stop_Generate(i2c_dev);
    return I2C_NORMAL;
}

/**
 * @brief  eeprorm 读取
 * @note 读取存储器,当设备忙且opn_mod为EEP_OPN_BLOCK时,会阻塞等待设备完成工作后读取,当opn_mod为EEP_OPN_UNBLOCK时会直接退出
 * @param i2c handle
 * @param reg 寄存器地址 0-0x1FFFF
 * @param data 读取的用户地址,NULL时会自动存入设备字节读取队列
 * @param len 读取的长度
 * @param opn_mod 操作模式
 *  @arg EEP_OPN_BLOCK      阻塞操作模式
 *  @arg EEP_OPN_UNBLOCK    非阻塞操作模式
 * @retval status.
 */
i2c_state_t Eeprom_Read(i2c_dev_t *i2c_dev, uint32_t reg ,__user uint8_t *data ,uint32_t len ,int opn_mod)
{
    if (I2c_Hal_Check(i2c_dev) != I2C_NORMAL) return I2C_HAL_ERROR;
    if ( !len) return I2C_ARG_ERROR;
    uint8_t addr = (i2c_dev->hal.dev_addr | ((reg & (0x01 << 16)) ? (0x01 << 1):0x00));

    // 检查是否芯片忙
    int stat = Eeprom_Is_Busy(i2c_dev ,addr);
    if ( stat == (int)I2C_ADDR_ERROR ){
        // 地址错误 无响应
        return I2C_ADDR_ERROR;
    }else if (stat == (int)true){
        // 设备忙 
        if (opn_mod == EEP_OPN_UNBLOCK) return I2C_DEV_BUSY;
        while ( 1 ) {
            switch ( Eeprom_Is_Busy(i2c_dev ,addr) ){
                case I2C_ADDR_ERROR: return I2C_ADDR_ERROR;
                case (int)true : continue;
                case (int)false: break;
            } 
        } 
    }

    // 起始信号
    I2c_Start_Generate(i2c_dev);

    // 发送设备地址
    
    I2c_Send_Byte(i2c_dev ,addr);
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_ADDR_ERROR;
    }

    // 发送寄存器地址高位
    I2c_Send_Byte(i2c_dev ,(uint8_t)(reg >> 8));
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        I2c_Ack_Error_Handle(i2c_dev);        
        return I2C_REG_ERROR;
    }

    // 发送寄存器地址低位
    I2c_Send_Byte(i2c_dev ,(uint8_t)(reg));
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_REG_ERROR;
    }

    // 重复起始信号
    I2c_Start_Generate(i2c_dev);

    // 发送读设备地址
    I2c_Send_Byte(i2c_dev ,addr | 0x01);
    I2c_Receive_Ack(i2c_dev ,&i2c_dev->hal.ack_reg);
    if (i2c_dev->hal.ack_reg) {
        I2c_Ack_Error_Handle(i2c_dev);
        return I2C_ADDR_ERROR;
    }

    // 读取
    for(uint32_t i = 0 ; i < len ; i ++)
    {
        I2c_Receive_Byte(i2c_dev ,data ? &data[i] : NULL);
        I2c_Send_Ack(i2c_dev ,(i == (len - 1)));
    }

    // 停止信号
    I2c_Stop_Generate(i2c_dev);
    return I2C_NORMAL;
}

/**
 * @brief  eeprorm 初始化并检查内存
 * @param i2c handle
 * @param address 设备地址
 * @param a1_lv A1引脚电平
 * @param qbyte_s 数据缓存
 * @param qack_s 应答缓存
 * @param badmn 坏 块/寄存器 数量
 * @retval status.
 */
int Eeprom_Init_Check_Memory(i2c_dev_t *i2c_dev ,uint8_t address ,uint8_t al_lv ,uint32_t qbyte_s ,uint32_t qack_s ,__user uint32_t *badmn)
{
    i2c_state_t stat = Eeprom_Init(i2c_dev ,address ,al_lv ,qbyte_s ,qbyte_s);
    if ( stat != I2C_NORMAL) {
        printf ( "eeprom init failed,error code:%d\r\n" ,stat )  ;
    }

    static uint8_t test_data[0x1FFFF];
    printf("set write memory\r\n");
    for (uint32_t i = 0; i < 0x1FFFF; i++)
    {
        test_data[i] = 0xAA;
        if (!(i%200)) printf("schedule:%lu/131,071\r" ,i);
    }
    printf("\n");
    printf("data set end:0xAA\r\n");

    uint32_t wokn = 0;
    i2c_state_t wstat = Eeprom_Write(i2c_dev ,0x0000 ,test_data ,sizeof(test_data) ,&wokn ,EEP_OPN_BLOCK);
    if (stat != I2C_NORMAL){
        printf("write failed,test stop,error code:%d ,write success number:%d\r\n" ,wstat ,wokn);
        return -1;
    }else {
        printf("write success\r\n");
    }

    printf("read register\r\n");
    i2c_state_t rstat = Eeprom_Read(i2c_dev ,0x0000 ,test_data ,sizeof(test_data) ,EEP_OPN_BLOCK);
    printf("verify result\r\n");
    uint32_t error_cnt = 0;
    for (uint32_t i = 0; i < 0x1FFFF; i++)
    {
        if (!(i%200)) printf("schedule:%lu/131,071\r" ,i);
        
        if (test_data[i] != 0xAA)
        {
            error_cnt ++;
            printf("\nat present error number:%d ,reg address:%02X\r\n" ,error_cnt ,i);
        }
    }
    printf("\n");
    printf("the all error number:%d\r\n" ,error_cnt);
    if (badmn) *badmn = error_cnt;
    return 0;
}





