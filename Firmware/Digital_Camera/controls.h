#ifndef CONTROLS_H
#define CONTROLS_H

#include <Arduino.h>

void initControls();

bool shutterPressed();

bool modePressed();

void setStatusLED(bool state);

void setCaptureActivity(bool active);

#endif