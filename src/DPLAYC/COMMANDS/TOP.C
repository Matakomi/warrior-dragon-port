// Top layer (externally interfacing) Commands routines (TOP.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// InitializeCommand
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 InitializeCommand (
        uint8 Command,       // Command to initialize
        uint32 Track         // Track to initialize it on
        ) {

        // Return value:    bit 0:  TRUE = Failed
        //                          FALSE = Success
        //                  bit 1:  TRUE = required to clear row flags
        //                          FALSE = not required

        DemandLoopAction = FALSE;

        CMDType = Command;
        CMDJumpTable[Command] ( Track );

        return ( DemandLoopAction << 1 );

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// InitializeSeekCommand
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 InitializeSeekCommand (
        uint8 Command,       // Command to initialize
        uint32 Track         // Track to initialize it on
        ) {

        // Return value:    bit 0:  TRUE = Failed
        //                          FALSE = Success
        //                  bit 1:  TRUE = required to clear row flags
        //                          FALSE = not required

        DemandLoopAction = FALSE;

        CMDType = Command;
        CMDJumpTableSeek[Command] ( Track );

        return ( DemandLoopAction << 1 );
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoResidentGlobalCommands
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DoResidentGlobalCommands () {

        // This calls all active global resident commands controller functions.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CMDSlot;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( CMDSlot = 0 ; CMDSlot < GCommandsMax.Size ; CMDSlot++ ) {

            if ( GCommands1[CMDSlot] != 0 ) {

                // Call resident command code

                CMDType = GCommands1 [CMDSlot];
                RCMDJumpTable[CMDType] ( 0, CMDSlot );

            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DoResidentLocalCommands
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DoResidentLocalCommands () {

        // This calls all active local resident commands' controller functions.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CMDSlot;
        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            for ( CMDSlot = 0 ; CMDSlot < CommandsMax.Size ; CMDSlot++ ) {

                if ( MChanRecCom1ACS ( MChan, CMDSlot ) != 0 ) {

                    // Call resident command code

                    CMDType = MChanRecCom1ACS ( MChan, CMDSlot ) & 127;
                    RCMDJumpTable[CMDType] (
                            MChan,
                            CMDSlot
                            );
                }
            }
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FlushResidentGlobalCommands
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FlushResidentGlobalCommands () {

        // This decreases the rows/ticks left on each active globally resident
        // command and flushes it if it's done.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CMDSlot;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( CMDSlot = 0 ; CMDSlot < GCommandsMax.Size ; CMDSlot++ ) {

            if ( GCommands1[CMDSlot] != 0 ) {

                // Decrease rows left if it's time
                if ( TicksLeft == CurrSpeed ) {

                    if ( GCommands5[CMDSlot] > 0 ) {

                        GCommands5[CMDSlot]--;

                    }
                }

                // Decrease ticks left if it's time
                if ( GCommands5[CMDSlot] == 0 ) {

                    if ( GCommands6[CMDSlot] > 0 ) {

                        GCommands6[CMDSlot]--;
                    }
                }

                // If both ticks left and rows left are zero, free command

                if ( GCommands5[CMDSlot] == 0 ) {

                    if ( GCommands6[CMDSlot] == 0 ) {

                        CMDType = GCommands1[CMDSlot];
                        UCMDJumpTable[CMDType] (
                                0,
                                CMDSlot
                                );
                    }
                }
            }
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FlushResidentLocalCommands
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FlushResidentLocalCommands () {

        // This decreases the rows/ticks left on each active locally resident
        // command and flushes it if it's done.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CMDSlot;
        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            for ( CMDSlot = 0 ; CMDSlot < CommandsMax.Size ; CMDSlot++ ) {

                if ( MChanRecCom1ACS(MChan,CMDSlot) != 0 ) {

                    // Decrease rows left if it's time to

                    if ( TicksLeft == CurrSpeed ) {

                        if ( MChanRecCom5ACS (MChan,CMDSlot) > 0 ) {

                            MChanRecCom5ACS ( MChan, CMDSlot )--;

                        }
                    }

                    // Decrease ticks left if it's time to

                    if ( MChanRecCom5ACS (MChan,CMDSlot) == 0 ) {

                        if ( MChanRecCom6ACS (MChan,CMDSlot) > 0 ) {

                            MChanRecCom6ACS ( MChan, CMDSlot )--;
                        }
                    }

                    // If both ticks left and rows left are zero, free command

                    if ( MChanRecCom5ACS (MChan,CMDSlot) == 0 ) {

                        if ( MChanRecCom6ACS (MChan,CMDSlot) == 0 ) {

                            CMDType = MChanRecCom1ACS ( MChan, CMDSlot );
                            UCMDJumpTable[CMDType] (
                                    MChan,
                                    CMDSlot
                                    );

                        }
                    }
                }
            }
        }

}

