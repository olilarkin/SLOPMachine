#pragma once
#include "IControls.h"
#include <chrono>
#include <random>

namespace slop {
constexpr int ink = 0x281831, gold = 0xffd544, pink = 0xff4678, cream = 0xfff8dd,
              white = 0xffffff, mint = 0x60efca, plum = 0x50274f, red = 0xff3547;
inline IColor color(int code) { return IColor::FromColorCode(code); }

struct Art
{
  IGraphics& g;
  void box(int c, float x, float y, float w, float h, float r, float edge = 0)
  {
    IRECT b(x,y,x+w,y+h);
    g.FillRoundRect(color(c), b, r);
    if (edge) g.DrawRoundRect(color(ink), b, r, nullptr, edge);
  }
  void oval(int c, float x, float y, float w, float h, float edge = 0)
  {
    g.FillEllipse(color(c),x,y,w,h);
    if (edge) g.DrawEllipse(color(ink),x,y,w,h,0,nullptr,edge);
  }
  void line(int c, float x, float y, float a, float b, float w)
  {
    g.DrawLine(color(c),x,y,a,b,nullptr,w);
    oval(c,x,y,w/2,w/2);
    oval(c,a,b,w/2,w/2);
  }
  void poly(int c, std::initializer_list<std::pair<float,float>> pts, float edge = 0)
  {
    for (int pass=0; pass <= (edge > 0); ++pass)
    {
      g.PathClear();
      g.PathMoveTo(pts.begin()->first,pts.begin()->second);
      for (auto p : pts) g.PathLineTo(p.first,p.second);
      g.PathClose();
      if (pass) g.PathStroke(color(ink),edge);
      else g.PathFill(color(c));
    }
  }
  void star(float x, float y, float r, int c, float edge = 0)
  {
    float a = r*.27f;
    poly(c,{{x,y-r},{x+a,y-a},{x+r*.8f,y},{x+a,y+a},{x,y+r},{x-a,y+a},{x-r*.8f,y},{x-a,y-a}},edge);
  }
  void label(const char* s, float x, float y, float size, int c, float angle=0)
  {
    g.DrawText(IText(size,color(c),"Lilita",EAlign::Center,EVAlign::Middle,angle),s,IRECT(x-180,y-55,x+180,y+55));
  }
  void logo(const char* s, float x, float y, float size, int c, float angle)
  {
    for (int i=0;i<16;++i)
    {
      float a = i*.392699f;
      label(s,x+6*cosf(a),y+4+9*sinf(a),size,ink,angle);
    }
    label(s,x,y+5,size,0xef663c,angle);
    label(s,x,y,size,c,angle);
  }
  void eyes(float y, float d)
  {
    for (int i : {-1,1})
    {
      float x=i*d;
      oval(white,x,y,15,20,4);
      oval(ink,x+3,y+3,7,11);
      oval(white,x+5,y-2,2.6,3);
    }
  }
  void icon(int id)
  {
    oval(0xead6be,0,55,49,7);
    switch (id)
    {
      case 0:
        oval(gold,-12,-46,10,19,4);
        oval(gold,5,-45,10,16,4);
        oval(gold,0,0,54,51,5);
        eyes(-12,16);
        oval(0xff9a47,-36,12,10,6);
        oval(0xff9a47,36,12,10,6);
        oval(0xff853a,5,32,25,15,4);
        oval(0xffac37,6,21,34,11,4);
        oval(ink,0,18,2,2);
        oval(ink,12,18,2,2);
        break;
      case 1:
        oval(0x86df48,0,10,60,40,5);
        for (int j : {-1,1}) oval(0x86df48,j*26,-23,25,29,5);
        eyes(-23,26);
        oval(ink,0,19,32,17);
        oval(pink,10,26,15,8);
        break;
      case 2:
        line(ink,0,-36,0,-56,6);
        oval(pink,0,-56,10,10,4);
        box(gold,-61,-15,122,33,8,4);
        box(0x93baff,-50,-39,100,86,17,5);
        box(ink,-40,-25,80,40,10);
        for (int j : {-1,1}) oval(mint,j*19,-6,7,13);
        box(white,-22,23,44,14,4,3);
        for (int j=-1;j<2;j++) line(ink,j*11,23,j*11,37,3);
        break;
      case 3:
        for (int j : {-1,1}) oval(pink,41*j,-34,18,22,5);
        oval(0xff94b9,0,1,55,51,5);
        eyes(-13,19);
        oval(pink,0,22,32,21,4);
        for (int j : {-1,1}) oval(ink,j*12,22,6,10);
        break;
      case 4:
        for (int j=0;j<4;j++)
        {
          float y=40-j*21;
          g.DrawEllipse(color(ink),0,y,42,15,-14,nullptr,14);
          g.DrawEllipse(color(0x9871ff),0,y,42,15,-14,nullptr,6);
        }
        oval(0xb39aff,0,-34,44,17,5);
        eyes(-37,15);
        for (int j : {-1,1}) line(ink,j*50,-38,j*59,-47,5);
        break;
      case 5:
      case 7:
        g.PathTransformSave();
        g.PathTransformRotate(id==5 ? 151 : 29);
        poly(pink,{{-39,39},{-25,-5},{25,-5},{39,39},{0,24}},5);
        oval(gold,0,42,11,22,4);
        oval(id==5 ? mint : red,0,-10,26,50,5);
        oval(cream,0,-15,17,17,4);
        oval(ink,3,-13,8,10);
        oval(white,6,-17,3,3);
        g.PathTransformRestore();
        break;
      case 6:
        for (int j=0;j<2;j++)
          for (int i=-48;i<48;i+=2)
            line(j?pink:ink,i,25*sinf(i*.09f),i+2,25*sinf((i+2)*.09f),j?24:34);
        eyes(-24,15);
        break;
      case 8:
        oval(0x88e9ff,0,-6,49,50,5);
        box(0x88e9ff,-49,-7,98,53,14,5);
        box(0x88e9ff,-46,-22,92,55,14);
        for (int j=-1;j<=1;j++) oval(0x88e9ff,j*32,39,16,15,4);
        box(0x88e9ff,-46,18,92,22,6);
        eyes(-14,17);
        oval(ink,1,20,10,14);
        for(int j : {-1,1}) oval(pink,j*31,12,10,5);
        break;
      case 9:
        for (int j : {-1,1})
        {
          oval(mint,j*40,-35,16,16,4);
          oval(white,j*40-4,-40,5,5);
        }
        oval(0x6adbff,0,10,43,43,5);
        eyes(4,16);
        oval(ink,0,33,7,6);
        break;
      case 10:
        poly(gold,{{4,-58},{45,-58},{12,-9},{47,-9},{-29,60},{-8,10},{-43,10}},6);
        eyes(-12,15);
        break;
      case 11:
        for (int i=0;i<6;i++) box(i%2?pink:mint,-47+(i%2)*12,-48+i*17,86,17,3,4);
        eyes(-12,19);
        line(ink,-12,23,17,18,6);
        break;
    }
  }
};
}

