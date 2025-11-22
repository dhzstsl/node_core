#pragma once

#include <Arduino.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

typedef void (*onenet_service_cb_t)(JsonDocument& onenet_json);        // 回调

typedef struct 
{
    String topic;                           // 订阅的话题
    onenet_service_cb_t onenet_event_cb ;     // 时间回调
} onenet_service_t;

typedef struct 
{
    struct {
        String ssid;            // wifi名称
        String pswd;            // wifi密码
    } wifi;

    struct 
    {
        String device_name;     // 设备名称
        String products_id;     // 产品ID
        String token;           // token
        String server;          // 服务器网址
        int port;               // 端口
    } onenet;
    
} onenet_init_arg_t;

extern PubSubClient mqtt_client;

int Onenet_Init(onenet_init_arg_t *init ,PubSubClient *client );    // 自定义初始化

PubSubClient *Onenet_Config_And_Init(void);     // 初始化
