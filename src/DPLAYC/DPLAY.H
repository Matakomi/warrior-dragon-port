// This is the main header file for the DPLAY unit (DPLAY.HSM)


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
        uint32 ByteLength;       // Amount of bytes to mix before reaching end
        uint32 ByteLoopBack;     // Amount of bytes mixed before loopback point
        } Seek_LengthTimes;

#pragma pack (pop)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


// Locations of callback routines

void ( __stdcall *CB_AllocMem ) (
        uint32 ByteAmount,      // Amount of bytes to allocate
        void ** AWP_Location,   // Location to store the location of memory
        uint32 * AWP_Handle     // Location to store the handle of memory
        );

void ( __stdcall *CB_ResizeMem ) (
        uint32 Handle,          // Handle of memory to modify
        uint32 NewSize,         // New amount of bytes
        uint32 * AWP_NewSize,   // Location to store the real new size
        void ** AWP_NewLocation // Location to store the new location
        );

void ( __stdcall *CB_FreeMem ) (
        uint32 Handle           // Handle of memory to free
        );

void ( __stdcall *CB_OpenFile ) (
        char * FileName,        // Location of ASCIIZ filename
        uint32 * AWP_Handle     // Location to store the file handle
        );

void ( __stdcall *CB_LoadFile ) (
        void * StorePtr,        // Location to store data
        uint32 ReadPos,         // Position in file to start reading from
        uint32 Handle,          // Handle of file
        uint32 ReadLen          // Amount of bytes to read
        );

void ( __stdcall *CB_CloseFile ) (
        uint32 Handle           // Handle of file
        );

void ( __stdcall *CB_GetRand ) (
        sint32 * AWP_Random     // Location to store the random number
        );


// Generic memory list
MEMSERVE_LISTHANDLE MemoryList;



