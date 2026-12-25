#include "../../include/secrets.h" // copy include/secrets.example.h to include/secrets.h
#include "EC200U.h"
#include "EC200UHelper.h"
#include <HardwareSerial.h>


#define SIM_RX 22
#define SIM_TX 21

#define SIGNAL_THRESHOLD 10             // Minimum acceptable signal strength (RSSI value)
const String apn = "airtelgprs.com";
const String phoneNumber = ALERT_PHONE_NUMBER;


HardwareSerial sim(2);

void InitEC200U() {
    sim.begin(115200, SERIAL_8N1, SIM_RX, SIM_TX);
    Serial.println("EC200U initialized");

    if (!StatusEC200U()) {
        Serial.println("Initialized But Not Well :(");
    }
}

bool StatusEC200U() {
    if (!sendATCommand("AT")) {
        return false;
    }
    return true;
}

bool ValidSignalStrength() {
    // 1. Check network registration status
    if (!sendATCommand("AT+CREG?")) {
        Serial.println("Not registered to network");
        return false;
    }

    //2. Check current APN 
    if (!sendATCommand("AT+CGDCONT?")){
        Serial.println("APN not matched");
        return false;
    }

    //3. Check Signal Strength
    if (sendATCommand("AT+CSQ")){
        // Serial.println("Signal strength check passed");
        return true;
    }

    Serial.println("Signal strength check failed");
    return false;

}

void ActivateSleepMode(){
    Serial.println("UnImplemented");
}
bool SendSMS(const String& message) {
    // Set SMS text mode
    if (!sendATCommand("AT+CMGF=1", 2000)) {
        Serial.println("Failed to set SMS text mode.");
        return false;
    }

    String cmd = "AT+CMGS=\"" + phoneNumber + "\"";
    sendRawCommand(cmd);      // Wait for prompt manually
    if (!waitForPrompt()) return false;


    // Send message content and Ctrl+Z (ASCII 26)
    sim.print(message);
    sim.write(26);  // End with Ctrl+Z
    Serial.println("Message sent. Waiting for response...");

    // Wait for "OK" or "ERROR"
    String response = "";
    unsigned long startTime = millis();

    while (millis() - startTime < 10000) {
        while (sim.available()) {
            char c = sim.read();
            response += c;
        }

        if (response.indexOf("OK") != -1) {
            Serial.println("SMS sent successfully.");
            return true;
        }
        if (response.indexOf("ERROR") != -1) {
            Serial.println("SMS sending failed.");
            return false;
        }
    }

    Serial.println("Timeout waiting for SMS confirmation.");
    Serial.println("Response:\n" + response);
    return false;
}
