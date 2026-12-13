// Module input/output commands
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NewModule
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


uint8 NewModule (uint32 slotno) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // Initializes the slot to point to a new, empty module
        // Returns 0 if successful, 1 if fail

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 * MainPointers;
        songvariables * NewSongVariables;
        globaleffect * NewGlobalEffect;
        effectmodule * NewEffectModule;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Allocate main pointers

        MainPointers = MemServe_Allocate (
                MemoryList,
                32,
                4,
                TRUE
                );
        if ( MainPointers == 0 ) { return 1; }

        slot[slotno] = MainPointers;

        MainPointers[0] = 0;

        // Allocate and set up "song variables"

        NewSongVariables = MemServe_Allocate (
                MemoryList,
                sizeof (songvariables) + 48 + 2,
                4,
                TRUE
                );
        if ( NewSongVariables == NULL ) {
            MemServe_FlushTemp ( MemoryList );
            return 1;
        }

        MainPointers[1] = (uint32)NewSongVariables;

        // Copy template new song variables to the new song variables
        memcpy (
                NewSongVariables,
                &NewSongVariablesTemplate,
                sizeof (songvariables)
                );

        // Set pointers
        NewSongVariables->PITV = (uint8 *)NewSongVariables + sizeof (songvariables);
        NewSongVariables->PITP = (uint8 *)NewSongVariables + sizeof (songvariables) + 16;
        NewSongVariables->PTS = (uint8 *)NewSongVariables + sizeof (songvariables) + 32;
        NewSongVariables->POL = (uint16 *) ((uint8 *)NewSongVariables + sizeof (songvariables) + 48);
        NewSongVariables->PCMM = NULL;

        // Set order

        NewSongVariables->POL[0] = 65535;

        // Set initial track volumes
        memset (
                NewSongVariables->PITV,
                128,
                16
                );

        // Set initial panning positions
        memset (
                NewSongVariables->PITP,
                64,
                16
                );

        // Set initial track status
        memset (
                NewSongVariables->PTS,
                16,
                16
                );


        // Set up the rest of Main Pointers
        MainPointers[2] = 0;    // Amount of instruments
        MainPointers[3] = 0;    // Amount of samples
        MainPointers[4] = 0;    // Amount of track data objects
        MainPointers[5] = 1;    // Amount of global effects
        MainPointers[7] = 0;    // Pointer to "Global Effects Defaults"

        // Set up that one global effect

        NewGlobalEffect = MemServe_Allocate (
                MemoryList,
                27,
                4,
                TRUE
                );
        if ( NewGlobalEffect == NULL ) {
            MemServe_FlushTemp ( MemoryList );
            return 1;
        }

        MainPointers[6] = (uint32)NewGlobalEffect;

        NewGlobalEffect->ED = 0;        // Effect definition
        NewGlobalEffect->AM = 1;        // Amount of modules
        NewGlobalEffect->F = 0;         // Flags

        // Find the address of that global effect's module
        NewEffectModule = (void *)((globaleffect *)NewGlobalEffect + 1);

        NewGlobalEffect->PMI = NewEffectModule;

        // Set up that effect module
        NewEffectModule->TM = 1;        // Type of module (output)
        NewEffectModule->AA = 0;        // Amount of attributes
        NewEffectModule->F = 0;         // Flags
        NewEffectModule->MTWT = 0;      // Module to write to
        NewEffectModule->RTS = 0;       // Required trailor size in buffer

        MemServe_Permanent ( MemoryList );

        return 0;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FreeDAMModule
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FreeDAMModule (
        uint32 slotno
        ) {

        // This frees the song in the slot.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 * MainPointers;
        sample * SamplePTR;
        track * TrackPTR;
        uint32 LoopCounter;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // is this slot full anyway?
        if ( slot[slotno] == NULL ) { return; }

        MainPointers = slot[slotno];

        // Deallocate primary header
        MemServe_Free ( MemoryList, (void *)MainPointers[0] );

        // Deallocate song variables object
        MemServe_Free ( MemoryList, (void *)MainPointers[1] );

        // Deallocate instrument objects
        if ( MainPointers[2] > 0 ) {
                MemServe_Free ( MemoryList, (void *)MainPointers[6] );
        }

        // Deallocate global effects objects
        if ( MainPointers[5] > 0 ) {
            MemServe_Free (
                    MemoryList,
                    (void *)MainPointers[ 6 + MainPointers[2] + MainPointers[3] + MainPointers[4] ]
                    );
        }

        // Okay, now go through all the Sample Objects and deallocate the sample

        for (LoopCounter = MainPointers[3] ; LoopCounter > 0 ; LoopCounter--) {

            SamplePTR = (void *)MainPointers[ 6 + MainPointers[2] + LoopCounter-1 ];

            MemServe_Free (
                    MemoryList,
                    SamplePTR->PRSD
                    );

        }

        // Okay, now go through all the Track Objects and deallocate the track

        for (LoopCounter = MainPointers[4] ; LoopCounter > 0 ; LoopCounter--) {

            TrackPTR = (void *)MainPointers [ 6 + MainPointers[2] + MainPointers[3] + LoopCounter-1 ];

            // Only track #0 for each pattern has an allocated memory block

            if ( TrackPTR->TNP == 0 ) {

                MemServe_Free (
                        MemoryList,
                        TrackPTR->PTED
                        );

            }
        }

        if ( MainPointers[3] > 0 ) {
            MemServe_Free (
                    MemoryList,
                    (void *)MainPointers [ 6 + MainPointers[2] ]
                    );
        }

        if ( MainPointers[4] > 0 ) {
            MemServe_Free (
                    MemoryList,
                    (void *)MainPointers [ 6 + MainPointers[2] + MainPointers[3] ]
                    );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSlot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSlot (
        uint32 slotno,
        void * damloc
        ) {

        slot[slotno] = damloc;

        }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// UnPrepareSlot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void UnPrepareSlot () {

        // Deallocate and zero-out everything

        headerptr = 0;
        variablesptr = 0;
        instlistptr = 0;
        samplistptr = 0;
        tracklistptr = 0;
        globefflistptr = 0;

        MemServe_Free ( MemoryList, WriteCMDMapBuffer );

        WriteCMDMapBuffer = NULL;

        memset (
                ReadCMDMapBuffer,
                0xFF,
                sizeof (ReadCMDMapBuffer)
                );

        memset (
                WriteCMDMapRef,
                0,
                sizeof (WriteCMDMapRef)
                );

        GlobalEffectsUnInit ();

        CommandMemoryMax.Size = 0;
        TrackMax.Size = 0;
        LocalModulesMax.Size = 0;
        LocalAttributeMax.Size = 0;
        EnvelopesMax.Size = 0;

        MemServe_Free ( MemoryList, RowFlags );

        RowFlags = NULL;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// PrepareSlot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 PrepareSlot (uint32 slotno) {

        // Returns 0 if success
        //         1 if failure due to bad song data
        //         2 if failure due to out of memory

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 * MainPointers;
        uint32 LoopCounter;
        uint32 LoopCounter2;
        uint16 * ReadCMDData;
        uint16 * WriteCMDData;
        uint8 CurrentSlot;
        uint32 WriteCMDDataSize;
        uint32 CommandSlots;
        uint8 * WriteCMDMapBufferIndex;
        uint32 HighestTrack;
        uint32 LargestPattern;
        uint32 CurrentPatternSize;
        uint32 Order;
        uint16 CurrentPattern;
        uint8 * RowFlagsIndex;
        uint32 * SlotsWritten;

        // АБВллллллллллллл CODE лллллллллллллВБА

        UnPrepareSlot (slotno);

        if ( slot[slotno] == NULL ) { return 1; }

        // Set quick-reference pointers
        MainPointers = slot[slotno];

        headerptr = (void *) MainPointers[0];
        variablesptr = (void *) MainPointers[1];
        instamount = MainPointers[2];
        sampamount = MainPointers[3];
        trackamount = MainPointers[4];
        globeffamount = MainPointers[5];

        instlistptr = (void *) &MainPointers [6];
        samplistptr = (void *) &instlistptr [instamount];
        tracklistptr = (void *) &samplistptr [sampamount];
        globefflistptr = (void *) &tracklistptr [trackamount];
        globeffdefptr = (void *) globefflistptr[globeffamount];

        // Now decipher the command memory mapping and make it convenient

        CommandMemoryMax.Size = 0;

        if ( variablesptr->PCMM != NULL ) {

            CommandMemoryMax.Size = variablesptr->PCMM[0];

            if ( CommandMemoryMax.Size > 0 ) {

                ReadCMDData = (void *)( variablesptr->PCMM + 1 );

                // Go through once per memory slot
                for ( CurrentSlot = 0 ; CurrentSlot < CommandMemoryMax.Size ; CurrentSlot++ ) {

                    // Go through once per command that reads from this slot
                    for ( LoopCounter2 = *ReadCMDData ; LoopCounter2 > 0 ; LoopCounter2-- ) {

                        ReadCMDData++;
                        if ( *ReadCMDData < SupportedCommands ) {
                            ReadCMDMapBuffer [ *ReadCMDData ] = CurrentSlot;
                        }
                    }

                    ReadCMDData++;

                }


                // Precalculate how much space the write-to buffer will take.
                // Use WriteCMDMapRef (which should be zeroed out) to count the
                // amount of slots that each command writes to.

                WriteCMDData = ReadCMDData;

                // STAGE 1:  WriteCMDMapRef is used as # of slots written to
                //           per command.

                SlotsWritten = (void *)WriteCMDMapRef;

                // Loop once per slot
                for ( LoopCounter = CommandMemoryMax.Size ; LoopCounter > 0 ; LoopCounter-- ) {

                    // Loop once per command that writes to the slot
                    for ( LoopCounter2 = *WriteCMDData ; LoopCounter2 > 0 ; LoopCounter2-- ) {

                        WriteCMDData++;

                        // If the command is supported, make room for it
                        if ( *WriteCMDData < SupportedCommands ) {
                            SlotsWritten [ *WriteCMDData ]++;
                        }
                    }
                    WriteCMDData++;

                }

                // Now we must tally up the size in SlotsWritten

                WriteCMDDataSize = 0;

                for ( LoopCounter = 0 ; LoopCounter < SupportedCommands ; LoopCounter++ ) {

                    if ( SlotsWritten[LoopCounter] > 0 ) {
                        WriteCMDDataSize += SlotsWritten[LoopCounter] + 1;
                    }

                }

                // Now allocate the size required for the CMD write information

                WriteCMDMapBuffer = MemServe_Allocate (
                        MemoryList,
                        WriteCMDDataSize,
                        4,
                        TRUE
                        );
                if ( WriteCMDMapBuffer == 0 ) { return 2; }

                // Now fill up the indexes in WriteCMDMapRef

                // STAGE 2:  WriteCMDMapRef is used to point to the next place
                //           to write a slot number to per command.

                WriteCMDMapBufferIndex = WriteCMDMapBuffer;

                for ( LoopCounter = 0 ; LoopCounter < SupportedCommands ; LoopCounter++ ) {

                    CommandSlots = SlotsWritten[LoopCounter];

                    if ( CommandSlots > 0 ) {
                        *WriteCMDMapBufferIndex = CommandSlots;
                        WriteCMDMapBufferIndex++;
                        WriteCMDMapRef [LoopCounter] = WriteCMDMapBufferIndex;
                        WriteCMDMapBufferIndex += CommandSlots;
                    }
                }

                // now do the calculation of the write-to buffer for real

                WriteCMDData = ReadCMDData;

                for ( CurrentSlot = 0 ; CurrentSlot < CommandMemoryMax.Size ; CurrentSlot++ ) {

                    for ( LoopCounter = *WriteCMDData ; LoopCounter > 0 ; LoopCounter-- ) {

                        WriteCMDData++;

                        if ( *WriteCMDData < SupportedCommands ) {
                            *WriteCMDMapRef [ *WriteCMDData ] = CurrentSlot;
                            WriteCMDMapRef [ *WriteCMDData ]++;
                        }
                    }
                    WriteCMDData++;

                }


                // STAGE 3:  WriteCMDMapRef is used to point to the proper
                //           place

                // Now refill up the indexes in WriteCMDMapRef

                memset (
                        WriteCMDMapRef,
                        0,
                        sizeof (WriteCMDMapRef)
                        );

                WriteCMDData = ReadCMDData;

                for ( LoopCounter = CommandMemoryMax.Size ; LoopCounter > 0 ; LoopCounter-- ) {

                    for ( LoopCounter2 = *WriteCMDData ; LoopCounter2 > 0 ; LoopCounter2-- ) {

                        WriteCMDData++;
                        if ( *WriteCMDData < SupportedCommands ) {
                            WriteCMDMapRef [*WriteCMDData]++;
                        }
                    }

                    WriteCMDData++;
                }

                WriteCMDMapBufferIndex = WriteCMDMapBuffer;

                for ( LoopCounter = 0 ; LoopCounter < SupportedCommands ; LoopCounter++ ) {

                    CommandSlots = (uint8) WriteCMDMapRef [LoopCounter];

                    if ( CommandSlots > 0 ) {
                        WriteCMDMapRef [LoopCounter] = WriteCMDMapBufferIndex;
                        WriteCMDMapBufferIndex += CommandSlots + 1;
                    }
                }
            }
        }

        // Now set TrackMax according to highest found track

        HighestTrack = 0;

        for ( LoopCounter = 0 ; LoopCounter < trackamount ; LoopCounter++ ) {

            if ( tracklistptr[LoopCounter] ) {

                if ( tracklistptr[LoopCounter]->TNP >= HighestTrack ) {
                    HighestTrack = tracklistptr[LoopCounter]->TNP;
                }
            }
        }

        TrackMax.Size = HighestTrack + 1;

        // LocalModulesMax= highest amount of local modules in an instrument
        // LocalAttributeMax= highest amount of local attributes in an instrument
        // EnvelopesMax= highest amount of envelopes in an instrument
        // CommandMemoryMax= amount of command memory slots

        LocalModulesMax.Size = 0;
        LocalAttributeMax.Size = 0;
        EnvelopesMax.Size = 0;

        // Count highest amount of share-able buffers between global and local.
        // Allocate those general buffers.

        // Allocate specific buffers for global effects.
        if ( GlobalEffectsInit () ) {
            MemServe_FlushTemp ( MemoryList );
            return 2;
        }

        // Allocate specific buffers for local effects.

        // Prepare row flags.

        // First, predict the size.
        RowFlagsSize = variablesptr->SOL << 2;
        LargestPattern = 0;
        Order = 0;

        if ( variablesptr->SOL > 0 ) {

            for ( ; Order < variablesptr->SOL ; ) {

                CurrentPattern = variablesptr->POL[Order];
                Order++;

                CurrentPatternSize = 0;

                if ( CurrentPattern < 65534 ) {
                    if ( CurrentPattern == 65533 ) {

                        CurrentPatternSize = 0;

                        // Get the highest row count from here to the next 65533
                        for (;;) {
                            CurrentPattern = variablesptr->POL[Order];
                            Order++;
                            if ( CurrentPattern == 65533 ) { break; }

                            // Set CurrentPatternSize if this pattern is larger
                            CurrentPatternSize = 64;     // assume 64 for now
                        }

                    } else {

                        // Set CurrentPatternSize to the size of this pattern
                        CurrentPatternSize = 64;    // assume 64 for now

                    }
                }

                CurrentPatternSize = (CurrentPatternSize + 7) >> 3;

                RowFlagsSize += CurrentPatternSize;

                if ( CurrentPatternSize >= LargestPattern ) {
                    LargestPattern = CurrentPatternSize;
                }

            }

            // Allocate RowFlagsSize bytes for RowFlags

            RowFlags = MemServe_Allocate (
                    MemoryList,
                    RowFlagsSize + LargestPattern + 64,	// port: the row flags are
							// copied 8 bytes at a time
                    4,
                    TRUE
                    );
            if ( RowFlags == NULL ) {
                MemServe_FlushTemp ( MemoryList );
                return 2;
            }

            RowFlagsBackup = (uint8 *)RowFlags + RowFlagsSize;

            // Now actually enter the indices and the data.

            RowFlagsIndex = (uint8 *)(RowFlags + variablesptr->SOL);

            for ( Order = 0 ; Order < variablesptr->SOL ; ) {

                CurrentPattern = variablesptr->POL [Order];
                RowFlags [Order] = RowFlagsIndex;
                Order++;

                CurrentPatternSize = 0;

                if ( CurrentPattern < 65534 ) {
                    if ( CurrentPattern == 65533 ) {
                        // Get highest row count from here to next 65533 found
                        for (;;) {
                            CurrentPattern = variablesptr->POL [Order];
                            RowFlags [Order] = RowFlagsIndex;
                            Order++;
                            if ( CurrentPattern == 65533 ) { break; }

                            // Get length of pattern, write it to
                            // CurrentPatternSize if bigger

                            CurrentPatternSize = 64;    // Assume 64 for now
                        }

                    } else {
                        CurrentPatternSize = 64;
                    }
                }

                RowFlagsIndex += (CurrentPatternSize + 7) >> 3;

            }

            // Adjust RowFlagsSize to not include the pointers

            RowFlagsSize -= (variablesptr->SOL << 2);

        }

        // Allocate the Channel Records that are module dependent
        if ( ChanRecAdjust () ) {
            MemServe_FlushTemp ( MemoryList );
            return 2;
        }

        MemServe_Permanent ( MemoryList );
        return 0;

}


