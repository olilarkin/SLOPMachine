// c++ -std=c++17 -O2 Tests/SlopVoice.cpp -o build/check-slop && build/check-slop
#include "../SLOPMachine/SlopVoice.h"
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <set>

int main(int argc, char**)
{
  for (int rate : {24000, 44100, 48000, 96000})
  {
    std::set<uint64_t> fingerprints;
    SlopVoice synth;
    double dt = 1. / rate;
    assert(synth.Tick(dt) == 0.);
    for (int id=0; id<64; ++id)
    {
      uint64_t hash = 1;
      double energy = 0., tail = 0.;
      synth.Trigger(id/16, id/4%4, id%4, 60, 112);
      for (int i=0; i<rate*3/2; ++i)
      {
        double s = synth.Tick(dt);
        assert(std::isfinite(s) && std::abs(s) <= .4);
        energy += s*s;
        if (i > rate*.6) tail += s*s;
        int16_t pcm = static_cast<int16_t>(s * .7 * 32767);
        hash = hash*31 + pcm;
        // Optional mono 24 kHz signed 16-bit audition stream.
        if (argc>1 && rate==24000 && id%21==0)
          std::fwrite(&pcm, sizeof(pcm), 1, stdout);
      }
      assert(energy > rate*.003 && tail > rate*.0001);
      assert(synth.Tick(dt) == 0.);
      assert(fingerprints.insert(hash).second);
    }
    std::fprintf(stderr,"%d Hz: %zu distinct sounds passed\n",rate,fingerprints.size());
  }
}
