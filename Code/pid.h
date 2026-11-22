#pragma once

void setupPID();
void updatePID();
void stopPID();

void setPID(float kp, float ki, float kd, int speed);

int getKp();
int getKi();
int getKd();
int getSpeed();