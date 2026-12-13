// Bottom layer track reading functions (BOTTOM.C)
// CHECKED



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CalcRowPointers
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CalcRowPointers () {

        // Recalculate TrackPointer based on the current tick/row/pattern.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentTrack;
        uint32 CurrentRow;
        uint32 TNP;
        uint8 * PTED;
        uint32 EndOfTrackData;
        uint8 CommandType;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // reset TrackPointer and TrackData

        memset (
                TrackPointer,
                0,
                sizeof ( TrackPointer )
                );

        memset (
                TrackData,
                0,
                sizeof ( TrackData )
                );

        // Go through all tracks in the module and set TrackPointer to point to
        // those which belong to CurrPattern

        for ( CurrentTrack = 0 ; CurrentTrack < trackamount ; CurrentTrack++ ) {

            if ( tracklistptr[CurrentTrack] ) {

                if ( tracklistptr[CurrentTrack]->APN == CurrPattern ) {

                    TNP = tracklistptr[CurrentTrack]->TNP;
                    if ( TNP < TrackMax.Size ) {

                        PTED = tracklistptr[CurrentTrack]->PTED;
                        if ( PTED ) {

                            TrackData[TNP] = tracklistptr[CurrentTrack];
                            TrackPointer[TNP] = PTED;

                        }
                    }
                }
            }
        }

        for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

            CurrentRow = 0;

            if ( TrackData[CurrentTrack] == NULL ) {
                goto CalcRowPointers_Derailed;
            }

            EndOfTrackData = (uint32)TrackData[CurrentTrack]->PTED;
            EndOfTrackData += TrackData[CurrentTrack]->STED;

            // EndOfTrackData is the first point which should never be reached

            for ( ;; ) {

                if ( (uint32)TrackPointer[CurrentTrack] >= EndOfTrackData ) {
                    goto CalcRowPointers_Derailed;
                }

                CurrentRow += *TrackPointer[CurrentTrack];

                TrackPointer[CurrentTrack]++;

                if ( CurrentRow >= CurrRow ) { break; }

                // Still got more to go, skip past this command and check next
                for (;;) {

                    CommandType = *TrackPointer[CurrentTrack];
                    TrackPointer[CurrentTrack]++;

                    // If CommandType is a prefix, go back and get another one
                    if ( (CommandType & 127) < 16 ) { break; }

                    if ( (CommandType & 127) < 32 ) { continue; }

                    if ( (CommandType & 127) >= 123 ) { continue; }

                    break;
                }

                // Get size of following data in CommandType
                CommandType >>= 7;
                CommandType |= (*TrackPointer[CurrentTrack] >> 6) & 2;

                if ( CommandType == 3 ) {
                    CommandType = 4;
                }

                TrackPointer [CurrentTrack] += CommandType + 2;

            }

            // Hurray, this is the one we will point to.
            TrackTicksLeft [CurrentTrack] = 0;

            TrackRowsLeft [CurrentTrack] = CurrentRow - CurrRow;

            continue;


CalcRowPointers_Derailed:

            // Oh no!  We've been derailed, there's no more track!!!!!!!!!
            TrackRowsLeft [CurrentTrack] = -1;
            TrackTicksLeft [CurrentTrack] = -1;
            TrackPointer [CurrentTrack] = 0;
            TrackData [CurrentTrack] = 0;

        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTEveryTick
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTEveryTick () {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 TrackQOn[32];      // Flags to say if each track has Qxy
        uint32 LoopCounter;
        uint32 CurrentTrack;
        uint32 CurrentMChan;
        uint32 CurrentCommand;
        uint8 * CurrentCom1Ptr;

        // АБВллллллллллллл CODE лллллллллллллВБА

        VolumeFactor.Current = VolumeFactor.NextFrame;

        // Check if RowDelay.Init > 0.  If so, add RowDelay.Init to "rows left"
        // of all resident commands and set RowDelay.Init to zero.

        if ( RowDelay.Init > 0 ) {

            for ( LoopCounter = 0 ; LoopCounter < CommandsMax.Size * MChanMax.Size ; LoopCounter++ ) {

                MChanRecCom5 [LoopCounter] = RowDelay.Init;

            }

            for ( LoopCounter = 0 ; LoopCounter < GCommandsMax.Size ; LoopCounter++ ) {

                GCommands5 [LoopCounter] = RowDelay.Init;

            }

        }

        RowDelay.Init = 0;

        // If in ST3 mode, check for each track if there is a Qxy.  If not,
        // reset the "ticks left for Qxy" field for the track.

        if ( VersionEmulation <= 2 ) {

            // First, we'll zero out the TrackQOn array

            memset (
                    TrackQOn,
                    0,
                    sizeof ( TrackQOn )
                    );

            // Now we'll set the bits in the TrackQOn array

            CurrentCom1Ptr = MChanRecCom1;  // Current command type to read

            // Loop through for each mixing channel

            for ( CurrentMChan = 0 ; CurrentMChan < MChanMax.Size ; CurrentMChan++ ) {

                // Loop through for each command on that mixing channel

                for ( CurrentCommand = 0 ; CurrentCommand < CommandsMax.Size ; CurrentCommand++ ) {

                    if ( CurrentCom1Ptr[CurrentCommand] == 49 ) {

                        // Set the appropriate bit in TrackQOn
                        CurrentTrack = MChanRec0 [CurrentMChan];

                        TrackQOn[CurrentTrack >> 3] |= 1 << (CurrentTrack & 7);
                        break;

                    }

                }

                CurrentCom1Ptr += CommandsMax.Size;

            }

            // Now we'll go through TrackQOn and reset the "Ticks left for
            // Qxy" field for every ON bit

            for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

                if ( TrackQOn[CurrentTrack >> 3] & (1 << (CurrentTrack & 7)) ) {

                    TrackRecCCm4[CurrentTrack] &= 15;   // Modify Qxy settings

                }
            }
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTBreakCodes
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 RTBreakCodes () {

        // Process break codes

        // Return value:    TRUE = Broke
        //                  FALSE = Did not break

        if ( BreakCode.Row == 0 ) {

            // Only branch order

            if ( BreakCode.Order == 0 ) {

                return FALSE;

            }

            BreakCode.Row = 1;

        }

        LoopBackFlag = 0;
        CurrRow = BreakCode.Row - 1;

        if ( BreakCode.Order == 0 ) {

            BreakCode.Order = CurrOrder + 2;

        }

        CurrOrder = BreakCode.Order - 1;

        BreakCode.Row = 0;
        BreakCode.Order = 0;

        return TRUE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTFixVolume
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTFixVolume () {

        // Fix volume for ST3 emulation to go from 64 to 63

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentTrack;
        uint32 CurrentMChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( VersionEmulation < 3 ) {

            for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

                if ( TrackRec6[CurrentTrack] == 64 ) {

                    TrackRec6[CurrentTrack] = 63;

                }
            }

            for ( CurrentMChan = 0 ; CurrentMChan < MChanMax.Size ; CurrentMChan++ ) {

                if ( MChanRecVol4[CurrentMChan] == 64 ) {

                    MChanRecVol4[CurrentMChan] = 63;
                    MChanRecVol1[CurrentMChan] = (63 * VolumeFactor.Current) >> 7;
                }
            }
        }

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTEveryRow
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTEveryRow () {

        // Stuff that happens every row

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentTrack;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( CurrentTrack = 0 ; CurrentTrack < TrackMax.Size ; CurrentTrack++ ) {

            TrackRecCCm3[CurrentTrack] |= 32;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTBackupRowFlags
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTBackupRowFlags () {

        // Copy a backup of the rowflags of this order

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentPattern;
        uint32 PatternLength;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( CurrOrder < variablesptr->SOL ) {

            CurrentPattern = variablesptr->POL[CurrOrder];

            // Get length of pattern
            PatternLength = 64;     // Assume 64 for now

            memcpy (
                    RowFlagsBackup,
                    RowFlags [CurrOrder],
                    (PatternLength + 7) >> 3
                    );

        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTMarkRow
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 RTMarkRow () {

        // Mark row as "played"

        // Returns:     TRUE = Already marked!
        //              FALSE = Not marked already

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 BitMask;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // Set the row flag for the current position ON.

        if ( CurrOrder < variablesptr->SOL ) {

            // Check the amount of rows in pattern AX to make sure it
            // does not exceed the limit (assume 64 for now)

            if ( CurrRow < 64 ) {

                BitMask = 1 << (CurrRow & 7);

                if ( RowFlags[CurrOrder][CurrRow >> 3] & BitMask ) {
                    return TRUE;
                }

                RowFlags[CurrOrder][CurrRow >> 3] |= BitMask;

            }
        }

        return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RTCopyRowFlags
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RTCopyRowFlags (
        uint32 CopyFrom,         // Row to copy from
        uint32 CopyTo            // Row to copy to
        ) {

        // Copies row flags from backup buffer from row CopyFrom to row CopyTo.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 FlagsToCopy;
        uint8 * SourceFlags;
        uint8 * DestFlags;
        uint8 CurrentMask;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( CopyFrom <= CopyTo ) {

            FlagsToCopy = (CopyTo - CopyFrom) + 1;

            SourceFlags = RowFlagsBackup;
            SourceFlags += CopyFrom >> 3;

            DestFlags = RowFlags[CurrOrder];
            DestFlags += CopyFrom >> 3;

            CurrentMask = 1 << (CopyFrom & 7);

            for ( ; FlagsToCopy > 0 ; FlagsToCopy-- ) {

                // Erase old bit
                *DestFlags &= ~CurrentMask;

                // Set new bit
                *DestFlags |= *SourceFlags & CurrentMask;

                // Advance the bit mask
                CurrentMask <<= 1;

                if ( CurrentMask == 0 ) {
                    CurrentMask = 1;
                    DestFlags++;
                    SourceFlags++;
                }
            }
        }

}