class MachineUI final : public IControl
{
public:
  MachineUI(const IRECT& bounds) : IControl(bounds,{kVoice,kBend,kFinish,kVolume})
  {
    mDblAsSingleClick = true;
  }

  void Draw(IGraphics& g) override
  {
    using namespace slop;
    Art a{g};
    g.PathTransformSave();
    g.PathTransformTranslate(mRECT.MW(),mRECT.MH());
    g.PathTransformScale(Scale());
    g.PathTransformTranslate(-450,-370);
    for (int i=0;i<24;i++)
    {
      float t=i*.2617994f;
      a.poly(0x71e1cf,{{410,360},{410+4000*cosf(t),360+4000*sinf(t)},
                         {410+4000*cosf(t+.13f),360+4000*sinf(t+.13f)}});
    }
    a.star(48,85,32,cream,3);
    a.star(86,28,12,white);
    a.star(777,64,26,gold,4);
    a.star(829,108,14,white);
    a.star(819,604,28,cream,4);
    a.star(865,563,12,white);
    a.oval(0x329e9e,418,695,383,27);
    for (int x : {120,600}) a.box(ink,x,654,102,50,16);

    // Pivot and chrome handle behind the cabinet.
    float pull = mSpin ? std::sin(std::min(1.f,mProgress*1.6f)*3.141593f) : 0;
    float ball = 222+272*pull;
    a.box(plum,730,364,91,97,18,7);
    a.oval(ink,816,412,32,50);
    a.line(ink,814,412,835,ball,31);
    a.line(0x9ca2bc,814,412,835,ball,19);
    a.line(white,811,412,832,ball,6);
    a.oval(red,835,ball,48,48,7);
    a.oval(0xff6562,830,ball-8,37,34);
    a.oval(white,817,ball-19,12,9);
    a.oval(white,835,ball-28,4,4);
    if (!mSpin)
    {
      a.box(ink,789,283,94,38,14);
      a.label("PULL",836,301,30,gold);
      a.poly(gold,{{830,324},{847,324},{847,342},{859,342},{839,365},{817,342},{830,342}},4);
    }

    a.box(ink,55,119,714,572,48);
    a.box(0xb72d61,53,97,710,580,46,7);
    a.box(pink,53,87,705,568,46,7);
    a.box(0xff94a0,61,97,688,544,38);
    a.box(pink,66,108,680,538,32);
    a.box(ink,80,54,655,147,44);
    a.box(0xf38930,78,43,655,147,44,7);
    a.box(gold,79,36,653,143,43,7);
    a.box(plum,107,62,597,92,24,5);
    for (int i=0;i<17;i++)
      for (int y : {49,166})
      {
        float x=123+i*35.4f;
        a.oval(mSpin && (i+int(16*mProgress))%2 ? 0xff8940 : cream,x,y,8,8,2.5);
        a.oval(white,x-2,y-2,3,3);
      }
    for (int x : {93,718})
      for (int y : {80,108,136}) a.oval(cream,x,y,8,8,2.5);
    a.logo("SLOP",236,101,103,gold,-5);
    a.logo("MACHINE",518,105,82,cream,2);

    a.box(0xb02558,83,217,645,283,29,6);
    a.box(ink,83,211,645,280,29);
    const char* names[] = {"VOICE","BEND","FINISH"};
    const int accents[] = {gold,0xcca6ff,mint};
    for (int i=0;i<3;i++)
    {
      float x=201+i*205;
      a.label(names[i],x,235,26,accents[i]);
      a.box(0xe4c6ac,x-96,256,192,218,14);
      a.box(0xffedcf,x-96,266,192,202,12);
      a.box(cream,x-96,278,192,179,8);
      int value = int(GetValue(i)*3+.5);
      float t=mSpin && !mHold[i] ? std::min(1.f,mProgress/(.64f+i*.18f)) : 1;
      float turns=(1-t)*(1-t)*9;
      int offset=int(turns+.5f);
      value=(value+offset)%4;
      g.PathTransformSave();
      g.PathTransformTranslate(x,348+(offset-turns)*90);
      g.PathTransformScale(1-std::abs(offset-turns)*.8f);
      a.icon(i*4+value);
      g.PathTransformRestore();
      a.label(GetDelegate()->GetParam(i)->GetDisplayTextAtIdx(value),x,437,34,ink);
      a.star(x-73,303,10,accents[i],2);
      a.star(x+72,383,8,accents[i],2);
      float y=mHold[i]?517:510;
      a.box(ink,x-78,515,156,52,15,4);
      a.box(mHold[i]?mint:0xffae33,x-78,y,156,46,14,5);
      a.box(mHold[i]?mint:gold,x-75,y+2,150,34,10);
      a.line(cream,x-59,y+6,x+55,y+6,3);
      a.label(mHold[i]?"HELD":"HOLD",x+13,y+22,27,ink);
      float lock=x-42;
      g.DrawEllipse(color(ink),lock+(mHold[i]?0:5),y+18,6,8,0,nullptr,3);
      a.box(ink,lock-10,y+18,20,15,3);
      a.oval(cream,lock,y+25,2,3);
    }
    for (int x : {66,745})
      for (int y : {204,624})
      {
        a.oval(0xffb0ac,x,y,8,8,3);
        a.line(ink,x-3,y+3,x+3,y-3,2);
      }
    a.box(ink,119,588,220,53,22);
    float y=mReplay?594:585;
    a.box(mReplay?white:mint,119,y,220,46,22,5);
    a.poly(ink,{{162,y+11},{162,y+35},{181,y+23}});
    a.label("REPLAY",247,y+22,30,ink);
    a.box(ink,368,584,325,51,24);
    a.label("VOL",415,609,24,cream);
    a.line(plum,462,609,662,609,12);
    float v=462+200*GetValue(kVolume);
    a.line(mint,462,609,v,609,11);
    a.oval(gold,v,609,16,16,4);
    a.oval(cream,v-4,604,5,4);
    g.PathTransformRestore();
  }

