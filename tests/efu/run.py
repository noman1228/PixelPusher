"""Compile the real EFU parser against a bounded host Update stub."""
from pathlib import Path
import sys
import subprocess

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tests/testmode'))
from extract_methods import method
import run as host

host.BUILD = ROOT / '.pio/efu-host-tests'
host.BUILD.mkdir(parents=True, exist_ok=True)
source = (ROOT / 'src/EFUpdate.cpp').read_text()
methods = ''.join(method(source, sig) for sig in (
    'void EFUpdate::begin()', 'bool EFUpdate::process(', 'bool EFUpdate::hasError()'))
fixture = r'''
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iostream>
struct String : std::string { using std::string::string; String(size_t n) : std::string(std::to_string(n)) {} };
#define F(x) x
#define __attribute__(x)
#pragma pack(push, 1)
#include "EFUpdate.h"
#pragma pack(pop)
uint16_t ntohs(uint16_t x) { return (x >> 8) | (x << 8); }
uint32_t ntohl(uint32_t x) { return (uint32_t(ntohs(uint16_t(x))) << 16) | ntohs(uint16_t(x >> 16)); }
constexpr int U_FLASH = 0, U_SPIFFS = 1;
struct { uint32_t getFreeSketchSpace() { return 2000000; } } ESP;
struct { void println(std::string) {} } LOG_PORT;
void logcon(const char*) {}
void FeedWDT() {}
struct Updater {
    const uint8_t* limit;
    std::vector<std::vector<uint8_t>> images;
    template<class T> void onProgress(T) {}
    bool begin(uint32_t, int) { images.emplace_back(); return true; }
    int getError() { return 0; }
    void write(uint8_t* p, uint32_t n) {
        if (p + n > limit) throw std::runtime_error("read beyond upload chunk");
        images.back().insert(images.back().end(), p, p+n);
    }
    void end(bool) {}
} Update;
void EFUpdate::ConvertErrorToString() {}
'''
main = r'''
int main() {
    std::vector<uint8_t> data = {'E','F','U',0,0,1};
    std::vector<std::vector<uint8_t>> expected;
    for (int type=1; type<=2; ++type) {
        int size = type == 1 ? 40 : 25;
        data.insert(data.end(), {0, uint8_t(type), 0,0,0,uint8_t(size)});
        expected.emplace_back(size, uint8_t(0xa0 + type));
        data.insert(data.end(), expected.back().begin(), expected.back().end());
    }
    for (size_t chunk=1; chunk<=data.size(); ++chunk) {
        EFUpdate parser;
        Update.images.clear();
        parser.begin();
        for (size_t offset=0; offset<data.size(); offset+=chunk) {
            size_t count=std::min(chunk,data.size()-offset);
            Update.limit=data.data()+offset+count;
            parser.process(data.data()+offset,uint32_t(count));
            if (parser.hasError()) throw std::runtime_error("parser rejected valid EFU");
        }
        if (Update.images != expected) throw std::runtime_error("image payload mismatch");
    }
    std::cout << "Passed all 83 upload chunk sizes\n";
}
'''
cpp = host.BUILD / 'efu.cpp'
cpp.write_text(fixture + methods + main)
command, executable = host.compiler_command(cpp, 'efu')
subprocess.run(command, check=True)
subprocess.run([str(executable)], check=True)
