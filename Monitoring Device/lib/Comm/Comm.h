#ifndef COMM_H
#define COMM_H

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "../../include/Msg.h"


extern uint8_t receiverAddress[6];

void initESPNow();
bool sendESPNowData(const uint8_t *peerAddr, const uint8_t *data, size_t len);
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *data, int len);
void createPayload(float temp, float hum, float ax, float ay, float az, float light, int mq, float mqVolt);

#endif
