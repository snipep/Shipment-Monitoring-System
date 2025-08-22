#include "GPS.h"
#include <HardwareSerial.h>
#include <TinyGPSPlus.h>

#define TX 16
#define RX 17

TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

float Last_lat = 0.0;
float Last_lon = 0.0;

void initGPS() {
    gpsSerial.begin(9600, SERIAL_8N1, RX, TX);
    Serial.println("GPS initialized");
}

void updateGPS() {
    while (gpsSerial.available() > 0) {
        gps.encode(gpsSerial.read());
    }
    // Update stored location if new data is available
    if (gps.location.isUpdated()) {
        Last_lat = gps.location.lat();
        Last_lon = gps.location.lng();
    }
}

float getLatitude() {
    return Last_lat;
}

float getLongitude() {
    return Last_lon;
}