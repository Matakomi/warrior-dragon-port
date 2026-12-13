// High level functions

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixMoreData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL MixMoreData (
        void * Buffer,      // Sound data area to fill
        uint32 BufferSize,  // Size of buffer (in bytes)
        uint16 HZ,          // Requested HZ of playback
        uint8 Format        // Requested format of data
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the callback called by LOWOS when it needs more data
        // to send to the sound device.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static  uint16  LastHZ = 0;
        static  uint8   LastFormat = 0;
        static  uint32  LastVolume = 0;
        uint32  Volume;

        uint64  SizeAdjusted;   // Size adjusted for current output format
        uint64  StartAdjusted;  // Start adjusted for current output format

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (g_Song.Volume < VOL_FULL) && (g_NextSong.Status == SONG_NOTHING) ) {

            if ( g_Song.Status != SONG_EMPTY ) {

                g_Song.Volume += VOL_STEP;
                if ( g_Song.Volume > VOL_FULL ) {

                    g_Song.Volume = VOL_FULL;
                }
            }
        }

        if ( g_NextSong.Status != SONG_NOTHING ) {

            if ( g_Song.Volume < VOL_STEP ) {

                // Free current song

                Playback_UnPrepare ();
                if ( g_Song.Status == SONG_EMPTY ) {

                    ModIO_FreeModule ( 0 );
                }

                // Load next song into current song

                if ( g_NextSong.Status == SONG_EMPTY ) {

                    g_Song.Status = SONG_EMPTY;
                    g_Song.Volume = 0;

                    g_NextSong.Status = SONG_NOTHING;

                    ModIO_NewModule ( 0 );
                    Playback_Prepare ( 0 );
                    Playback_Silence ();
		    Mods_StartSong ( 0, FALSE );

                    Playback_SetParams ( -1, -1, -1, 3, 0, 0, 256, 128 );

                } else {

                    g_Song.SongIndex = g_NextSong.SongIndex;
                    g_Song.Status = SONG_LOADABLE;

                    if ( g_NextSong.SeekBytes ) {

                        g_Song.Volume = 0;

                    } else {

                        g_Song.Volume = VOL_FULL;
                    }

                    g_Song.BytesSent = g_NextSong.SeekBytes;

                    g_NextSong.Status = SONG_NOTHING;

                    DATASERV_LoadData (
                            g_DataType,
                            1,
                            g_SongList[g_NextSong.SongIndex].DataID
                            );

                    ModIO_SetSlot (
                            0,
                            DATASERV_GetPointer (
                                    g_DataType,
                                    g_SongList[g_NextSong.SongIndex].DataID
                                    )
                            );

                    Playback_Prepare ( 0 );
                    Playback_Silence ();

                    Playback_SetParams ( -1, -1, -1, 3,
                            g_SongList[g_NextSong.SongIndex].Order,
                            0, 256, 128
                            );

                    Seek_Mix ( g_Song.BytesSent );

		    Mods_StartSong (
			g_SongList[g_Song.SongIndex].DataID,
			g_Song.BytesSent != 0
			);

                }

            } else {

                g_Song.Volume -= VOL_STEP;
            }
        }


        if ( g_Song.Volume != LastVolume ) {

            LastVolume = g_Song.Volume;
            Volume = g_Song.Volume;

        } else {

            Volume = -1;
        }

        if ( Format != LastFormat ) {

            LastFormat = Format;
            Format = ( Format & LOWOS_SND16BIT ? 1 : 0 ) |
                    ( Format & LOWOS_SNDSTEREO ? 2 : 0 ) |
                    ( Format & LOWOS_SNDSIGNED ? 16 : 0 ) |
                    ( Format & LOWOS_SNDLITTLEENDIAN ? 0 : 32 ) |
                    g_OutputQuality << 2;

        } else {

            Format = -1;
        }

        if ( HZ != LastHZ ) {

            LastHZ = HZ;

        } else {

            HZ = -1;
        }

        Playback_SetParams (
                Volume,
                HZ,
                Format,
                -1,
                -1,
                -1,
                256,
                128
                );

        if ( Buffer ) {

            Playback_Mix (
                    Buffer,
                    BufferSize
                    );

	    // port: replacement track from the mods folder
	    if ( g_Song.Status != SONG_EMPTY ) {

		Mods_MixSong ( Buffer, BufferSize, g_Song.Volume, VOL_FULL );
	    }

	    if ( g_Song.Status != SONG_EMPTY ) {	// port: silence for the storm

		Port_HushMusic ( Buffer, (int) BufferSize, (int) g_Song.SongIndex );
	    }

        } else {

            Seek_Mix ( BufferSize );
        }

        g_Song.BytesSent += BufferSize;

        StartAdjusted = g_SongList[g_Song.SongIndex].Start;
        SizeAdjusted = g_SongList[g_Song.SongIndex].Size;

        StartAdjusted *= LastHZ;
        StartAdjusted /= 44100;
        SizeAdjusted *= LastHZ;
        SizeAdjusted /= 44100;

        if ( Format & LOWOS_SND16BIT ) {

            StartAdjusted *= 2;
            SizeAdjusted *= 2;
        }

        if ( Format & LOWOS_SNDSTEREO ) {

            StartAdjusted *= 2;
            SizeAdjusted *= 2;
        }

        while ( g_Song.BytesSent > SizeAdjusted ) {

            g_Song.BytesSent -= SizeAdjusted - StartAdjusted;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY CALLBACKS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void __stdcall dplayc_allocmem (
        uint32 byteamount,
        void ** awp_location,
        void ** awp_handle
        ) {

        * awp_location = MemServe_Allocate (
                g_MemList,
                byteamount,
                1,
                FALSE
                );
        * awp_handle = * awp_location;
        }

void __stdcall dplayc_freemem (uint32 handle) {

        MemServe_Free (
                g_MemList,
                (void *)handle
                );

        }

void __stdcall dplayc_openfile (
        char * FileName,
        uint32 * AWP_Handle
        ) {

        *AWP_Handle = (uint32) fopen ( FileName, "rb" );

        }

void __stdcall dplayc_loadfile (
        void * StorePtr,        // Location to store data
        uint32 ReadPos,         // Position in file to start reading from
        uint32 Handle,          // Handle of file
        uint32 ReadLen          // Amount of bytes to read
        ) {

        if ( ReadPos != -1 ) {

            fseek ( (void *) Handle, ReadPos, SEEK_SET );

        }

        fread ( StorePtr, 1, ReadLen, (void *) Handle );

}


void __stdcall dplayc_closefile (
        uint32 Handle
        ) {

        fclose ( (void *) Handle );

}


void __stdcall dplayc_random (uint32 * numberptr) {

        * numberptr = rand() + ( rand()<<15 ) + ( rand() << 17);
        }

void __stdcall dplayc_report ( uint32 reportnum ) {

        //report ( reportnum );
        }


