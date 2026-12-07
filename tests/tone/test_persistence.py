#!/usr/bin/env python3
"""Compile the actual tone persistence methods against a small EEPROM/clock mock."""
from pathlib import Path
import os, subprocess, tempfile
root = Path(__file__).resolve().parents[2]
source = (root / "yoRadio/src/core/config.cpp").read_text()
start = source.index("static std::atomic<uint32_t> toneSaveAt")
end = source.index("void Config::setSmartStart", start)
fixture = r"""
#include <atomic>
#include <cstdint>
#include <cassert>
#include <cstdio>
uint32_t nowMs = 0;
uint32_t millis() { return nowMs; }
template<class T> int constrain(T v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
constexpr int EEPROM_START = 500, EQUALIZER = 1;
struct Store { int8_t bass=0, middle=0, trebble=0; };
struct Player { Store last; void setTone(int8_t b,int8_t m,int8_t t) {last={b,m,t};} } player;
struct NetServer { void requestOnChange(int,int) {} } netserver;
struct Config {
 Store store, persisted; int commits=0;
 void eepromWrite(int, const Store &s) { persisted=s; ++commits; }
 void setTone(int8_t,int8_t,int8_t);
} config;
"""
tests = r"""
int main() {
 config.setTone(3,0,0);
 assert(config.store.bass==3 && player.last.bass==3 && config.commits==0);
 nowMs=749; flushPendingToneSettings(); assert(config.commits==0);
 nowMs=750; flushPendingToneSettings(); assert(config.commits==1 && config.persisted.bass==3);
 nowMs=1000; config.setTone(3,2,0);
 nowMs=1750; flushPendingToneSettings(); assert(config.commits==2 && config.persisted.middle==2);
 for(int b=1;b<=7;++b) {nowMs=2000+(b-1)*50; config.setTone(b,2,0); flushPendingToneSettings();}
 assert(config.commits==2);
 nowMs=3049; flushPendingToneSettings(); assert(config.commits==2);
 nowMs=3050; flushPendingToneSettings(); assert(config.commits==3 && config.persisted.bass==7);
 nowMs=3500; config.setTone(7,2,0);
 nowMs=5000; flushPendingToneSettings(); assert(config.commits==3);
 nowMs=6000; config.setTone(-99,99,-13);
 nowMs=6750; flushPendingToneSettings();
 assert(config.commits==4 && config.persisted.bass==-12 && config.persisted.middle==12 && config.persisted.trebble==-12);
 nowMs=UINT32_MAX-100; config.setTone(1,0,0);
 nowMs=648; flushPendingToneSettings(); assert(config.commits==4);
 nowMs=649; flushPendingToneSettings(); assert(config.commits==5 && config.persisted.bass==1);
 std::puts("Tone persistence: bass/mid-only, debounce, coalescing, unchanged values, clamp and millis wrap passed");
}
"""
with tempfile.TemporaryDirectory(prefix="yoradio-tone-test-") as temp:
    cpp=Path(temp)/"test.cpp"; exe=Path(temp)/"test"
    cpp.write_text(fixture + source[start:end] + tests)
    subprocess.run([os.environ.get("CXX","c++"),"-std=c++20","-O2",str(cpp),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
