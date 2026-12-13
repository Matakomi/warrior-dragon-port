
// Variables that have to do with the song as it's playing

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


uint32 CurrRow = 0;             // Current Row
uint16 CurrPattern = 0;         // Current Pattern
uint32 CurrOrder = 0;           // Current Order

uint32 CurrSpeed = 36;          // Current frames per row
uint32 CurrTempo = 480000;      // Current 1/10000000ths of a second per 4 rows

uint8 CurrModuleVolume;         // Current module volume
uint8 CurrGlobalVolume;         // Current global volume

struct {
    uint8 Current;
    uint8 NextFrame;
    } VolumeFactor;             // Factor for new volume settings

uint8 CurrPanSep;               // Current Panning Separation

uint8 Playing;                  // bit 0:
                                // 0= do not advance tick counter
                                // 1= advance tick counter
                                //
                                // bit 1:
                                // 0= clear bit 0 instead of looping song
                                // 1= loop song as normal
                                //
                                // bit 2:
                                // 0= song has not looped yet
                                // 1= song has looped

struct {
    uint32 Row;                 // Row + 1
    uint32 Order;               // Order + 1
    } BreakCode;

struct {
    uint32 Left;                // This counts down instead of advancing row
    uint32 Init;                // This is set once to extend resident commands
    } RowDelay;

uint32 LoopBeginRow;            // Row to loop back to
uint8 LoopBackTimes;            // Amount of times to loop back
uint8 LoopBackFlag;             // 0= Don't loop,  1= Loop

uint8 VersionEmulation;         // 0= st2.25    1=st3.01b       2=st3.2/3.21
                                // 3= it        4=ft2


uint8 ** RowFlags;              // Pointer to row flags data block
uint32 RowFlagsSize;            // Size of the data block (excluding pointers)
uint8 * RowFlagsBackup;         // Pointer to row flags backup pattern

uint8 LoopIRDetect;             // 0 or 1, prevents infinite redundancies for
                                // ST3.01 SBx commands

// Row flags data block is described as follows:
//
// The first OrdNum dwords in this data block are memory addresses of the
// rowflags.  After those dword pointers are the data which are pointed to:
// the actual row flags themselves.  For each order, these take
// (RowAmount+7)>>8 bytes.  There is one bit per row, 1=played and 0=not
// played.  The first row flag can be found in bit 0 of the first byte.  The
// second row flag is found in bit 1 of the first byte, etc...  The eighth
// row flag is found in bit 0 of the second byte.
//
// Quick reference:
//
// To quickly zero out the row flags, write RowFlagsSize zeros to
// (RowFlags + OrdNum*4).

