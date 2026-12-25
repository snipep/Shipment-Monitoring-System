#ifndef CONTROLLER_CORE_H
#define CONTROLLER_CORE_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include "../../include/Msg.h"

extern HardwareSerial sim;

bool processAndPublishSensorData(const struct_message &data);
void UnderControl(const struct_message &data);


#endif