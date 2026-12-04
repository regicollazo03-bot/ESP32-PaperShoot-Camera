#include "controls.h"
#include "pins_config.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

volatile bool captureActive = false;

void ledTask(void *parameter) {

    bool ledState = true;

    while (true) {

        if (captureActive) {

            ledState = !ledState;

            digitalWrite(
                PIN_STATUS_LED,
                ledState ? LED_ON : LED_OFF
            );

            vTaskDelay(pdMS_TO_TICKS(150));

        } else {

            digitalWrite(PIN_STATUS_LED, LED_ON);

            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }
}

void initControls() {

    pinMode(PIN_SW2_SHUTTER, INPUT_PULLUP);
    pinMode(PIN_SW3_MODE, INPUT_PULLUP);

    pinMode(PIN_STATUS_LED, OUTPUT);

    digitalWrite(PIN_STATUS_LED, LED_OFF);

    xTaskCreate(
        ledTask,
        "LED Task",
        2048,
        nullptr,
        1,
        nullptr
    );
}

bool readButton(int pin) {

    static bool shutterLastReading = HIGH;
    static bool modeLastReading = HIGH;

    static bool shutterStableState = HIGH;
    static bool modeStableState = HIGH;

    static unsigned long shutterLastChange = 0;
    static unsigned long modeLastChange = 0;

    bool *lastReading;
    bool *stableState;
    unsigned long *lastChange;

    if (pin == PIN_SW2_SHUTTER) {
        lastReading = &shutterLastReading;
        stableState = &shutterStableState;
        lastChange = &shutterLastChange;
    } else {
        lastReading = &modeLastReading;
        stableState = &modeStableState;
        lastChange = &modeLastChange;
    }

    bool reading = digitalRead(pin);

    if (reading != *lastReading) {
        *lastChange = millis();
        *lastReading = reading;
    }

    if ((millis() - *lastChange) >= DEBOUNCE_TIME_MS) {

        if (reading != *stableState) {

            *stableState = reading;

            if (reading == BUTTON_PRESSED) {
                return true;
            }
        }
    }

    return false;
}

bool shutterPressed() {
    return readButton(PIN_SW2_SHUTTER);
}

bool modePressed() {
    return readButton(PIN_SW3_MODE);
}

void setStatusLED(bool state) {
    digitalWrite(
        PIN_STATUS_LED,
        state ? LED_ON : LED_OFF
    );
}

void setCaptureActivity(bool active) {
    captureActive = active;
}