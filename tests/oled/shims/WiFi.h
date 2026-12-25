#pragma once
#include "ESPixelStick.h"
struct FakeAddress { String toString() { return "192.168.1.10"; } };
struct FakeWiFi
{
    bool isConnected() { return true; }
    FakeAddress localIP() { return {}; }
    FakeAddress softAPIP() { return {}; }
    int RSSI() { return -50; }
    String SSID() { return "test wifi"; }
    String softAPSSID() { return "test AP"; }
};
inline FakeWiFi WiFi;
