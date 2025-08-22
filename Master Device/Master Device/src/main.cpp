#include <Arduino.h>
#include "Comm.h"
#include "..\..\include\Msg.h"
#include "GPS.h"
#include "MQTTClient.h"
#include "EC200U.h"
#include "ControllerCore.h"

void setup() {
  Serial.begin(115200);
  
  // initGPS();
  initESPNow();
  InitEC200U();
  InitMQTT();

}

void loop() {
  // updateGPS();

  // Serial.printf("Latitude: %.6f, Longitude: %.6f\n", getLatitude(), getLongitude());
  // delay(1000);
}



