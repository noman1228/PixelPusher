# PixelPusher

This project starts from the supplied `F:\ESPixelStick-main` tree. The import is
recorded in the first Git commit; `git diff HEAD` shows the PixelPusher feature
port. Both source folders remain unchanged. Local Wi-Fi secrets and Pixler build
caches were not imported.

## Retained Pixler features

- GUI layout, styling, file-management improvements, and a dedicated Test Mode tab.
- Live ZIP/XLZ extraction status across tabs: queued, progress, completion, errors,
  and reconnect handling. Extraction waits for networking and active uploads and
  advances in bounded steps from the main loop.
- SSD1306 128×32 OLED carousel: Wi-Fi/AP, Ethernet/network, sequence playback, and
  uptime/free heap. Extraction temporarily takes display priority. Rotation is
  persisted; `BUTTON_GPIO1`, when defined, flips the display.
- Red, green, blue, white, RGB cycle, chase, locate-pixel, and Count LEDs tests.
  Tests address physical LEDs, bypassing grouping/zigzag while retaining color
  order, intensity correction, and inversion. They leave saved configuration
  unchanged. Inputs cannot overwrite active tests. Relays go off and restore
  their previous levels; servos retain their channel data and are not polled
  during a pixel test.
- JMT Wi-Fi, JMT Ethernet, and JMT Dig-Octa build environments. JMT pin assignments
  are expressed using the base's `OM_OutputPortDefinitions` and
  `SUPPORT_OutputProtocol_*` conventions.
- Upstream FSEQ v2 zstd/zlib conversion on SdFat-backed cards, with conversion
  state shown in the file list and device status. WS2805 uses the upstream
  five-channel RGBCC implementation and keeps the previous protocol ID 17.

Effects inputs, FPP playlist effects, MQTT, and Amazon/Alexa interoperability are
removed, including their web fragments and third-party dependencies. E1.31,
DDP, Art-Net, and FPP inputs retain the base's implementations. Legacy numeric
input IDs remain stable; removed input selections fall back to Disabled.

## Conflict decisions

The upstream main branch is the functional baseline. PixelPusher retains its
OLED support, GUI enhancements, and live extraction status; Alexa, MQTT, and
playlist-effect abilities remain excluded. WS2805 replaces the duplicate
Monster Permanent driver and reuses its protocol ID for existing configurations.

Output form fragments and their serialization follow the newer base's protocol
schema. Existing Pixler configuration files are not guaranteed to be portable;
configure outputs against this firmware's port layout.

The active Pixler JMT Wi-Fi build used `GPIO_Defs_ESP32_JMT_RELAYS.hpp`. That
version supplies five serial pins (27, 25, 22, 17, 21). It takes precedence over
the unused JMT header's duplicated `DEFAULT_RMT_3_GPIO`. The Dig-Octa physical
assignments already match the base, so its base header is unchanged.

Pin sharing remains a hardware constraint: JMT Wi-Fi's OLED uses SDA GPIO32 and
SCL GPIO33, which overlap serial ports 4 and 3 (zero-based). With OLED enabled,
serial output configurations using either pin are disabled at runtime and logged;
remap those outputs to available, correctly wired GPIOs before enabling them.
The OLED uses the second ESP32 I2C controller, independently of the PCA9685's
`Wire` bus. Startup probes SSD1306 addresses 0x3C and 0x3D and logs a missing
display with the configured pin numbers. JMT
Ethernet's legacy relay default GPIO1 overlaps its last serial output. Dig-Octa
I2C clock GPIO13 shares its last pixel output. Configure only one use of a
shared pin or remap it to an available, correctly wired GPIO. The OLED is enabled
for JMT Wi-Fi/Ethernet and disabled for the Dig-Octa build, as in Pixler.

## Build

```powershell
npm ci
npx gulp
pio run -e esp32_jmt -e esp32_jmt_eth -e jmt_esp32_dig_octa
pio run -e esp32_jmt -t buildfs
```

The filesystem-download helper resolves a serial port only for a download.
These commands only build; they do not upload or flash a controller.
Use the actual port when explicitly running an upload target. The generated GUI
files live in `data/www`; install the matching filesystem image with the firmware
when testing a controller. Application binaries are copied to `firmware/esp32`.

## Validation

```powershell
python tests/unzip/run.py
python tests/testmode/run.py
python tests/oled/run.py
npm install --prefix .pio/ui-verification jsdom@26 --no-audit --no-fund
node tests/unzip/ui.cjs
node tests/testmode/count-ui.cjs
node tools/tests/testmode-ui.cjs
node tools/tests/testmode-startup.cjs
```

The extraction suite runs production extraction code against real ZIP/XLZ
fixtures, including corruption and SD faults. The diagnostic suites compile
production manager/pixel/relay methods with hardware substitutes. GUI suites
exercise startup, navigation, progress/reconnects, output selection, live LED
counting, request ordering, and Stop/Resume. The inherited base test tree is also
preserved; its old effect/MQTT/Alexa contracts do not describe PixelPusher.

Physical OLED, SD, Ethernet, LED, and relay behavior still needs validation on the
actual custom boards. No controller has been flashed as part of this port.

Validated: all three custom-board application builds and the shared LittleFS
image build succeeded. Extraction passed 3,880 assertions; the Test Mode native
and all four GUI regression suites passed. Generated images and their SHA-256
checksums are in `firmware/esp32` (`SHA256.json`); the shared web image is
`pixelpusher-littlefs.bin`.
