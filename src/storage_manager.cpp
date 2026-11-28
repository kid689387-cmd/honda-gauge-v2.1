#include "storage_manager.h"
#include <LittleFS.h>
#include <SD.h>

StorageManager storage;

bool StorageManager::validPath(const char *path) {
  if (!path || path[0] != '/') return false;
  // Keep paths inside the filesystem root; reject traversal and control chars.
  for (const char *p = path; *p; ++p) {
    if ((uint8_t)*p < 0x20) return false;
    if (p[0] == '.' && p[1] == '.') return false;
  }
  return true;
}

bool StorageManager::beginLittleFS(bool formatOnFail) {
  // Default is deliberately non-destructive: never auto-format user data.
  littleReady = LittleFS.begin(formatOnFail);
  return littleReady;
}

bool StorageManager::beginSD(SPIClass &bus, int csPin, int sckPin, int misoPin,
                             int mosiPin, uint32_t frequencyHz) {
  // Caller must provide a genuinely free SPI bus and verified board pin mapping.
  // Do not share this bus with TFT_eSPI or the XPT2046 touch controller unless
  // their devices use the same physical SCK/MISO/MOSI wires and proper CS handling.
  bus.begin(sckPin, misoPin, mosiPin, csPin);
  sdReadyFlag = SD.begin(csPin, bus, frequencyHz);
  return sdReadyFlag;
}

bool StorageManager::writeFile(fs::FS &fs, const char *path,
                               const uint8_t *data, size_t len) {
  if (!validPath(path) || (!data && len)) return false;
  fs.remove(path);
  File f = fs.open(path, FILE_WRITE);
  if (!f) return false;
  size_t written = f.write(data, len);
  f.flush();
  f.close();
  return written == len;
}

bool StorageManager::readFile(fs::FS &fs, const char *path, uint8_t *out,
                              size_t capacity, size_t &bytesRead) {
  bytesRead = 0;
  if (!validPath(path) || !out) return false;
  File f = fs.open(path, FILE_READ);
  if (!f || f.isDirectory()) { if (f) f.close(); return false; }
  size_t size = f.size();
  if (size > capacity) { f.close(); return false; }
  bytesRead = f.read(out, size);
  f.close();
  return bytesRead == size;
}

bool StorageManager::copyFile(fs::FS &from, fs::FS &to,
                              const char *src, const char *dst) {
  if (!validPath(src) || !validPath(dst)) return false;
  File in = from.open(src, FILE_READ);
  if (!in || in.isDirectory()) { if (in) in.close(); return false; }
  to.remove(dst);
  File out = to.open(dst, FILE_WRITE);
  if (!out) { in.close(); return false; }
  uint8_t buffer[512];
  bool ok = true;
  while (in.available()) {
    int n = in.read(buffer, sizeof(buffer));
    if (n <= 0 || out.write(buffer, (size_t)n) != (size_t)n) { ok = false; break; }
    yield();
  }
  out.flush();
  out.close();
  in.close();
  return ok;
}

uint32_t StorageManager::crc32(const uint8_t *data, size_t len) {
  uint32_t crc = 0xFFFFFFFFUL;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (uint8_t bit = 0; bit < 8; ++bit)
      crc = (crc >> 1) ^ (0xEDB88320UL & (uint32_t)-(int32_t)(crc & 1));
  }
  return ~crc;
}

bool StorageManager::verifyFile(fs::FS &fs, const char *path,
                                uint32_t expectedCrc, uint32_t &actualCrc,
                                size_t &fileSize) {
  actualCrc = 0;
  fileSize = 0;
  if (!validPath(path)) return false;
  File f = fs.open(path, FILE_READ);
  if (!f || f.isDirectory()) { if (f) f.close(); return false; }
  uint32_t crc = 0xFFFFFFFFUL;
  uint8_t buffer[512];
  while (f.available()) {
    int n = f.read(buffer, sizeof(buffer));
    if (n <= 0) { f.close(); return false; }
    fileSize += (size_t)n;
    for (int i = 0; i < n; ++i) {
      crc ^= buffer[i];
      for (uint8_t bit = 0; bit < 8; ++bit)
        crc = (crc >> 1) ^ (0xEDB88320UL & (uint32_t)-(int32_t)(crc & 1));
    }
    yield();
  }
  f.close();
  actualCrc = ~crc;
  return actualCrc == expectedCrc;
}

bool StorageManager::selfTest(fs::FS &fs, uint32_t &crcOut) {
  static const uint8_t testData[] = "HONDA_ECU_TOOL_V2_STORAGE_TEST";
  const char *path = "/v2_storage_test.tmp";
  crcOut = crc32(testData, sizeof(testData) - 1);
  if (!writeFile(fs, path, testData, sizeof(testData) - 1)) return false;
  uint32_t actual = 0;
  size_t size = 0;
  bool ok = verifyFile(fs, path, crcOut, actual, size) &&
            size == sizeof(testData) - 1;
  fs.remove(path);
  return ok;
}
