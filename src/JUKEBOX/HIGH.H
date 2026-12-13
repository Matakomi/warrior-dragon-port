// Header file for HIGH.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL MixMoreData (
        void * Buffer,      // Sound data area to fill
        uint32 BufferSize,  // Size of buffer (in bytes)
        uint16 HZ,          // Requested HZ of playback
        uint8 Format        // Requested format of data
        );

