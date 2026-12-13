// This is the header file for EFFECTS.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CONSTANTS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define KnownEffects 3              // there are 3 known effects in this ver.



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

#pragma pack (push)
#pragma pack (1)


typedef struct {
        uint16 TM;      // Type of module
        uint8 AA;       // Amount of attributes
        uint8 F;        // Flags
                        //     bit 0:  0= general buffer    1= specific buffer
                        //     bit 1:  0= no looping        1= looping buffer
        uint32 MTWT;    // Module to write to (internal reference #), -1= none
        uint32 ABUFF;   // Associated SGMIB or GGMIB (SGMIB or GGMIB determined
                        //     by flags)
        uint16 ATT[];   // Attributes (modifiable)
        } internalmodule;

#pragma pack (pop)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


#pragma pack (push)
#pragma pack (1)

//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

// Data for Specific Global Module Input Buffers (SGMIB)

// ллл DMX for SGMIBs ллл

// SizeX
DMX_ArraySize SGMIBAmount;              // size of the following arrays

// Array Pointers
uint32 ** SGMIBBuffer;          // Pointer to start of buffer info
uint32 * SGMIBSize;             // Size of buffer (TrailSize+InputSize)
uint32 * SGMIBPointer;          // Current position (relative to start)
uint16 * SGMIBEffectOwner;      // Number of the owning effect
uint16 * SGMIBModuleOwner;      // Module owner (within that effect)
uint8 * SGMIBFlags;              // Flags
                                //     bit 0: 0 = was not touched this turn
                                //            1 = was touched this turn

// DMX_Description
struct {
        DMX_Header;
        DMX_Single SGMIBBuffer;
        DMX_Single SGMIBSize;
        DMX_Single SGMIBPointer;
        DMX_Single SGMIBEffectOwner;
        DMX_Single SGMIBModuleOwner;
        DMX_Single SGMIBFlags;
        DMX_End;
        } SGMIBArrays = {
            {   &SGMIBAmount
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBBuffer),
                &SGMIBBuffer
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBSize),
                &SGMIBSize
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBPointer),
                &SGMIBPointer
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBEffectOwner),
                &SGMIBEffectOwner
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBModuleOwner),
                &SGMIBModuleOwner
                },

            {   DMX_SINGLEARRAY,
                sizeof (* SGMIBFlags),
                &SGMIBFlags
                },

            {   DMX_EOLL
                }
        };


//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

// Data for General Global Module Input Buffers (GGMIB)

// ллл DMX for GGMIBs ллл

// SizeX
DMX_ArraySize GGMIBAmount;                  // size of the following arrays

// Array Pointers
uint32 ** GGMIBBuffer;          // Pointer to the start of buffer info
uint8 * GGMIBFlags;             // Flags
                                //      bit 0: 0 = was not touched this turn
                                //             1 = was touched this turn

// DMX_Description
struct {
        DMX_Header;
        DMX_Single GGMIBBuffer;
        DMX_Single GGMIBFlags;
        DMX_End;
        } GGMIBArrays = {
            {   &GGMIBAmount
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GGMIBBuffer),
                &GGMIBBuffer
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GGMIBFlags),
                &GGMIBFlags
                },

            {   DMX_EOLL
                }
        };


//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

// Data for Master Output Buffer (MOB)

uint8 MOBFlags;                     // flags
                                    // bit 0: 0 = was not touched this turn
                                    //        1 = was touched this turn
                                    // bit 1: 0 = is needed for output
                                    //        1 = is not needed for output
uint32 * MOBBuffer;                 // pointer to the start of buffer info

//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

// Data for current global effects

// ллл DMX for Global Effects ллл

// SizeX
DMX_ArraySize GEAmount;                 // size of the following arrays

// Array Pointers
uint32 * GEModule;              // Initial module number

// DMX_Description
struct {
        DMX_Header;
        DMX_Single GEModule;
        DMX_End;
        } GEArrays = {
            {   &GEAmount
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GEModule),
                &GEModule
                },

            {   DMX_EOLL
                }
        };


//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

// Data for current global effects modules

// ллл DMX for global effects modules ллл

// SizeX
DMX_ArraySize GMAmount;             // size of the following arrays

// Array Pointers
internalmodule ** GMPointers;   // Pointer to module definition
uint16 * GMGE;                  // General Effect Owner #
uint16 * GMOriginal;            // Original Module Number in the Effect Owner

// DMX_Description
struct {
        DMX_Header;
        DMX_Single GMPointers;
        DMX_Single GMGE;
        DMX_Single GMOriginal;
        DMX_End;
        } GMArrays = {
            {   &GMAmount
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GMPointers),
                &GMPointers
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GMGE),
                &GMGE
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GMOriginal),
                &GMOriginal
                },

            {   DMX_EOLL
                }
        };



internalmodule * GMDefinitions;     // block of memory for definitions

#pragma pack (pop)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "general.h"





