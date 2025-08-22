#ifndef PAYLOAD_H
#define PAYLOAD_H


typedef struct __attribute__((packed)) struct_message {
    float temperature;
    float humidity;
    float accelX;
    float accelY;
    float accelZ;
    int light;
    int mqValue;
    float mqVoltage;
} struct_message;

extern struct_message outgoingMessage;

#endif
