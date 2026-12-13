// Low layer Command routines (LOW.C)
// CHECKED



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TrackNoteOn
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TrackNoteOn (
        uint32 Track,
        uint32 RampUp    // FALSE = Don't do a volume ramp up to this note vol
                        // TRUE = Do a volume ramp up to this note vol
        ) {

        // Note ON will perform a Note OFF for the specified note, either in
        // CMDNoteToAffect, the prefix, or both.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Sample;
        sample * SamplePTR;    // pointer to sample
        uint8 Volume;
        uint8 Pan;              // 255=none

        uint8 SetDefaultVolume;

        uint32 MChan;
        uint32 HZ;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Set Sample, Volume, Pan

        TrackRec5[Track] = CMDNoteToAffect;

        if ( CMDDataSize >= 1 ) {

            Sample = CMDData.byte[0];

            if ( CMDDataSize >= 4 ) {
                Sample |= CMDData.byte[3] << 8;
            }

        } else {

            if ( (TrackRec1[Track] & 4) == 0 ) {
                return;
            }

            Sample = TrackRec3[Track];

            if ( CheckSample (Sample) == 0 ) {
                return;
            }
        }

        // Resolve the sample down to the appropriate one to use.  Steps:
        // Verify sample's existence.  If it exists, do nothing.  If it
        // doesn't, check songvariables_F2 AND 2.  If this is zero, cut the
        // note and exit.  If it is one, use "last sample".

        SamplePTR = CheckSample ( Sample );

        SetDefaultVolume = TRUE;

        if ( SamplePTR == NULL ) {

            if ( variablesptr->F2 & 2 ) {

                // Use last sample

                if ( (TrackRec1[Track] & 4) == 0) {
                    return;
                }

                Sample = TrackRec3[Track];

                SamplePTR = CheckSample ( Sample );

                if ( SamplePTR == NULL ) {

                    TrackRec3 [Track] = Sample;
                    // SamplePTR = 0 signals to quit after note cut

                } else {

                    // Signal next section NOT to set the default volume
                    SetDefaultVolume = FALSE;

                }

            } else {

                TrackRec3 [Track] = Sample;
                // SamplePTR = 0 signals to exit after note cutting

            }

        }

        if ( CMDDataSize >= 2 ) {

            Volume = CMDData.byte[1];

            TrackRec6[Track] = Volume;
            TrackRecCCm11[Track] = Volume;

        } else {

            Volume = TrackRec6[Track];

            if ( CMDDataSize >= 1 ) {

                if ( SetDefaultVolume == TRUE ) {

                    if ( SamplePTR != NULL ) {

                        Volume = SamplePTR->DV;

                        TrackRec6[Track] = Volume;
                        TrackRecCCm11[Track] = Volume;
                    }
                }
            }
        }

        Pan = 255;

        if ( CMDDataSize >= 3 ) {

            Pan = CMDData.byte[2];

        }

        if ( VersionEmulation != 3 ) {

            // SCREAM TRACKER EMULATION MODE ONLY

            TrackRecCCm1 [Track] = 0;
            TrackRecCCm2 [Track] = 0;

        } else {

            TrackRecCCm4 [Track] &= 15;

        }

        TrackRecCCm8 [Track] = 0;
        TrackRecCCm9 [Track] = 0;

        ReRouter (
                Track,
                MChanNoteCut
                );

        // Now do a note-cut for the specified note

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            if ( MChanRecSmp4[MChan] & 64 ) {

                if ( MChanRec0[MChan] == Track ) {

                    if ( MChanRecFrq1[MChan] == CMDNoteToAffect ) {

                        NoteCut ( MChan ) ;

                    }
                }
            }
        }

        // Bad sample?  Quit now.
        if ( SamplePTR == NULL ) { return; }


        // NOTE ON

        // Store and acknowledge default sample
        TrackRec3 [Track] = Sample;
        TrackRec1 [Track] |= 4;

        // Initialize with note CMDNoteToAffect and sample in Sample

        MChan = FindFreeMChan ();

        TrackRec1 [Track] |= 2;     // Set last MChan as valid
        TrackRec2 [Track] = MChan;  // Set last MChan

        MChanRec0 [MChan] = Track;  // Set "belongs to" record in MChan

        if ( RampUp == FALSE ) {

            // Notify volume sliding that the sound has just begun
            MChanCurrentVolume[MChan].Left = -1;

        } else {

            // Make it slide up the volume from zero
            MChanCurrentVolume[MChan].Left = 0;
            MChanCurrentVolume[MChan].Right = 0;
            MChanDeltaVolume[MChan].Left = 0;
            MChanDeltaVolume[MChan].Right = 0;
        }

        // Set current sample position
        MChanRecSmp0 [MChan] = SamplePTR->PRSD;
        MChanRecSmp1 [MChan] = 0;

        if ( SamplePTR->SDF & 4 ) {

            // Set boundaries for looping sample

            MChanRecSmp2 [MChan] = SamplePTR->LEND - SamplePTR->LBGN;
            MChanRecSmp3 [MChan] = SamplePTR->LEND + (uint32)SamplePTR->PRSD;

        } else {

            // Set boundaries for non-looping sample

            MChanRecSmp3 [MChan] = SamplePTR->LS + (uint32)SamplePTR->PRSD;

        }

        // Copy sample flags

        // Copy mono / stereo flags
        MChanRecSmp4 [MChan] = SamplePTR->SDF & 3;

        // Copy looping info flags
        MChanRecSmp4 [MChan] |= ( SamplePTR->SDF & 12 ) << 2;

        // Copy interpolation flags
        MChanRecSmp4 [MChan] |= ( SamplePTR->SDF & 192 ) >> 4;

        MChanRecSmp5 [MChan] = Sample;

        MChanRecSmp7 [MChan] = SamplePTR;

        // Store note

        MChanRecFrq1 [MChan] = CMDNoteToAffect;

        // Store HZ

        HZ = ((uint64)SamplePTR->PHZ * PitchTable[CMDNoteToAffect]) >> 8;

        MChanRecFrq2 [MChan] = HZ;
        TrackRecCCm7 [Track] = HZ;
        TrackRec7 [Track] = HZ;

        // Store Step

        MChanRecFrq3 [MChan] = ((uint64)HZ << 8) / PlaybackHZ;

        MChanRecVol4 [MChan] = Volume;
        MChanRecVol1 [MChan] = ( (uint16)VolumeFactor.Current * Volume ) >> 7;
        MChanRecVol2 [MChan] = SamplePTR->GV;

        if ( Pan <= 128 ) {

            MChanRecPan1 [MChan] = Pan;

        } else {

            MChanRecPan1 [MChan] = TrackRec4 [Track];

        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSampInst_FixHZ      ( used by:  SetSampInst )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSampInst_FixHZ (
        uint32 MChan
        ) {

        TrackRec7 [ MChanRec0[MChan] ] = FixHZ;

        MChanRecFrq2 [MChan] = FixHZ;
        MChanRecFrq3 [MChan] = ((uint64)FixHZ << 8) / PlaybackHZ;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSampInst_ChangeSMP      ( used by:  SetSampInst )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSampInst_ChangeSMP (
        uint32 MChan
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sample * SamplePTR;
        uint32 OffsetInSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MChanRecSmp4[MChan] & 192 ) {
            return;
        }

        SamplePTR = MChanRecSmp7 [MChan];

        // Get the offset into the new sample
        OffsetInSample = (uint32)MChanRecSmp0[MChan] - (uint32)SamplePTR->PRSD;

        SamplePTR = CheckSample (
                CMDData.dword & DataSizeMaskTable[CMDDataSize]
                );

        if ( SamplePTR == NULL ) {
                return;
        }

        MChanRecSmp7 [MChan] = SamplePTR;
        MChanRecSmp5 [MChan] = SamplePTR->SN;

        if ( OffsetInSample >= SamplePTR->LS ) {

            MChanStopMixing ( MChan );
            return;

        }

        MChanRecSmp3 [MChan] = SamplePTR->LS + (uint32)SamplePTR->PRSD;

        if ( SamplePTR->SDF & 4 ) {

            // Now we should put a loop only if the current position is less
            // than the ending position of the new loop

            if ( OffsetInSample >= SamplePTR->LEND ) {

                MChanStopMixing ( MChan );
                return;

            }

            // Hoo-ray, we should set up the loop!

            MChanRecSmp2 [MChan] = SamplePTR->LEND - SamplePTR->LBGN;
            MChanRecSmp3 [MChan] = SamplePTR->LEND + (uint32)SamplePTR->PRSD;

            // Copy mono / stereo flags
            MChanRecSmp4 [MChan] = SamplePTR->SDF & 3;

            // Copy loop info flags
            MChanRecSmp4 [MChan] |= ( SamplePTR->SDF & 12 ) << 2;

            // Copy interpolation info flags
            MChanRecSmp4 [MChan] |= ( SamplePTR->SDF & 192 ) >> 4;

        } else {

            // No loop

            // Copy mono / stereo flags
            MChanRecSmp4 [MChan] = SamplePTR->SDF & 3;

            // Copy interpolation info flags
            MChanRecSmp4 [MChan] |= ( SamplePTR->SDF & 192 ) >> 4;

        }

        MChanRecSmp0 [MChan] = (void *)((uint32)SamplePTR->PRSD + OffsetInSample);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSampInst_SetDefaultVolume       ( used by:  SetSampInst )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSampInst_SetDefaultVolume (
        uint32 MChan
        ) {

        // Sets the default volume on the channel for the "last instrument"

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        sample * SamplePTR;
        uint8 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Track = MChanRec0 [MChan];

        SamplePTR = CheckSample (
                TrackRec3[Track]
                );

        if ( SamplePTR == NULL ) {
                return;
        }

        Volume = SamplePTR->DV;

        MChanRecVol4 [MChan] = Volume;
        TrackRec6 [Track] = Volume;
        TrackRecCCm11 [Track] = Volume;
        MChanRecVol1 [MChan] = ( (uint16)VolumeFactor.Current * Volume ) >> 7;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSampInst_ChangeSMPIfStart       ( used by:  SetSampInst )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSampInst_ChangeSMPIfStart (
        uint32 MChan
        ) {

        // This calls SetSampInst_ChangeSMP only if at the start of sample

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MChanRecSmp0[MChan] != MChanRecSmp7[MChan]->PRSD ) {
            return;
        }

        if ( MChanRecSmp1[MChan] == 0 ) {
            SetSampInst_ChangeSMP ( MChan );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SetSampInst
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SetSampInst (
        uint32 Track
        ) {

        // Take appropriate action from Flags3

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sample * SamplePTR;
        uint16 Sample;

        uint8 SetDefaultVolume;

        uint32 SavedCCm7;

        // АБВллллллллллллл CODE лллллллллллллВБА


        if ( (variablesptr->F3 & 24) == 8 ) {

            // Flags say mode 01

            SetDefaultVolume = TRUE;

            #if ENDIAN == LITTLE

                Sample = CMDData.word[0] & DataSizeMaskTable[CMDDataSize];

            #else

                Sample = 0;
                if ( CMDDataSize > 0 ) {
                    Sample = CMDData.byte[0];
                }
                if ( CMDDataSize > 1 ) {
                    Sample |= CMDData.byte[1] << 8;
                }

            #endif

            SamplePTR = CheckSample ( Sample );

            if ( SamplePTR == NULL ) {

                // Great, the specified sample does not exist.  What to do?
                // If F2 AND 2 is zero, cut the note and set "last sample" to
                // Sample.  If F2 AND 2 is 2, then try to use the last sample.
                // If that isn't valid, or if there is none, quit.

                // Should we try to use the last?

                if ( (variablesptr->F2 & 2) == 0 ) {
                    goto SetSampInst_CutNoteAndExit;
                }

                // We should!  Check if the last is actually there

                if ( (TrackRec1[Track] & 4) == 0 ) {
                    goto SetSampInst_CutNoteAndExit;
                }

                // It is!  Now check if it's valid

                Sample = TrackRec3 [Track];
                SamplePTR = CheckSample ( Sample );

                if ( SamplePTR == NULL ) {
                    goto SetSampInst_CutNoteAndExit;
                }

                // Signal the next part not to take default volume

                SetDefaultVolume = FALSE;
            }

            TrackRec3 [Track] = Sample;

            ReRouter (
                    Track,
                    SetSampInst_ChangeSMP
                    );

            if ( SetDefaultVolume == TRUE ) {

                ReRouter (
                        Track,
                        SetSampInst_SetDefaultVolume
                        );
            }

            return;

        }

        if ( (variablesptr->F3 & 24) == 16 ) {

            // Flags say mode 02

            #if ENDIAN == LITTLE

                Sample = CMDData.word[0] & DataSizeMaskTable[CMDDataSize];

            #else

                Sample = 0;
                if ( CMDDataSize > 0 ) {
                    Sample = CMDData.byte[0];
                }
                if ( CMDDataSize > 1 ) {
                    Sample |= CMDData.byte[1] << 8;
                }

            #endif

            if ( TrackRec1[Track] & 4 ) {

                if ( TrackRec3[Track] == Sample ) {

                    ReRouter (
                            Track,
                            SetSampInst_SetDefaultVolume
                            );

                    return;
                }
            }

            CMDDataSize = 4;
            CMDData.byte[0] = Sample;
            CMDData.byte[3] = Sample >> 8;
            CMDData.byte[2] = 255;
            CMDData.byte[1] = TrackRec6 [Track];

            SamplePTR = CheckSample ( Sample );

            if ( SamplePTR != NULL ) {
                CMDData.byte[1] = SamplePTR->DV;
            }

            CMDNoteToAffect = TrackRec5 [Track];

            FixHZ = TrackRec7 [Track];

            SavedCCm7 = TrackRecCCm7 [Track];

            TrackNoteOn (
                    Track,
                    0
                    );

            TrackRecCCm7 [Track] = SavedCCm7;

            ReRouter (
                    Track,
                    SetSampInst_FixHZ
                    );

            return;
        }

        // Flags say mode 00

        #if ENDIAN == LITTLE

            Sample = CMDData.word[0] & DataSizeMaskTable[CMDDataSize];

        #else

            Sample = 0;
            if ( CMDDataSize > 0 ) {
                Sample = CMDData.byte[0];
            }
            if ( CMDDataSize > 1 ) {
                Sample |= CMDData.byte[1] << 8;
            }

        #endif

        SamplePTR = CheckSample ( Sample );

        SetDefaultVolume = TRUE;

        if ( SamplePTR == NULL ) {

            // Great, the specified sample does not exist.  What to do?
            // If F2 AND 2 is zero, cut the note and set "last sample" to
            // Sample.  If F2 AND 2 is 2, then try to use the last sample.
            // If that isn't valid, or if there is none, quit.

            // Should we try to use the last?

            if ( (variablesptr->F2 & 2) == 0 ) {
                goto SetSampInst_CutNoteAndExit;
            }

            // We should!  Check if the last is actually there

            if ( (TrackRec1[Track] & 4) == 0 ) {
                goto SetSampInst_CutNoteAndExit;
            }

            // It is!  Now check if it's valid

            Sample = TrackRec3 [Track];
            SamplePTR = CheckSample ( Sample );

            if ( SamplePTR == NULL ) {
                goto SetSampInst_CutNoteAndExit;
            }

            // Signal the next part not to take default volume

            SetDefaultVolume = FALSE;
        }

        TrackRec3 [Track] = Sample;

        ReRouter (
                Track,
                SetSampInst_ChangeSMPIfStart
                );

        if ( SetDefaultVolume == TRUE ) {

            ReRouter (
                    Track,
                    SetSampInst_SetDefaultVolume
                    );

        }

        return;

SetSampInst_CutNoteAndExit:

        TrackRec3 [Track] = Sample;
        TrackRec1 [Track] |= 4;

        ReRouter (
                Track,
                MChanNoteCut
                );

}
