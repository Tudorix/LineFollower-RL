#include "rl_control.h"
#include "web.h"
#include "sensors.h"
#include "motors.h"
#include "pid.h"
#include "settings.h"
#include "controller.h"

float mode = 0;

void setup() {
  Serial.begin(9600);

  setupSettings();

  setupWeb();
  setupSensors();
  setupMotors();
  setupController();
}

void loop() {
  handleWeb();
  updateController();

  if (startRequested()) {
    mode = getMode();
    Serial.print(mode);
    start_run();
    clearStartRequest();
  }

  if (stopRequested()) {
    stop_run();
    clearStopRequest();
  }

  //################################################
  //                    MODE
  //################################################
  if (isRobotRunning()) {
    updatePID();
  }else {
    stopMotors();
  }

  vTaskDelay(1);
}