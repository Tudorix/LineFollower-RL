#pragma once

void setupSettings();

void savePID(float kp, float ki, float kd, int speed);
void saveMode(int mode);

float getMode();