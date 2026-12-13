// This is the header file for BIND.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 MasterVolume;            // 0 to 20000h, 10000h = normal
uint16 PlaybackHZ = 44100;      // 1 to 65534
uint8 MixingFlags;              // Flags
                //       0:  BitWidth.  0=8 bit, 1=16 bit
                //       1:  Stereo.    0=Mono,  1=Stereo
                //       2,3:Interpolation.  00=None  01=Linear  02=Quadratic
                //       4:  Sign.      0=Unsigned output,  1=Signed
                //       5:  16-bit Endian.  0=Little Endian,  1=Big Endian
                //       6:  Stereo.    0=Left sound pixel, then right
                //                      1=Right sound pixel, then left
uint16 Separation;              // Stereo separation
uint16 Balance;                 // Stereo balance

uint32 Cloxels = 2890137;       // Amount of samples per clock 16.16 bit
sint32 CloxelsLeft;             // # of cloxels left before next clock 16.16
uint32 Tocks = 19660;           // Amount of ticks per clock, 16.16
sint32 TocksLeft;               // # of tocks left before next clock, 16.16



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 BindMix (
        uint8 * location,   // Location to mix to
        uint32 amount       // Amount of bytes to mix
        );

uint8 BindMixSplit (
        uint8 * locationLeft,    // Location to write left channel data to
        uint8 * locationRight,   // Location to write right channel data to
        uint32 amount           // Amount of data to mix
        );

void ErasePCMBuffer (
        uint8 * location,    // location of buffer
        uint32 amount       // Amount of bytes to clear
        );


