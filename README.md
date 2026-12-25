# Waveshare desk dashboard

The graphics test compiled and was uploaded with user approval on 2026-11-18.
Serial output confirms display initialization OK and 8 MiB PSRAM detected.
Visual confirmation is pending. The verified factory backup remains unchanged.
The default environment is now `graphics_test`, using pinned
Arduino 3.3.12 and the exact-board Waveshare GFX library. See [GRAPHICS.md](GRAPHICS.md)
for configuration, build results and hardware limitations. The original
`serial_test` environment/source is preserved separately. Historical serial-stage
details below describe its Arduino 2.0.17 toolchain, not the graphics environment.

Stage: build-only. Factory firmware is still installed. COM3 at 115200 baud
returned factory SystemInfo output during a read-only serial check.
This proves host reception; the custom echo test has not run on hardware.

Factory backup is now complete in the Git-ignored `backups/` folder:
`waveshare_factory_backup.bin` is 16,777,216 bytes and passed esptool's separate
full-flash digest comparison. See `backups/RESTORE.md` and the saved SHA-256 file.
Esptool identified ESP32-S3 revision v0.2, 16 MB quad flash and 8 MB embedded
PSRAM. Secure Boot and Flash Encryption are disabled. No firmware was written.
The exact physical product suffix still has not been inspected; memory capacity
is now confirmed, while PSRAM runtime operation remains untested by our program.

Build verification: `pio run` completed successfully. Program size: 265,613
bytes; static RAM: 18,860 bytes. The image-generation command used 16 MB flash.
The startup banner still names the underlying DevKitC N8 base profile; the
explicit overrides and generated partition/image settings define this build.
The protection script was checked with simulated build/upload/erase/uploadfs
targets without invoking any flashing command.

## Files

- `platformio.ini`: pins the PlatformIO platform/toolchain, selects Arduino,
  configures memory and native USB serial, selects COM3, and loads the protection script.
- `src/main.cpp`: C++ serial heartbeat, chip/memory diagnostics, and character echo.
- `scripts/protect_factory.py`: rejects PlatformIO upload and erase targets.
  This is a project guard, not protection against external flashing tools.
- `.gitignore`: excludes generated build files, editor files, and device backups from Git.
- `.pio/`: generated packages/build output; not source configuration.

## Build settings and limits

Target is provisionally the standard ESP32-S3-Touch-AMOLED-1.75 (including B/G
shared base hardware), NOT the 1.75C. The supplied listing matches the standard
product, but the physical label/flash capacity remains to be checked before uploading.
The standard board has an ESP32-S3R8, 16 MB flash and 8 MB PSRAM.

`esp32-s3-devkitc-1` supplies MCU/toolchain defaults only. Overrides specify 16 MB
flash, QIO flash / OPI PSRAM, 240 MHz CPU and 80 MHz flash. These memory-mode
settings are a candidate build configuration, not a successful hardware test.
`default_16MB.csv` is the Arduino package's partition layout for a NEW application;
it is not claimed to match the factory firmware's partitions.
`ARDUINO_USB_MODE=1` selects hardware USB Serial/JTAG and
`ARDUINO_USB_CDC_ON_BOOT=1` routes `Serial` to USB. DTR/RTS are disabled in the monitor.

PlatformIO espressif32 6.12.0 supplies Arduino-ESP32 2.0.17. This environment is
limited to serial diagnostics. Waveshare's website specifies Arduino 3.1.0 and
the current repository CI uses 3.3.10. Before graphics, choose and validate a
PlatformIO-compatible Arduino 3.x toolchain against a pinned Waveshare example.
Do not assume its graphics code will work with this serial-only environment.

## Official display/example review (not enabled)

The official 01_HelloWorld sketch uses Arduino_ESP32QSPI and Arduino_CO5300,
466 x 466 with constructor offsets 6, 0, 0, 0. The pin header agrees with the
hardware reference for display and touch:

| Signal | GPIO |
| --- | --- |
| Display QSPI D0 / D1 / D2 / D3 | 4 / 5 / 6 / 7 |
| Display clock / CS / reset | 38 / 12 / 39 |
| Display TE | 13 |
| Shared I2C SDA / SCL | 15 / 14 |
| CST9217 touch interrupt / reset | 11 / 40 |
| USB D- / D+ | 19 / 20 |

Touch address is 0x5A, AXP2101 PMIC is 0x34. AMOLED brightness is a controller
command, not a generic PWM backlight pin. Power initialization needs review
for the chosen graphics example before enabling the panel.

No extra libraries are needed for this serial test. For later graphics the
Waveshare website specifies its bundled CO5300-adapted GFX library and pin header.
Its full UI examples also list LVGL 8.4.0, SensorLib 0.3.1,
XPowersLib 0.2.6, ESP32_IO_Expander 0.0.3 and bundled lv_conf.h. These have not
been installed or mixed into this serial build.

## Verification sequence

1. Compile with PlatformIO Build (`pio run`). This does not connect to the board.
2. Confirm physical model and read chip/flash identification; preserve a verified
   full flash backup before replacing the factory application.
3. Obtain explicit confirmation for the first serial-test upload, then remove
   the project upload guard deliberately.
4. Verify recurring status messages and character echo before adding graphics.

## Sources consulted

- https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.75/Arduino
- https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/blob/main/HARDWARE_REFERENCE.md
- https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/blob/main/examples/arduino/01_HelloWorld/01_HelloWorld.ino
- https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/blob/main/examples/arduino/libraries/Mylibrary/pin_config.h
- https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/blob/main/.github/workflows/examples.yml
- https://docs.platformio.org/en/latest/boards/espressif32/esp32-s3-devkitc-1.html
- https://github.com/platformio/platform-espressif32/blob/v6.12.0/platform.json
