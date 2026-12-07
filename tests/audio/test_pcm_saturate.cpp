#include "../../yoRadio/src/audioI2S/pcm_saturate.h"
#include <cassert>
#include <cstdio>
int main() {
 assert(pcm_saturate(0.0f)==0);
 assert(pcm_saturate(123456.0f)==123456);
 assert(pcm_saturate(-123456.0f)==-123456);
 assert(pcm_saturate(2147483520.0f)==2147483520);
 assert(pcm_saturate(2147483648.0f)==INT32_MAX);
 assert(pcm_saturate(4.0e9f)==INT32_MAX);
 assert(pcm_saturate(-2147483648.0f)==INT32_MIN);
 assert(pcm_saturate(-4.0e9f)==INT32_MIN);
 assert(pcm_saturate(std::numeric_limits<float>::quiet_NaN())==0);
 assert(pcm_saturate(std::numeric_limits<float>::infinity())==0);
 assert(pcm_saturate(-std::numeric_limits<float>::infinity())==0);
 puts("11 PCM conversion cases passed");
}
