#ifndef EC200U_HELPER_H
#define EC200U_HELPER_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include "../../include/Msg.h"


extern HardwareSerial sim;

// bool sendATCommand(String cmd);
bool sendATCommand(const String& command, unsigned long timeout = 2000);
bool waitForPrompt(unsigned long timeout = 5000);
bool waitForResponse(unsigned long timeout = 5000);
void sendRawCommand(const String& cmd);
void printStructMessage(const struct_message &data);

#endif 