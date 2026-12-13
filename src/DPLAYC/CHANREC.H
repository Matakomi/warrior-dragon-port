// All data that has to do with the channel records

// Channel records are allocated and resized when maxima are changed.



// * = Module Dependent
// ** = Module Independent


#pragma pack (push)
#pragma pack (1)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TrackRec DMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// ллл SizeX ллл
DMX_ArraySize TrackMax;         // Amount of tracks *

// ллл SizeY ллл
DMX_ArraySize GlobalEffectsMax; // Max global effects acting on a channel **
DMX_ArraySize CommandMemoryMax; // Max command memory slots *

// ллл Array Pointers ллл

uint8 * TrackRec0;          // Current Track Volume
uint8 * TrackRec1;          // Flags
uint8 * TrackRec2;          // Last mixing channel initialized
uint16 * TrackRec3;         // Last sample/instrument
uint8 * TrackRec4;          // Current track panning
uint8 * TrackRec5;          // Last Note (zero by default)
uint8 * TrackRec6;          // Last Volume (zero by default)
uint32 * TrackRec7;         // Last Frequency in HZ * 256

uint32 * TrackRecCom1;      // Memory for commands, mapped
#define TrackRecCom1ACS(x,y) A2D (TrackRecCom1, CommandMemoryMax, x, y)

uint8 * TrackRecEff1;       // Definition #'s of global effects to output to
#define TrackRecEff1ACS(x,y) A2D (TrackRecEff1, GlobalEffectsMax, x, y)

uint8 * TrackRecEff2;       // Volumes to mix to these global effects (0-255)
#define TrackRecEff2ACS(x,y) A2D (TrackRecEff2, GlobalEffectsMax, x, y)

uint32 * TrackRecLoop1;     // Row to loop back to
uint8 * TrackRecLoop2;      // Amount of times left to loop back

uint8 * TrackRecCCm1;       // Position in wave chart for H
uint8 * TrackRecCCm2;       // Position in wave chart for R
uint8 * TrackRecCCm3;       // Info for tremor
uint8 * TrackRecCCm4;       // SAx info, Qxy info
uint8 * TrackRecCCm5;       // waveforms and glissando
uint8 * TrackRecCCm6;       // NNA, Qxy info
uint32 * TrackRecCCm7;      // Destination HZ for Gxx and Lxy, 0=none
sint8 * TrackRecCCm8;       // Permanent volume modification (signed)
sint8 * TrackRecCCm9;       // Permanent panning modification (signed)
uint8 * TrackRecCCm10;      // Position in wave chart for Y
uint8 * TrackRecCCm11;      // "reset" volume for ST3 tremor

// ллл DMX_Definition ллл

struct {
        DMX_Header;
        DMX_Single TrackRec0;
        DMX_Single TrackRec1;
        DMX_Single TrackRec2;
        DMX_Single TrackRec3;
        DMX_Single TrackRec4;
        DMX_Single TrackRec5;
        DMX_Single TrackRec6;
        DMX_Single TrackRec7;
        DMX_Double TrackRecCom1;
        DMX_Double TrackRecEff1;
        DMX_Double TrackRecEff2;
        DMX_Single TrackRecLoop1;
        DMX_Single TrackRecLoop2;
        DMX_Single TrackRecCCm1;
        DMX_Single TrackRecCCm2;
        DMX_Single TrackRecCCm3;
        DMX_Single TrackRecCCm4;
        DMX_Single TrackRecCCm5;
        DMX_Single TrackRecCCm6;
        DMX_Single TrackRecCCm7;
        DMX_Single TrackRecCCm8;
        DMX_Single TrackRecCCm9;
        DMX_Single TrackRecCCm10;
        DMX_Single TrackRecCCm11;
        DMX_End;
        } TrackRec = {
            {   &TrackMax,
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec0),
                &TrackRec0
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec1),
                &TrackRec1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec2),
                &TrackRec2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec3),
                &TrackRec3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec4),
                &TrackRec4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec5),
                &TrackRec5
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec6),
                &TrackRec6
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRec7),
                &TrackRec7
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* TrackRecCom1),
                &CommandMemoryMax,
                &TrackRecCom1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* TrackRecEff1),
                &GlobalEffectsMax,
                &TrackRecEff1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* TrackRecEff2),
                &GlobalEffectsMax,
                &TrackRecEff2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecLoop1),
                &TrackRecLoop1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecLoop2),
                &TrackRecLoop2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm1),
                &TrackRecCCm1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm2),
                &TrackRecCCm2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm3),
                &TrackRecCCm3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm4),
                &TrackRecCCm4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm5),
                &TrackRecCCm5
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm6),
                &TrackRecCCm6
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm7),
                &TrackRecCCm7
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm8),
                &TrackRecCCm8
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm9),
                &TrackRecCCm9
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm10),
                &TrackRecCCm10
                },

            {   DMX_SINGLEARRAY,
                sizeof (* TrackRecCCm11),
                &TrackRecCCm11
                },

            {   DMX_EOLL
                }
        };


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MChanRec DMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// ллл SizeX ллл
DMX_ArraySize MChanMax;             // Amount of mixing channels **

