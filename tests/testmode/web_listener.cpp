#include <cassert>
#include <iostream>
#define DEBUG_START
#define DEBUG_END
struct config_t {};
struct { bool connected = false; bool IsConnected() { return connected; } } NetworkMgr;
struct
{
    unsigned listeners = 0;
    unsigned registrations = 0;
    void begin() { assert(registrations); ++listeners; }
} webServer;
struct c_WebMgr
{
    bool HasBeenInitialized = false;
    void Begin(config_t *);
    void NetworkStateChanged(bool);
    void init();
};
#include "web_listener_methods.inc"

int main()
{
    c_WebMgr web;
    web.Begin(nullptr);
    assert(webServer.listeners == 0);
    // The base WiFi FSM reports connected when a station joins its SoftAP.
    NetworkMgr.connected = true;
    web.NetworkStateChanged(true);
    assert(webServer.listeners == 1 && web.HasBeenInitialized);
    web.NetworkStateChanged(false);
    web.NetworkStateChanged(true);
    web.Begin(nullptr);
    assert(webServer.listeners == 1); // No double bind after reconnect.
    std::cout << "PASS: AP connection starts HTTP directly without Alexa, and reconnect is idempotent\n";
}
