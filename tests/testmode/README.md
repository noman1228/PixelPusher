# PixelPusher Test Mode checks

Run `python tests/testmode/run.py` after a PlatformIO build has installed ArduinoJson.
The runner uses a C++17 compiler (including Visual Studio Build Tools on Windows).

The production pattern code and current pixel/manager/relay methods are compiled
with hardware substitutes. Checks cover RGB/RGBW physical addressing, grouping and
zigzag bypass, color correction, inversion, output selection, LED bounds, stable
Count markers, RGB timing, repeated Apply, normal-input exclusion, Stop/Resume,
upload/extraction/reboot busy states, preserved non-pixel storage, and relay
PWM/digital off-state restoration. Shared output-buffer checks cover valid reads
and writes, end boundaries, integer overflow, zero-length operations, and null
buffers.

GUI checks:

```powershell
npm install --prefix .pio/ui-verification jsdom@26 --no-audit --no-fund
node tests/testmode/count-ui.cjs
node tools/tests/testmode-ui.cjs
node tools/tests/testmode-startup.cjs
```

These check output selection, sliders, endpoint bounds, drafts, serialized
Start/Apply/Stop requests, reconnects, and startup/navigation across tabs.
Physical board validation is still required.
