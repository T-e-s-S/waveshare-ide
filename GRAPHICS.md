# First graphics test: ESP32-S3-Touch-AMOLED-1.75

## First approved upload (2026-11-18)

The user approved uploading this graphics build. PlatformIO uploaded on COM3
and returned success. Its console reader encountered a cp1252 UnicodeEncodeError
while printing esptool progress, so the complete write-verification output was
not captured. A subsequent 12-second read from COM3 received repeated messages:

```text
Graphics test alive | display init=OK | PSRAM=8388608 bytes
```

This confirms the new application booted and reports successful display and
8 MiB PSRAM initialization. Visual panel output and a cold power-cycle remain
to be confirmed by the user. The monitor is closed.

The upload guard remains on by default. For this approved upload only, the
command's process environment set `WAVESHARE_APPROVED_UPLOAD=graphics_test`;
the guard accepts that only for the graphics `upload` target, not erase targets.
Future Python command output should use `PYTHONUTF8=1` and
`PYTHONIOENCODING=utf-8`; the build helper now sets these.
The earlier build-only notes below record the preparation stage.

## Build result (2026-11-18)

`pio run -e graphics_test` completed with **SUCCESS**, exit code 0.
The application and unmodified Waveshare GFX library compiled and linked using
Arduino 3.3.12 / IDF 5.5.5. No driver patch was needed.

- Program: 397,896 bytes (6.1% of the 6,553,600-byte application partition).
- Static RAM: 24,808 bytes (7.6% of the 327,680-byte reported RAM budget).
- Application image: `.pio/build/graphics_test/firmware.bin`.
- Combined new image: `.pio/build/graphics_test/firmware.factory.bin`.
  Despite its generated filename, this is OUR NEW TEST, not the Waveshare
  factory backup. The backup remains `backups/waveshare_factory_backup.bin`.
- Non-fatal warnings: Windows long-path support is disabled; the terminal's
  encoding prevented the optional detailed metrics display; an unused parallel
  LCD bus driver has a narrowing-conversion warning. Basic size reporting and
  image creation succeeded. No system-wide path policy was changed.
- No upload or erase was run. Visual output, cold boot and PSRAM operation
  require a separately approved hardware test. Touch remains outside this test.

Target: Waveshare's standard **1.75**, including shared B/G base hardware; not
1.75C. No upload is authorized. Factory flash and the verified backup are untouched.

## Reproducible sources

- Waveshare repository: https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75
- Pinned commit: `e4344e70c2fa78a13e8a06566507f1ba8af6672a`
- Starting sketch: `examples/arduino/01_HelloWorld/01_HelloWorld.ino`
- Unmodified bundled GFX library: `lib/WaveshareGFX`, version 1.6.4.
- Unmodified Waveshare pin header: `include/pin_config.h`.
- Original sketch, touch reference and hardware reference: `reference/waveshare/`.
- `reference/waveshare/manifest.json` records the source path and SHA-256 of each
  downloaded file. `scripts/fetch_waveshare.py` reproduces the pinned download.
- Library license is retained in `lib/WaveshareGFX/license.txt`.

## PlatformIO integration

`platformio.ini` defines two separate environments and filters their C++ sources:

- `graphics_test` (default): pinned pioarduino release `55.03.312-1`, supplying
  Espressif Arduino-ESP32 3.3.12 and ESP-IDF 5.5.5.
- `serial_test`: original official PlatformIO Espressif32 6.12.0 / Arduino 2.0.17.

pioarduino is a community-maintained PlatformIO platform, not the official
PlatformIO Espressif32 distribution. It supplies official Espressif Arduino core
packages. The installed pioarduino Core 6.2.0 meets its requirement.
The dependency repair pinned `pioarduino==6.2.0` in the PlatformIO Python
environment: 6.2.0.post1 identified itself as `6.2.0-post.1`, which failed the
platform's `>=6.2.0` check. Installing the dependencies outside the running
build completed successfully; `pip check` reported no broken requirements.
The repair pin is recorded in `scripts/tooling-requirements.txt`. The original
installer hid its error details, so its earlier exit code 2 is not independently
attributed to a particular package. The version-check failure was reproduced.
Source: https://github.com/pioarduino/platform-espressif32/releases/tag/55.03.312-1

