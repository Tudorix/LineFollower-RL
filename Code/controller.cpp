#include "controller.h"

#include <Arduino.h>
#include <Bluepad32.h>

ControllerPtr controller = nullptr;

bool connected = false;
bool startRequest = false;
bool stopRequest = false;

// Pentru edge detection
bool lastA = false;
bool lastB = false;


void onConnectedController(ControllerPtr ctl) {
  Serial.println("Xbox controller connected!");
  controller = ctl;
  connected = true;
}


void onDisconnectedController(ControllerPtr ctl) {
  Serial.println("Xbox controller disconnected!");
  if (controller == ctl) {
    controller = nullptr;
    connected = false;

    // Safety: daca pierdem controllerul,
    // cerem oprirea robotului
    stopRequest = true;
  }
}


void setupController() {

  BP32.setup(
    &onConnectedController,
    &onDisconnectedController
  );

  BP32.enableVirtualDevice(false);

  Serial.println("Waiting for Xbox controller...");
}


void updateController() {

  BP32.update();

  if (controller == nullptr)
    return;

  if (!controller->isConnected())
    return;

  bool currentA = controller->a();
  bool currentB = controller->b();

  // A tocmai a fost apasat
  if (currentA && !lastA) {
    startRequest = true;
    Serial.println("START requested");
  }

  // B tocmai a fost apasat
  if (currentB && !lastB) {
    stopRequest = true;
    Serial.println("STOP requested");
  }

  lastA = currentA;
  lastB = currentB;
}


bool controllerConnected() {
  return connected;
}


bool startRequested() {
  return startRequest;
}


bool stopRequested() {
  return stopRequest;
}


void clearStartRequest() {
  startRequest = false;
}


void clearStopRequest() {
  stopRequest = false;
}