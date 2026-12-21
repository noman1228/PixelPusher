#ifdef SUPPORT_OLED
#include "service/DisplayOLED.h"
#include "network/NetworkMgr.hpp"
#include "service/FPPDiscovery.h"
#include "UnzipFiles.hpp"
#include <WiFi.h>
#ifdef SUPPORT_ETHERNET
#include <ETH.h>
#endif

#ifndef ESP_SCL_PIN
#define ESP_SCL_PIN SCL
#endif
#ifndef ESP_SDA_PIN
#define ESP_SDA_PIN SDA
#endif

namespace
{
    U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C Display(U8G2_R0, U8X8_PIN_NONE, ESP_SCL_PIN, ESP_SDA_PIN);

    void Line(uint8_t row, const String & text)
    {
        String clipped = text;
        while (clipped.length() && Display.getStrWidth(clipped.c_str()) > 128)
            clipped.remove(clipped.length() - 1);
        Display.drawStr(0, (row + 1) * 10, clipped.c_str());
    }
}

void c_OLED::Begin()
{
    Settings.begin("oled", false);
    Flipped = Settings.getBool("flipState", false);
    Display.setDisplayRotation(Flipped ? U8G2_R2 : U8G2_R0);
    Ready = Display.begin();
    LastPage = millis();
#ifdef BUTTON_GPIO1
    pinMode(BUTTON_GPIO1, INPUT_PULLUP);
#endif
    ShowToast("PixelPusher", "Starting");
}

void c_OLED::Flip()
{
    if (!Ready) return;
    Flipped = !Flipped;
    Settings.putBool("flipState", Flipped);
    Display.setDisplayRotation(Flipped ? U8G2_R2 : U8G2_R0);
}

void c_OLED::ShowToast(const String & message, const String & title)
{
    ToastTitle = title;
    ToastMessage = message;
    ToastStarted = millis() | 1;
}

void c_OLED::UpdateUploadStatus(const String & filename, int progress)
{
    ShowToast(String("Expand: ") + String(progress) + "%", filename);
}

void c_OLED::Poll()
{
    if (!Ready) return;
    const uint32_t current = millis();
#ifdef BUTTON_GPIO1
    static bool wasPressed = false;
    static uint32_t lastButton = 0;
    const bool pressed = digitalRead(BUTTON_GPIO1) == LOW;
    if (pressed && !wasPressed && current - lastButton >= 1000)
    {
        Flip();
        lastButton = current;
    }
    wasPressed = pressed;
#endif
    if (current - LastRefresh < 250) return;
    LastRefresh = current;
    if (current - LastPage >= 7500)
    {
        Page = (Page + 1) % 4;
        LastPage = current;
    }
    Display.clearBuffer();
    Display.setFont(u8g2_font_6x10_tr);
    JsonDocument status;
#ifdef SUPPORT_UNZIP
    JsonObject system = status.to<JsonObject>();
    gUnzipFiles.GetStatus(system);
    JsonObject unzip = system["unzip"].as<JsonObject>();
    const String state = unzip["state"].as<String>();
    if (state == "extracting" || state == "waiting")
    {
        Line(0, state == "waiting" ? "Extraction queued" : "Decompressing");
        Line(1, unzip["fileName"].as<String>());
        const uint32_t total = unzip["totalBytes"] | 0U;
        const uint32_t written = unzip["bytesWritten"] | 0U;
        Line(2, String(total ? uint32_t(uint64_t(written) * 100 / total) : 0) + "% " + unzip["entryName"].as<String>());
        Display.sendBuffer();
        return;
    }
#endif
    if (ToastStarted && current - ToastStarted < 5000)
    {
        Line(0, ToastTitle);
        Line(1, ToastMessage);
    }
    else if (Page == 0)
    {
        Line(0, "WiFi " + String(WiFi.isConnected() ? "connected" : "offline"));
        Line(1, WiFi.isConnected() ? WiFi.localIP().toString() : WiFi.softAPIP().toString());
        Line(2, WiFi.isConnected() ? String(WiFi.RSSI()) + " dBm" : "AP: " + WiFi.softAPSSID());
    }
    else if (Page == 1)
    {
#ifdef SUPPORT_ETHERNET
        Line(0, ETH.linkUp() ? "Ethernet connected" : "Ethernet offline");
        Line(1, ETH.localIP().toString());
#else
        Line(0, "Network");
        Line(1, WiFi.isConnected() ? WiFi.SSID() : WiFi.softAPSSID());
#endif
        Line(2, NetworkMgr.IsConnected() ? "Network ready" : "Waiting for network");
    }
    else if (Page == 2)
    {
        status.clear();
        JsonObject playback = status.to<JsonObject>();
        FPPDiscovery.GetStatus(playback);
        Line(0, FPPDiscovery.PlayingAfile() ? "Sequence playing" : "Player idle");
        Line(1, playback["current_sequence"].as<String>());
        Line(2, playback["time_elapsed"].as<String>() + " / " + playback["time_remaining"].as<String>());
    }
    else
    {
        Line(0, "PixelPusher");
        Line(1, String("Uptime: ") + String(current / 1000) + "s");
        Line(2, String("Free heap: ") + String(ESP.getFreeHeap() / 1024) + " KB");
    }
    Display.sendBuffer();
}

c_OLED OLED;
#endif
