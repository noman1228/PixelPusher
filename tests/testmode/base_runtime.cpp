#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <mutex>
#include <string>
#include "output/TestModePatterns.hpp"

class String : public std::string
{
public:
    using std::string::string;
    String(const std::string & value) : std::string(value) {}
    String(const char * value = "") : std::string(value ? value : "") {}
    bool isEmpty() const { return empty(); }
    size_t write(uint8_t value) { push_back(char(value)); return 1; }
    size_t write(const uint8_t * data, size_t count) { append(reinterpret_cast<const char *>(data), count); return count; }
};
#include <ArduinoJson.h>
using byte = uint8_t;
using uint = unsigned int;
template <typename A, typename B> auto min(A a, B b) { return a < b ? a : b; }
#define F(value) value
#define DEBUG_V(...)
#define DEBUG_START
#define DEBUG_END
std::recursive_mutex stateMutex;
#define FEATURE_STATE_GUARD std::lock_guard<std::recursive_mutex> guard(stateMutex)
static const String emptyString;
static uint32_t clockMs = 0;
static bool rebooting = false;
uint32_t millis() { return clockMs; }
bool RebootInProgress() { return rebooting; }
struct { bool paused = false; bool IsFileExtractionPaused() { return paused; } } InputMgr;
struct { bool upload = false; bool IsUploadInProgress() { return upload; } } FileMgr;

// The production base stores each driver in-place, rather than as a pointer.
// These stand-ins exercise that layout and manager ownership, without hardware.
struct c_OutputCommon
{
    byte * buffer = nullptr;
    uint32_t pixels = 0;
    bool paused = false;
    bool testPaused = false;
    unsigned writes = 0;
    uint32_t GetTestPixelCount() { return pixels; }
    void WriteTestPixel(uint32_t pixel, uint8_t r, uint8_t g, uint8_t b)
    { buffer[pixel * 3] = r; buffer[pixel * 3 + 1] = g; buffer[pixel * 3 + 2] = b; ++writes; }
    void SetTestModePaused(bool value, bool = true) { testPaused = value; }
    void PauseOutput(bool value) { paused = value; }
    void GetDriverName(String & name) { name = "WS2811"; }
    void WriteChannelData(uint32_t start, uint32_t count, byte * data)
    { memcpy(buffer + start, data, count); }
};
struct DriverInfo_t
{
    c_OutputCommon OutputDriver;
    uint8_t DriverId = 0;
    uint32_t OutputChannelStartingOffset = 0;
    uint32_t OutputChannelEndOffset = 0;
};
static DriverInfo_t drivers[2];
static DriverInfo_t * pOutputChannelDrivers = drivers;

struct c_OutputMgr
{
    uint8_t NumOutputPorts = 2;
    bool HasBeenInitialized = true;
    bool ConfigInProgress = false;
    bool OutputIsPaused = false;
    uint8_t memory[64]{};
    uint8_t * pOutputBuffer = memory;
    uint32_t ReservedTailSize = 0;
    uint32_t UsedBufferSize = 30;
    struct TestModeSettings
    {
        bool active = false;
        TestModePatterns::Pattern pattern = TestModePatterns::Pattern::Red;
        int32_t output = -1;
        uint32_t pixel = 1;
        uint8_t brightness = 64;
        uint32_t interval = 250;
        uint32_t segment = 5;
    } TestMode;
    std::atomic<bool> TestModeActive {false};
    uint32_t TestStartedAt = 0;
    uint32_t LastTestStep = uint32_t(-1);
    uint32_t GetBufferSize() { return sizeof(memory); }
    uint32_t GetBufferUsedSize() { return UsedBufferSize; }
    bool IsBufferTailReserved() { return ReservedTailSize != 0; }
    bool SetTestMode(const JsonObject &, String &);
    void GetTestModeStatus(JsonObject &);
    void StopTestMode(bool = true);
    void RenderTestMode();
    void WriteChannelData(uint32_t, uint32_t, uint8_t *);
    void ClearBuffer();
    void PauseOutputs(bool);
} OutputMgr;

