
#include <TargetConditionals.h>
#if TARGET_OS_IOS == 1 || TARGET_OS_VISION == 1
#import <UIKit/UIKit.h>
#else
#import <Cocoa/Cocoa.h>
#endif

#define IPLUG_AUVIEWCONTROLLER IPlugAUViewController_vSLOPMachine
#define IPLUG_AUAUDIOUNIT IPlugAUAudioUnit_vSLOPMachine
#import <SLOPMachineAU/IPlugAUViewController.h>
#import <SLOPMachineAU/IPlugAUAudioUnit.h>

//! Project version number for SLOPMachineAU.
FOUNDATION_EXPORT double SLOPMachineAUVersionNumber;

//! Project version string for SLOPMachineAU.
FOUNDATION_EXPORT const unsigned char SLOPMachineAUVersionString[];

@class IPlugAUViewController_vSLOPMachine;
