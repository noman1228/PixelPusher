#pragma once
#ifndef ESP_SCL_PIN 
    #define ESP_SCL_PIN             gpio_num_t::GPIO_NUM_33
#endif
#ifndef ESP_SDA_PIN 
    #define ESP_SDA_PIN             gpio_num_t::GPIO_NUM_32
#endif
#define FPP_VARIANT_NAME "ESP32"
/*
* GPIO_Defs_ESP32_JMT.hpp - JMT Wi-Fi port definitions
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2025 Shelby Merrick
* http://www.forkineye.com
*
*  This program is provided free for you to use in any way that you wish,
*  subject to the laws and regulations where you are using it.  Due diligence
*  is strongly suggested before using this code.  Please give credit where due.
*
*  The Author makes no warranty of any kind, express or implied, with regard
*  to this program or the documentation contained in this document.  The
*  Author shall not be liable in any event for incidental or consequential
*  damages in connection with, or arising out of, the furnishing, performance
*  or use of these programs.
*
*/
// File Manager
#define SUPPORT_SD
#define SD_CARD_MISO_PIN        gpio_num_t::GPIO_NUM_19
#define SD_CARD_MOSI_PIN        gpio_num_t::GPIO_NUM_23
#define SD_CARD_CLK_PIN         gpio_num_t::GPIO_NUM_18
#define SD_CARD_CS_PIN          gpio_num_t::GPIO_NUM_5

// Output ports (ESPixelStick base format).
const OM_OutputPortDefinition_t OM_OutputPortDefinitions[] =
{
    {OM_PortId_t(0), OM_PortType_t::OM_SERIAL, {gpio_num_t::GPIO_NUM_4}},
    {OM_PortId_t(1), OM_PortType_t::OM_SERIAL, {gpio_num_t::GPIO_NUM_13}},
    {OM_PortId_t(2), OM_PortType_t::OM_SERIAL, {gpio_num_t::GPIO_NUM_26}},
    {OM_PortId_t(3), OM_PortType_t::OM_SERIAL, {gpio_num_t::GPIO_NUM_33}},
    {OM_PortId_t(4), OM_PortType_t::OM_SERIAL, {gpio_num_t::GPIO_NUM_32}},
    {OM_PortId_t(5), OM_PortType_t::OM_SPI, {gpio_num_t::GPIO_NUM_15, gpio_num_t::GPIO_NUM_25}},
    {OM_PortId_t(6), OM_PortType_t::OM_I2C, {gpio_num_t::GPIO_NUM_21, gpio_num_t::GPIO_NUM_22}},
    {OM_PortId_t(7), OM_PortType_t::OM_RELAY, {gpio_num_t::GPIO_NUM_1}}
};

#define SUPPORT_OutputProtocol_APA102
#define SUPPORT_OutputProtocol_DMX
#define SUPPORT_OutputProtocol_GECE
#define SUPPORT_OutputProtocol_GS8208
#define SUPPORT_OutputProtocol_Renard
#define SUPPORT_OutputProtocol_Serial
#define SUPPORT_OutputProtocol_TM1814
#define SUPPORT_OutputProtocol_UCS1903
#define SUPPORT_OutputProtocol_UCS8903
#define SUPPORT_OutputProtocol_WS2801
#define SUPPORT_OutputProtocol_WS2811
#define SUPPORT_OutputProtocol_WS2805
#define SUPPORT_OutputProtocol_Relay
#define SUPPORT_OutputProtocol_Servo_PCA9685
