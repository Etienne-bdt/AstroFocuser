#include "Focuser.hpp"
#include <SoftwareSerial.h>

// Create SoftwareSerial for TMC2209 UART communication
SoftwareSerial TMCSerial(FOCUS_SERIAL_PORT_RX, FOCUS_SERIAL_PORT_TX);

Focuser::Focuser() 
    : targetPosition(0),
      maxSpeed(1000.0f),        // Default: 2000 steps/sec
      acceleration(1000.0f)      // Default: 500 steps/sec²
{
    // Create TMC2209 driver with SoftwareSerial
    driver = new TMC2209Stepper(&TMCSerial, 0.11f, FOCUS_DRIVER_ADDRESS);
    
    // Create AccelStepper in DRIVER mode (step/dir pins)
    stepper = new AccelStepper(AccelStepper::DRIVER, FOCUS_STEP_PIN, FOCUS_DIR_PIN);
}

void Focuser::begin() {
    // Initialize pins
    pinMode(FOCUS_EN_PIN, OUTPUT);
    pinMode(FOCUS_STEP_PIN, OUTPUT);
    pinMode(FOCUS_DIR_PIN, OUTPUT);
    pinMode(FOCUS_DIAG_PIN, INPUT);
    
    // Start TMC serial communication
    TMCSerial.begin(115200);
    
    // Initialize TMC2209 driver
    driver->begin();
    driver->toff(5);                          // Enable driver
    driver->rms_current(FOCUS_DRIVER_CURRENT); // Set motor current in mA
    driver->microsteps(FOCUS_DRIVER_MICROSTEPS); // Set microstepping
    driver->pwm_autoscale(true);              // Enable automatic current scaling
    driver->en_spreadCycle(false);            // Use StealthChop (silent mode)
    
    // Enable the driver
    digitalWrite(FOCUS_EN_PIN, LOW);
    
    // Configure AccelStepper
    stepper->setMaxSpeed(maxSpeed);
    stepper->setAcceleration(acceleration);
    stepper->setCurrentPosition(0);
    
    targetPosition = 0;
    
    delay(100); // Allow driver to initialize
}

void Focuser::setTargetPosition(long position) {
    // Store target but don't move yet (Moonlite SN command)
    targetPosition = position;
}

void Focuser::startMove() {
    // Begin moving to the previously set target (Moonlite FG command)
    stepper->moveTo(targetPosition);
}

void Focuser::moveTo(long position) {
    // Legacy: set target and move immediately
    targetPosition = position;
    stepper->moveTo(position);
}

void Focuser::move(long steps) {
    targetPosition = stepper->currentPosition() + steps;
    stepper->move(steps);
}

void Focuser::halt() {
    stepper->stop();
    targetPosition = stepper->currentPosition();
}

void Focuser::update() {
    // This must be called repeatedly in loop()
    stepper->run();
}

long Focuser::getCurrentPosition() {
    return stepper->currentPosition();
}

long Focuser::getTargetPosition() {
    return stepper->targetPosition();
}

bool Focuser::isMoving() {
    return stepper->isRunning();
}

void Focuser::setCurrentPosition(long position) {
    // Set current position without moving (calibration)
    stepper->setCurrentPosition(position);
    targetPosition = position;
}

void Focuser::setMaxSpeed(float speed) {
    maxSpeed = speed;
    stepper->setMaxSpeed(speed);
}

void Focuser::setAcceleration(float accel) {
    acceleration = accel;
    stepper->setAcceleration(accel);
}

float Focuser::getMaxSpeed() {
    return maxSpeed;
}

int Focuser::getTemperature() {
    // No temperature sensor implemented yet
    return 0;
}

uint8_t Focuser::getStepMode() {
    // Return configured microstep mode
    return FOCUS_DRIVER_MICROSTEPS;
}
