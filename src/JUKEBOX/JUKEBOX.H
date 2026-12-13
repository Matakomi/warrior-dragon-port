// Header file for JukeBox module


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define SONG_EMPTY      0       // Empty song playing silence
#define SONG_NOTHING    1       // Nothing (only valid for next song)
#define SONG_LOADABLE   2       // Song loadable off of disk

#define VOL_FULL        0x18000 // Full volume
#define VOL_STEP        0x700  // Amount to increase/decrease volume

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
    uint32 DataID;      // ID for loading with dataserv
    uint32 Order;       // Order in order list to start playing at
    uint32 Size;        // Size of rendered song in bytes (precalculated),
                        // 0 means end of linked list
    uint32 Start;       // Position of song started back from beginning
                        // (precalculated)
    } JUKEBOX_SONG;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static MEMSERVE_LISTHANDLE g_MemList;
static JUKEBOX_SONG * g_SongList;
static uint32 g_DataType;
static uint8 g_OutputQuality = 1;

struct {
        uint32 SongIndex;       // Index of song
        uint8 Status;           // SONG_EMPTY or SONG_LOADABLE
        uint32 Volume;          // Current playback volume
        uint32 BytesSent;       // Current amount of bytes sent
        } g_Song;

struct {
        uint32 SongIndex;       // Index identifying song in list
        uint8 Status;           // SONG_EMPTY, SONG_NOTHING or SONG_LOADABLE
        uint32 SeekBytes;       // Amount of bytes to seek into song
        } g_NextSong;

struct {
        uint32 SongIndex;
        uint8 Status;
        uint32 SeekBytes;       // Amount of bytes to seek into song
        } g_PushedSong;
