#pragma once
inline bool savedFlip = false;
struct Preferences
{
    bool begin(const char*, bool) { return true; }
    bool getBool(const char*, bool) { return savedFlip; }
    void putBool(const char*, bool value) { savedFlip = value; }
    void end() {}
};
