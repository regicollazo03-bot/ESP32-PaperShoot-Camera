
#ifndef CAMERA_MODULE_H
#define CAMERA_MODULE_H

#include <Arduino.h>

bool initCamera();

bool captureImage(
    uint8_t **imageData,
    size_t *imageLength
);

void releaseImage(uint8_t *imageData);

#endif
