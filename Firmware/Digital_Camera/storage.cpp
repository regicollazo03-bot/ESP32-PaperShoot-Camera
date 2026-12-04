#include "storage.h"
#include "pins_config.h"

#include "SD_MMC.h"

bool initStorage() {

    // Configurar pines de la microSD
    if (!SD_MMC.setPins(PIN_SD_CLK, PIN_SD_CMD, PIN_SD_D0)) {
        Serial.println("Error al configurar los pines SD.");
        return false;
    }

    // Inicializar en modo de 1 bit
    if (!SD_MMC.begin("/sdcard", true)) {
        Serial.println("Error al inicializar la microSD.");
        return false;
    }

    if (SD_MMC.cardType() == CARD_NONE) {
        Serial.println("No se detecto una tarjeta microSD.");
        return false;
    }

    Serial.println("microSD inicializada correctamente.");

    return true;
}

bool saveImage(uint8_t *imageData, size_t imageLength) {

    if (imageData == nullptr || imageLength == 0) {
        Serial.println("Imagen no valida.");
        return false;
    }

    char filename[32];
uint16_t photoNumber = 1;

while (photoNumber <= 9999) {

    snprintf(
        filename,
        sizeof(filename),
        "/PHOTO%04u.jpg",
        photoNumber
    );

    if (!SD_MMC.exists(filename)) {
        break;
    }

    photoNumber++;
}

if (photoNumber > 9999) {
    Serial.println("Se alcanzo el limite de fotografias.");
    return false;
}
}