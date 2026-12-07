#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
// No attenuation below the PCM ceiling. A linked stereo envelope only
// reduces real overloads, with immediate attack and an 80 ms release.
class StereoPeakLimiter {
    float gain_ = 1.0f;
    float release_ = 1.0f / 3528.0f;
    static bool finite(float v) {
        uint32_t bits;
        std::memcpy(&bits, &v, sizeof(bits));
        return (bits & 0x7f800000u) != 0x7f800000u;
    }
public:
    static constexpr float ceiling = 2126008704.0f; // 99% of full scale
    void reset(uint32_t rate) {
        gain_ = 1.0f;
        release_ = 1.0f - std::exp(-1.0f / (0.080f * (rate ? rate : 44100)));
    }
    float gain() const { return gain_; }
    bool process(float &left, float &right) {
        if (!finite(left) || !finite(right)) {
            left = right = 0.0f;
            gain_ = 1.0f;
            return false;
        }
        const float peak = std::fmax(std::fabs(left), std::fabs(right));
        const float target = peak > ceiling ? ceiling / peak : 1.0f;
        if (target < gain_) gain_ = target;
        else gain_ = std::fmin(target, gain_ + (1.0f - gain_) * release_);
        left *= gain_;
        right *= gain_;
        return true;
    }
};
