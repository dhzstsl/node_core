#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "stm32h750xx.h"
#include "stm32h7xx_hal.h"

#define __user
#define GPIO_OBJ_OK         0
#define GPIO_OBJ_NOT_OK     1

#define GPIO_GET_STATE_REG(__DEV__ ,__MEMBER__)  (reg_t *)&(((io_dev_t)__DEV__).gpio.port->__MEMBER__)

#define GPIO_OBJ_INIT(__DEV__ ,__MEMBER__)      do { \
                                                    __DEV__.state = GPIO_GET_STATE_REG(__DEV__ ,__MEMBER__); \
                                                    __DEV__.set = __DEV__.gpio.pin; \
                                                    __DEV__.reset = __DEV__.gpio.pin << 16U; \
                                                } while(0)

#define GPIO_OBJ_CHECK_ERROR(__DEV__)              (!__DEV__.gpio.port || !__DEV__.gpio.pin)
#define GPIO_OBJ_SET(__DEV__)                   __DEV__.state->data = __DEV__.set
#define GPIO_OBJ_RESET(__DEV__)                 __DEV__.state->data = __DEV__.reset
#define GPIO_OBJ_READ(__DEV__)                  ((__DEV__.gpio.port->IDR & __DEV__.gpio.pin)?1:0)

#define RGB_BITS(x)                     (0x01 << x)
#define RGB_IS_RED(__COLOR__)           (GPIO_PinState)((__COLOR__ & RGB_Red) ? true : false)
#define RGB_IS_GREEN(__COLOR__)         (GPIO_PinState)((__COLOR__ & RGB_Green) ? true : false)
#define RGB_IS_BLUE(__COLOR__)          (GPIO_PinState)((__COLOR__ & RGB_Blue) ? true : false)


typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
}gpio_t ;

typedef struct {
    __IO uint32_t data;
}reg_t ;

// define io structure
typedef struct {
    gpio_t gpio;
    reg_t *state;
    __IO uint32_t set ,reset;
} io_dev_t;

// define beep structure
typedef struct {
    io_dev_t dev;
} beep_t;

// define relay structure
typedef struct {
    io_dev_t dev;
} relay_t;

// define key structure
typedef struct {
    io_dev_t dev;
} key_t;

// define rgb structure
typedef struct {
    io_dev_t red ,green ,blue;
} rgb_t;

// define soft i2c structure
typedef struct {
    io_dev_t scl ,sda;
    uint8_t dev_addr;
    uint8_t read_reg;
    uint8_t ack_reg;
} i2c_drv_t;


//  define uart init structure
typedef struct 
{
    uint32_t baud_rate;     // 波特率
    uint32_t stop_bit;      // 停止位
    uint32_t parity;        // 校验
    uint8_t rx_int;         // 接收中断
    uint8_t idle_int;       // 空闲中断
    uint8_t ndrv;           // 设备号
    struct {
        uint32_t rx[2];      // 接收中断优先级
        uint32_t idle[2];    // 空闲中断优先级
    } priority;
    struct 
    {
        void (*rx) (uint8_t rx_data ,void *dev);    // 字节中断回调
        void (*idle) (void *dev);                   // 空闲中断回调
    } callback;
} uart_drv_init_t;


//  define uart structure
typedef struct 
{
    struct {
        reg_t *rdr;    // 接收寄存器
        reg_t *tdr;    // 发送寄存器
    } reg ;
    USART_TypeDef *hal;     // 设备
    uart_drv_init_t init;   // 初始化字段
    void *owner;
} uart_drv_t;


