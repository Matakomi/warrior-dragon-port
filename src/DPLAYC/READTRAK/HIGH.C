// High layer track reading routines (HIGH.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoRow
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DoRow () {

        // Return Value:    TRUE = Failure
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // First, make sure there are no tick overflows.  Go through to each
        // track whose TrackPointer > 0 and whose TrackRowsLeft=0 and keep
        // calling PROCESSEVENT until TrackPointer=0 or TrackRowsLeft > 0.
        // Next, go through each track whose TrackPointer > 0 and decrease
        // TrackRowsLeft.

        for ( Track = 0 ; Track < TrackMax.Size ; Track++ ) {
            for (;;) {

                if ( TrackPointer[Track] == 0 ) { break; }

                if ( TrackRowsLeft[Track] > 0 ) { break; }

                TrackTicksLeft[Track] = 0;

                if ( variablesptr->F1 & 128 ) {

                    ProcessEvent (Track);

                } else {

                    SkipEvent (Track);

                }
            }
        }

        for ( Track = 0 ; Track < TrackMax.Size ; Track++ ) {

            if ( TrackPointer[Track] != NULL ) {
                TrackRowsLeft[Track]--;
            }

        }

        TicksLeft = CurrSpeed;

        TrackFast.Process = TrackMax.Size;
        TrackFast.Decrease = TrackMax.Size;

        if ( LoopBackEmulation23 () ) {
            RTMarkAndCheckRow ();
            return;
        }

        CurrRow++;

        RTEveryRow ();

        if ( RTBreakCodes () ) {
            DoRow_AdjustOrder ();
            RTMarkAndCheckRow ();
            return;
        }

        if ( LoopBackEmulation1 () ) {
            RTMarkAndCheckRow ();
            return;
        }

        if ( CurrRow < 64 ) {       // ASSUME 64 FOR NOW
            RTMarkAndCheckRow ();
            return;
        }

        CurrRow = 0;
        CurrOrder++;

        DoRow_AdjustOrder ();

        RTMarkAndCheckRow ();

        return;

}
