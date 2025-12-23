#pragma once

#include <Arduino.h>
#include "Focuser.hpp"

class MoonliteProtocol {
public:
    MoonliteProtocol(Focuser* focuser);
    
    // Process incoming serial data
    void processCommand();
    
private:
    Focuser* focuser;
    String commandBuffer;
    
    // Helper functions
    void sendResponse(const String& response);
    String toHex(long value, int digits);
    long fromHex(const String& hexStr);
    
    // Command handlers
    void handleGetPosition();           // :GP#
    void handleGetTarget();             // :GN#
    void handleSetTarget();             // :SN####
    void handleFocusGo();               // :FG#
    void handleFocusQuit();             // :FQ#
    void handleGetIsMoving();           // :GI#
    void handleGetTemperature();        // :GT#
    void handleGetBacklight();          // :GB#
    void handleGetFullStep();           // :GD#
    void handleGetHalfStep();           // :GH#
    void handleGetVersion();            // :GV#
    void handleSetFastSpeed();          // :SF####
    void handleSetSlowSpeed();          // :SS####
    void handleSetSpeed();              // :SD##
    void handleHomePosition();          // :PH#
    void handleSetPosition();           // :SP####
    void handleJogInward();             // :+#
    void handleJogOutward();            // :-#
};