  void OnMouseDown(float x,float y,const IMouseMod&) override
  {
    x=(x-mRECT.MW())/Scale()+450;
    y=(y-mRECT.MH())/Scale()+370;
    mDragging = y>578 && y<643 && x>445 && x<686;
    if (mDragging) return SetVolume(x);
    if (mSpin) return;
    if (x>775 && y>160 && y<470)
    {
      // Pack the unlocked reels as base-four digits and skip the current roll.
      int current = 0, count = 1;
      for (int i=0;i<3;i++)
      {
        if (mHold[i]) continue;
        current += count * int(GetValue(i)*3+.5);
        count *= 4;
      }
      if (count > 1)
      {
        int roll = std::uniform_int_distribution<int>(0,count-2)(mRandom);
        if (roll >= current) ++roll;
        for (int i=0;i<3;i++)
        {
          if (mHold[i]) continue;
          SetValueFromUserInput((roll%4)/3.,i);
          roll /= 4;
        }
      }
      Play(true);
    }
    else if (x>115 && x<344 && y>580 && y<645) Play(false);
    else for (int i=0;i<3;i++)
    {
      float d=std::abs(x-(201+i*205));
      if (d<80 && y>505 && y<570)
      {
        mHold[i]=!mHold[i];
        SetDirty(false);
      }
      if (d<96 && y>256 && y<474)
      {
        SetValueFromUserInput(((int(GetValue(i)*3+.5)+1)%4)/3.,i);
        Play(false);
      }
    }
  }

  void OnMouseDrag(float x,float,float,float,const IMouseMod&) override
  {
    if (mDragging) SetVolume((x-mRECT.MW())/Scale()+450);
  }

private:
  float Scale() const { return std::min(mRECT.W()/900.f,mRECT.H()/740.f); }
  void SetVolume(float x) { SetValueFromUserInput(std::clamp((x-462)/200.f,0.f,1.f),kVolume); }
  void Play(bool spin)
  {
    IMidiMsg msg;
    msg.MakeNoteOnMsg(60,112,0);
    GetDelegate()->SendMidiMsgFromUI(msg);
    mSpin=spin;
    mReplay=!spin;
    mProgress=0;
    SetAnimation([this](IControl*) {
      mProgress=GetAnimationProgress();
      if (mProgress>=1)
      {
        mSpin=mReplay=false;
        OnEndAnimation();
      }
    },spin?540:140);
    SetDirty(false);
  }

  std::minstd_rand mRandom{static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count())};
  bool mHold[3]{}, mSpin=false, mReplay=false, mDragging=false;
  float mProgress=0;
};
