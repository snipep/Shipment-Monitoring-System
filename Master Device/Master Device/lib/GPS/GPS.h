#ifndef GPS_SENSOR_H
#define GPS_SENSOR_H

#include <Arduino.h>

void initGPS();
void updateGPS();
float getLongitude();
float getLatitude();

#endif
