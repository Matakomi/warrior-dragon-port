// This is the header file for the DPLAY/Commands sub-unit (COMMANDS.H)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// Included H files


#include "midpfx.h"         // Prefix command routines



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА



// Information about the current command being processed

uint8 CMDType;           // Current command type
uint8 CMDPrefix;         // Current prefix info
                        // +1 = All Notes prefix
                        // +2 = Last Note prefix
uint8 CMDMIDIPrefix;     // Default channel (255=use normal one)
uint8 CMDDataSize;
union {
        uint32 dword;
        uint8 byte[4];
        uint16 word[2];
        } CMDData;
uint8 CMDNoteToAffect;
uint32 CMDRowsToLast;
uint16 CMDTicksToLast;

#if ENDIAN == LITTLE

    uint32 DataSizeMaskTable[] = {
            0x00000000, 0x000000FF, 0x0000FFFF, 0x00FFFFFF, 0xFFFFFFFF
            };

#else

    uint32 DataSizeMaskTable[] = {
            0x00000000, 0xFF000000, 0xFFFF0000, 0xFFFFFF00, 0xFFFFFFFF
            };

#endif


uint32 FixHZ;


uint8 DemandLoopAction;      // Boolean value


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


