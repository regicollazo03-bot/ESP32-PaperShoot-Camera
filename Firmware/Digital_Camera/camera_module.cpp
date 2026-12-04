#include "camera_module.h"
#include "pins_config.h"

#include "esp_camera.h"
#include "esp_heap_caps.h"
#include <stdlib.h>
#include <string.h>

bool initCamera() {

    camera_config_t config = {};

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;

    config.pin_d0 = CAM_PIN_D0;
    config.pin_d1 = CAM_PIN_D1;
    config.pin_d2 = CAM_PIN_D2;
    config.pin_d3 = CAM_PIN_D3;
    config.pin_d4 = CAM_PIN_D4;
    config.pin_d5 = CAM_PIN_D5;
    config.pin_d6 = CAM_PIN_D6;
    config.pin_d7 = CAM_PIN_D7;

    config.pin_xclk = CAM_PIN_XCLK;
    config.pin_pclk = CAM_PIN_PCLK;
    config.pin_vsync = CAM_PIN_VSYNC;
    config.pin_href = CAM_PIN_HREF;

    config.pin_sccb_sda = CAM_PIN_SIOD;
    config.pin_sccb_scl = CAM_PIN_SIOC;

    config.pin_pwdn = CAM_PIN_PWDN;
    config.pin_reset = CAM_PIN_RESET;

    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_UXGA;
    config.jpeg_quality = 12;

    config.fb_count = 1;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

    esp_err_t result = esp_camera_init(&config);

    if (result != ESP_OK) {
        Serial.printf("Error al inicializar la camara: 0x%x\n", result);
        return false;
    }

    Serial.println("Camara inicializada correctamente.");

    return true;
}

bool captureImage(uint8_t **imageData, size_t *imageLength) {

    camera_fb_t *fb = esp_camera_fb_get();

    if (fb == nullptr) {
        Serial.println("Error al capturar imagen.");
        return false;
    }

    uint8_t *buffer = (uint8_t *)heap_caps_malloc(
        fb->len,
        MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT
    );

    if (buffer == nullptr) {
        buffer = (uint8_t *)malloc(fb->len);
    }

    if (buffer == nullptr) {
        Serial.println("Memoria insuficiente.");

        esp_camera_fb_return(fb);
        return false;
    }

    memcpy(buffer, fb->buf, fb->len);

    *imageData = buffer;
    *imageLength = fb->len;

    esp_camera_fb_return(fb);

    Serial.println("Imagen capturada.");

    return true;
}

void releaseImage(uint8_t *imageData) {

    if (imageData != nullptr) {
        free(imageData);
    }
}