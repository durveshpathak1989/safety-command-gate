#pragma once

#include <stdint.h>

enum class ExternalCommand : uint8_t {
    TUNE = 0,
    CALIBRATE,
    OTA,
    CONFIG,
    COUNT
};

class SafetyCommandGate {
public:
    bool allows(ExternalCommand command,
                bool armed,
                bool calibrationActive,
                uint32_t nowMs,
                uint32_t minimumIntervalMs)
    {
        if (armed || calibrationActive) return false;

        const uint8_t index = static_cast<uint8_t>(command);
        if (index >= static_cast<uint8_t>(ExternalCommand::COUNT)) return false;

        const uint32_t previous = lastAcceptedMs_[index];
        if (previous != 0U && nowMs - previous < minimumIntervalMs) return false;
        lastAcceptedMs_[index] = nowMs;
        return true;
    }

private:
    uint32_t lastAcceptedMs_[static_cast<uint8_t>(ExternalCommand::COUNT)] = {};
};
