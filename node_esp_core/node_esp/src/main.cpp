#include <Arduino.h>
#include "Drv/TFT/TFT.h"
#include "Drv/MQTT/mqtt.h"
#include "ArduinoJson.h"

ST7735_LTSM TFT;
PubSubClient *client;

void task0 (void *arg)
{
  JsonDocument doc;
  while (1)
  { 
    String payload;
    long dat = random(-9999 ,9999);
    Serial.printf("dat:%-02d\r\n",dat);
    doc.clear();

    doc["id"] = "1";
    doc["version"] = "1.0";

    JsonObject params = doc["params"].to<JsonObject>();
    JsonObject temp = params["temp"].to<JsonObject>();

    temp["value"] = dat;
    serializeJson(doc,payload);
    client->publish(
       "$sys/hsZF0m0hkC/ESP01/thing/property/post",
       payload.c_str());
    vTaskDelay(5000);
  }
}

void hreat_cb (void *arg){while (1){digitalWrite(2 ,!digitalRead(2));delay(500);}}

void setup() {
  // 串口初始化
  Serial.begin(115200);
  // TFT屏幕初始化
  tft_init_t tft_config;
  TFT_Init(tft_config ,TFT);

  // wifi onenet mqtt云平台 初始化
  client = Onenet_Config_And_Init();

  // led 初始化
  pinMode(4 ,OUTPUT);

  TaskHandle_t test ,hreat;
  xTaskCreate(task0 ,"test" ,1024 * 3,NULL ,3 ,&test);
  // xTaskCreate( hreat_cb,"hreat" ,1024 ,NULL ,4 ,&hreat);
}


void loop() { client->loop(); }



