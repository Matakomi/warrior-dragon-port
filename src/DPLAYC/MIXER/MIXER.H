// This is the header file for the DPLAY/Mixer unit (MIXER.H)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// Included H files


#include "low.h"



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА



typedef struct {
    sint32 Left;
    sint32 Right;
    } MChanWavePhysics;

MChanWavePhysics MChanDisplacement[256];
MChanWavePhysics MChanVelocity[256];
MChanWavePhysics MChanAcceleration[256];
MChanWavePhysics MChanCurrentVolume[256];
MChanWavePhysics MChanDestVolume[256];
MChanWavePhysics MChanDeltaVolume[256];
MChanWavePhysics MChanLastOutput[256];

uint8 MChanDataReady[256];           // type of wave physics data
                                    // that is already prepared

uint8 MixDataReady;                  // version for mixer to manipulate

uint32 MixCounter;

uint32 MixStepInteger;
uint16 MixStepFractional;

uint32 MixDVA[6];

MChanWavePhysics MixLastOutput;

// The following are variables to set before calling mixchannel.

sint32 MixLeftVolume;
sint32 MixRightVolume;
uint64 * mixchannel_Output;             // Location to output
uint8 mixchannel_Flags;                 // Flags for output buffer
                                        // bit 0: 0 = was not touched this turn
                                        //        1 = was touched this turn

uint32 MixPreVolume;                    // to be used by panning/vol modifiers


