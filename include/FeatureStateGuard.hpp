#pragma once

#include "ESPixelStick.h"

// Input processing can write outputs; output reconfiguration updates inputs.
// A shared recursive mutex gives both paths the same lock order on ESP32.
#ifdef ARDUINO_ARCH_ESP32
inline SemaphoreHandle_t PixelPusherStateMutex()
{
    static SemaphoreHandle_t mutex = xSemaphoreCreateRecursiveMutex();
    return mutex;
}

class FeatureStateGuard
{
public:
    FeatureStateGuard() { xSemaphoreTakeRecursive(PixelPusherStateMutex(), portMAX_DELAY); }
    ~FeatureStateGuard() { xSemaphoreGiveRecursive(PixelPusherStateMutex()); }
};
#define FEATURE_STATE_GUARD FeatureStateGuard featureStateGuard
#else
#define FEATURE_STATE_GUARD
#endif
