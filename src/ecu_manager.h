
#pragma once

#include <Arduino.h>
#include "kline.h"
#include "ecu_profile.h"

class EcuManager {
public:
    void begin(HondaKLine& driver);

    bool connectReadOnly(
        uint8_t modelIndex,
        char* id,
        size_t idSize
    );

    bool readRawTable(
        uint8_t table,
        uint8_t* out,
        uint8_t& outLen
    );

    bool isConnected() const {
        return connected;
    }

    const EcuProfile* profile() const {
        return selectedProfile;
    }

private:
    HondaKLine* link = nullptr;
    const EcuProfile* selectedProfile = nullptr;
    bool connected = false;
};

