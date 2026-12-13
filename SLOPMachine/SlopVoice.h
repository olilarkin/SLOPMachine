#pragma once
#include <cmath>
#include <algorithm>

// Four timbres, four pitch gestures and four punchlines. All timing is in seconds.
class SlopVoice
{
public:
  void Trigger(int voice, int bend, int finish, int note, int velocity)
  {
    mVoice = voice;
    mBend = bend;
    mFinish = finish;
    mPitch = std::exp2((std::clamp(note, 36, 76) - 60) / 12.);
    mLevel = velocity / 127.;
    mTime = mPhase = 0.;
  }

  double Tick(double dt)
  {
    if (mTime >= 1.4) return 0.;
    const double t = mTime;
    mTime += dt;
    double u = t, amp = mLevel, shift = 1.;
    if (t >= .56)
    {
      u -= .56;
      switch (mFinish)
      {
        case 0: // Two tiny answering voices
          amp *= u < .42 ? .52 : .26;
          shift = u < .42 ? 1.25 : 1.5;
          u = std::fmod(u, .42) * (.56 / .42);
          break;
        case 1: // Rising bubbles
          if (u >= .45) return 0.;
          return amp * (.36 * Envelope(std::fmod(u, .15), .15)) *
            Osc(dt, (230 + 95 * int(u / .15)) * mPitch * (1 + 8 * std::fmod(u, .15)));
        case 2:
          if (u >= .36) return 0.;
          return amp * .31 * Envelope(u, .36) * Osc(dt, mPitch * (70 + 1100 * std::exp(-13*u)), 1.8);
        case 3: // Stuck record
          if (u >= .48) return 0.;
          shift = 1.4 - .2 * int(u / .08);
          amp *= .8 - u;
          u = std::fmod(u, .08) * 7;
          break;
      }
    }

    const double x = u / .56;
    double pitch = mPitch * shift;
    switch (mBend)
    {
      case 0: pitch *= 1 + .85 * std::exp(-3*x) * std::cos(24*x); break;
      case 1: pitch *= 2.2 * std::exp(-2*x); break;
      case 2: pitch *= 1 + .36 * std::sin(29*x); break;
      case 3: pitch *= .57 + 2.4*x*x; break;
    }
    const double mouth = std::sin(10*x);
    double sound = 0.;
    switch (mVoice)
    {
      case 0: // Two nasal quacks with a gap between syllables
      {
        double beak = std::min(1., std::abs(x-.39)*17.);
        sound = Osc(dt, 263*pitch, 2.2 + .9*mouth, 2.) * beak;
        break;
      }
      case 1: // Low fluttering croak
        sound = Osc(dt, 98*pitch, 2.6 + mouth, 3.) * (.58 + .42*std::sin(83*x));
        break;
      case 2: // Quantised pitch and metallic sidebands
        sound = Osc(dt, 24*std::max(2.,std::round(8*pitch)), 1.65, 2.41) * (.7 + .3*std::cos(42*x));
        break;
      case 3: // A grunt that breaks into a squeal
      {
        double squeal = 1. + 1.8*std::exp(-80*(x-.66)*(x-.66));
        sound = Osc(dt, 154*pitch*squeal*(1 + .11*std::sin(110*x)), 2 + mouth, 1.);
        break;
      }
    }
    return .39 * amp * Envelope(u, .56) * sound;
  }

private:
  static double Envelope(double t, double length)
  {
    return std::clamp(std::min(t/.006, (length-t)/(.34*length)), 0., 1.);
  }

  double Osc(double dt, double hz, double depth = 0., double ratio = 1.)
  {
    mPhase += 6.28318530718 * dt * hz;
    return std::sin(mPhase + depth * std::sin(ratio*mPhase));
  }

  int mVoice = 0, mBend = 0, mFinish = 0;
  double mTime = 2., mPhase = 0., mPitch = 1., mLevel = 0.;
};
