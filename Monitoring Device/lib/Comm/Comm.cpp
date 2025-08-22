#include "Comm.h"
#include <esp_now.h>
#include <WiFi.h>


esp_now_peer_info_t peerInfo;
struct_message outgoingMessage;

// Define peer MAC address here if not passed in main
uint8_t receiverAddress[6] = { 0x94, 0x54, 0xC5, 0xAF, 0xE7, 0xF4 };     //ESP32-WROVER
// uint8_t receiverAddress[6] = { 0x8C, 0x4F, 0x00, 0x2F, 0xAB, 0x08 };  //ESP32-WROOM


uint8_t encryptionKey[16] = {
    0x01, 0x23, 0x45, 0x67,
    0x89, 0xAB, 0xCD, 0xEF,
    0x10, 0x32, 0x54, 0x76,
    0x98, 0xBA, 0xDC, 0xFE
};


void initESPNow() {
    WiFi.mode(WIFI_STA);
    
    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(OnDataRecv);

    memcpy(peerInfo.peer_addr, receiverAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = true;
    memcpy(peerInfo.lmk, encryptionKey, 16);

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Failed to add peer");
    } else {
        Serial.println("ESP-NOW peer added");
    }
}

bool sendESPNowData(const uint8_t *peerAddr, const uint8_t *data, size_t len) {
    esp_err_t result = esp_now_send(peerAddr, data, len);
    if (result == ESP_OK) {
        Serial.println("ESP-NOW: Sent successfully");
        return true;
    } else {
        Serial.print("ESP-NOW: Send failed with error code ");
        Serial.println(result);
        return false;
    }  
}

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("Send Status: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void OnDataRecv(const uint8_t *mac_addr, const uint8_t *incomingData, int len) {
    Serial.println("---- Incoming Data ----");
    if (mac_addr != nullptr) {
    char macStr[18];
    snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
            mac_addr[0], mac_addr[1], mac_addr[2],
            mac_addr[3], mac_addr[4], mac_addr[5]);
    Serial.print("From: ");
    Serial.println(macStr);
    }

    Serial.print("Data (raw): ");
    for (int i = 0; i < len; i++) {
        Serial.print(incomingData[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    Serial.println("------------------------");
}
void createPayload(float temp, float hum, float ax, float ay, float az, float light, int mqValue, float mqVoltage) {
    outgoingMessage.temperature = isnan(temp) ? NAN : temp;
    outgoingMessage.humidity = isnan(hum) ? NAN : hum;
    outgoingMessage.accelX = ax;
    outgoingMessage.accelY = ay;
    outgoingMessage.accelZ = az;
    outgoingMessage.light  = isnan(light) ? NAN : light;
    outgoingMessage.mqValue = mqValue;
    outgoingMessage.mqVoltage = mqVoltage;
}
