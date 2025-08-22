#include "Comm.h"
#include <esp_now.h>
#include <WiFi.h>
#include "ControllerCore.h"

// Define the MAC address of the sender
uint8_t senderMac[] = { 0x3C, 0x8A, 0x1F, 0x7F, 0x3F, 0xF8 };  // Replace with your actual sender's MAC

// 16-byte encryption key (same as the sender must use)
uint8_t encryptionKey[16] = {
    0x01, 0x23, 0x45, 0x67,
    0x89, 0xAB, 0xCD, 0xEF,
    0x10, 0x32, 0x54, 0x76,
    0x98, 0xBA, 0xDC, 0xFE
};

void initESPNow() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }   

    //Register callback function
    esp_now_register_recv_cb(OnDataRecv);

    //Define peer info
    esp_now_peer_info peerInfo = {};
    memcpy(peerInfo.peer_addr, senderMac, 6);
    peerInfo.channel = 0;                           //Use channel 0
    peerInfo.encrypt = true;
    mempcpy(peerInfo.lmk, encryptionKey, 16);       //LMK - Local Master Key

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Failed to add peer");
        return;
    }   

    Serial.println("ESP-NOW Receiver Ready");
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
    if (len != sizeof(struct_message)) {
        Serial.println("Received data size mismatch!");
        return;
    }

    struct_message receivedData;
    memcpy(&receivedData, incomingData, sizeof(receivedData));

    unsigned long startTime = millis();

    //Send data to Azure IOT Hub via MQTT
    if (!processAndPublishSensorData(receivedData)) {
        Serial.println("Error occured!!");
    }
    
    unsigned long endTime = millis();
    Serial.println("Time took for processing & publishing: " + String((endTime - startTime) / 1000.0, 3) + " sec");

}

