#include <Arduino.h>

// Native USB Serial/JTAG; no display, touch, PMIC, or GPIO initialization.
void setup() {
    Serial.begin(115200);
    const uint32_t started = millis();
    while (!Serial && millis() - started < 3000) {
        delay(10);
    }
}

void loop() {
    static uint32_t lastReport = 0;
    if (Serial && millis() - lastReport >= 2000) {
        lastReport = millis();
        Serial.printf("Serial OK | uptime=%lu ms | chip=%s | flash=%lu bytes | PSRAM=%lu bytes\n",
                      static_cast<unsigned long>(millis()),
                      ESP.getChipModel(),
                      static_cast<unsigned long>(ESP.getFlashChipSize()),
                      static_cast<unsigned long>(ESP.getPsramSize()));
    }
    // Bounded echo work so continuous input cannot prevent status messages.
    for (unsigned count = 0; Serial && Serial.available() && count < 64; ++count) {
        const int received = Serial.read();
        if (received >= 0) {
            Serial.write(static_cast<uint8_t>(received));
        }
    }
    delay(1);
}
