#pragma once
#include "ESPixelStick.h"
inline int oledDeviceAddress = 0x3c;
struct FakeWire
{
    bool canBegin = true;
    int sda = -1, scl = -1, address = -1, begins = 0;
    bool begin(int data, int clock, int) { ++begins; sda = data; scl = clock; return canBegin; }
    void beginTransmission(int target) { address = target; }
    int endTransmission() { return address == oledDeviceAddress ? 0 : 2; }
    void end() {}
};
inline FakeWire Wire1;
