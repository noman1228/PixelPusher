#include "service/DisplayOLED.h"
#include <Wire.h>
#include <cassert>
#include "UnzipFiles.hpp"
#include "service/FPPDiscovery.h"

int main()
{
    c_OLED display;
    testClock = 0;
    Wire1.canBegin = false;
    display.Begin();
    display.Poll();
    assert(displayBegins == 0 && displayFrames == 0);
    Wire1.canBegin = true;
    oledDeviceAddress = -1;
    display.Begin();
    assert(displayBegins == 0 && displayFrames == 0);
    oledDeviceAddress = 0x3d;
    display.Begin();
    assert(Wire1.sda == 32 && Wire1.scl == 33);
    assert(displayAddress == 0x7a && displayBegins == 1);
    assert(displayFrames == 1 && displayLines.at(1) == "PixelPusher");
    display.Begin();
    assert(displayBegins == 1);
    testClock = 249;
    display.Poll();
    assert(displayFrames == 1);
    testClock = 5000;
    display.Poll();
    assert(displayLines.at(0) == "WiFi connected");
    display.Flip();
    assert(savedFlip && displayRotation == U8G2_R2);
    testClock = 7500;
    display.Poll();
    testClock = 15000;
    display.Poll();
    assert(displayLines.at(0) == "Sequence playing");
    assert(displayLines.at(1) == "test.fseq");
    assert(displayLines.at(2) == "00:10 / 00:20");
    FPPDiscovery.playlist = true;
    testClock += 250;
    display.Poll();
    assert(displayLines.at(1) == "test.fseq");
    unzipState = "extracting";
    testClock += 250;
    display.Poll();
    assert(displayLines.at(0) == "Decompressing");
    assert(displayLines.at(2) == "50% song.fseq");
    unzipState = "waiting";
    testClock += 250;
    display.Poll();
    assert(displayLines.at(0) == "Extraction queued");
    unzipState = "idle";
    testClock = 0xfffffff0U;
    display.ShowToast("wrap", "toast");
    testClock = 250;
    display.Poll();
    assert(displayLines.at(1) == "wrap");
    testClock = 6000;
    display.Poll();
    assert(displayLines.at(1) != "wrap");
    c_OLED primary;
    oledDeviceAddress = 0x3c;
    primary.Begin();
    assert(displayAddress == 0x78);
    std::cout << "PASS: OLED device detection, configured pins, startup drawing, refresh, rotation, playback and timer rollover\n";
}
