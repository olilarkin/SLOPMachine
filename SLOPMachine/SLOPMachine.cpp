#include "SLOPMachine.h"
#include "IPlug_include_in_plug_src.h"
#if IPLUG_EDITOR
#include "MachineUI.h"
#endif

SLOPMachine::SLOPMachine(const InstanceInfo& info)
: Plugin(info, MakeConfig(kNumParams, 1))
{
  GetParam(kVoice)->InitEnum("Voice", 0, {"Duck", "Frog", "Robot", "Pig"});
  GetParam(kBend)->InitEnum("Bend", 0, {"Boing", "Dive", "Wiggle", "Rocket"});
  GetParam(kFinish)->InitEnum("Finish", 0, {"Echo", "Bubbles", "Zap", "Glitch"});
  GetParam(kVolume)->InitDouble("Volume", 70., 0., 100., .1, "%");
#if IPLUG_EDITOR
  mMakeGraphicsFunc = [&]() { return MakeGraphics(*this, PLUG_WIDTH, PLUG_HEIGHT, PLUG_FPS); };
  mLayoutFunc = [](IGraphics* g) {
    const auto bounds = g->GetBounds();
    if (g->NControls())
    {
      g->GetBackgroundControl()->SetTargetAndDrawRECTs(bounds);
      g->GetControlWithTag(kMachine)->SetTargetAndDrawRECTs(bounds);
      return;
    }
    g->SetLayoutOnResize(true);
    g->AttachCornerResizer(EUIResizerMode::Size, true);
    g->LoadFont("Lilita", LILITA_FN);
    g->AttachPanelBackground(IColor(255, 88, 213, 203));
    g->AttachControl(new MachineUI(bounds), kMachine);
  };
#endif
}

#if IPLUG_DSP
void SLOPMachine::OnReset()
{
  mQueue.Clear();
  mQueue.Resize(GetBlockSize());
  mSound = {};
  mLast = mFade = 0.;
}

void SLOPMachine::ProcessMidiMsg(const IMidiMsg& msg)
{
  if (msg.StatusMsg() == IMidiMsg::kNoteOn && msg.Velocity())
    mQueue.Add(msg);
}

void SLOPMachine::ProcessBlock(sample**, sample** outputs, int nFrames)
{
  const double dt = 1. / GetSampleRate();
  const double level = GetParam(kVolume)->Value() * .01;
  const int channels = NOutChansConnected();
  for (int i = 0; i < nFrames; ++i)
  {
    while (!mQueue.Empty() && mQueue.Peek().mOffset <= i)
    {
      const auto& msg = mQueue.Peek();
      mFade = mLast;
      mSound.Trigger(GetParam(kVoice)->Int(), GetParam(kBend)->Int(), GetParam(kFinish)->Int(),
                     msg.NoteNumber(), msg.Velocity());
      mQueue.Remove();
    }
    mLast = mSound.Tick(dt) + mFade;
    mFade *= 1. - 1500.*dt;
    if (std::abs(mFade) < 1.e-9) mFade = 0.;
    for (int c = 0; c < channels; ++c)
      outputs[c][i] = mLast * level;
  }
  mQueue.Flush(nFrames);
}
#endif
