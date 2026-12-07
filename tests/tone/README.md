# Tone persistence regression test

Run `python3 tests/tone/test_persistence.py` with a C++20 host compiler. The test compiles the actual tone setter and deferred flush methods against mocked clock, player and EEPROM dependencies. It covers bass/mid-only edits with unchanged treble, the 750 ms delay, slider-event coalescing, unchanged values, gain bounds and `millis()` wrap.
