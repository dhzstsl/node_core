#include "app.h"
#include "config.h"
#include "beep_mid.h"
#include "relay_mid.h"
#include "rgb_mid.h"
#include "key_mid.h"
#include "i2c_mid.h"
#include "uart_mid.h"
#include "eeprom.h"
#include "esp_mid.h"
#include "mid_queue.h"
#include "misc.h"

rgb_t rgb0;
i2c_dev_t eeprom0 ,eeprom1;
esp_t esp;

TaskHandle_t Hreat;
cJSON *Root;
void Task_Hreat(void *arg)
{   
    Root = cJSON_CreateObject();
    
    if ( !Root ) {
        printf("Root null\r\n");
    }  
    
    cJSON_AddStringToObject(Root ,"value" ,"Hello");
    
    char *msg = cJSON_PrintUnformatted(Root);
    
    cJSON_Delete(Root); 
    
    if (Uart_Snd_String(&debug ,msg) == UART_NORMAL)
    {
        printf("normal\r\n");
    }else {
        printf("hal error\r\n");
    }
    
    free(msg);
    
    while (1)
    {
        Rgb_Control(&rgb0 ,RGB_Cyan);
        vTaskDelay(500);
        Rgb_Control(&rgb0 ,RGB_Black);
        vTaskDelay(500);
    }
}

void Init(void)
{
    // rgb灯初始化
    Rgb_Init(&rgb0 ,(io_dev_t [3]){ \
        {.gpio.port = GPIOE ,.gpio.pin = GPIO_PIN_5} , \
        {.gpio.port = GPIOE ,.gpio.pin = GPIO_PIN_4} , \
        {.gpio.port = GPIOE ,.gpio.pin = GPIO_PIN_6}});
    rgb_color_t color;
    Rgb_Read(&rgb0 ,&color);
    if (color != RGB_Black) {
        Rgb_Control(&rgb0 ,RGB_Black);
    }
    // 调试串口初始化
    Debug_Init(NULL);
    // eeprom0初始化
    if( Eeprom_Init(&eeprom0 ,0xA0 ,0 ,32 ,32) != I2C_NORMAL){
        printf ( "eeprom0 init failed ,please check hardware\r\n" ) ;
    }else{
        printf( "eeprom0 init success\r\n") ;
    }
    // eeprom1初始化
    if( Eeprom_Init(&eeprom0 ,0xA0 ,1 ,32 ,32) != I2C_NORMAL){
        printf ( "eeprom1 init failed ,please check hardware\r\n" ) ;
    }else{
        printf( "eeprom1 init success\r\n") ;
    }


    // WIFI模组
    Esp_Init(&esp ,3 ,GPIOE ,GPIO_PIN_3 ,32);
    
    if ( pdPASS != xTaskCreate(Task_Hreat ,"Hreat" ,1024 ,NULL ,4 ,&Hreat))
    {
        Rgb_Control(&rgb0 ,RGB_Red);
        printf("hreate task create success\r\n");
    }else{
        Rgb_Control(&rgb0 ,RGB_Green);
        printf("hreate task create success\r\n");
    }
}


