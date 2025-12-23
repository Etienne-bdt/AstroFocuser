#include <Arduino.h>
#include "Focuser.hpp"
#include "MoonliteProtocol.hpp"

// Create focuser and protocol handler instances
Focuser focuser;
MoonliteProtocol moonlite(&focuser);

void setup() {
  // Initialize serial communication at 9600 baud (Moonlite standard)
  Serial.begin(9600);
  
  // Initialize focuser (TMC2209 + AccelStepper)
  focuser.begin();
  
  // No startup message - ASCOM drivers don't expect unsolicited output
}

void loop() {
  // Update stepper motor position (must be called continuously)
  focuser.update();
  
  // Process incoming Moonlite commands
  moonlite.processCommand();
}