
#ifndef PINS_CONFIG_H
#define PINS_CONFIG_H

// ===================================
// PAPER SHOOT - ESP32-S3
// Hardware configuration
// ===================================

// BUTTONS
#define PIN_SW2_SHUTTER  0
#define PIN_SW3_MODE     48

// STATUS LED
#define PIN_STATUS_LED 42
#define LED_ON HIGH
#define LED_OFF LOW

// CAMERA - OV2640
#define CAM_PIN_SIOD     4
#define CAM_PIN_SIOC     5

#define CAM_PIN_XCLK     7
#define CAM_PIN_VSYNC    6
#define CAM_PIN_HREF     15
#define CAM_PIN_PCLK     13

#define CAM_PIN_RESET    21
#define CAM_PIN_PWDN     14

// CAMERA DATA BUS
#define CAM_PIN_D0       11
#define CAM_PIN_D1        9
#define CAM_PIN_D2        8
#define CAM_PIN_D3       10
#define CAM_PIN_D4       12
#define CAM_PIN_D5       18
#define CAM_PIN_D6       17
#define CAM_PIN_D7       16

// MICROSD - SDMMC 1 BIT
#define PIN_SD_CLK       39
#define PIN_SD_CMD       38
#define PIN_SD_D0        40

// IMAGE CONFIGURATION
#define CAMERA_FRAME_WIDTH  1600
#define CAMERA_FRAME_HEIGHT 1200

// BUTTON CONFIGURATION
#define BUTTON_PRESSED   LOW
#define BUTTON_RELEASED  HIGH

#define DEBOUNCE_TIME_MS 50

// CAMERA MODES
#define SELF_TIMER_SECONDS 5

#endif
