#include "MoonliteProtocol.hpp"

MoonliteProtocol::MoonliteProtocol(Focuser* foc) 
    : focuser(foc), commandBuffer("") {
}

void MoonliteProtocol::processCommand() {
    while (Serial.available() > 0) {
        char c = Serial.read();
        
        // Commands start with ':' and end with '#'
        if (c == ':') {
            commandBuffer = "";
        } else if (c == '#') {
            // Process complete command
            if (commandBuffer == "GP") {
                handleGetPosition();
            } else if (commandBuffer == "GN") {
                handleGetTarget();
            } else if (commandBuffer.startsWith("SN")) {
                handleSetTarget();
            } else if (commandBuffer == "FG") {
                handleFocusGo();
            } else if (commandBuffer == "FQ") {
                handleFocusQuit();
            } else if (commandBuffer == "GI") {
                handleGetIsMoving();
            } else if (commandBuffer == "GT") {
                handleGetTemperature();
            } else if (commandBuffer == "GB") {
                handleGetBacklight();
            } else if (commandBuffer == "GD") {
                handleGetFullStep();
            } else if (commandBuffer == "GH") {
                handleGetHalfStep();
            } else if (commandBuffer == "GV") {
                handleGetVersion();
            } else if (commandBuffer == "PH") {
                handleHomePosition();
            } else if (commandBuffer.startsWith("SF")) {
                handleSetFastSpeed();
            } else if (commandBuffer.startsWith("SS")) {
                handleSetSlowSpeed();
            } else if (commandBuffer.startsWith("SD")) {
                handleSetSpeed();
            } else if (commandBuffer.startsWith("SP")) {
                handleSetPosition();
            } else if (commandBuffer == "+") {
                handleJogInward();
            } else if (commandBuffer == "-") {
                handleJogOutward();
            }
            
            commandBuffer = "";
        } else {
            // Build command buffer
            commandBuffer += c;
        }
    }
}

void MoonliteProtocol::sendResponse(const String& response) {
    Serial.print(response);
    Serial.print('#');
}

String MoonliteProtocol::toHex(long value, int digits) {
    String hex = String(value, HEX);
    hex.toUpperCase();
    
    // Pad with leading zeros
    while (hex.length() < (unsigned int)digits) {
        hex = "0" + hex;
    }
    
    return hex;
}

long MoonliteProtocol::fromHex(const String& hexStr) {
    return strtol(hexStr.c_str(), NULL, 16);
}

void MoonliteProtocol::handleGetPosition() {
    // :GP# - Get current position (4-digit hex)
    long pos = focuser->getCurrentPosition();
    sendResponse(toHex(pos, 4));
}

void MoonliteProtocol::handleGetTarget() {
    // :GN# - Get target position (4-digit hex)
    long target = focuser->getTargetPosition();
    sendResponse(toHex(target, 4));
}

void MoonliteProtocol::handleSetTarget() {
    // :SN##### - Set new target position (4-digit hex) but don't move yet
    String hexValue = commandBuffer.substring(2); // Remove "SN"
    long newTarget = fromHex(hexValue);
    focuser->setTargetPosition(newTarget);
    // No response for this command
}

void MoonliteProtocol::handleFocusGo() {
    // :FG# - Start moving to the target set by SN command
    focuser->startMove();
    // No response for this command
}

void MoonliteProtocol::handleFocusQuit() {
    // :FQ# - Stop movement immediately
    focuser->halt();
    // No response for this command
}

void MoonliteProtocol::handleGetIsMoving() {
    // :GI# - Get is moving status (00 = stopped, 01 = moving)
    String status = focuser->isMoving() ? "01" : "00";
    sendResponse(status);
}

void MoonliteProtocol::handleGetTemperature() {
    // :GT# - Get current temperature in 2-digit hex (returns 00)
    int temp = focuser->getTemperature();
    sendResponse(toHex(temp, 2));
}

void MoonliteProtocol::handleGetBacklight() {
    // :GB# - Get LED backlight value (always 00)
    sendResponse("00");
}

void MoonliteProtocol::handleGetFullStep() {
    // :GD# - Get motor speed (02=250sps, 04=125sps, 08=60sps, 10=30sps, 20=15sps)
    float currentSpeed = focuser->getMaxSpeed();
    
    uint8_t speedValue;
    if (currentSpeed >= 187) speedValue = 0x02;      // 250 sps (fastest)
    else if (currentSpeed >= 92) speedValue = 0x04;  // 125 sps
    else if (currentSpeed >= 45) speedValue = 0x08;  // 60 sps
    else if (currentSpeed >= 22) speedValue = 0x10;  // 30 sps
    else speedValue = 0x20;                          // 15 sps (slowest)
    
    sendResponse(toHex(speedValue, 2));
}

void MoonliteProtocol::handleGetHalfStep() {
    // :GH# - Get if half step mode (00 = no, FF = yes)
    // We use 1/4 step, so return 00
    sendResponse("00");
}

void MoonliteProtocol::handleGetVersion() {
    // :GV# - Get firmware version (2-digit hex)
    sendResponse("10");  // Version 1.0
}

void MoonliteProtocol::handleHomePosition() {
    // :PH# - Move to home position (position 0)
    focuser->moveTo(0);
    // No response
}

void MoonliteProtocol::handleSetFastSpeed() {
    // :SF##### - Set fast speed (optional, not required for basic operation)
    String hexValue = commandBuffer.substring(2); // Remove "SF"
    long speed = fromHex(hexValue);
    if (speed > 0) {
        focuser->setMaxSpeed((float)speed);
    }
    // No response for this command
}

void MoonliteProtocol::handleSetSlowSpeed() {
    // :SS##### - Set slow speed (optional, not used in simple implementation)
    // For now, we ignore this command as we use AccelStepper's acceleration
    // No response for this command
}

void MoonliteProtocol::handleSetSpeed() {
    // :SD## - Set motor speed (02=250sps, 04=125sps, 08=60sps, 10=30sps, 20=15sps)
    String hexValue = commandBuffer.substring(2); // Remove "SD"
    long speed = fromHex(hexValue);
    
    float actualSpeed;
    switch(speed) {
        case 0x02: actualSpeed = 250.0f; break;  // Fastest
        case 0x04: actualSpeed = 125.0f; break;
        case 0x08: actualSpeed = 60.0f; break;
        case 0x10: actualSpeed = 30.0f; break;
        case 0x20: actualSpeed = 15.0f; break;   // Slowest
        default: actualSpeed = 1000.0f; // Default to current setting
    }
    
    if (actualSpeed > 0) {
        focuser->setMaxSpeed(actualSpeed);
    }
    // No response for this command
}

void MoonliteProtocol::handleSetPosition() {
    // :SP#### - Set current position without moving (calibration)
    String hexValue = commandBuffer.substring(2); // Remove "SP"
    long newPosition = fromHex(hexValue);
    focuser->setCurrentPosition(newPosition);
    // No response for this command
}

void MoonliteProtocol::handleJogInward() {
    // :+# - Jog inward (move positive direction by 1 step)
    long currentPos = focuser->getCurrentPosition();
    focuser->moveTo(currentPos + 1);
    // No response for this command
}

void MoonliteProtocol::handleJogOutward() {
    // :-# - Jog outward (move negative direction by 1 step)
    long currentPos = focuser->getCurrentPosition();
    focuser->moveTo(currentPos - 1);
    // No response for this command
}
