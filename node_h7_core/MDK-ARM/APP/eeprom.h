#pragma once

#include "config.h"
#include "i2c_mid.h"

#define EEP_OPN_BLOCK       0
#define EEP_OPN_UNBLOCK     !EEP_OPN_BLOCK

/**
 * @brief  eeprorm 初始化
 * @param i2c handle
 * @param dev_addr 设备地址
 * @param a1_lv A1引脚电平
 * @param qbyte_s 数据缓存
 * @param qack_s 应答缓存
 * @retval status.
 */
i2c_state_t Eeprom_Init(i2c_dev_t *i2c_dev ,uint8_t dev_addr ,uint8_t a1_lv , uint32_t  qbyte_s , uint32_t qack_s );

/**
 * @brief  检查 eeprorm 是否忙
 * @param i2c handle
 * @param dev_addr 设备地址
 * @retval status: I2C_ADDR_ERROR , true , false
 */
int Eeprom_Is_Busy(i2c_dev_t *i2c_dev ,uint8_t addr);

/**
 * @brief  eeprorm 写入
 * @param i2c handle
 * @retval status.
 */
i2c_state_t Eeprom_Write(i2c_dev_t *i2c_dev, uint32_t reg ,uint8_t *data ,uint32_t len, uint32_t *wokn ,int opn_mod);

/**
 * @brief  eeprorm 读取
 * @param i2c handle
 * @retval status.
 */
i2c_state_t Eeprom_Read(i2c_dev_t *i2c_dev, uint32_t reg ,__user uint8_t *data ,uint32_t len ,int opn_mod);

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
int Eeprom_Init_Check_Memory(i2c_dev_t *i2c_dev ,uint8_t address ,uint8_t al_lv ,uint32_t qbyte_s ,uint32_t qack_s ,__user uint32_t *badmn);

