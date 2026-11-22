#include "HardwareSerial.h"
#include "pid.h"
#include "sensors.h"
#include "motors.h"
#include "math.h"
#include <Arduino.h>

float Kp = 30.0;
float Ki = 0.0;
float Kd = 10.0;

int baseSpeed = 160;
int minSpeed = -160;
int maxSpeed = 160;

float integral = 0;

float lastError = 0;          // pentru D
float lastNonZeroError = 0;   // pentru recovery

bool wasLost = false;

int rightSpeed, leftSpeed;

float sw = 0;
int extreme;
unsigned long swStartTime = 0;
const unsigned long SW_MIN_TIME = 40; // ms

float filteredError = 0.0;
const float alpha = 1;

float getError()
{
    bool sensors[7] = {
        readSL3(),

        readS1(),
        readS2(),
        readS3(),
        readS4(),
        readS5(),

        readSR1()
    };

    bool extreme = false;

    if (!readSR2()) {
        extreme = true;
        if (sw == 0) {
            sw = 4.5;
            swStartTime = millis();
        }
    }

    if (!readSR3()) {
        extreme = true;
        if (sw == 0) {
            sw = 6;
            swStartTime = millis();
        }
    }

    if (!readSL1()) {
        extreme = true;
        if (sw == 0) {
            sw = -4.5;
            swStartTime = millis();
        }
    }

    if (!readSL2()) {
        extreme = true;
        if (sw == 0) {
            sw = -6;
            swStartTime = millis();
        }
    }

    // Center
    if (millis() - swStartTime >= SW_MIN_TIME) {
        sw = 0;
    }

    static unsigned long lastCenterSeen = 0;

    bool centerDetected =
        !sensors[2] ||
        !sensors[3];

    if (centerDetected) {
        lastCenterSeen = millis();
    }

    bool centerGood = centerDetected || (millis() - lastCenterSeen < 60);

    // Turn
    static unsigned long lastTurnSeen = 0;

    bool turnDetected =
        !sensors[0] ||
        !sensors[1] ||
        !sensors[4] ||
        !sensors[5] ||
        !sensors[6];

    if (turnDetected) {
        lastTurnSeen = millis();
    }

    bool turnGood = turnDetected || (millis() - lastTurnSeen < 40);

    if(sw != 0) {
        maxSpeed =  0.8f * baseSpeed;
        minSpeed = -0.9f * baseSpeed;
    }
    else if (turnGood) {
        maxSpeed = 0.9f * baseSpeed;
        minSpeed = -0.1f * baseSpeed;
    }
    else if (centerGood) {
        maxSpeed = baseSpeed;
        minSpeed = 0.9f * baseSpeed;
    }
    else{
        maxSpeed =  0.8f * baseSpeed;
        minSpeed = -0.9f * baseSpeed;
    }

    if (sw != 0) {
        lastNonZeroError = sw;
        return sw;
    }

    const float weights[7] = {
        -3,
        -1.5,
        -0.4,
         0.4,
         0.8,
         1.5,
         3
    };

    float sum = 0;
    int active = 0;

    for (int i = 0; i < 7; i++) {
        if (!sensors[i]) {
            sum += weights[i];
            active++;
        }
    }

    if (active > 0) {
        float error = sum / active;

        wasLost = false;

        if (error != 0)
            lastNonZeroError = error;

        return error;
    }

    wasLost = true;

    if (lastNonZeroError > 0)
        return 6.0;

    if (lastNonZeroError < 0)
        return -6.0;

    return 0;
}


void setupPID()
{
    integral = 0;
    lastError = 0;
    lastNonZeroError = 0;
    wasLost = false;
}


void updatePID()
{
    float rawError = getError();

    filteredError = (1.0 - alpha) * filteredError + alpha * rawError;
    float error = filteredError;

    integral += error;

    float derivative = error - lastError;

    float correction =
        Kp * error +
        Ki * integral +
        Kd * derivative;

    int currentSpeed = maxSpeed - abs(correction);

    leftSpeed  = currentSpeed + correction;
    rightSpeed = currentSpeed - correction;

    leftSpeed  = constrain(leftSpeed,  minSpeed, maxSpeed);
    rightSpeed = constrain(rightSpeed, minSpeed, maxSpeed);
     
    setMotorA(leftSpeed);
    setMotorB(rightSpeed);

    lastError = error;
}


void stopPID()
{
    stopMotors();

    integral = 0;
    lastError = 0;
    lastNonZeroError = 0;
    wasLost = false;
    sw = 0;
}


void setPID(float kp, float ki, float kd, int speed)
{
    Kp = kp;
    Ki = ki;
    Kd = kd;
    baseSpeed = speed;
}


int getKp()
{
    return Kp;
}

int getKi()
{
    return Ki;
}

int getKd()
{
    return Kd;
}

int getSpeed()
{
    return baseSpeed;
}