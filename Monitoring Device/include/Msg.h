#ifndef MSG_H
#define MSG_H

#include <Arduino.h>

typedef struct struct_message {
  float temperature;
  float humidity;
  float accelX;
  float accelY;
  float accelZ;
  int light;
  int mqValue;
  float mqVoltage;
}  struct_message;

extern struct_message outgoingMessage;

#endif
