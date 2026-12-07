#include <initializer_list>
#include "../../yoRadio/src/audioI2S/stereo_peak_limiter.h"
#include "../../yoRadio/src/audioI2S/pcm_saturate.h"
#include <cassert>
#include <limits>
#include <cstdio>
int main() {
 for (uint32_t rate: {8000u, 44100u, 48000u, 192000u}) {
  StereoPeakLimiter lim;lim.reset(rate);
  float l=100000000.0f,r=-50000000.0f;
  assert(lim.process(l,r));assert(l==100000000.0f&&r==-50000000.0f);assert(lim.gain()==1.0f);
  // 6 dB / 2x boost at an ordinary listening level must remain a boost.
  l=200000000.0f;r=-100000000.0f;assert(lim.process(l,r));
  assert(l==200000000.0f&&r==-100000000.0f);assert(lim.gain()==1.0f);
  l=StereoPeakLimiter::ceiling*2;r=l/4;assert(lim.process(l,r));
  assert(l<=StereoPeakLimiter::ceiling+256.0f);assert(std::fabs(r/l-.25f)<1e-6f);
  assert(lim.gain()==.5f);
  assert(pcm_saturate(l)>0);assert(pcm_saturate(-l)<0);
  for(uint32_t n=0;n<rate;++n) {l=r=1000;assert(lim.process(l,r));}
  assert(lim.gain()>.999f);
  lim.reset(rate);l=std::numeric_limits<float>::quiet_NaN();r=2;
  assert(!lim.process(l,r));assert(l==0&&r==0);
  l=std::numeric_limits<float>::infinity();r=2;
  assert(!lim.process(l,r));assert(l==0&&r==0);
  l=200;r=100;assert(lim.process(l,r));assert(l==200&&r==100);
 }
 std::puts("Limiter: unity below ceiling, real boost, linked overload, recovery and invalid-input tests passed at 4 sample rates");
}
