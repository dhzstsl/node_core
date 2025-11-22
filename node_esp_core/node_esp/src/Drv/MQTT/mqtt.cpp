#include "mqtt.h"
#include <WiFi.h>
#include "o_cb.h"
#include "ArduinoJson.h"

#define lenof(__array__)        (sizeof(__array__) / sizeof(__array__[0]))

WiFiClient espClient;
PubSubClient mqtt_client(espClient);


/////////////////////////////// event define /////////////////////////////////
onenet_service_t event_list[] = {
    {
        .topic = "$sys/hsZF0m0hkC/ESP01/thing/service/TFT_ShowChar/invoke" ,
        .onenet_event_cb = TFT_ShowChar_Cb 
    } ,
    {
        .topic = "$sys/hsZF0m0hkC/ESP01/thing/property/set" ,
        .onenet_event_cb = Board_Control_Cb 
    }
};
/////////////////////////////////////////////////////////////////////////


static void mqttCallback(char *topic, uint8_t *payload, unsigned int length){
  Serial.println("====================");
  Serial.print("主题: ");
  Serial.println(topic);

  // 1. 把 payload 转为字符串
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.print("收到原始内容: ");
  Serial.println(msg);

  // 2. 解析 JSON
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, msg);

  if (error) {
    Serial.print("JSON 解析失败: ");
    Serial.println(error.f_str());
    return;
  }

  for (uint16_t i = 0; i < lenof(event_list); i++)
  {
    if ( !strcmp(topic ,event_list[i].topic.c_str()) ){
        if ( event_list[i].onenet_event_cb != nullptr ){
            event_list[i].onenet_event_cb(doc);
        }
    }
  }

  Serial.println("解析成功!");
  Serial.println("====================");
}

static void connectToWiFi(String& ssid ,String& pswd) {

    WiFi.begin(ssid, pswd);
    Serial.print("Connecting to WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        vTaskDelay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected to WiFi");
}

static int connectToMQTT (String& clientid ,
                    String& username ,
                    String& password ,
                    String& server , 
                    int port ,
                    String& wifi_ssid ,
                    String& wifi_pswd) {

    connectToWiFi(wifi_ssid ,wifi_pswd);
    Serial.println("\nConnect to Mqtt...");
    mqtt_client.setBufferSize(1024);
    mqtt_client.setKeepAlive(60);
    mqtt_client.setServer(server.c_str() ,port);
    mqtt_client.setCallback(mqttCallback);

    int try_cnt = 0;
    while(1)
    {
        if ( (++ try_cnt) > 5) {
            Serial.println("try count >5 connect failed ,please check internet");
            return -1;
        }
        if ( mqtt_client.connect(clientid.c_str() ,username.c_str() ,password.c_str()) ){
            Serial.println("connect success");
            break;
        }else {
            Serial.printf("connect failed ,rc = %d ,try late 5 second\r\n" ,mqtt_client.state());
            vTaskDelay(5000);
        }
    }

    // 订阅主题
    for(uint16_t i = 0 ; i < lenof(event_list) ; i ++)
    {
        mqtt_client.subscribe(event_list[i].topic.c_str());
        Serial.printf("subscribe topic:\r\n%s\r\n",event_list[i].topic.c_str());
    }
    return 0;
}


int Onenet_Init(onenet_init_arg_t *init ,PubSubClient *client )
{
    if ( !init ) return -1;

    if ( client != nullptr ) client = &mqtt_client; 

    if ( init != nullptr ){
        return connectToMQTT(
            init->onenet.device_name ,  // 设备名称
            init->onenet.products_id ,  // 产品id
            init->onenet.token ,        // token
            init->onenet.server ,       // 服务器
            init->onenet.port ,         // 端口
            init->wifi.ssid ,           // wifi名称
            init->wifi.pswd             // 密码
        );
    }else {
        return -1;
    }
}

PubSubClient *Onenet_Config_And_Init(void)
{
    onenet_init_arg_t onenet_init;
    onenet_init.wifi.ssid = "iPhone18";
    onenet_init.wifi.pswd = "00000000";
    onenet_init.onenet.device_name = "ESP01";
    onenet_init.onenet.products_id = "hsZF0m0hkC";
    onenet_init.onenet.token = "version=2018-10-31&res=products%2FhsZF0m0hkC%2Fdevices%2FESP01&et=19102700000&method=md5&sign=cfBkIyuSZ6DU1d2aW8xm8Q%3D%3D";
    onenet_init.onenet.server = "mqtts.heclouds.com";
    onenet_init.onenet.port = 1883;
    Onenet_Init(&onenet_init ,nullptr);
    return &mqtt_client;
}
















