# HONDA GAUGE V3.0 SD Edition — Patch Notes

## Changes

- Preserved the existing ILI9341/ST7789 display builds and existing UI screens.
- Kept the SD card on VSPI (SCK 18, MISO 19, MOSI 23, CS 5), separate from the TFT HSPI bus and software-SPI touch implementation.
- Made SD remount close and flush an active CSV log first.
- Added safer SD capacity handling and clearer mount/list errors.
- Changed the SD firmware picker to list only the OTA app image matching the compiled panel name.
- Rejects `*-full.bin` for SD and Wi-Fi in-device updates. Full images include bootloader/partition data and are reserved for first-time USB flashing.
- Checks the ESP app image magic byte (`0xE9`) and app partition capacity before starting SD OTA.
- Removed `Update.end(true)` from the in-device SD and Wi-Fi update flows so incomplete writes are not force-accepted.
- Improves CSV logger write checking and flushes every 16 rows; logging stops and reports an error if a write fails.
- Updated displayed firmware version to `3.0.0`.

## Verification

- Desktop UI simulator: passed; rendered 28 screens, including SD settings, SD file picker, and confirmation state.
- PlatformIO hardware firmware build: not run in this environment because PlatformIO is not installed here. The repository GitHub Actions workflow should be used to compile both panel targets.
- Physical SD card, touch, display, and USB/OTA tests: not run; these require the actual ESP32-2432S028 board and card.

## SD usage

- Format the card as FAT32.
- For the ILI9341 build, put `honda-gauge-ili9341-ota.bin` in the SD card root.
- For the ST7789 build, put `honda-gauge-st7789-ota.bin` in the SD card root.
- Do not use `*-full.bin` in the SD or Wi-Fi update menus.
- CSV logs are created as `log000.csv`, `log001.csv`, etc. in the card root.

This SD firmware updater updates only the ESP32 gauge application. It does not read, write, or reflash a motorcycle ECU.
