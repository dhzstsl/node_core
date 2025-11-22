#pragma once

#include "ST7735_LTSM.hpp"
#include "fonts_LTSM/FontDefault_LTSM.hpp"
#include <Arduino.h>

typedef struct 
{
    uint8_t RST =  17;// 复位引脚
    uint8_t DC  =  16;// 数据/命令 引脚
    uint8_t CS  =  4;// SPI片选引脚
    uint8_t SCLK = 18;// SPI时钟引脚
    uint8_t SDIN = 19; // SPI数据引脚
} tft_pin_t;

typedef struct 
{
    // TFT宽度
    uint32_t width = 128;
    // 高度
    uint32_t hight = 160;
} tft_pixl_t;

typedef struct 
{
    tft_pin_t pin;
    tft_pixl_t pixl;
    bool use_swspi = false;
    uint16_t comm_delay = 0;
    uint32_t hal_spi_freq = (10000000);
} tft_init_t;


/**
 * @brief TFT init
 * @param init tft init handles
 */
void TFT_Init(tft_init_t& tft_info ,ST7735_LTSM& TFT);




