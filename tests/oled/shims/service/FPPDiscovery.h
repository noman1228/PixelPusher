#pragma once
#include "ESPixelStick.h"
struct FakeFPP
{
    bool playlist = false;
    bool PlayingAfile() { return true; }
    void GetStatus(JsonObject& status)
    {
        JsonObject playback = status["FPPDiscovery"].to<JsonObject>();
        if (playlist) playback = playback["File"].to<JsonObject>();
        playback["current_sequence"] = "test.fseq";
        playback["time_elapsed"] = "00:10";
        playback["time_remaining"] = "00:20";
    }
};
inline FakeFPP FPPDiscovery;
