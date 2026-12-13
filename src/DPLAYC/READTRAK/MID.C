// Middle layer track reading commands (MID.C)
// CHECKED



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTMarkAndCheckRow
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTMarkAndCheckRow () {

        // Mark the current row, but if it was already marked, erase all marks
        // and stop the song if looping is off

        if ( RTMarkRow () ) {

            RTLoopAction ();

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoRow_AdjustOrder
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DoRow_AdjustOrder () {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Seek the next order with a valid pattern

        for (;;) {

            if ( CurrOrder < variablesptr->SOL ) {

                CurrPattern = variablesptr->POL[CurrOrder];

                if ( CurrPattern == 65534 ) {
                    CurrOrder++;
                    continue;
                }

                if ( CurrPattern != 65535 ) {
                    break;
                }

            }

            // Set the restart order
            CurrOrder = variablesptr->RO;

            // Check if safe (if there are any actual patterns between here and
            // the next 65535 or overflow)

            for (;;) {

                if (    (CurrOrder >= variablesptr->SOL) ||
                        (variablesptr->POL[CurrOrder] == 65535)
                        ) {

                    Playing &= ~1;
                    return;
                }

                if ( variablesptr->POL[CurrOrder] < 65533 ) { break; }

                CurrOrder++;

            }

            // It survived the test...  Reset CurrOrder
            CurrOrder = variablesptr->RO;

            CurrPattern = variablesptr->POL[CurrOrder];

        }

        RTBackupRowFlags ();

        LoopBeginRow = -1;
        LoopBackTimes = 0;
        LoopBackFlag = 0;

        if ( VersionEmulation >= 2 ) {
            LoopBeginRow = 0;
            LoopIRDetect = 0;
        }

        CalcRowPointers();

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ProcessEvent
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ProcessEvent (
        uint32 Track         // Track to process an event on
        ) {

        // Return value:    TRUE = Fail
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 ReturnValue;
        uint8 * EndOfTrackData;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Process the event found on track ESI and advance the pointer

        CMDPrefix = 0;
        CMDMIDIPrefix = 255;

        ReturnValue = InitializeCommand (
                *TrackPointer[Track] & 127,
                Track
                );

        if ( ReturnValue & 1 ) { return; }

        // Call RTLoopAction if the command demanded loop action

        if ( ReturnValue & 2 ) {
            RTLoopAction ();
        }

        // Adjust TrackPointer if it overflowed

        EndOfTrackData = TrackData[Track]->PTED + TrackData[Track]->STED;

        if ( TrackPointer[Track] < EndOfTrackData ) {

            TrackRowsLeft[Track] = *TrackPointer[Track];
            TrackPointer[Track]++;

        } else {

            TrackPointer[Track] = 0;
            TrackData[Track] = 0;
            TrackTicksLeft[Track] = -1;
            TrackRowsLeft[Track] = -1;

        }

        return;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ProcessEventSeek
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void ProcessEventSeek (
        uint32 Track         // Track to process an event on
        ) {

        // Return value:    TRUE = Fail
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 ReturnValue;
        uint8 * EndOfTrackData;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Process the event found on track ESI and advance the pointer

        CMDPrefix = 0;
        CMDMIDIPrefix = 255;

        ReturnValue = InitializeSeekCommand (
                *TrackPointer[Track] & 127,
                Track
                );

        if ( ReturnValue & 1 ) { return; }

        // Call RTLoopAction if the command demanded loop action

        if ( ReturnValue & 2 ) {
            RTLoopAction ();
        }

        // Adjust TrackPointer if it overflowed

        EndOfTrackData = TrackData[Track]->PTED + TrackData[Track]->STED;

        if ( TrackPointer[Track] < EndOfTrackData ) {

            TrackRowsLeft[Track] = *TrackPointer[Track];
            TrackPointer[Track]++;

        } else {

            TrackPointer[Track] = 0;
            TrackData[Track] = 0;
            TrackTicksLeft[Track] = -1;
            TrackRowsLeft[Track] = -1;

        }

        return;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SkipEvent
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void SkipEvent (
        uint32 Track         // Track to process an event on
        ) {

        // skip the event found on track ESI and advance the pointer

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSize;
        uint8 * EndOfTrackData;

        // АБВллллллллллллл CODE лллллллллллллВБА


        for (;;) {

            if ( (*TrackPointer[Track] & 127) < 123 ) {
                break;
            }

            TrackPointer[Track]++;

        }

        CommandSize = TrackPointer[Track][0] >> 7;
        CommandSize |= (TrackPointer[Track][1] >> 6) & 2;

        if ( CommandSize == 3 ) {
            CommandSize = 4;
        }

        TrackPointer[Track] += CommandSize + 3;

        EndOfTrackData = TrackData[Track]->PTED + TrackData[Track]->STED;

        if ( TrackPointer[Track] < EndOfTrackData ) {

            TrackRowsLeft[Track] = *TrackPointer[Track];
            TrackPointer[Track]++;

        } else {

            TrackPointer[Track] = 0;
            TrackData[Track] = 0;
            TrackTicksLeft[Track] = -1;
            TrackRowsLeft[Track] = -1;

        }

        return;

}

