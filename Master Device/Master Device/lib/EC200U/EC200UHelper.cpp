#include "EC200UHelper.h"


#define EXPECTED_APN "airtelgprs.com"
#define SIGNAL_THRESHOLD 9


// Wait for ">" prompt (used in SMS send)
bool waitForPrompt(unsigned long timeout) {
    String response = "";
    unsigned long startTime = millis();

    while (millis() - startTime < timeout) {
        while (sim.available()) {
            char c = sim.read();
            response += c;
            if (c == '>') {
                Serial.println("Got prompt: >");
                return true;
            }
        }
    }

    Serial.println("Timeout waiting for > prompt.");
    Serial.println("Response:\n" + response);
    return false;
}

bool sendATCommand(const String& cmd, unsigned long timeout) {
    sendRawCommand(cmd);
    if (cmd.indexOf("AT+QMTPUBEX") != -1) return true;
    return waitForResponse(timeout);
}


void sendRawCommand(const String& cmd){
    while (sim.available()) sim.read();         //Clear buffer
    sim.println(cmd);
    // Serial.println("Sent raw: " + cmd);
}

bool waitForResponse(unsigned long timeout) {
    String response = "";
    unsigned long startTime = millis();

    while (millis() - startTime < timeout) {
        while (sim.available()) {
            String line = sim.readStringUntil('\n');
            line.trim();
            if (line.length() > 0) {
                // Serial.println("<< " + line);
                response += line + "\n";
            }
        }

        if (response.indexOf("OK") != -1) {
            return true;
        }
        if (response.indexOf("ERROR") != -1) {
            return false;
        }
    } 

    // Serial.println("Timeout or unknown resposne: \n" + response);
    return false;
}

void printStructMessage(const struct_message &data) {
    Serial.print("Temperature: ");
    Serial.println(data.temperature);
    
    Serial.print("Humidity: ");
    Serial.println(data.humidity);
    
    Serial.print("Accel X: ");
    Serial.println(data.accelX);
    
    Serial.print("Accel Y: ");
    Serial.println(data.accelY);
    
    Serial.print("Accel Z: ");
    Serial.println(data.accelZ);
    
    Serial.print("Light: ");
    Serial.println(data.light);
    
    Serial.print("MQ Value: ");
    Serial.println(data.mqValue);
    
    Serial.print("MQ Voltage: ");
    Serial.println(data.mqVoltage);
}