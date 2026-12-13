// Low layer track reading functions (LOW.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LoopBackEmulation23
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 LoopBackEmulation23 () {

        // Return value:    FALSE = Did not loop
        //                  TRUE = Looped

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 OldRow;
        uint32 TrackSeek;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( VersionEmulation == 2 ) {

            // DO LOOPBACK STUFF HERE IN ST3.2/3.21 EMULATION MODE

            if ( LoopBackFlag != 0 ) {

                LoopBackFlag = 0;
                OldRow = CurrRow;
                CurrRow = LoopBeginRow;
                RTCopyRowFlags (
                        CurrRow,
                        OldRow
                        );
                CalcRowPointers ();
                return TRUE;
            }

        }

        if ( VersionEmulation == 3 ) {

            // DO LOOPBACK STUFF HERE IN IT EMULATION MODE

            if ( LoopBackFlag != 0 ) {

                OldRow = CurrRow;

                for ( TrackSeek = 0 ; TrackSeek < TrackMax.Size ; TrackSeek++ ) {

                    if ( TrackRec1[TrackSeek] & 8 ) {

                        CurrRow = TrackRecLoop1[TrackSeek];
                        TrackRec1[TrackSeek] &= ~8;
                    }

                }

                LoopBackFlag = 0;
                RTCopyRowFlags (
                        CurrRow,
                        OldRow
                        );
                CalcRowPointers ();
                return TRUE;
            }

        }
        return FALSE;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LoopBackEmulation1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 LoopBackEmulation1 () {

        // Return value:    FALSE = Did not loop
        //                  TRUE = Looped

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 OldRow;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( VersionEmulation != 2 ) {

            // DO LOOPBACK STUFF HERE IN ST3.01 EMULATION MODE

            if ( LoopBackFlag != 0 ) {

                LoopBackFlag = 0;
                OldRow = CurrRow;
                CurrRow = LoopBeginRow;
                RTCopyRowFlags (
                        CurrRow,
                        OldRow
                        );
                CalcRowPointers ();
                return TRUE;
            }

        }

        return FALSE;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTLoopAction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTLoopAction () {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        Playing |= 4;

        if ( (Playing & 2) == 0 ) {

            Playing &= ~1;

        }

        // Zero out the row flags

        if ( (uint32 *)RowFlags + variablesptr->SOL ) {

            memset (
                    (uint32 *)RowFlags + variablesptr->SOL,
                    0,
                    RowFlagsSize
                    );

            RTMarkRow ();

        }

}
