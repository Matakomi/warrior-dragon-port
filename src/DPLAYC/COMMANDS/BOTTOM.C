// Bottom layer Command routines (BOTTOM.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetCMDData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GetCMDData (
        uint32 Track         // Track to get CMD Data from
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 DataSize;
        uint8 * CMDDataPtr;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDNoteToAffect = TrackPointer[Track][1] & 127;

        DataSize = TrackPointer[Track][0] >> 7;
        DataSize |= ( TrackPointer[Track][1] >> 6 ) & 2;

        if ( DataSize == 3 ) {
            DataSize = 4;
        }

        CMDDataSize = DataSize;

        // Figure out how long this should last
        CMDRowsToLast = TrackPointer[Track][2];
        CMDTicksToLast = 0;

        TrackPointer[Track] += 3;

        CMDDataPtr = CMDData.byte;
        CMDData.dword = 0;

        for ( ; DataSize > 0 ; DataSize-- ) {

            *CMDDataPtr = *TrackPointer[Track];
            TrackPointer[Track]++;
            CMDDataPtr++;

        }


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetOldData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GetOldData (
        uint32 Track,        // Track of command
        uint8 Command        // Command to process
        ) {

        // To be called after GetCMDData.  Retrieves appropriate data from
        // memory slots for unspecified information, and stores appropriate
        // data for specified information.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSlot;
        uint32 OldData;
        uint32 OldDataMask;
        uint8 * WriteSlotInfo;
        uint16 SlotsToWriteTo;
        uint32 SpecifiedData;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CommandSlot = ReadCMDMapBuffer[Command];
        OldData = 0;

        if ( CommandSlot != 0xFF ) {

            OldData = TrackRecCom1ACS ( Track, CommandSlot );

        }

        // OldData is now the old data.  Get a bitmask of what wasn't specified

        OldDataMask = ~DataSizeMaskTable[CMDDataSize];

        // Zero out what wasn't specified in CMDData
        CMDData.dword &= DataSizeMaskTable[CMDDataSize];
        SpecifiedData = CMDData.dword;

        // Keep what wasn't specified in OldData
        OldData &= OldDataMask;
        CMDData.dword |= OldData;

        // Now AND all write-to data records by OldDataMask and OR them
        // by SpecifiedData

        WriteSlotInfo = WriteCMDMapRef[Command];

        if ( WriteSlotInfo == NULL ) { return; }

        SlotsToWriteTo = *WriteSlotInfo;

        for ( ; SlotsToWriteTo > 0 ; SlotsToWriteTo-- ) {

            WriteSlotInfo++;
            TrackRecCom1ACS ( Track, *WriteSlotInfo ) &= OldDataMask;
            TrackRecCom1ACS ( Track, *WriteSlotInfo ) |= SpecifiedData;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CheckSample
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

sample * CheckSample (
        uint16 Sample         // Sample to search for
        ) {

        // Check for sample (used by other commands).

        // This checks if the sample exists.  It returns a pointer to the
        // sample, or NULL if the sample does not exist.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Search for sample, check if exists

        for ( CurrentSample = 0 ; CurrentSample < sampamount ; CurrentSample++ ) {

            if ( samplistptr[CurrentSample]->SN == Sample ) {
                return samplistptr[CurrentSample];
            }

        }

        return NULL;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NoteCut
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void NoteCut (
        uint32 MChan             // Mixing channel to cut note on
        ) {

        // Perform "note cut" for channel MChan

        if ( (MChanRecSmp4[MChan] & 128+512) == 0 ) {

            MChanRecSmp4[MChan] |= 128;

        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MChanNoteCut
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void MChanNoteCut (
        uint32 MChan             // The mixing channel to cut
        ) {

        NoteCut ( MChan );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ReRouter
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 ReRouter (
        uint32 Track,        // Track of the command
        void Handler (      // Function to call
            uint32 MChan         // Mixing channel
            )
        ) {

        // Reroutes track commands to channel commands according to prefix.

        // Return value:  Actual amount of channels called.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 ReRouterCount;
        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        ReRouterCount = 0;

        // Check for prefixes before deciding how to reroute

        if ( (CMDPrefix & 3) == 0 ) {

            // Specified Note

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( MChanRecFrq1[MChan] == CMDNoteToAffect ) {

                        if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                            Handler ( MChan );
                            ReRouterCount++;

                        }
                    }
                }
            }

            return (ReRouterCount);
        }

        if ( CMDPrefix & 1 ) {

            // All Notes

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                        Handler ( MChan );
                        ReRouterCount++;
                    }
                }
            }

            return (ReRouterCount);
        }

        // Affect the last note.

        if ( TrackRec1[Track] & 2 ) {

            Handler ( TrackRec2[Track] );
            ReRouterCount++;

        }

        return (ReRouterCount);

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ChannelTree
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 ChannelTree (
        uint32 Track         // Track of the command
        ) {

        // Counts how many channels a command applies to.

        // Return value:  Actual amount of channels applying.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 ReRouterCount;
        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        ReRouterCount = 0;

        // Check for prefixes before deciding how to reroute

        if ( (CMDPrefix & 3) == 0 ) {

            // Specified Note

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( MChanRecFrq1[MChan] == CMDNoteToAffect ) {

                        if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                            ReRouterCount++;

                        }
                    }
                }
            }

            return (ReRouterCount);
        }

        if ( CMDPrefix & 1 ) {

            // All Notes

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                        ReRouterCount++;
                    }
                }
            }

            return (ReRouterCount);
        }

        // Affect the last note.

        if ( TrackRec1[Track] & 2 ) {

            ReRouterCount++;

        }

        return (ReRouterCount);

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MChanStopMixing
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void MChanStopMixing (
        uint32 MChan             // Mixing channel to stop mixing on
        ) {

        // Stop mixing on channel MChan (because it can no longer mix properly)

        MChanRecSmp4[MChan] |= 128;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MChanFree
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void MChanFree (
        uint32 MChan         // Channel to free
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 OwningTrack;
        uint32 CurrentCommand;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // This frees channel MChan so that it will be free for other usage

        MChanVelocity[MChan].Left = 0;
        MChanVelocity[MChan].Right = 0;
        MChanAcceleration[MChan].Left = 0;
        MChanAcceleration[MChan].Right = 0;
        MChanCurrentVolume[MChan].Left = 0;
        MChanCurrentVolume[MChan].Right = 0;
        MChanDestVolume[MChan].Left = 0;
        MChanDestVolume[MChan].Right = 0;

        MChanRecSmp4[MChan] |= 64+128;

        if ( MChanRecSmp4[MChan] & 512 ) {
            // If External, do nothing
            return;
        }


        // If the owning track had this channel as a last channel, disable
        // "last channel"

        OwningTrack = MChanRec0 [MChan];

        if ( TrackRec2 [OwningTrack] == MChan ) {
            TrackRec1 [OwningTrack] &= ~2;
        }

        // Erase all resident commands for the channel

        for ( CurrentCommand = 0 ; CurrentCommand < CommandsMax.Size ; CurrentCommand++ ) {

            MChanRecCom1ACS ( MChan, CurrentCommand ) = 0;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindFreeMChan
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 FindFreeMChan () {

        // Find a free mixing channel and return it

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 MChan;
        uint32 QuietestMChan;
        uint32 QuietestVolume;
        uint32 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // FIRST PASS:  LOOK FOR UNUSED CHANNEL

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            if ( MChanRecSmp4[MChan] & 64 ) {
                return ( MChan );
            }

        }

        // SECOND PASS:  LOOK FOR NOT MIXING CHANNEL

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            if ( MChanRecSmp4[MChan] & 128 ) {
                goto FindFreeMChan_Found;
            }

        }

        // THIRD PASS:  SEEK CHANNEL WITH SMALLEST FINAL VOLUME

        QuietestMChan = 0;
        QuietestVolume = 0xFFFFFFFF;

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            Volume = TrackRec0[ MChanRec0[MChan] ];
            Volume *= MChanRecVol1 [MChan];
            Volume *= MChanRecVol2 [MChan];

            if ( Volume < QuietestVolume ) {
                QuietestVolume = Volume;
                QuietestMChan = MChan;
            }

        }

        MChan = QuietestMChan;

FindFreeMChan_Found:

        MChanFree ( MChan );

        return MChan;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SaveCommand_SaveToChannel      ( used by:  SaveCommand )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 SaveCommand_SaveToChannel (
        uint32 MChan,        // Channel to save command to
        uint8 CommandType    // Type of command to save
        ) {

        // Return Value:    TRUE = Failure
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CommandSeek;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for (;;) {

            CommandSeek = 0;

            for ( CommandSeek = 0 ; CommandSeek < CommandsMax.Size ; CommandSeek++ ) {

                if ( MChanRecCom1ACS (MChan, CommandSeek) == 0 ) {

                    // Hooray, this one is clear!

                    // Set command type
                    MChanRecCom1ACS (MChan, CommandSeek) = CommandType;

                    // Set command attribute
                    MChanRecCom2ACS (MChan, CommandSeek) = CMDData.dword;

                    // Set rows left
                    MChanRecCom5ACS (MChan, CommandSeek) = CMDRowsToLast;

                    // Set ticks left
                    MChanRecCom6ACS (MChan, CommandSeek) = CMDTicksToLast;

                    return FALSE;

                }

            }

            // Hmm, none found.  Increase CommandsMax and adjust chanrec size.

            CommandsMax.Size += 4;

            if ( ChanRecAdjust () ) {
                return TRUE;
            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SaveCommand
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 SaveCommand (
        uint32 Track,        // Track to save command to
        uint8 CommandType    // Type of command to save
        ) {

        // Reserves a space for a command (if no space, expands channel
        // records) and sets the appropriate "time left" variables

        // Return Value:    TRUE = Failure
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Check for prefixes before deciding new ESI's to use

        if ( (CMDPrefix & 3) == 0 ) {

            // Specified Note

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( MChanRecFrq1[MChan] == CMDNoteToAffect ) {

                        if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                            if ( SaveCommand_SaveToChannel (
                                    MChan,
                                    CommandType
                                    ) ) {
                                        return TRUE;
                            }
                        }
                    }
                }
            }

            return FALSE;
        }

        if ( CMDPrefix & 1 ) {

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( (MChanRecSmp4[MChan] & 64) == 0 ) {

                        if ( SaveCommand_SaveToChannel (
                                MChan,
                                CommandType
                                ) ) {
                                    return TRUE;
                        }
                    }
                }
            }
            return FALSE;

        }

        // Affect the last note.

        if ( TrackRec1[Track] & 2 ) {

            return ( SaveCommand_SaveToChannel (
                        TrackRec2[Track],
                        CommandType
                        ) );

        }

        return FALSE;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SaveGCommand
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 SaveGCommand (
        uint8 CommandType    // Type of command to save
        ) {

        // Reserves a space for a command (if no space, expands channel
        // records) and sets the appropriate "time left" variables

        // Return Value:    TRUE = Failure
        //                  FALSE = Success

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CommandSeek;

        // АБВллллллллллллл CODE лллллллллллллВБА


        for (;;) {

            for ( CommandSeek = 0 ; CommandSeek < GCommandsMax.Size ; CommandSeek++ ) {

                if ( GCommands1[CommandSeek] == 0 ) {

                    // This command slot is empty HOORAY!

                    GCommands1[CommandSeek] = CommandType;

                    GCommands2[CommandSeek] = CMDData.dword;

                    GCommands5[CommandSeek] = CMDRowsToLast;
                    GCommands6[CommandSeek] = CMDTicksToLast;

                    return FALSE;

                }

            }

            // Hmm, none found.  Increase CommandsMax and adjust chanrec size.

            GCommandsMax.Size += 4;
            if ( ChanRecAdjust() ) {
                return TRUE;
            }
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITEmulationApplyLimit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 ITEmulationApplyLimit (
        uint32 Period
        ) {

        // This applies the appropriate limit action for a period

        // Return value:  New period.  0 means MixStop is required.

        if ( (variablesptr->F1 & (64+32)) == 0 ) {

            return ( Period & 65535 );

        }

        if ( (variablesptr->F1 & (64+32)) == 32 ) {

            // Stop the sound if Period is negative.
            if ( (sint32)Period > 0 ) {

                return ( Period );

            }

            return 0;
        }

        // Truncate the pitch if Period is above 65535.

        if ( (sint32)Period < 1 ) {

            return 1;

        }

        if ( Period > 65535 ) {

            return 65535;

        }

        return ( Period );

}
