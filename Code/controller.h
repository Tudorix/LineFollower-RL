#pragma once

void setupController();
void updateController();

bool controllerConnected();
bool startRequested();
bool stopRequested();

void clearStartRequest();
void clearStopRequest();