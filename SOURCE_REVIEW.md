# Source review: OLED failure

The confirmed wiring is JMT Wi-Fi, SDA GPIO32 and SCL GPIO33. The board definition
also assigns these GPIOs to two serial/pixel outputs. An active output driver can
take ownership of those pins and stop OLED communication.

## Changes

| Area | Finding and correction |
| --- | --- |
| Output configuration | Reject serial/pixel configurations on the OLED's SDA/SCL before configuring the driver. Log the conflicting port and GPIO. Remapped outputs remain usable. |
| OLED I2C | Use ESP32's second controller with explicit pins, leaving the PCA9685's `Wire` controller independent. Enable U8g2's second-controller callback in both JMT build environments. |
| Device detection | U8g2 initialization reports success without detecting hardware. Probe addresses 0x3C/0x3D first and log missing hardware or bus initialization failures. |
| Display rendering | Draw the startup message immediately, fix toast timing at zero and across clock rollover, and read playback details from the actual nested FPP/playlist status. |
| Output buffers | Reject invalid reads/writes, null pointers, and ranges whose addition could overflow. Preserve valid accesses, including the final byte. |
| Protocol validation | Validate the signed configuration value before converting it to the protocol enum. |
| Build helper | Resolve a serial port only during filesystem download. Compilation no longer requires a connected controller or a dummy port. |

The existing local changes to the JMT Wi-Fi board header were preserved.

## Verification

- Compile all production source for JMT Wi-Fi, JMT Ethernet, and JMT Dig-Octa.
- `python tests/oled/run.py`: compile production OLED code and output configuration
  processing with hardware substitutes; test discovery, drawing, rotation, refresh,
  playback, extraction priority, timer rollover, and GPIO conflict rejection.
- `python tests/oled/check_firmware.py`: check the actual linked U8g2 callback.
  Without the required flag it silently compiles to a seven-byte no-op, which a
  successful firmware build or mocked OLED test alone would miss.
- `python tests/testmode/run.py`: pixel patterns/addressing, manager behavior,
  relays, web listener lifecycle, and shared output-buffer boundaries.
- `python tests/unzip/run.py`: real ZIP/XLZ extraction and fault handling,
  including 3,880 assertions.
- Four GUI regression suites covering extraction, LED counting, Test Mode, and
  application startup/navigation; syntax checks of the application scripts.

## Controller check

Use `firmware/esp32/esp32_jmt-app.bin` for the confirmed Wi-Fi controller's
application update. GPIO32/33 must remain dedicated to the OLED; pixel outputs
previously configured on either pin will stay disabled until remapped to correctly
wired GPIOs. Hardware rendering, power, pull-ups, and electrical behavior still
require validation on the controller. No firmware was flashed during this review.
