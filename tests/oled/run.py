"""Compile the production OLED service with hardware substitutes."""
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tests/testmode"))
import run as compiler
from extract_methods import method

compiler.BUILD = ROOT / ".pio/oled-host-tests"
compiler.BUILD.mkdir(parents=True, exist_ok=True)
json_header = next((ROOT / ".pio/libdeps").glob("*/ArduinoJson/src/ArduinoJson.h"))
(compiler.BUILD / "output_guard.inc").write_text(method(
    (ROOT / "src/output/OutputMgr.cpp").read_text(encoding="utf-8-sig"),
    "bool c_OutputMgr::ProcessJsonConfig ("), encoding="utf-8")
for name, paths in {
    "oled": ["src/service/DisplayOLED.cpp", "tests/oled/host.cpp"],
    "output_guard": ["tests/oled/output_guard.cpp"],
}.items():
    source = compiler.BUILD / (name + ".cpp")
    source.write_text(
        '#define SUPPORT_OLED\n#define SUPPORT_UNZIP\n#define ESP_SDA_PIN 32\n#define ESP_SCL_PIN 33\n' +
        "".join('#include "' + (ROOT / path).as_posix() + '"\n' for path in paths),
        encoding="utf-8")
    # Put substitutes before production headers, preserving the actual OLED header.
    command, executable = compiler.compiler_command(source, name, [
        ROOT / "tests/oled/shims", json_header.parent, compiler.BUILD])
    if command[0] == "cmd":
        script = compiler.BUILD / (name + ".cmd")
        text = script.read_text(encoding="utf-8")
        include = subprocess.list2cmdline([f"/I{ROOT / 'include'}"])
        text = text.replace(include + " ", "")
        text = text.replace(" /Fe:", " " + include + " /Fe:")
        script.write_text(text, encoding="utf-8")
    else:
        flag = f"/I{ROOT / 'include'}" if command[0] == "cl" else f"-I{ROOT / 'include'}"
        command.remove(flag)
        command.append(flag)
    subprocess.run(command, cwd=ROOT, check=True)
    subprocess.run([str(executable)], cwd=ROOT, check=True)
