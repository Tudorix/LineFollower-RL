#pragma once

void setupMotors();

void setMotorA(int speed);
void setMotorB(int speed);

void stopMotors();
void enableMotors();
void disableMotors();

void start_run();
void stop_run();

bool isRobotRunning();