#include "base_runtime_methods.inc"

int main()
{
    auto & manager = OutputMgr;
    for (int i = 0; i < 2; ++i)
    {
        drivers[i].DriverId = uint8_t(i);
        drivers[i].OutputChannelStartingOffset = i * 15;
        drivers[i].OutputChannelEndOffset = (i + 1) * 15;
        drivers[i].OutputDriver.buffer = manager.memory + i * 15;
        drivers[i].OutputDriver.pixels = 5;
    }
    manager.memory[35] = 173; // Non-pixel or upload-tail storage must survive.
    JsonDocument command;
    JsonObject request = command.to<JsonObject>();
    String error;
    assert(!manager.SetTestMode(request, error));
    request["active"] = true;
    request["pattern"] = "count";
    assert(!manager.SetTestMode(request, error)); // Count requires one port.
    request["output"] = 1;
    request["pixel"] = 4;
    request["segment"] = 5;
    assert(manager.SetTestMode(request, error));
    assert(manager.TestModeActive.load());
    for (int i = 0; i < 24; ++i) assert(manager.memory[i] == 0);
    for (int i = 24; i < 30; ++i) assert(manager.memory[i] == 64);
    byte input[30]; memset(input, 255, sizeof(input));
    manager.WriteChannelData(0, 30, input);
    manager.ClearBuffer();
    assert(manager.memory[0] == 0 && manager.memory[24] == 64);
    unsigned writes = drivers[1].OutputDriver.writes;
    clockMs = 5000;
    manager.RenderTestMode();
    assert(drivers[1].OutputDriver.writes == writes); // Steady Count stays steady.
    assert(manager.SetTestMode(request, error));
    assert(drivers[1].OutputDriver.writes == writes); // Repeated Apply is idempotent.
    request["pixel"] = 6;
    assert(!manager.SetTestMode(request, error));
    request["pixel"] = 5;
    request["segment"] = 6;
    assert(!manager.SetTestMode(request, error));
    request["segment"] = 1;
    request["brightness"] = 0;
    assert(!manager.SetTestMode(request, error));
    request["brightness"] = 255;
    request["active"] = false;
    assert(manager.SetTestMode(request, error));
    assert(!manager.TestModeActive.load());
    assert(manager.memory[35] == 173);
    manager.WriteChannelData(0, 30, input);
    for (int i = 0; i < 30; ++i) assert(manager.memory[i] == 255);

    request["active"] = true;
    request["pattern"] = "rgb";
    request["output"] = -1;
    request["interval"] = 50;
    assert(manager.SetTestMode(request, error));
    assert(manager.memory[0] == 255 && manager.memory[1] == 0);
    clockMs += 50;
    manager.RenderTestMode();
    assert(manager.memory[0] == 0 && manager.memory[1] == 255);
    manager.PauseOutputs(true);
    assert(!manager.TestModeActive.load());
    assert(manager.memory[35] == 173);
    assert(!manager.SetTestMode(request, error));
    manager.PauseOutputs(false);
    InputMgr.paused = true;
    assert(!manager.SetTestMode(request, error));
    InputMgr.paused = false;
    FileMgr.upload = true;
    assert(!manager.SetTestMode(request, error));
    FileMgr.upload = false;
    manager.ReservedTailSize = 16;
    assert(!manager.SetTestMode(request, error));
    manager.ReservedTailSize = 0;
    rebooting = true;
    assert(!manager.SetTestMode(request, error));
    rebooting = false;
    JsonDocument status;
    JsonObject result = status.to<JsonObject>();
    manager.GetTestModeStatus(result);
    assert(result["outputs"].size() == 2 && result["totalPixels"] == 10);
    std::cout << "PASS: base port layout, physical selection, bounds, timing, input exclusion, stop/resume and busy states\n";
}
