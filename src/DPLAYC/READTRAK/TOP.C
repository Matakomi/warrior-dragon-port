// Top layer (externally interfacing) track reading functions (TOP.C)
// CHECKED


/*                         Pseudocode for playback:

    TRACKADVANCE:
 If TrackPointer=0 then quit.
 Check if the next event falls within the bounds of the track's size.  If not,
 set TrackPointer to zero, and set TrackTicksLeft and TrackRowsLeft to -1.
 Read the delta time for the next event.  Store the Delta ticks and delta rows
 into TrackTicksLeft and TrackRowsLeft respectively.  Set TrackPointer to
 point to the command data found just after the delta time.

    PROCESSEVENT:
 If TrackPointer=0 then quit.
 Read the command data from the track and set the channel records accordingly.
 Then set TrackPointer to the delta time for the next event, and call
 TRACKADVANCE.

    Starting a pattern:
 Set TrackPointer to the start of each track.  If the track doesn't exist,
 set TrackPointer to zero and TrackTicksLeft and TrackRowsleft to -1.
 Call TRACKADVANCE.  Process the first tick.

    Each tick:
 Check if for any track both TrackTicksLeft and TrackRowsLeft are zero.  If
 they are both zero, call PROCESSEVENT.  Keep doing this until they are zero
 for no track.  Then, decrease TicksLeft.

    If TicksLeft=0:
 First, make sure there are no tick overflows.  Go through to each track
 whose TrackPointer > 0 and whose TrackRowsLeft=0 and keep calling
 PROCESSEVENT until either TrackPointer=0 or TrackRowsLeft > 0.
 Next, go through each track whose TrackPointer > 0 and decrease
 TrackRowsLeft.

    If TicksLeft>0:
 Go through to each track whose TrackPointer > 0 and whose TrackRowsLeft = 0
 and decrease TrackTicksLeft.                                       */



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// UpdateTrackPosition
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void UpdateTrackPosition () {

        CalcRowPointers ();

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoTick
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// This reads a tick from a track and advances the tick counter.

void DoTick () {

        // Return value:        TRUE = Failure
        //                      FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 TrackFastCounter;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Check if for any track both TrackTicksLeft and TrackRowsLeft are
        // zero.  If they are both zero, call PROCESSEVENT.  Keep doing this
        // until they are zero for no track.  Then, decrease TicksLeft.

        FlushResidentLocalCommands ();
        FlushResidentGlobalCommands ();

        if ( TrackFast.Process > 0 ) {

            TrackFastCounter = 0;
            Track = 0;

            for ( ;; ) {

                if ( TrackPointer[Track] != NULL ) {

                    if ( TrackRowsLeft[Track] == 0 ) {

                        TrackFastCounter = Track;

                        if ( TrackTicksLeft[Track] == 0 ) {

                            ProcessEvent (Track);
                            RTFixVolume ();
                            continue;
                        }
                    }
                }

                Track++;
                if ( Track >= TrackFast.Process ) { break; }

            }

            TrackFast.Process = TrackFastCounter + 1;

        }

        DoResidentLocalCommands ();
        DoResidentGlobalCommands ();

        TicksLeft--;

        RTEveryTick ();

        // Check if RowDelay > 0.  If so, don't increase row.

        if ( RowDelay.Left == 0 ) {

            if ( TicksLeft <= 0 ) {
                DoRow();
                return;
            }

        } else {

            if ( TicksLeft <= 0 ) {
                TicksLeft = CurrSpeed;
                RowDelay.Left--;
            }

        }

        // Go through to each track whose TrackPointer > 0 and whose
        // TrackRowsLeft = 0 and decrease TrackTicksLeft.

        if ( TrackFast.Decrease > 0 ) {

            TrackFastCounter = 0;

            for ( Track = 0 ; Track < TrackFast.Decrease ; Track++ ) {

                if ( TrackPointer[Track] != NULL ) {

                    if ( TrackRowsLeft[Track] == 0 ) {

                        TrackTicksLeft[Track]--;
                        TrackFastCounter = Track;
                    }
                }
            }

            TrackFast.Decrease = TrackFastCounter + 1;
        }

        return;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoTick_Seek
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// This reads a tick from a track and advances the tick counter.

void DoTick_Seek () {

        // Return value:        TRUE = Failure
        //                      FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 TrackFastCounter;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Check if for any track both TrackTicksLeft and TrackRowsLeft are
        // zero.  If they are both zero, call PROCESSEVENT.  Keep doing this
        // until they are zero for no track.  Then, decrease TicksLeft.

        FlushResidentLocalCommands ();

        if ( TrackFast.Process > 0 ) {

            TrackFastCounter = 0;
            Track = 0;

            for ( ;; ) {

                if ( TrackPointer[Track] != NULL ) {

                    if ( TrackRowsLeft[Track] == 0 ) {

                        TrackFastCounter = Track;

                        if ( TrackTicksLeft[Track] == 0 ) {

                            ProcessEventSeek (Track);
                            continue;

                        }
                    }
                }

                Track++;
                if ( Track >= TrackFast.Process ) { break; }

            }

            TrackFast.Process = TrackFastCounter + 1;

        }

        DoResidentLocalCommands ();

        TicksLeft--;

        RTEveryTick ();

        // Check if RowDelay > 0.  If so, don't increase row.

        if ( RowDelay.Left == 0 ) {

            if ( TicksLeft <= 0 ) {
                DoRow();
                return;
            }

        } else {

            if ( TicksLeft <= 0 ) {
                TicksLeft = CurrSpeed;
                RowDelay.Left--;
            }

        }

        // Go through to each track whose TrackPointer > 0 and whose
        // TrackRowsLeft = 0 and decrease TrackTicksLeft.

        if ( TrackFast.Decrease > 0 ) {

            TrackFastCounter = 0;

            for ( Track = 0 ; Track < TrackFast.Decrease ; Track++ ) {

                if ( TrackPointer[Track] != NULL ) {

                    if ( TrackRowsLeft[Track] == 0 ) {

                        TrackTicksLeft[Track]--;
                        TrackFastCounter = Track;
                    }
                }
            }

            TrackFast.Decrease = TrackFastCounter + 1;
        }

        return;

}
