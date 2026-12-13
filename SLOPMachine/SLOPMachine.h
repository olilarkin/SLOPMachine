#pragma once
#include "IPlug_include_in_plug_hdr.h"
#if IPLUG_DSP
#include "SlopVoice.h"
#endif

enum EParams { kVoice, kBend, kFinish, kVolume, kNumParams };
enum ECtrlTags { kMachine };
using namespace iplug;
using namespace igraphics;

class SLOPMachine final : public Plugin
{
public:
  SLOPMachine(const InstanceInfo& info);
#if IPLUG_EDITOR
  bool OnHostRequestingSupportedViewConfiguration(int, int) override { return true; }
#endif
#if IPLUG_DSP
  void ProcessBlock(sample**, sample** outputs, int nFrames) override;
  void ProcessMidiMsg(const IMidiMsg& msg) override;
  void OnReset() override;
private:
  IMidiQueue mQueue;
  SlopVoice mSound;
  double mLast = 0., mFade = 0.;
#endif
};
