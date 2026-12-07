#pragma once
#include <cstdint>
#include <cstring>
#include <limits>
// Bitwise finite check remains valid with the audio library's -Ofast.
inline int32_t pcm_saturate(float sample) {
    uint32_t bits;
    std::memcpy(&bits, &sample, sizeof(bits));
    if ((bits & 0x7f800000u) == 0x7f800000u) return 0;
    // INT32_MAX rounds up to 2^31 as a float: compare before conversion.
    if (sample >= 2147483648.0f) return std::numeric_limits<int32_t>::max();
    if (sample <= -2147483648.0f) return std::numeric_limits<int32_t>::min();
    return static_cast<int32_t>(sample);
}
