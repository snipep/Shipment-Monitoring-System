#include "ControllerCore.h"
#include "EC200UHelper.h"
#include "MQTTClient.h"
#include "EC200U.h"

bool processAndPublishSensorData(const struct_message &data) {
    // Check Unusual Sensor Data and send alert SMS if needed
    UnderControl(data);
    // printStructMessage(data);
    // Check EC200U status and Signal strength
    if (!StatusEC200U()) {
        Serial.println("EC200U not well");
        return false;
    }

    if (!ValidSignalStrength()) {
        Serial.println("Not enough signal strength");
        return false;
    }

    // Establish MQTT Connection
    ConnectMQTT();

    // Publish Payload
    if (!PublishMQTT(MQTT_TOPIC, data)) {
        Serial.println("Unable to publish data");
        return false;
    }

    // Disconnect MQTT Connection
    if (!DisConnectMQTT()) {
        Serial.println("Unable to disconnect");
        return false;
    }

    Serial.println("Data Sent Successfully");
    return true;
}

void UnderControl(const struct_message &data) {

    // Light intensity
    if (data.light > 1000) {
        SendSMS("Light Intensity too high, Can Damage the Product");
    }

    if (data.temperature  > 40) {
        SendSMS("Temperature too high, Can Damage the Product");
    }

    if (data.humidity > 100) {
        SendSMS("Humidity too high, Can Damage the Product");
    }

    if (data.accelX > 20 || data.accelY > 20 || data.accelZ > 20) {
        SendSMS("Product Tilted/impacted, might be damaged, Please check and repair if needed.");
    }

    if (data.mqValue > 5000) {
        SendSMS("Gas detected, Please check if the item is rotten.");
    }

}