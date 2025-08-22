#include "ADXL345Sensor.h"
#include <Adafruit_ADXL345_U.h>
#include <Arduino.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

void initADXL345Sensor() {
    if (!accel.begin()) {
        Serial.println("ADXL345 Not Detected!");
        while (1);
    }
    Serial.println("ADXL345 Initialized");
}

float readADXL345SensorX() {
    sensors_event_t event;
    accel.getEvent(&event);
    return event.acceleration.x;
}

float readADXL345SensorY() {
    sensors_event_t event;
    accel.getEvent(&event);
    return event.acceleration.y;
}

float readADXL345SensorZ() {
    sensors_event_t event;
    accel.getEvent(&event);
    return event.acceleration.z;
}