#ifndef EC200U_MODULE_H
#define EC200U_MODULE_H

#include <Arduino.h>


void InitEC200U();
bool StatusEC200U();
bool ValidSignalStrength();
void ActivateSleepMode();
bool SendSMS(const String& message);

#endif

