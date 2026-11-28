#pragma once

#include <Arduino.h>
#include <FS.h>
#include <SPI.h>

// V2.1 storage layer. This module manages files only; it does not program an ECU.
class StorageManager {
public:
  bool beginLittleFS(bool formatOnFail = false);
  bool beginSD(SPIClass &bus, int csPin, int sckPin, int misoPin, int mosiPin,
               uint32_t frequencyHz = 4000000);

  bool littleFsReady() const { return littleReady; }
  bool sdReady() const { return sdReadyFlag; }

  bool writeFile(fs::FS &fs, const char *path, const uint8_t *data, size_t len);
  bool readFile(fs::FS &fs, const char *path, uint8_t *out, size_t capacity,
                size_t &bytesRead);
  bool copyFile(fs::FS &from, fs::FS &to, const char *src, const char *dst);
  bool verifyFile(fs::FS &fs, const char *path, uint32_t expectedCrc,
                  uint32_t &actualCrc, size_t &fileSize);
  bool selfTest(fs::FS &fs, uint32_t &crcOut);

  static uint32_t crc32(const uint8_t *data, size_t len);

private:
  bool littleReady = false;
  bool sdReadyFlag = false;
  static bool validPath(const char *path);
};

extern StorageManager storage;
