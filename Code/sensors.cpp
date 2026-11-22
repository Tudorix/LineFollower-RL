#include "Sensors.h"
#include <Arduino.h>

// =========================
// SENZORI LATERALI STANGA
// =========================

// Privind robotul de sus:
// SL1 = LEFT  / exterior
// SL2 = MID
// SL3 = RIGHT / interior

#define SL1_PIN 34
#define SL2_PIN 35
#define SL3_PIN 32


// =========================
// SENZORI CENTRALI
// =========================

#define S1_PIN 14
#define S2_PIN 13
#define S3_PIN 15
#define S4_PIN 16
#define S5_PIN 17


// =========================
// SENZORI LATERALI DREAPTA
// =========================

// Privind robotul de sus:
// SR1 = LEFT  / interior
// SR2 = MID
// SR3 = RIGHT / exterior

#define SR1_PIN 5
#define SR2_PIN 18
#define SR3_PIN 19


// =========================
// SETUP
// =========================

void setupSensors()
{
    // LEFT
    pinMode(SL1_PIN, INPUT);
    pinMode(SL2_PIN, INPUT);
    pinMode(SL3_PIN, INPUT);

    // CENTER
    pinMode(S1_PIN, INPUT);
    pinMode(S2_PIN, INPUT);
    pinMode(S3_PIN, INPUT);
    pinMode(S4_PIN, INPUT);
    pinMode(S5_PIN, INPUT);

    // RIGHT
    pinMode(SR1_PIN, INPUT);
    pinMode(SR2_PIN, INPUT);
    pinMode(SR3_PIN, INPUT);
}

// =========================
// LEFT
// =========================

int readSL1()
{
    return digitalRead(SL1_PIN);
}

int readSL2()
{
    return digitalRead(SL2_PIN);
}

int readSL3()
{
    return digitalRead(SL3_PIN);
}


// =========================
// CENTER
// =========================

int readS1()
{
    return digitalRead(S1_PIN);
}

int readS2()
{
    return digitalRead(S2_PIN);
}

int readS3()
{
    return digitalRead(S3_PIN);
}

int readS4()
{
    return digitalRead(S4_PIN);
}

int readS5()
{
    return digitalRead(S5_PIN);
}


// =========================
// RIGHT
// =========================

int readSR1()
{
    return digitalRead(SR1_PIN);
}

int readSR2()
{
    return digitalRead(SR2_PIN);
}

int readSR3()
{
    return digitalRead(SR3_PIN);
}


// =========================
// PRINT
// =========================

void printSensors()
{
    Serial.print("SL [LEFT MID RIGHT]: ");

    Serial.print(readSL1());
    Serial.print("\t");

    Serial.print(readSL2());
    Serial.print("\t");

    Serial.print(readSL3());


    Serial.print("\t| CENTER: ");

    Serial.print(readS1());
    Serial.print("\t");

    Serial.print(readS2());
    Serial.print("\t");

    Serial.print(readS3());
    Serial.print("\t");

    Serial.print(readS4());
    Serial.print("\t");

    Serial.print(readS5());


    Serial.print("\t| SR [LEFT MID RIGHT]: ");

    Serial.print(readSR1());
    Serial.print("\t");

    Serial.print(readSR2());
    Serial.print("\t");

    Serial.println(readSR3());
}