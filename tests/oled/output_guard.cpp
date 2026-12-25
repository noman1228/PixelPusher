#include "ESPixelStick.h"
#include <cassert>

enum OM_PortType_t { OM_SERIAL, OM_I2C };
struct PortDefinition { OM_PortType_t PortType = OM_SERIAL; struct { int data = 32; } gpios; };
struct c_OutputCommon
{
    int configurations = 0;
    void SetConfig(JsonObject&) { ++configurations; }
};
inline const char *CN_type = "type", *CN_data_pin = "data_pin";
inline const String MN_19, MN_20, MN_03, MN_16, MN_18;
inline String operator+(const String& text, int value) { return String(std::string(text) + std::to_string(value)); }
struct c_OutputMgr
{
    enum e_OutputProtocolType { OutputProtocol_Disabled, Pixels, OutputProtocol_Last };
    struct DriverInfo_t { int DriverId = 0; ::PortDefinition PortDefinition; c_OutputCommon OutputDriver; };
    DriverInfo_t pOutputChannelDrivers[1];
    int NumOutputPorts = 1;
    e_OutputProtocolType selected = OutputProtocol_Disabled;
    void PauseOutputs(bool) {}
    bool FindJsonChannelConfig(JsonDocument& doc, int, JsonObject& config)
    { config = doc.as<JsonObject>(); return true; }
    void InstantiateNewOutputChannel(int, e_OutputProtocolType type) { selected = type; }
    void CreateNewConfig() { assert(false); }
    void UpdateDisplayBufferReferences() {}
    void SetSerialUart() {}
    bool ProcessJsonConfig(JsonDocument&);
};
template<class T> void setFromJSON(T& value, JsonObject& obj, const char* key)
{ if (!obj[key].isNull()) value = obj[key].as<T>(); }
#include "output_guard.inc"

int main()
{
    for (int pin : {32, 33, 4, 27})
    {
        c_OutputMgr manager;
        JsonDocument config;
        config["type"] = 1;
        config["1"]["data_pin"] = pin;
        assert(manager.ProcessJsonConfig(config));
        const bool conflict = pin == 32 || pin == 33;
        assert(manager.selected == (conflict ? c_OutputMgr::OutputProtocol_Disabled : c_OutputMgr::Pixels));
        assert(manager.pOutputChannelDrivers[0].OutputDriver.configurations == (conflict ? 0 : 1));
    }
    // Missing data_pin must still reserve a board's default OLED pin.
    c_OutputMgr manager;
    JsonDocument config;
    config["type"] = 1;
    config["1"].to<JsonObject>();
    manager.ProcessJsonConfig(config);
    assert(manager.selected == c_OutputMgr::OutputProtocol_Disabled);
    // A disabled port may retain its original pin without claiming it.
    config["type"] = 0;
    config["0"].to<JsonObject>();
    manager.ProcessJsonConfig(config);
    assert(manager.pOutputChannelDrivers[0].OutputDriver.configurations == 1);
    config["type"] = -1;
    manager.ProcessJsonConfig(config);
    assert(manager.selected == c_OutputMgr::OutputProtocol_Disabled);
    std::cout << "PASS: OLED GPIO conflicts rejected before driver configuration, remapped outputs allowed, invalid protocol rejected\n";
}
