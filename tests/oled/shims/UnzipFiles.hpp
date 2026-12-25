#pragma once
#include "ESPixelStick.h"
inline String unzipState = "idle";
struct FakeUnzip
{
    void GetStatus(JsonObject& status)
    {
        status["unzip"]["state"] = std::string(unzipState);
        status["unzip"]["fileName"] = "archive.xlz";
        status["unzip"]["entryName"] = "song.fseq";
        status["unzip"]["totalBytes"] = 200;
        status["unzip"]["bytesWritten"] = 100;
    }
};
inline FakeUnzip gUnzipFiles;
