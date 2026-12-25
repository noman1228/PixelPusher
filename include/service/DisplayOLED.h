#pragma once

#ifdef SUPPORT_OLED
#include "ESPixelStick.h"
#include <U8g2lib.h>
#include <Preferences.h>

// The main loop owns the display and its carousel; no second I2C task is needed.
class c_OLED
{
public:
    void Begin();
    void Poll();
    void Flip();
    void ShowToast(const String & message, const String & title = "");
    void UpdateUploadStatus(const String & filename, int progress);
    void GetDriverName(String & name) { name = "OLED"; }

private:
    Preferences Settings;
    bool Ready = false;
    bool Flipped = false;
    uint8_t Page = 0;
    uint32_t LastPage = 0;
    uint32_t LastRefresh = 0;
    uint32_t ToastStarted = 0;
    bool ToastActive = false;
    String ToastTitle;
    String ToastMessage;
};

extern c_OLED OLED;
#endif
