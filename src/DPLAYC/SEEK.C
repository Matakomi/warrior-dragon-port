// Routines for seeking up the song
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ReSeek
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 ReSeek (uint32 action, uint32 * AWP_Length) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrRowBackup;
        uint32 CurrOrderBackup;
        uint64 TickSamples;
        uint32 CurrentTocks;
        uint64 SamplesCount;
        uint64 LastSamplesCount;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Expects: action = 0  <-- Return amount of bytes only
        //          action = 1  <-- Also seek to proper sample positions
        // Returns: *AWP_Length = Bytes required to get to the current position
        //                        of CurrRow / CurrOrder.
        //          0     <-- Operation successful
        //          1     <-- Operation failed (out of memory)
        //          2     <-- Operation failed (can't seek to position)

        if ( action == 1 ) { goto ReSeek_Mix; }

        CurrRowBackup = CurrRow;
        CurrOrderBackup = CurrOrder;

        if ( variablesptr->SOL ) {

                CurrRow = 0;
                CurrOrder = 0;
                CurrPattern = variablesptr->POL[0];
                UpdateTrackPosition ();

                Playback_ResetSound();

                Playing &= ~3;
                Playing |= 1;

                // First, we have to calculate in samples how much every tick
                // is worth: this value will be 32.32 bit

                // TickSamples = (1 / Tocks) * Cloxels

                TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

                CurrentTocks = Tocks;

                for ( SamplesCount = 0 ;; SamplesCount += TickSamples ) {

                        // Do the tick
                        DoTick_Seek ();

                        if ( (CurrRowBackup == CurrRow) && (CurrOrderBackup == CurrOrder ) ) {
                                *AWP_Length = SamplesCount >> 32;
                                return 0;
                        }

                        // Break if it stopped playing
                        if ( (Playing & 1) == 0 ) { break; }

                        // Recalculate TickSamples if tempo changed
                        if ( CurrentTocks != Tocks ) {

                                // recalculate TickSamples

                                TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

                                CurrentTocks = Tocks;

                        }

                }

        }

        // Failed miserably!

        CurrRow = CurrRowBackup;
        CurrOrder = CurrOrderBackup;

        UpdateTrackPosition ();

        Playback_ResetSound ();

        *AWP_Length = -1;
        return 2;


ReSeek_Mix:

        // This is jumped to if sample position seeking is required

        CurrRowBackup = CurrRow;
        CurrOrderBackup = CurrOrder;

        if ( variablesptr->SOL ) {

                CurrRow = 0;
                CurrOrder = 0;
                CurrPattern = variablesptr->POL[0];
                UpdateTrackPosition ();

                Playback_ResetSound ();

                Playing &= ~3;
                Playing |= 1;

                // First, we have to calculate in samples how much every
                // tick is worth this value will be 32.32 bit

                // TickSamples = (1 / Tocks) * Cloxels

                TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

                CurrentTocks = Tocks;

                LastSamplesCount = 0;

                for ( SamplesCount = 0 ;; SamplesCount += TickSamples ) {

                        // Process a tick
                        DoTick ();

                        if (    (CurrRowBackup == CurrRow) &&
                                (CurrOrderBackup == CurrOrder)
                                ) {
                            *AWP_Length = SamplesCount >> 32;
                            return 0;
                        }

                        // Break if it stopped playing
                        if ( (Playing & 1) == 0 ) { break; }

                        // Recalculate TickSamples if tempo changed
                        if ( CurrentTocks != Tocks ) {

                                // Recalculate TickSamples
                                TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

                                CurrentTocks = Tocks;

                        }

                        BumpAllChannels ( (SamplesCount - LastSamplesCount) >> 32 );
                        LastSamplesCount = SamplesCount;

                }
        }

        // Failed miserably!

        CurrRow = CurrRowBackup;
        CurrOrder = CurrOrderBackup;

        UpdateTrackPosition ();

        Playback_ResetSound ();

        *AWP_Length = -1;
        return 2;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetSongLength
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 GetSongLength (Seek_LengthTimes * AWP_LengthTimes) {

        // This will return the amount of bytes it takes to get to the end in
        // AWP_LengthTimes->ByteLength and the amount of bytes it takes to get
        // to the loopback point in AWP_LengthTimes->ByteLoopBack.  It returns
        // 0 if successful, 1 if there was an error.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint64 TickSamples;
        uint32 CurrentTocks;
        uint64 SamplesCount;

        // АБВллллллллллллл CODE лллллллллллллВБА


        Playing &= ~3;
        Playing |= 1;

        // First, we have to calculate in samples how much every tick is worth.
        // this value will be 32.32 bit

        // TickSamples = (1 / Tocks) * Cloxels

        TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

        SamplesCount = 0;

        CurrentTocks = Tocks;

        for (;;) {

                DoTick_Seek ();

                if ( (Playing & 1) == 0 )  { break; }

                if ( Tocks != CurrentTocks ) {

                        // Recalculate TickSamples

                        TickSamples = ((uint64)0x100000000 / Tocks) * Cloxels;

                        CurrentTocks = Tocks;

                }

                SamplesCount += TickSamples;

        }

        AWP_LengthTimes->ByteLength = SamplesCount >> 32;

        ReSeek (0, &AWP_LengthTimes->ByteLoopBack);

        return 0;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SeekMix
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


uint8 SeekMix ( uint32 BytesToMix ) {

        // This will pretend to mix EDX # of bytes for seeking purposes
        // Returns EAX = 1 if failed, EAX = 0 if success.

        // Adjust "bytes" to "samples"
        BytesToMix >>= ( (MixingFlags & 2) >> 1 ) + (MixingFlags & 1);

        // Must we just skip up external sounds?
        if ( (Playing & 1) == 0 ) {
                BumpAllChannels ( BytesToMix );
                return 0;
        }

        for (;;) {

                if ( CloxelsLeft <= 65535 ) {
                        CloxelsLeft += Cloxels;
                        TocksLeft -= Tocks;

                        for ( ; TocksLeft < 0 ; TocksLeft += 65536 ) {

                                DoTick ();
                        }
                continue;
                }

                if ( BytesToMix < (CloxelsLeft >> 16) ) { break; }

                // Mix CloxelsLeft >> 16 pixels, then go loop back again

                BumpAllChannels ( CloxelsLeft >> 16 );

                BytesToMix -= CloxelsLeft >> 16;
                CloxelsLeft &= 65535;
        }

        // Mix the remaining pixels, then quit

        BumpAllChannels ( BytesToMix );
        CloxelsLeft -= BytesToMix << 16;

        return 0;
}
