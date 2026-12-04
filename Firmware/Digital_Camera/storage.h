
#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>

bool initStorage();

bool saveImage(
    uint8_t *imageData,
    size_t imageLength
);

#endif