The new platform requires Git. Portable Git 2.56.1 is installed locally under
`.tools/mingit`, verified against the official release SHA-256. It does not modify
the machine's permanent PATH. `.vscode/settings.json` supplies the extension's
custom PATH; reload VS Code if it has not picked up that setting. For a terminal
build, run `powershell -ExecutionPolicy Bypass -File scripts/build_graphics.ps1`,
which adds portable Git to its process PATH and runs only the graphics build.
On another machine, install Git or adjust this local path.

Both environments inherit `scripts/protect_factory.py`, which blocks upload and
erase targets. No display-driver source has been changed or replaced.

## Hardware settings

The DevKitC board manifest is an MCU/toolchain base, not a display definition.
Overrides configure 16 MB QIO flash at 80 MHz, OPI PSRAM (`qio_opi` and
`BOARD_HAS_PSRAM`), and 240 MHz CPU. Prior esptool inspection confirmed 16 MB quad
flash and 8 MB embedded PSRAM. Runtime PSRAM initialization is still untested.
`default_16MB.csv` supplies the new application's partition layout; it is not the
factory partition layout. USB Serial/JTAG uses native USB and 115200 monitoring.

| Signal | GPIO / setting |
| --- | --- |
| CO5300 QSPI D0 / D1 / D2 / D3 | 4 / 5 / 6 / 7 |
| QSPI CS / clock | 12 / 38 |
| Display reset | 39 |
| Display dimensions / rotation | 466 x 466 / 0 |
| CO5300 offsets | 6, 0, 0, 0, matching official constructor |
| QSPI driver defaults | 40 MHz, mode 0, SPI2_HOST, automatic DMA |
| I2C SDA / SCL | 15 / 14 |
| CST9217 interrupt / reset | 11 / 40 |
| CST9217 address | 0x5A |

The display uses `Arduino_ESP32QSPI` and `Arduino_CO5300`. The official
`display.begin()` path is retained, including its reset/initialization sequence.
Brightness is set by a CO5300 command to 128; there is no PWM backlight GPIO.
The source pin header also contains unrelated audio definitions; this test uses
only its verified display/I2C constants.

Touch was checked against Waveshare's `10_Touch_CST9217` sketch and SensorLib
0.3.1: class `TouchDrvCST92xx`, header `TouchDrvCSTXXX.hpp`, reset/interrupt via
`setPins`, two-point support, falling-edge interrupt handling. The static display
test does not initialize touch or depend on SensorLib. Touch is not yet tested
or compiled into this firmware. No LVGL, XPowersLib, or expander dependency is
needed by the official 01_HelloWorld display path.

## Behavior and limits

`src/graphics.cpp` clears to black, sets white text at size 4, measures HELLO WORLD
with `getTextBounds`, then centers the text bounds in both axes. It draws once.
Serial diagnostics report PSRAM capacity and display initialization status.
Serial waiting is bounded, so no host monitor is required for display startup.
The test draws directly through GFX and does not need a full-screen PSRAM buffer.

The official example starts I2C but does not explicitly initialize the AXP2101
PMIC; this test preserves that behavior. Cold-boot display power, actual panel
output, centering, USB reconnection and PSRAM behavior require hardware validation
after a separately approved upload. A successful `begin()` is not visual proof
that the panel received data. No custom power-register assumptions are added.

Waveshare's web tutorial specifies Arduino 3.1.0; its repository lists validation
on 3.3.10. This project uses 3.3.12, so build compatibility must be checked here
and runtime compatibility cannot be claimed before hardware testing.
