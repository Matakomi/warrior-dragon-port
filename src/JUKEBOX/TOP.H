// This is the header file for TOP.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_StartOutput ( void );
void TOPLEVEL JukeBox_StopOutput ( void );
void TOPLEVEL JukeBox_SetSongList (
        JUKEBOX_SONG * SongList,    // List of songs in JUKESONG format
        uint32 DataType             // Data type for songs in DATASERV
        );
void TOPLEVEL JukeBox_SetNextSong (
        uint32 SongIndex,       // Index into the list of songs
        uint32 SeekBytes        // Bytes to seek up (0 means play from start)
        );
void TOPLEVEL JukeBox_NoSong ( void );
void TOPLEVEL JukeBox_PushSong ( void );
void TOPLEVEL JukeBox_PopSong ( void );
void TOPLEVEL JukeBox_ZeroVolume ( void );
void TOPLEVEL JukeBox_ClearCurrentSong ( void );
void TOPLEVEL JukeBox_SetQuality (
        uint8 OutputQuality         // Mixing quality, 0, 1 or 2
        );

