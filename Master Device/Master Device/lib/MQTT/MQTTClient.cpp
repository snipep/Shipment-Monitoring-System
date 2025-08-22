#include "MQTTClient.h"
#include "../EC200U/EC200UHelper.h"
#include <ArduinoJson.h>

//Configutable MQTT parameters
String MQTT_BROKER = "broker.emqx.io";
String MQTT_PORT = "1883";
String MQTT_TOPIC = "test/EC200U";
String MQTT_CLIENTID = "ESP_EC200U_001";
// #define MQTT_USERNAME "ShipmentMonitoringSystem"
// #define MQTT_PASSWORD "IOT_POC_Ciklum"


extern HardwareSerial sim; // Make sure 'sim' is declared golablly

bool InitMQTT() {
    const char* configCommands[] = {
        "AT+QMTCFG=\"version\",0,4",
        "AT+QMTCFG=\"keepalive\",0,60",
        "AT+QMTCFG=\"session\",0,0",
        "AT+QMTCFG=\"timeout\",0,30,5,1",
        "AT+QMTCFG=\"send/mode\",0,1",
    };

    const int numCommands = sizeof(configCommands) / sizeof(configCommands[0]);

    for (int i = 0; i < numCommands; ++i) {
        if (!sendATCommand(String(configCommands[i]))) {
            Serial.println("Failed to send config command: " + String(configCommands[i]));
        } else {
            Serial.println("Successfully sent: " + String(configCommands[i]));
        }
    }

    return OpenMQTTConnection();
}

bool OpenMQTTConnection() {
    String cmd = "AT+QMTOPEN=0,\"" + MQTT_BROKER + "\"," + MQTT_PORT;
    return sendATCommand(cmd, 10000);
}


bool ConnectMQTT() {
    OpenMQTTConnection();
    String cmd = String("AT+QMTCONN=0,\"") + MQTT_CLIENTID + "\"";
    
    // // Add username/password if needed:
    // if (MQTT_USERNAME != "" && MQTT_PASSWORD != "") {
    //     cmd += ",\"" + String(MQTT_USERNAME) + "\",\"" + String(MQTT_PASSWORD) + "\"";
    // }

    return sendATCommand(cmd, 10000); // Might need a longer timeout
}


// QoS: 0, 1, or 2; retain: true/false
bool PublishMQTT(const String& topic, const struct_message& data, uint8_t qos, bool retain){    
    if (qos > 2) {
        qos = 0;
    }

    String payload = ConvertStructToJSON(data);
    String cmd = String("AT+QMTPUBEX=0,0,") + String(qos) + "," + String(retain ? 1 : 0) + ",\"" + topic + "\"";

    sendATCommand(cmd);
    printStructMessage(data);
    Serial.println(payload);
    sim.print(payload);
    delay(100);
    sim.write(26);

    return true;
}

bool DisConnectMQTT() {
    return sendATCommand("AT+QMTDISC=0");
    // return waitForResponse(5000);
}

String ConvertStructToJSON(const struct_message& data) {
    JsonDocument doc; 
    doc["temperature"] = data.temperature;
    doc["humidity"] = data.humidity;
    doc["accelX"] = data.accelX;
    doc["accelY"] = data.accelY;
    doc["accelZ"] = data.accelZ;
    doc["light"] = data.light;
    doc["mqValue"] = data.mqValue;
    doc["mqVoltage"] = data.mqVoltage;

    String json;
    if (serializeJson(doc, json) == 0) {
        Serial.println("Failed to write to file");
    }
    return json;
}