#pragma once
#include "ESPixelStick.h"

inline constexpr int U8G2_R0 = 0, U8G2_R2 = 2, U8X8_PIN_NONE = 255;
inline constexpr int u8g2_font_6x10_tr = 1;
inline int displayBegins = 0, displayFrames = 0, displayRotation = 0, displayAddress = 0;
inline std::vector<String> displayLines;
struct U8G2_SSD1306_128X32_UNIVISION_F_2ND_HW_I2C
{
    U8G2_SSD1306_128X32_UNIVISION_F_2ND_HW_I2C(int, int) {}
    void setDisplayRotation(int rotation) { displayRotation = rotation; }
    void setI2CAddress(int address) { displayAddress = address; }
    void setBusClock(int) {}
    bool begin() { ++displayBegins; return true; }
    int getStrWidth(const char* text) { return int(std::strlen(text)) * 6; }
    void drawStr(int, int, const char* text) { displayLines.emplace_back(text); }
    void clearBuffer() { displayLines.clear(); }
    void setFont(int) {}
    void sendBuffer() { ++displayFrames; }
};
