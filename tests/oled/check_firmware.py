"""Check that the linked U8g2 second-I2C callback is enabled, not a no-op."""
from pathlib import Path
import os
import subprocess

ROOT = Path(__file__).resolve().parents[2]
suffix = ".exe" if os.name == "nt" else ""
nm = ROOT / ".pio/packages/toolchain-xtensa-esp32/bin" / ("xtensa-esp32-elf-nm" + suffix)
for environment in ("esp32_jmt", "esp32_jmt_eth"):
    elf = ROOT / ".pio/build" / environment / "firmware.elf"
    symbols = subprocess.check_output([str(nm), "-S", str(elf)], text=True)
    callback = next(line.split() for line in symbols.splitlines()
                    if line.endswith(" u8x8_byte_arduino_2nd_hw_i2c"))
    size = int(callback[1], 16)
    # The disabled callback in the pinned ESP32 toolchain is seven bytes:
    # it returns success without touching the I2C peripheral.
    if size <= 8:
        raise RuntimeError(f"{environment}: U8g2 second-I2C callback is disabled ({size} bytes)")
    print(f"PASS: {environment} links an enabled second-I2C callback ({size} bytes)")
