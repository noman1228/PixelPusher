#include <cassert>
#include <cstdint>
#include <iostream>
#define ARDUINO_ARCH_ESP32
#define Relay_DEFAULT_GPIO_ID -1
#define DEBUG_START
#define DEBUG_END
#define DEBUG_V(...)
using gpio_num_t = int;
static uint8_t rawValue = 0;
void ledcWrite(int, uint8_t value) { rawValue = value; }
void digitalWrite(uint8_t, uint8_t value) { rawValue = value; }
int map(int value, int low, int high, int outLow, int outHigh)
{ return (value - low) * (outHigh - outLow) / (high - low) + outLow; }

struct c_OutputRelay
{
    bool TestModePaused = false;
    uint8_t TestModeSavedValue = 0;
    uint8_t previousValue = 0;
    bool Pwm = false;
    uint8_t OffValue = 0;
    uint8_t OnValue = 1;
    uint8_t OnOffTriggerLevel = 128;
    gpio_num_t GpioId = 4;
    int GetOutputPortId() { return 2; }
    void OutputValue(uint8_t);
    void SetTestModePaused(bool, bool = true);
};
#include "base_relay_methods.inc"

int main()
{
    for (bool pwm : {false, true})
    for (bool inverted : {false, true})
    {
        c_OutputRelay relay;
        relay.Pwm = pwm;
        relay.OffValue = inverted ? (pwm ? 255 : 1) : 0;
        relay.OnValue = inverted ? 0 : (pwm ? 255 : 1);
        relay.OutputValue(200);
        const uint8_t before = rawValue;
        relay.SetTestModePaused(true);
        assert(rawValue == relay.OffValue);
        relay.SetTestModePaused(true);
        relay.SetTestModePaused(false);
        assert(rawValue == before && relay.previousValue == before);
        relay.SetTestModePaused(true);
        relay.SetTestModePaused(false, false);
        assert(rawValue == relay.OffValue);
    }
    std::cout << "PASS: base per-port relay digital/PWM off state and exact restoration, including inversion\n";
}
