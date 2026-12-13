// Top level jukebox routines


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_StartOutput
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_StartOutput ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This routine starts continuous output and allows for songs to
        // be played.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        LOWOS_StartStreamedOutput (
                MixMoreData,
                LOWOS_ALLOWSILENCE
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_StopOutput
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_StopOutput ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This routine stops the continuous sound output.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        LOWOS_StopStreamedOutput ();

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_SetSongList
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_SetSongList (
        JUKEBOX_SONG * SongList,    // List of songs in JUKEBOX_SONG format
        uint32 DataType             // Data type for songs in DATASERV
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This routine sets initial information needed to let the jukebox
        // play application-specific songs.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        JUKEBOX_SONG * Song;

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_SongList = SongList;
        g_DataType = DataType;

        for ( Song = SongList ; Song->Size ; Song++ ) {

            DATASERV_LoadData (
                    DataType,
                    1,
                    Song->DataID
                    );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_SetNextSong
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_SetNextSong (
        uint32 SongIndex,       // Index into the list of songs
        uint32 SeekBytes        // Bytes to seek up (0 means play from start)
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This identifies the next song which the jukebox should play
        // when finished with the current one.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_NextSong.SongIndex = SongIndex;
        g_NextSong.Status = SONG_LOADABLE;
        g_NextSong.SeekBytes = SeekBytes;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_NoSong
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_NoSong ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This makes the current song fade off and be replaced by no sound.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_NextSong.Status = SONG_EMPTY;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_PushSong
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_PushSong ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This pushes the current song into a 1 song "stack", ie. it
        // remembers specific information about the song so that it may
        // be retrieved at a later time (with JukeBox_PopSong).

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( g_NextSong.Status != SONG_NOTHING ) {

            g_PushedSong.SongIndex = g_NextSong.SongIndex;
            g_PushedSong.Status = g_NextSong.Status;
            g_PushedSong.SeekBytes = g_NextSong.SeekBytes;

        } else {

            g_PushedSong.SongIndex = g_Song.SongIndex;
            g_PushedSong.Status = g_Song.Status;
            g_PushedSong.SeekBytes = g_Song.BytesSent;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_PopSong
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_PopSong ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This causes the music to resume at whatever point it was when
        // JukeBox_PushSong was called.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_NextSong.SongIndex = g_PushedSong.SongIndex;
        g_NextSong.Status = g_PushedSong.Status;
        g_NextSong.SeekBytes = g_PushedSong.SeekBytes;
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_ZeroVolume
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_ZeroVolume ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // Call this to set the volume of the currently playing song to zero.
        // This is useful to prevent the song from having to fade out before
        // starting a new one.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_Song.Volume = 0;
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_ClearCurrentSong
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_ClearCurrentSong ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function clears the currently playing song immediately, so
        // that if the current song is pushed it will push nothing, and
        // therefore pop nothing later on.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_Song.Status = SONG_EMPTY;
        g_Song.Volume = 0;
}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_SetQuality
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_SetQuality (
        uint8 OutputQuality         // Mixing quality, 0, 1 or 2
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This sets the quality of output mixing, 0 for low quality, 1 for
        // medium quality, 2 for high quality.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА


        g_OutputQuality = OutputQuality;

}
