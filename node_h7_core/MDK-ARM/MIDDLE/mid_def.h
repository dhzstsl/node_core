#pragma once

#include "drv_def.h"

typedef struct 
{
    uint32_t front ,rear ;
    uint32_t size;
    uint8_t data[1];
} mid_queue_t;

// ***************************************************************I2C*************************************************
typedef struct 
{
    /**
     * @brief  i2c 模拟初始化
     * @param hadc i2c handle
     * @retval status.
     */
    int (*init)(i2c_drv_t *i2c);

    /**
     * @brief  i2c SCL 控制接口
     * @param hadc i2c handle
     * @retval status.
     */
    int (*scl_ctl)(i2c_drv_t *i2c, uint8_t stat);

    /**
     * @brief  i2c SDA 控制接口
     * @param hadc i2c handle
     * @retval status.
     */
    int (*sda_ctl)(i2c_drv_t *i2c, uint8_t stat);

    /**
     * @brief  i2c SCL 读取接口
     * @param hadc i2c handle
     * @retval status.
     */
    int (*sda_read)(i2c_drv_t *i2c, __user uint8_t *stat);

    /**
     * @brief  i2c SCL 读取接口
     * @param hadc i2c handle
     * @retval status.
     */
    __user int (*sda_get)(i2c_drv_t *i2c);
} i2c_ctl_api_t;



typedef struct 
{
    /**
     * @brief  硬件信息
     */
    i2c_drv_t hal;

    /**
     * @brief  硬件控制api
     */
    i2c_ctl_api_t *api;

    /**
     * @brief  字节队列与应答队列
     */
    mid_queue_t *qbyte ,*qack;
} i2c_dev_t;

// ***************************************************************Uart*************************************************
#include "uart_drv.h"
typedef struct 
{
        /**
     * @brief  Uart 初始化
     * @param uart handle
     * @retval status.
     */
    int (*init)(uart_drv_t *uart);

    /**
     * @brief  Uart 发送一个字节
     * @param uart handle
     * @retval status.
     */
    int (*snd_byte)(uart_drv_t *uart ,__user uint8_t data);

    /**
     * @brief  Uart 发送字节流
     * @param uart handle
     * @retval status.
     */
    int (*snd_stream)(uart_drv_t *uart ,__user uint8_t *data ,uint32_t len);

        /**
     * @brief  Uart 更改波特率
     * @param uart handle
     * @retval status.
     */
    int (*fix_baud)(uart_drv_t *uart ,uint32_t baud);

    /**
     * @brief  Uart 更改校验位
     * @param uart handle
     * @retval status.
     */
    int (*fix_parity)(uart_drv_t *uart ,uint32_t parity);

    /**
     * @brief  Uart 更改停止位
     * @param uart handle
     * @retval status.
     */
    int (*fix_stop_bit)(uart_drv_t *uart ,uint32_t stop_bit);
} uart_ctl_api_t;

typedef struct 
{
        /**
     * @brief  硬件信息
     */
    uart_drv_t hal;

    /**
     * @brief  硬件控制api
     */
    uart_ctl_api_t *api;

    /**
     * @brief  数据队列
     */
    mid_queue_t *qdata;
} uart_dev_t ;


typedef struct {
    uint8_t ndrv;           // 设备号

    struct 
    {
        uint32_t baud_rate;     // 波特率
        uint32_t stop_bit;      // 停止位
        uint32_t parity;        // 校验
    } arg;
    
    struct 
    {
        uint8_t rx;         // 接收中断
        uint8_t idle;       // 空闲中断
    } _int;
    
    struct {
        uint32_t rx[2];      // 接收中断优先级
        uint32_t idle[2];    // 空闲中断优先级
    } priority;

    struct 
    {
        void (*rx) (uint8_t rx_data ,void *dev);    // 字节中断回调
        void (*idle) (void *dev);                   // 空闲中断回调
    } callback;
} uart_init_t ;


