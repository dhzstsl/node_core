
#include "TFT.h"
/**
 * @brief TFT init
 * @param init tft init handles
 */
void TFT_Init(tft_init_t& tft_info ,ST7735_LTSM& TFT)
{
    if (tft_info.use_swspi = true) {
        // Èí¼þSPI
        TFT.setupGPIO_SPI(
            0,
            tft_info.pin.RST, 
            tft_info.pin.DC, 
            tft_info.pin.CS, 
            tft_info.pin.SCLK, 
            tft_info.pin.SDIN);
    }else {
        // Ó²¼þSPI
        TFT.setupGPIO_SPI(
            tft_info.hal_spi_freq, 
            tft_info.pin.RST, 
            tft_info.pin.DC, 
            tft_info.pin.CS); 
    }
    TFT.TFTInitScreenSize(0, 0 , tft_info.pixl.width , tft_info.pixl.hight);
	  TFT.TFTInitPCBType(TFT.TFT_ST7735S_Black);
}
 
