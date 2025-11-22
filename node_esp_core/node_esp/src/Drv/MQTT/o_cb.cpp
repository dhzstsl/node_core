#include "o_cb.h"
#include "mqtt.h"
#include "../TFT/TFT.h"


extern PubSubClient *client;
extern ST7735_LTSM TFT;

void TFT_ShowChar_Cb(JsonDocument& doc)
{
    const char *text = doc["params"]["text"];
    if (!strcmp(text ,"clear")){
        TFT.fillRect(0,0,128,160 ,0);
        return ;
    }
    int x = doc["params"]["x"].as<int>();
    int y = doc["params"]["y"].as<int>();
    TFT.setCursor(x ,y);
    TFT.println(text);
}

void Board_Control_Cb(JsonDocument& doc)
{
    JsonDocument cb;
    String payload;
    cb["id"] = doc["id"];
    cb["code"] = 0;
    cb["message"] = "success";
    serializeJson(cb ,payload);
    client->publish(
        "$sys/hsZF0m0hkC/ESP01/thing/property/set_reply",
        payload.c_str()
    );

    digitalWrite(4 ,doc["params"]["LED"].as<int>());
}
