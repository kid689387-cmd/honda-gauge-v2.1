
#include "ecu_manager.h"

void EcuManager::begin(HondaKLine& driver) {
    link = &driver;
    connected = false;
    selectedProfile = nullptr;
}

bool EcuManager::connectReadOnly(
    uint8_t modelIndex,
    char* id,
    size_t idSize
) {
    connected = false;
    selectedProfile = findEcuProfile(modelIndex);

    if (!link) return false;

    if (id && idSize > 0) {
        id[0] = '\0';
    }

    if (!link->connect()) {
        return false;
    }

    connected = true;

    if (id && idSize > 0) {
        link->readEcmId(id, idSize);
    }

    return true;
}

bool EcuManager::readRawTable(
    uint8_t table,
    uint8_t* out,
    uint8_t& outLen
) {
    if (!connected || !link || !out) {
        return false;
    }

    if (!selectedProfile ||
        !selectedProfile->allowRawRead) {
        return false;
    }

    if (table != selectedProfile->identityTable &&
        table != selectedProfile->liveTable) {
        return false;
    }

    return link->readTable(table, out, outLen);
}

