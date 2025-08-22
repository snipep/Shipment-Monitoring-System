#include <Arduino.h>
#include "Comm.h"
#include "..\..\include\Msg.h"
#include "DHTSensor.h"
#include "ADXL345Sensor.h"
#include "TSL2561Sensor.h"
#include "MQ135Sensor.h"

void setup() {
    Serial.begin(115200);
    initDHT();
    initADXL345Sensor();
    initTSL2561Sensor();
    initMQ135Sensor();
    initESPNow();
}

void loop() {
    //Reading from DHT22
    float temp = readTemperature();
    float hum = readHumidity();

    //Reading from ADXL345
    float ax = readADXL345SensorX();
    float ay = readADXL345SensorY();
    float az = readADXL345SensorZ();

    //Reading from TSL2561
    float light = readTSL2561SensorValue();

    //Reading from MQ135
    int mqValue = readMQ135SensorValue();
    float mqVoltage = readMQ135SensorVoltage();

    //Creating Payload for ESPNow
    createPayload(temp, hum, ax, ay, az, light, mqValue, mqVoltage);

    //Sending Payload
    int retries = 3;
    while (retries-- > 0 && !sendESPNowData(receiverAddress, (uint8_t*)&outgoingMessage, sizeof(outgoingMessage))) {
        delay(100);
    }

    delay(30000);
}
