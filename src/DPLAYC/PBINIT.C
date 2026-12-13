// Routines pertaining to the initialization of the player (DAM exclusive)
// CHECKED



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Playback_ResetSound
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Playback_ResetSound () {

        // Silence all channels and restore defaults

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 TotalTrackCounter;
        uint8 DescriptTrackCounter;
        uint32 LoopCounter;
        uint32 CurrentTrack;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Erase all channel records

        ChanRecClear ();

        // Reset mixing channel physics

        #define EraseMCP( ArrayName )           \
            memset ( ArrayName, 0, sizeof(ArrayName) )

        EraseMCP ( MChanDisplacement );
        EraseMCP ( MChanVelocity );
        EraseMCP ( MChanAcceleration );
        EraseMCP ( MChanCurrentVolume );
        EraseMCP ( MChanDestVolume );
        EraseMCP ( MChanDeltaVolume );
        EraseMCP ( MChanLastOutput );

        memset (
                MChanDataReady,
                255,
                sizeof (MChanDataReady)
                );

        // Restore default volumes to TrackRec0

        TotalTrackCounter = TrackMax.Size - 1;
        DescriptTrackCounter = variablesptr->AT;

        if ( DescriptTrackCounter > TotalTrackCounter ) {
            DescriptTrackCounter = TotalTrackCounter;
        }

        CurrentTrack = 0;

        for ( LoopCounter = DescriptTrackCounter+1 ; LoopCounter > 0 ; LoopCounter-- ) {

            TrackRec0 [CurrentTrack] = variablesptr->PITV [CurrentTrack];
            CurrentTrack++;
            TotalTrackCounter--;

        }

        // Any tracks existing which are not specified in the init volume list?

        for ( LoopCounter = (BYTE)(TotalTrackCounter+1) ; LoopCounter > 0 ; LoopCounter-- ) {

            TrackRec0 [CurrentTrack] = 128;
            CurrentTrack++;

        }

        // Set "note to slide to" to 255

        memset (
                TrackRecCCm7,
                255,
                TrackMax.Size
                );

        // Set sound enabled for Ixy

        for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

            TrackRecCCm3 [CurrentTrack] |= 32;

        }

        // Restore default panning to TrackRec4

        TotalTrackCounter = TrackMax.Size - 1;
        DescriptTrackCounter = variablesptr->AT;

        if ( DescriptTrackCounter > TotalTrackCounter ) {
            DescriptTrackCounter = TotalTrackCounter;
        }

        CurrentTrack = 0;

        for ( LoopCounter = DescriptTrackCounter+1 ; LoopCounter > 0 ; LoopCounter-- ) {

            TrackRec4 [CurrentTrack] = variablesptr->PITP [CurrentTrack];
            CurrentTrack++;
            TotalTrackCounter--;

        }

        // Any tracks existing which are not specified in the init panning list?

        for ( LoopCounter = (BYTE)(TotalTrackCounter+1) ; LoopCounter > 0 ; LoopCounter-- ) {

            TrackRec4 [CurrentTrack] = 64;
            CurrentTrack++;

        }


        // Now set TrackRec1 flags

        for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

            if ( variablesptr->PTS [CurrentTrack] & 32 ) {
                TrackRec1 [CurrentTrack] = 1;
            } else {
                TrackRec1 [CurrentTrack] = 0;
            }

        }

        // Clear command memory

        memset (
                TrackRecCom1,
                0,
                CommandMemoryMax.Size * TrackMax.Size * 4
                );


        // Set all channels to the default global effects

        if ( globeffdefptr != NULL ) {
            // Set each channel according to the global effects defaults object

            // PUT CODE HERE SOME TIME

        } else {

            // Set each channel to output to effect #0 at vol 128

            for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

                TrackRecEff1ACS (CurrentTrack, 0) = 0;
                TrackRecEff2ACS (CurrentTrack, 0) = 128;

                for ( LoopCounter = 1 ; LoopCounter < GlobalEffectsMax.Size ; LoopCounter++ ) {
                    TrackRecEff1ACS (CurrentTrack, LoopCounter) = 0;
                    TrackRecEff2ACS (CurrentTrack, LoopCounter) = 0;
                }

            }

        }

        // Set all virtual channels to "unused"

        for ( LoopCounter = 0 ; LoopCounter < MChanMax.Size ; LoopCounter++ ) {
            MChanRecSmp4 [LoopCounter] = 64;
        }

        // Now set the tempo/speed to the default
        CurrSpeed = variablesptr->IS;
        CurrTempo = variablesptr->IT;

        TicksLeft = CurrSpeed;

        CloxelsLeft = 0;
        TocksLeft = 0;

        BreakCode.Row = 0;
        BreakCode.Order = 0;
        RowDelay.Left = 0;
        RowDelay.Init = 0;
        LoopBeginRow = -1;
        LoopBackTimes = 0;
        LoopBackFlag = 0;

        // Cloxels=(Hz*clockdiv)/1000

        Cloxels = ((uint64)(PlaybackHZ * ClockDiv) << 16) / 1000;

        // Tocks= (ClockDiv*94371840000)/tempo

        Tocks = ( (ClockDiv << 16) * (uint64)1440000 ) / CurrTempo;

        // Set global volumes & CurrPanSep to their defaults

        CurrModuleVolume = variablesptr->IMV;
        CurrGlobalVolume = variablesptr->IGV;
        VolumeFactor.Current = variablesptr->IVF;
        VolumeFactor.NextFrame = variablesptr->IVF;
        CurrPanSep = variablesptr->IPS;

        VersionEmulation = variablesptr->F3 >> 5;

        if ( VersionEmulation >= 2 ) {
            LoopBeginRow = 0;
            LoopIRDetect = 0;
        }

        // Zero out the row flags

        if ( RowFlags != NULL ) {
            memset (
                    &RowFlags[variablesptr->SOL],
                    0,
                    RowFlagsSize
                    );

            RTBackupRowFlags ();
            RTMarkRow ();
            TrackFast.Process = TrackMax.Size;
            TrackFast.Decrease = TrackMax.Size;
       }

}
