#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <Wire.h>
#include "pin_config.h"

// Bus, controller, geometry and offset match Waveshare's exact-board
// 01_HelloWorld example at e4344e70c2fa78a13e8a06566507f1ba8af6672a.
static Arduino_ESP32QSPI bus(
    LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
static Arduino_CO5300 display(
    &bus, LCD_RESET, 0, LCD_WIDTH, LCD_HEIGHT, 6, 0, 0, 0);
static bool displayReady = false;

void setup() {
    Serial.begin(115200);
    // Bounded wait: the display must start even with no serial monitor attached.
    const uint32_t started = millis();
    while (!Serial && millis() - started < 2000) {
        delay(10);
    }
    Serial.printf("Waveshare 1.75 graphics | flash=%lu | PSRAM=%lu bytes\n",
                  static_cast<unsigned long>(ESP.getFlashChipSize()),
                  static_cast<unsigned long>(ESP.getPsramSize()));

    Wire.begin(IIC_SDA, IIC_SCL);
    // The official QSPI driver's default is 40 MHz, SPI mode 0, SPI2_HOST.
    if (!display.begin()) {
        Serial.println("ERROR: CO5300 initialization failed");
        return;
    }
    display.fillScreen(RGB565_BLACK);
    display.setBrightness(128); // CO5300 command; AMOLED has no PWM backlight.
    display.setTextWrap(false);
    display.setTextSize(4);
    display.setTextColor(RGB565_WHITE);

    constexpr char message[] = "HELLO WORLD";
    int16_t boundsX = 0, boundsY = 0;
    uint16_t textWidth = 0, textHeight = 0;
    display.getTextBounds(message, 0, 0, &boundsX, &boundsY, &textWidth, &textHeight);
    const int16_t x = (display.width() - textWidth) / 2 - boundsX;
    const int16_t y = (display.height() - textHeight) / 2 - boundsY;
    display.setCursor(x, y);
    display.print(message);
    displayReady = true;
    Serial.printf("HELLO WORLD drawn at (%d,%d), bounds %ux%u\n",
                  x, y, textWidth, textHeight);
}

void loop() {
    // Leave the image static. Periodic serial output helps diagnose boot/reconnect.
    static uint32_t lastReport = 0;
    if (Serial && millis() - lastReport >= 5000) {
        lastReport = millis();
        Serial.printf("Graphics test alive | display init=%s | PSRAM=%lu bytes\n",
                      displayReady ? "OK" : "FAILED",
                      static_cast<unsigned long>(ESP.getPsramSize()));
    }
    delay(10);
}
