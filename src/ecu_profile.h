
#pragma once
#include <Arduino.h>
#include <string.h>
#include "models.h"

enum EcuProfileStatus {
    PROFILE_UNKNOWN,
    PROFILE_EXPERIMENTAL,
    PROFILE_VERIFIED
};

struct EcuProfile {
    const char* code;
    uint8_t identityTable;
    uint8_t liveTable;
    bool allowRawRead;
    bool allowLiveDecode;
    bool allowDtcRead;
    EcuProfileStatus status;
};

// โปรไฟล์เริ่มต้น: K1M ยังต้องยืนยันกับ ECU จริง
static const EcuProfile ECU_PROFILES[] = {
    {
        "K1M",
        0x00,
        0x11,
        true,
        false,
        false,
        PROFILE_EXPERIMENTAL
    }
};

static const size_t ECU_PROFILE_COUNT =
    sizeof(ECU_PROFILES) / sizeof(ECU_PROFILES[0]);

inline const EcuProfile* findEcuProfile(uint8_t modelIndex) {
    if (modelIndex >= BIKE_COUNT) return nullptr;

    const char* code = bikeModels[modelIndex].code;

    for (size_t i = 0; i < ECU_PROFILE_COUNT; i++) {
        if (strcmp(code, ECU_PROFILES[i].code) == 0) {
            return &ECU_PROFILES[i];
        }
    }

    return nullptr;
}
