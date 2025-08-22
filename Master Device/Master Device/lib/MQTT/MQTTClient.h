#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <Arduino.h>
#include "..\..\include\Msg.h"

#pragma once
extern String MQTT_BROKER;
extern String MQTT_PORT;
extern String MQTT_CLIENTID;
extern String MQTT_TOPIC;


bool InitMQTT();
bool OpenMQTTConnection();
bool ConnectMQTT();
bool PublishMQTT(const String& topic, const struct_message& data, uint8_t qos = 0, bool retain = false);
bool DisConnectMQTT();
String ConvertStructToJSON(const struct_message& data);



#endif