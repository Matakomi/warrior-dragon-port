
// Header file to be used by C programs using DPLAY

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#pragma pack (push)
#pragma pack (1)

typedef struct {
        uint32 MasterVolume;    // Value between 0 to 20000h.
        uint16 PlaybackHZ;      // Value between 1 and 65534.
        uint8 Flags;            // Playback output buffer flags (see DPLAY.TXT)
        uint8 Playing;          // Playback playstate flags (see DPLAY.TXT)
        uint16 Order;           // Current order
        uint16 Row;             // Current row
        uint16 Separation;      // Current separation
        uint16 Balance;         // Current balance
        } Playback_Parameters;

typedef struct {
        uint32 ByteLength;      // Amount of bytes to mix before reaching end
        uint32 ByteLoopBack;    // Amount of bytes mixed before loopback point
        } Seek_LengthTimes;

#pragma pack (pop)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

extern uint8 DPLAY_BasicInit (
        void * AllocMemRoutine,
        void * ResizeMemRoutine,
        void * FreeMemRoutine,
        void * OpenFileRoutine,
        void * LoadFileRoutine,
        void * CloseFileRoutine,
        void * GetRandRoutine
        );

extern void DPLAY_BasicUnInit ();

extern uint8 ModIO_NewModule (uint32 slotno);

extern void ModIO_FreeModule (uint32 slotno);

extern void ModIO_SetSlot (
        uint32 slotno,
        void * damloc
        );

extern char Playback_Prepare (uint32 slotno);

extern void Playback_UnPrepare ();

extern uint8 Playback_Initialize (
        uint32 MaxMixingChannels,
        uint32 MaxGlobalEffectsPerTrack,
        uint32 MaxCommandsPerChannel,
        uint32 MaxLocalSpecificBuffers,
        uint32 MinLocalSpecificBuffers,
        uint32 ClockDiv,
        uint32 InputSize
        );

extern void Playback_UnInitialize ();

extern void Playback_SetParams (
        uint32 MasterVolume,    // Value between 0 to 20000h.
        uint16 PlaybackHZ,      // Value between 1 and 65534.
        uint8 Flags,            // Playback output buffer flags (see DPLAY.TXT)
        uint8 Playing,          // Playback playstate flags (see DPLAY.TXT)
        uint16 Order,           // Current order
        uint16 Row,             // Current row
        uint16 Separation,      // Current separation
        uint16 Balance          // Current balance
        );

extern void Playback_GetParams (Playback_Parameters * AWP_InfoTable);

extern uint8 Playback_Mix (
        void * location,        // Location of output buffer to mix to
        uint32 size             // Amount of bytes to mix
        );

extern uint8 Playback_MixSplit (
        void * locationl,       // Location of right-ear output buffer
        void * locationr,       // Location of left-ear output buffer
        uint32 size             // Amount of bytes to mix into each
        );

extern void Playback_Silence ();

extern void Playback_StartSFX (
        char * location,        // Location of the sample data
        uint32 hz,              // HZ to play the sound effect at
        uint8 vol,              // Volume to play the sound effect
        uint8 pan,              // Panning position to play the sound effect
        uint8 flag,             // Flags (see DPLAY.TXT)
        uint32 lpstart,         // Position to start the loop
        uint32 lpend,           // Position to end the loop
        uint8 * AWP_chan        // Pointer to write destination channel to
        );

extern void Playback_ChannelSet (
        uint8 Channel,              // Channel to set
        uint16 Volume,              // New volume (-1 means no change)
        uint8 Pan,                  // New panning (-1 means no change)
        uint8 Status                // 0 = Cut channel
                                    // 1 = Do nothing
        );

extern void Playback_ChannelGet (
        uint8 Channel,          // Channel to get info from
        uint8 * AWP_Volume,     // Area to fill out with volume
        uint8 * AWP_Pan,        // Area to fill out with panning position
        uint8 * AWP_Status      // Area to fill out with status
        );

extern uint8 Playback_QueueSFX (
        uint8 channel,          // Which channel to queue the effect on
        char * location,        // Location of the sample data
        uint32 hz,              // HZ to play the sound effect at
        uint8 vol,              // Volume to play the sound effect
        uint8 pan,              // Panning position to play the sound effect
        uint8 flag,             // Flags (see DPLAY.TXT)
        uint32 lpstart,         // Position to start the loop
        uint32 lpend            // Position to end the loop
        );

extern void Playback_Erase (
        uint8 * location,       // location of buffer
        uint32 amount           // Amount of bytes to clear
        );

extern uint8 Seek_GetLength (Seek_LengthTimes * location);

extern uint8 Seek_ReSeek (
        uint32 action,          // 1 = also fix sample positions (slower)
        uint32 * length         // Location to store answer
        );

extern uint8 Seek_Mix (uint32 bytes);

extern uint8 * DPLAY_s3mload (
        uint8 * s3mfilename,     // Pointer to null terminated filename
        uint8 sbgusemulation,    // 0 = Emulate ST3 with an SB
                                 // 1 = Emulate ST3 with a GUS
                                 // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );

uint8 * DPLAY_s3mdecode (
        uint8 * s3mimage,       // Pointer to loaded S3M image
        uint8 sbgusemulation,   // 0 = Emulate ST3 with an SB
                                // 1 = Emulate ST3 with a GUS
                                // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );

void freedam (
        void * DAM,         // Pointer to DAM image to free
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );

