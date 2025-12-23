#pragma once

#include <Arduino.h>
#include <TMCStepper.h>
#include <AccelStepper.h>
#include "pins.hpp"
#include "config.hpp"

class Focuser {
public:
    Focuser();
    
    // Initialization
    void begin();
    
    // Motion control
    void setTargetPosition(long position);  // Set target without moving
    void startMove();                        // Start moving to target
    void moveTo(long position);              // Legacy: set target and move immediately
    void move(long steps);
    void halt();
    void update();  // Call this in loop() to process movement
    
    // Position queries
    long getCurrentPosition();
    long getTargetPosition();
    bool isMoving();
    
    // Position control
    void setCurrentPosition(long position);
    
    // Speed configuration
    void setMaxSpeed(float speed);
    void setAcceleration(float acceleration);
    float getMaxSpeed();
    
    // Temperature (returns 0 for now - no sensor)
    int getTemperature();
    
    // Step mode
    uint8_t getStepMode();
    
private:
    TMC2209Stepper* driver;
    AccelStepper* stepper;
    
    long targetPosition;
    
    // Motor configuration
    const float STEPS_PER_REVOLUTION = 400.0f * FOCUS_DRIVER_MICROSTEPS;  // 0.9° motor * microsteps
    
    // Speed limits
    float maxSpeed;
    float acceleration;
};
