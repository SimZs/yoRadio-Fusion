# EQ / PCM regression tests

Run `sh tests/audio/run.sh` with a C++20 host compiler supporting UBSan.

The tests cover signed PCM boundaries, NaN/Inf handling under `-Ofast`, unity below the limiter ceiling, a real 2x boost below clipping, stereo-linked peak limiting and release/recovery at 8, 44.1, 48 and 192 kHz.

The audio changes were built with Arduino ESP32 3.3.7 and tested in a combined firmware on a Guition JC4827W543C with an external PCM5102. The listener reported a clear improvement in sound quality. This is a listening result, not a measured distortion or frequency-response claim; other boards and long-duration behavior still need testing.
