#include <Arduino.h>

#include "pins_config.h"
#include "camera_module.h"
#include "storage.h"
#include "controls.h"

// Modos de captura
enum CaptureMode {
    SINGLE_SHOT,
    SELF_TIMER
};

CaptureMode currentMode = SINGLE_SHOT;

// Estado del sistema
bool cameraReady = false;
bool storageReady = false;

// Función para tomar una fotografía
void takePhoto() {

    if (!cameraReady || !storageReady) {
        Serial.println("Sistema no disponible.");
        return;
    }

    Serial.println("Iniciando captura...");

    setCaptureActivity(true);

    // Temporizador de 5 segundos
    if (currentMode == SELF_TIMER) {

        Serial.println("Temporizador activado.");

        for (int i = SELF_TIMER_SECONDS; i > 0; i--) {
            Serial.printf("Fotografia en %d...\n", i);
            delay(1000);
        }
    }

    uint8_t *imageData = nullptr;
    size_t imageLength = 0;

    // Capturar imagen
    bool captureOK = captureImage(
        &imageData,
        &imageLength
    );

    if (captureOK) {

        // Guardar imagen en microSD
        bool saveOK = saveImage(
            imageData,
            imageLength
        );

        if (saveOK) {
            Serial.println("Fotografia guardada correctamente.");
        } else {
            Serial.println("No se pudo guardar la fotografia.");
        }

        // Liberar memoria
        releaseImage(imageData);

    } else {

        Serial.println("Error durante la captura.");
    }

    setCaptureActivity(false);

    Serial.println("Sistema listo.");
}

void setup() {

    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("       PAPER SHOOT CAMERA       ");
    Serial.println("================================");

    // Inicializar botones y LED
    initControls();

    // Inicializar almacenamiento
    storageReady = initStorage();

    // Inicializar cámara
    cameraReady = initCamera();

    if (cameraReady && storageReady) {

        Serial.println("Sistema inicializado correctamente.");
        Serial.println("Modo: Fotografia individual.");

        setStatusLED(true);

    } else {

        Serial.println("Error al inicializar el sistema.");

        setStatusLED(false);
    }
}

void loop() {

    if (!cameraReady || !storageReady) {
        delay(500);
        return;
    }

    // Cambiar modo de captura
    if (modePressed()) {

        if (currentMode == SINGLE_SHOT) {

            currentMode = SELF_TIMER;

            Serial.println("Modo: Temporizador de 5 segundos.");

        } else {

            currentMode = SINGLE_SHOT;

            Serial.println("Modo: Fotografia individual.");
        }
    }

    // Tomar fotografía
    if (shutterPressed()) {

        takePhoto();
    }

    delay(10);
}