// ллл SizeY ллл
DMX_ArraySize LocalModulesMax;      // Max local modules per channel *
DMX_ArraySize LocalAttributeMax;    // Max attributes between all modules *
DMX_ArraySize EnvelopesMax;         // Max envelopes per channel *
DMX_ArraySize CommandsMax;          // Max simultaneous commands per channel **

// ллл Array Pointers ллл

uint8 * MChanRec0;              // Owning Track

void ** MChanRecSmp0;           // Offset of the current position in the sample
uint16 * MChanRecSmp1;          // 16 bit fractional portion of position
uint32 * MChanRecSmp2;          // Loop length in bytes
uint32 * MChanRecSmp3;          // Offset of the end of the loop / sample
uint16 * MChanRecSmp4;          // Flags
uint16 * MChanRecSmp5;          // Current Sample
uint16 * MChanRecSmp6;          // Current Instrument
sample ** MChanRecSmp7;         // Pointer to Sample
uint32 * MChanRecSmp8;          // Pointer to Instrument

uint8 * MChanRecFrq1;           // Current note, from 0 to 127
uint32 * MChanRecFrq2;          // Frequency in HZ * 256
uint32 * MChanRecFrq3;          // Step, 16.16

uint8 * MChanRecVol1;           // Current note volume (w/ volume factor)
uint8 * MChanRecVol2;           // Current sample volume
uint8 * MChanRecVol3;           // Current instrument volume
uint8 * MChanRecVol4;           // Current note volume (w/o volume factor)

uint8 * MChanRecPan1;           // Current panning position

uint8 * MChanRecEff1;           // Volume to output to local module
#define MChanRecEff1ACS(x,y) A2D (MChanRecEff1, LocalModulesMax, x, y)

uint16 * MChanRecEff2;          // Type of each local module
#define MChanRecEff2ACS(x,y) A2D (MChanRecEff2, LocalModulesMax, x, y)

uint16 * MChanRecEff3;          // Attributes (stacked by all modules)
#define MChanRecEff3ACS(x,y) A2D (MChanRecEff3, LocalAttributeMax, x, y)

uint16 * MChanRecEff4;          // Input buffer mapping
#define MChanRecEff4ACS(x,y) A2D (MChanRecEff4, LocalModulesMax, x, y)

uint32 * MChanRecEff5;          // Clocks left before termination

uint16 * MChanRecEnv1;          // Current tick number
#define MChanRecEnv1ACS(x,y) A2D (MChanRecEnv1, EnvelopesMax, x, y)

uint32 * MChanRecEnv2;          // Pointer to envelope data (zero means none)
#define MChanRecEnv2ACS(x,y) A2D (MChanRecEnv2, EnvelopesMax, x, y)

uint8 * MChanRecCom1;           // The command type (zero means none)
#define MChanRecCom1ACS(x,y) A2D (MChanRecCom1, CommandsMax, x, y)

uint32 * MChanRecCom2;          // The command attribute
#define MChanRecCom2ACS(x,y) A2D (MChanRecCom2, CommandsMax, x, y)

uint32 * MChanRecCom3;          // Extra local data for command
#define MChanRecCom3ACS(x,y) A2D (MChanRecCom3, CommandsMax, x, y)

uint32 * MChanRecCom4;          // More extra local data for command
#define MChanRecCom4ACS(x,y) A2D (MChanRecCom4, CommandsMax, x, y)

uint32 * MChanRecCom5;          // Amount of rows left to last
#define MChanRecCom5ACS(x,y) A2D (MChanRecCom5, CommandsMax, x, y)

uint16 * MChanRecCom6;          // Amount of ticks left to last
#define MChanRecCom6ACS(x,y) A2D (MChanRecCom6, CommandsMax, x, y)

// ллл DMX_Definition ллл

