#include "settings.h"
#include "pid.h"
#include "web.h"
#include <Arduino.h>
#include "rl_control.h"

#include <Preferences.h>

Preferences preferences;
float nowMode;

void setupSettings() {

  preferences.begin("turtle", false);

  float Kp = preferences.getFloat("kp", 30.0);
  float Ki = preferences.getFloat("ki", 0.0);
  float Kd = preferences.getFloat("kd", 10.0);
  int baseSpeed = preferences.getInt("speed", 160);
  nowMode = preferences.getFloat("mode", 0);
  setPID(Kp,Ki,Kd,baseSpeed);
  setSpeed(baseSpeed);
}

float getMode(){
  return nowMode;
}

void savePID(float kp, float ki, float kd, int speed) {
  preferences.putFloat("kp", kp);
  preferences.putFloat("ki", ki);
  preferences.putFloat("kd", kd);
  preferences.putInt("speed", speed);
}

void saveMode(int mode){
  nowMode = mode;
  preferences.putFloat("mode", mode);
}
