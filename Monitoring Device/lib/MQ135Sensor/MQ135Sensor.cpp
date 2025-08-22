#include "MQ135Sensor.h"
#include <Arduino.h>
#define MQ135_PIN 34

void initMQ135Sensor() {
    pinMode(MQ135_PIN, INPUT);
}

int readMQ135SensorValue() {
    return analogRead(MQ135_PIN);
}

float readMQ135SensorVoltage() {
    return (analogRead(MQ135_PIN) / 4095.0) * 3.3;
}

