#include "motors.h"
#include <Arduino.h>

#define PWMB 21
#define BIN2 22
#define BIN1 23

#define PWMA 27
#define AIN2 26
#define AIN1 25

#define STBY 33

bool running = false;

void setupMotors() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, LOW);
}

void enableMotors() {
  digitalWrite(STBY, HIGH);
}

void disableMotors() {
  digitalWrite(STBY, LOW);
}

void setMotorA(int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    analogWrite(PWMA, speed);
  }
  else if (speed < 0) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, abs(speed));
  }
  else {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, 0);
  }
}

void setMotorB(int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    analogWrite(PWMB, speed);
  }
  else if (speed < 0) {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, abs(speed));
  }
  else {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, 0);
  }
}

void start_run(){
  running = true;
  enableMotors();
  Serial.println("START pressed");
}

void stop_run(){
  running = false;
  disableMotors();
  stopMotors();
  Serial.println("STOP pressed");
}

bool isRobotRunning() {
  return running;
}


void stopMotors() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
}