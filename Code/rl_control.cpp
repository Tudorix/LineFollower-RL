#include "rl_control.h"
#include "model.h"
#include "sensors.h"
#include "motors.h"
#include <Arduino.h>

int exterior = 0;
float leftPower = 0;
float rightPower = 0;
int maxPower = 100;

void setSpeed(int speed){
  maxPower = speed * 3.33;
}

void UpdateRL() {
    float input[1][12];
    float output[1][2];

    // Extreme sensors - update memory
    if (!readSL1()) {
        exterior = 1;
    }

    if (!readSR3()) {
        exterior = -1;
    }

    // Read the 9 central sensors once
    input[0][0] = !readSL2();
    input[0][1] = !readSL3();
    input[0][2] = !readS1();
    input[0][3] = !readS2();
    input[0][4] = !readS3();
    input[0][5] = !readS4();
    input[0][6] = !readS5();
    input[0][7] = !readSR1();
    input[0][8] = !readSR2();

    // Count active central sensors
    int active = 0;

    for (int i = 0; i < 9; i++) {
        active += input[0][i];
    }

    // Exterior sensor has an impact only when
    // none of the central sensors see the line
    if (active == 0) {
        input[0][9] = exterior;
    }
    else {
        input[0][9] = 0;
    }

    // Previous motor commands
    input[0][10] = leftPower;
    input[0][11] = rightPower;

    // Run neural network
    entry(input, output);

    // Same scaling as in Unity
    leftPower = output[0][0] * 0.3f;
    rightPower = output[0][1] * 0.3f;

    // Convert normalized commands to real motor power
    setMotorA(leftPower * maxPower);
    setMotorB(rightPower * maxPower);

}