// Interfacing routines (the ones outlined in dplay.doc)
// CHECKED


// CALL FORWARDS.  These routines are used by external C routines.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY_BasicInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 DPLAY_BasicInit (
        void * AllocMemRoutine,
        void * ResizeMemRoutine,
        void * FreeMemRoutine,
        void * OpenFileRoutine,
        void * LoadFileRoutine,
        void * CloseFileRoutine,
        void * GetRandRoutine
        ) {

        CB_AllocMem = AllocMemRoutine;
        CB_ResizeMem = ResizeMemRoutine;
        CB_FreeMem = FreeMemRoutine;
        CB_OpenFile = OpenFileRoutine;
        CB_LoadFile = LoadFileRoutine;
        CB_CloseFile = CloseFileRoutine;
        CB_GetRand = GetRandRoutine;

        MemoryList = MemServe_CreateList ();
        if ( MemoryList == NULL ) { return 1; }

        return 0;

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY_BasicUnInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DPLAY_BasicUnInit () {

        CB_AllocMem = NULL;
        CB_ResizeMem = NULL;
        CB_FreeMem = NULL;
        CB_OpenFile = NULL;
        CB_LoadFile = NULL;
        CB_CloseFile = NULL;
        CB_GetRand = NULL;

        MemServe_DestroyList ( MemoryList );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ModIO_NewModule
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 ModIO_NewModule (uint32 slotno) {

        return ( NewModule ( slotno ) );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ModIO_FreeModule
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ModIO_FreeModule (uint32 slotno) {

        FreeDAMModule ( slotno );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ModIO_SetSlot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ModIO_SetSlot (
        uint32 slotno,
        void * damloc
        ) {

        SetSlot ( slotno, damloc );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_Prepare
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Playback_Prepare (uint32 slotno) {

        return ( PrepareSlot ( slotno ) );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_UnPrepare
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_UnPrepare () {

        UnPrepareSlot ();

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_Initialize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Playback_Initialize (
        uint32 MaxMixingChannels,
        uint32 MaxGlobalEffectsPerTrack,
        uint32 MaxCommandsPerChannel,
        uint32 MaxLocalSpecificBuffers,
        uint32 MinLocalSpecificBuffers,
        uint32 ClockDivParam,
        uint32 InputSizeParam
        ) {

        MChanMax.Size = MaxMixingChannels;
        GlobalEffectsMax.Size = MaxGlobalEffectsPerTrack;
        CommandsMax.Size = 1;// MaxCommandsPerChannel;
        GCommandsMax.Size = 16;
        LocalSpecificBufferMax = MaxLocalSpecificBuffers;
        LocalSpecificBufferMin = MinLocalSpecificBuffers;
        ClockDiv = ClockDivParam;
        InputSize = InputSizeParam;

        return ( ChanRecAdjust () );

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_UnInitialize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_UnInitialize () {

        ChanRecUnInit ();

        }



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_SetParams
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_SetParams (
        uint32 MasterVolumePrm,  // Value between 0 to 20000h.
        uint16 PlaybackHZPrm,     // Value between 1 and 65534.
        uint8 FlagsPrm,         // Playback output buffer flags (see DPLAY.TXT)
        uint8 PlayingPrm,       // Playback playstate flags (see DPLAY.TXT)
        uint16 OrderPrm,          // Current order
        uint16 RowPrm,            // Current row
        uint16 SeparationPrm,     // Current separation
        uint16 BalancePrm         // Current balance
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CloxelsRatio;             // CloxelsLeft / Cloxels
        uint32 TocksRatio;               // TocksLeft / Tocks
        uint8 TocksSign;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MasterVolumePrm != 0xFFFFFFFF ) {
                MasterVolume = MasterVolumePrm;
        }

        if ( PlaybackHZPrm != 0xFFFF ) {
                PlaybackHZ = PlaybackHZPrm;

                // Now find the ratio between Cloxels and CloxelsLeft

                CloxelsRatio = ((uint64)CloxelsLeft << 16) / Cloxels;


                // ratio is in CloxelsRatio.  65536=same, 32768=half, etc...

                // Calculate the new Cloxels (PlaybackHZ / (1000 / ClockDiv)

                // Cloxels=(Hz*clockdiv)/1000

                Cloxels = ((uint64)(PlaybackHZ * ClockDiv) << 16) / 1000;

                CloxelsLeft = ((uint64)Cloxels * CloxelsRatio) >> 16;


                // Now find the ratio between Tocks and TocksLeft

                if ( TocksLeft < 0 ) {
                    TocksSign = 1;
                    TocksLeft = 0 - TocksLeft;
                } else {
                    TocksSign = 0;
                }

                TocksRatio = ((uint64)TocksLeft << 16) / Tocks;
                Tocks = (((uint64)ClockDiv * 1440000) << 16 ) / CurrTempo;
                TocksLeft = ((uint64)Tocks * TocksRatio) >> 16;

                if ( TocksSign == 1 ) {
                    TocksLeft = 0 - TocksLeft;
                }

        }

        if ( PlayingPrm != 0xFF ) {

                Playing = PlayingPrm;

        }

        if ( FlagsPrm != 0xFF ) {
                MixingFlags = FlagsPrm;

                memset (
                        MChanVelocity,
                        0,
                        sizeof ( MChanVelocity )
                        );

                memset (
                        MChanAcceleration,
                        0,
                        sizeof ( MChanAcceleration )
                        );

        }

        if ( OrderPrm != 0xFFFF ) {

                CurrRow = 0;
                CurrOrder = OrderPrm;
                CurrPattern = variablesptr->POL[CurrOrder];
                UpdateTrackPosition ();
        }

        if ( RowPrm != 0xFFFF ) {

                CurrRow = RowPrm;
                UpdateTrackPosition ();

        }

        if ( SeparationPrm != 0xFFFF ) {
                Separation = SeparationPrm;
        }

        if ( BalancePrm != 0xFFFF ) {
                Balance = BalancePrm;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_Mix
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Playback_Mix (
        void * location,        // Location of output buffer to mix to
        uint32 size              // Amount of bytes to mix
        ) {

        return ( BindMix( location, size ) );
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_MixSplit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

extern uint8 Playback_MixSplit (
        void * locationl,       // Location of right-ear output buffer
        void * locationr,       // Location of left-ear output buffer
        uint32 size              // Amount of bytes to mix into each
        ) {

        return ( BindMixSplit ( locationl, locationr, size ) );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_Silence
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_Silence () {

        Playback_ResetSound ();

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_StartSFX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_StartSFX (
        uint8 * location,       // Location of the sample data
        uint32 hz,               // HZ to play the sound effect at
        uint8 vol,               // Volume to play the sound effect
        uint8 pan,               // Panning position to play the sound effect
        uint8 flag,              // Flags (see DPLAY.TXT)
        uint32 lpstart,          // Position to start the loop
        uint32 lpend,            // Position to end the loop
        uint8 * AWP_chan         // Pointer to write destination channel to
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 MixChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Find a free mixing channel
        MixChan = FindFreeMChan ();

        // Set data
        MChanRecSmp0 [MixChan] = location;
        MChanRecSmp1 [MixChan] = 0;
        MChanRecFrq2 [MixChan] = hz * 256;
        MChanRecVol1 [MixChan] = vol;
        MChanRecPan1 [MixChan] = pan;
        MChanRecSmp4 [MixChan] = flag | 512;
        MChanRecSmp3 [MixChan] = (uint32)location + lpend;
        MChanRecSmp2 [MixChan] = lpend - lpstart;

        // Calculate source sample step
        MChanRecFrq3 [MixChan] = ((uint64)hz << 8) / PlaybackHZ;

        *AWP_chan = MixChan;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_QueueSFX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Playback_QueueSFX (
        uint8 channel,          // Which channel to queue the effect on
        uint8 * location,       // Location of the sample data
        uint32 hz,               // HZ to play the sound effect at
        uint8 vol,              // Volume to play the sound effect
        uint8 pan,              // Panning position to play the sound effect
        uint8 flag,             // Flags (see DPLAY.TXT)
        uint32 lpstart,          // Position to start the loop
        uint32 lpend             // Position to end the loop
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        SFXQueue * CurrentChunk;
        uint32 CurrentNode;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CurrentChunk = &FirstSFXQueueBlock;
        CurrentNode = 0;

        for (;;) {

            // Is this node free?
            if ( CurrentChunk->Node[CurrentNode].SampleLocation == 0 ) {
                    break;
            }

            // Seek to next node
            CurrentNode++;

            // Seek to next chunk if necessary
            if ( CurrentNode > 15 ) {

                // Is there another chunk?
                if ( CurrentChunk->Next == 0 ) {

                    // We must create another chunk
                    CurrentChunk->Next = MemServe_Allocate (
                            MemoryList,
                            sizeof (SFXQueue),
                            4,
                            FALSE
                            );

                    if ( CurrentChunk->Next == 0 ) {
                        return 1;
                    }

                }

                CurrentChunk = CurrentChunk->Next;
                CurrentNode = 0;

            }
        }

        CurrentChunk->Node[CurrentNode].Channel = channel;
        CurrentChunk->Node[CurrentNode].SampleLocation = location;
        CurrentChunk->Node[CurrentNode].HZ = hz;
        CurrentChunk->Node[CurrentNode].Volume = vol;
        CurrentChunk->Node[CurrentNode].Pan = pan;
        CurrentChunk->Node[CurrentNode].Flags = flag;
        CurrentChunk->Node[CurrentNode].LPStart = lpstart;
        CurrentChunk->Node[CurrentNode].LPEnd = lpend;

        return 0;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_ChannelSet
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_ChannelSet (
        uint8 Channel,              // Channel to set
        uint16 Volume,              // New volume (-1 means no change)
        uint8 Pan,                  // New panning (-1 means no change)
        uint8 Status                // 0 = Cut channel
                                    // 1 = Do nothing
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This sets information about the channel.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Volume != 0xFFFF ) {

            MChanRecVol1[Channel] = Volume;
        }

        if ( Pan != 0xFF ) {

            MChanRecPan1[Channel] = Pan;
        }

        if ( Status == 0 ) {

            MChanRecSmp4[Channel] |= 128;
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_ChannelGet
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_ChannelGet (
        uint8 Channel,          // Channel to get info from
        uint8 * AWP_Volume,     // Area to fill out with volume
        uint8 * AWP_Pan,        // Area to fill out with panning position
        uint8 * AWP_Status      // Area to fill out with status
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This receives information about the specified channel.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        *AWP_Volume = MChanRecVol1[Channel];
        *AWP_Pan = MChanRecPan1[Channel];
        if ( MChanRecSmp4[Channel] & 512 ) {

            *AWP_Status = ( ~MChanRecSmp4[Channel] & 64 ) >> 6;

        } else {

            *AWP_Status = 2;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_GetParams
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_GetParams (Playback_Parameters * AWP_InfoTable) {

        AWP_InfoTable->MasterVolume = MasterVolume;
        AWP_InfoTable->PlaybackHZ = PlaybackHZ;
        AWP_InfoTable->Flags = MixingFlags;
        AWP_InfoTable->Playing = Playing;
        AWP_InfoTable->Order = CurrOrder;
        AWP_InfoTable->Row = CurrRow;
        AWP_InfoTable->Separation = Separation;
        AWP_InfoTable->Balance = Balance;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_Erase
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_Erase (
        uint8 * location,   // location of buffer
        uint32 amount        // Amount of bytes to clear
        ) {

        ErasePCMBuffer ( location, amount );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Seek_GetLength
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Seek_GetLength (Seek_LengthTimes * location) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 PlayingBackup;
        uint8 ReturnValue;

        // АБВллллллллллллл CODE лллллллллллллВБА

        PlayingBackup = Playing;

        // Get the length of the song
        ReturnValue = GetSongLength ( location );

        Playing = PlayingBackup;

        return (ReturnValue);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Seek_ReSeek
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Seek_ReSeek (
        uint32 action,
        uint32 * length
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 PlayingBackup;
        uint8 ReturnValue;

        // АБВллллллллллллл CODE лллллллллллллВБА

        PlayingBackup = Playing;

        ReturnValue = ReSeek (action, length);

        Playing = PlayingBackup;

        return (ReturnValue);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Seek_Mix
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 Seek_Mix ( uint32 bytes ) {

        return ( SeekMix ( bytes ) );

}
