# OLED regressions

Run `python tests/oled/run.py` after a PlatformIO build has installed ArduinoJson.
The runner uses the existing C++17 host compiler helper and writes build products
under `.pio/oled-host-tests`.

It compiles the production OLED source and header with hardware substitutes.
Checks cover failed bus startup, absent displays, both SSD1306 addresses, SDA32 /
SCL33, immediate startup rendering, refresh throttling, saved rotation, nested FPP
playback status, extraction priority/progress, toast expiry, and millisecond rollover.

The output checks compile the production configuration-processing method. They
verify rejection of serial outputs on SDA/SCL before driver configuration,
acceptance of remapped outputs, default-pin handling, disabled ports, and negative
protocol IDs.

After building both JMT environments, run `python tests/oled/check_firmware.py`.
This checks the linked U8g2 callback, because the pinned library silently compiles
a no-op second-I2C driver without `U8X8_HAVE_2ND_HW_I2C`. That flag must be applied
to library compilation as well as application compilation.

Physical rendering, wiring, power, and I2C electrical behavior require testing on
the controller. No host test detects a disconnected pull-up or a damaged display.
