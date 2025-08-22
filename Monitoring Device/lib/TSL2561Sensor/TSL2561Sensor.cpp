#include "TSL2561Sensor.h"
#include <Arduino.h>
#include <Adafruit_TSL2561_U.h>

Adafruit_TSL2561_Unified tsl = Adafruit_TSL2561_Unified(TSL2561_ADDR_FLOAT, 12346);
TwoWire Wire2 = TwoWire(1);

void initTSL2561Sensor() {
    Wire2.begin(16, 17);
    if(!tsl.begin(&Wire2)) {
        Serial.println("Couldn't find TSL2561 chip");
    }
    Serial.println("TSL2561 Initialized!");
}

int readTSL2561SensorValue() {
    sensors_event_t event; 
    tsl.getEvent(&event);
    return event.light;
}