struct {
        DMX_Header;
        DMX_Single MChanRec0;
        DMX_Single MChanRecSmp0;
        DMX_Single MChanRecSmp1;
        DMX_Single MChanRecSmp2;
        DMX_Single MChanRecSmp3;
        DMX_Single MChanRecSmp4;
        DMX_Single MChanRecSmp5;
        DMX_Single MChanRecSmp6;
        DMX_Single MChanRecSmp7;
        DMX_Single MChanRecSmp8;
        DMX_Single MChanRecFrq1;
        DMX_Single MChanRecFrq2;
        DMX_Single MChanRecFrq3;
        DMX_Single MChanRecVol1;
        DMX_Single MChanRecVol2;
        DMX_Single MChanRecVol3;
        DMX_Single MChanRecVol4;
        DMX_Single MChanRecPan1;
        DMX_Double MChanRecEff1;
        DMX_Double MChanRecEff2;
        DMX_Double MChanRecEff3;
        DMX_Double MChanRecEff4;
        DMX_Single MChanRecEff5;
        DMX_Double MChanRecEnv1;
        DMX_Double MChanRecEnv2;
        DMX_Double MChanRecCom1;
        DMX_Double MChanRecCom2;
        DMX_Double MChanRecCom3;
        DMX_Double MChanRecCom4;
        DMX_Double MChanRecCom5;
        DMX_Double MChanRecCom6;
        DMX_End;
        } MChanRec = {
            {   &MChanMax
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRec0),
                &MChanRec0
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp0),
                &MChanRecSmp0
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp1),
                &MChanRecSmp1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp2),
                &MChanRecSmp2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp3),
                &MChanRecSmp3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp4),
                &MChanRecSmp4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp5),
                &MChanRecSmp5
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp6),
                &MChanRecSmp6
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp7),
                &MChanRecSmp7
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecSmp8),
                &MChanRecSmp8
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecFrq1),
                &MChanRecFrq1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecFrq2),
                &MChanRecFrq2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecFrq3),
                &MChanRecFrq3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecVol1),
                &MChanRecVol1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecVol2),
                &MChanRecVol2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecVol3),
                &MChanRecVol3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecVol4),
                &MChanRecVol4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecPan1),
                &MChanRecPan1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEff1),
                &LocalModulesMax,
                &MChanRecEff1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEff2),
                &LocalModulesMax,
                &MChanRecEff2
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEff3),
                &LocalAttributeMax,
                &MChanRecEff3
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEff4),
                &LocalModulesMax,
                &MChanRecEff4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* MChanRecEff5),
                &MChanRecEff5
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEnv1),
                &EnvelopesMax,
                &MChanRecEnv1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecEnv2),
                &EnvelopesMax,
                &MChanRecEnv2
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom1),
                &CommandsMax,
                &MChanRecCom1
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom2),
                &CommandsMax,
                &MChanRecCom2
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom3),
                &CommandsMax,
                &MChanRecCom3
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom4),
                &CommandsMax,
                &MChanRecCom4
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom5),
                &CommandsMax,
                &MChanRecCom5
                },

            {   DMX_DOUBLEARRAY,
                sizeof (* MChanRecCom6),
                &CommandsMax,
                &MChanRecCom6
                },

            {   DMX_EOLL
                }

        };


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GComRec DMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// ллл SizeX ллл
DMX_ArraySize GCommandsMax;     // Amount of mixing channels **

// ллл Array Pointers ллл
uint8 * GCommands1;             // The command type (zero means none)
uint32 * GCommands2;            // The command attribute
uint32 * GCommands3;            // Extra local data for command
uint32 * GCommands4;            // More extra local data for command
uint32 * GCommands5;            // Amount of rows left to last
uint16 * GCommands6;            // Amount of ticks left to last

// ллл DMX_Definition ллл

struct {
        DMX_Header;
        DMX_Single GCommands1;
        DMX_Single GCommands2;
        DMX_Single GCommands3;
        DMX_Single GCommands4;
        DMX_Single GCommands5;
        DMX_Single GCommands6;
        DMX_End;
        } GComRec = {
            {   &GCommandsMax,
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands1),
                &GCommands1
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands2),
                &GCommands2
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands3),
                &GCommands3
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands4),
                &GCommands4
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands5),
                &GCommands5
                },

            {   DMX_SINGLEARRAY,
                sizeof (* GCommands6),
                &GCommands6
                },

            {   DMX_EOLL
                }

        };

#pragma pack (pop)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 LocalSpecificBufferMax;
uint32 LocalSpecificBufferMin;

BOOL TrackRecFlag;      // TRUE = Initialized, FALSE = Not initialized
BOOL MChanRecFlag;      // TRUE = Initialized, FALSE = Not initialized
BOOL GComRecFlag;       // TRUE = Initialized, FALSE = Not initialized
