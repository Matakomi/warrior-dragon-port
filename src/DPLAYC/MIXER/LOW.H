// Low layer mixer routines (LOW.H)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 CalculateDeltaVolume (
        sint32 TotalChange      // Total volume change
        );

uint32 MixChunk_Normal (
        uint32 MChan,           // Channel to mix
        void * Destination,     // Location to mix to
        uint32 SamplesToMix     // Amount of samples to mix
        );

uint32 MixChunk_VolumeRamping (
        uint32 MChan,           // Channel to mix
        void * Destination,     // Location to mix to
        uint32 SamplesToMix     // Amount of samples to mix
        );

void ModifyFrq3 (
        uint32 MChan
        );

