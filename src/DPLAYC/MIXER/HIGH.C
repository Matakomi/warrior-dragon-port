// High layer mixer routines (HIGH.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixInputSize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void MixInputSize (
        uint32 SamplesToMix      // Must not be bigger than InputSize
        ) {

        // Mixes to GMOutputLocation

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SGMIB;
        uint32 GGMIB;
        uint32 MChan;
        uint32 Track;

        uint32 ValidGEAmount;
        uint32 GE;
        sint32 NewPan;

        uint32 GENumber;
        internalmodule * MTWT;

        uint64 * Destination;

        uint32 SGMIBSamplesLeft;

        uint32 SamplesToMixBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА

        SamplesToMixBackup = SamplesToMix;

        // Set ALL buffers to "untouched"

        MOBFlags &= ~1;         // Set Master Output buffer to "untouched"

        // Go through SGMIB flags

        for ( SGMIB = 0 ; SGMIB < SGMIBAmount.Size ; SGMIB++ ) {

            SGMIBFlags[SGMIB] &= ~1;

        }


        // Go through GGMIB flags

        for ( GGMIB = 0 ; GGMIB < GGMIBAmount.Size ; GGMIB++ ) {

            GGMIBFlags[GGMIB] &= ~1;

        }


        // ФФФФФФФФФФФФФФФФФФФФФФФФФ
        // Now for the channel loop.

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            // Is the channel unused?

            if ( MChanRecSmp4[MChan] & 64 ) {

                // Process any sound blocks queued for this channel
                // GETQUEUEDSFX STUFF
                continue;
            }

            // Is the sound external or from the DAM?

            if ( MChanRecSmp4[MChan] & 512 ) {

                // Mix an external sound in this channel to global effect 0

                mixchannel_Output = (void *)SGMIBBuffer[0];
                mixchannel_Flags = SGMIBFlags[0];


                // Now set volume

                MixLeftVolume = MChanRecVol1[MChan] << 8;

                // implement panning

                MixRightVolume = ( (uint64)MChanRecPan1[MChan] * MixLeftVolume ) >> 7;
                MixLeftVolume -= MixRightVolume;

                // implement balance

                if ( Balance != 128 ) {

                    MixRightVolume = ( (uint64)MixRightVolume * Balance ) >> 7;
                    MixLeftVolume = ( (uint64)MixLeftVolume * (256-Balance) ) >> 7;

                }

                MixChannel (
                        MChan,
                        SamplesToMix
                        );

                SGMIBFlags[0] |= 1;

                continue;

            }

            // From this point on, we deal only with DAM sounds.

            // Is the song playing?  If not, do not mix

            if ( (Playing & 1) == 0 ) { continue; }

            Track = MChanRec0[MChan];

            // Is this track disabled?

            if ( TrackRec1[Track] & 1 ) {

                bumpchannel (
                        MChan,
                        SamplesToMix
                        );

            }

            // Check how many global effects this channel's track outputs to

            ValidGEAmount = 0;

            for ( GE = 0 ; GE < GlobalEffectsMax.Size ; GE++ ) {

                if ( TrackRecEff2ACS ( Track, GE ) != 0 ) {
                    ValidGEAmount++;
                }

            }

            // now ValidGEAmount = # of global effects to output to...

            // If there no effects to output to, bump the channel & do the next

            if ( ValidGEAmount == 0 ) {
                bumpchannel (
                        MChan,
                        SamplesToMix
                        );
                continue;
            }

            if ( ValidGEAmount > 1 ) {

                // Okay, now there is more than 1 effect to output to.  We'll
                // temporarily mix to the Master Output Buffer, since it's not
                // in use yet, and then copy to the appropriate Global Effects

                // Mix channel at NV*SV*TV*MV*GV / 1048576 to the MOB

                MixPreVolume = (uint32)MChanRecVol2[MChan] * CurrModuleVolume;
                MixPreVolume = ( (uint64)MixPreVolume * CurrGlobalVolume ) >> 6;
                MixPreVolume = ( (uint64)MixPreVolume * TrackRec0[Track] ) >> 7;
                MixPreVolume = ( (uint64)MixPreVolume * MasterVolume ) >> 16;

                MixLeftVolume = ( (uint64)MixPreVolume * MChanRecVol1[MChan] ) >> 7;

                NewPan = (uint32)MChanRecPan1[MChan] - 64;

                if ( variablesptr->F3 & 1 ) {

                    NewPan *= CurrPanSep;
                    NewPan *= Separation;

                } else {

                    NewPan = 0;

                }

                NewPan += 1 << 21;

                MixRightVolume = ((uint64)NewPan * MixLeftVolume) >> 22;
                MixLeftVolume -= MixRightVolume;

                // implement balance

                if ( Balance != 128 ) {

                    MixRightVolume = ( (uint64)MixRightVolume * Balance ) >> 7;
                    MixLeftVolume = ( (uint64)MixLeftVolume * (256-Balance) ) >> 7;

                }

                mixchannel_Flags = 0;
                mixchannel_Output = (void *)MOBBuffer;

                MixChannel (
                        MChan,
                        SamplesToMix
                        );

                // Now copy from MOBBuffer to all global effects (and change
                // volume if necessary)

                for ( GE = 0 ; GE < GlobalEffectsMax.Size ; GE++ ) {

                    // If it outputs at volume zero, ignore this output

                    if ( TrackRecEff2ACS (Track, GE) == 0 ) {
                        continue;
                    }

                    // Copy it straight from MOB to the effect

                    GENumber = TrackRecEff1ACS ( Track, GE );
                    MTWT = GMPointers [ GEModule[GENumber] ];

                    if ( MTWT->F & 2 ) {

                        // Buffer is looping...  Get SGMIB number

                        Destination = (uint64 *)SGMIBBuffer[MTWT->ABUFF] + SGMIBPointer[MTWT->ABUFF];

                        SGMIBSamplesLeft = SGMIBSize[MTWT->ABUFF] - SGMIBPointer[MTWT->ABUFF];

                        if ( SGMIBSamplesLeft < SamplesToMix ) {

                            // We must first copy just SGMIBSamplesLeft
                            // samples from mixchannel_Output to Destination

                            SamplesToMix -= SGMIBSamplesLeft;

                            CopySoundData (
                                    (void *)Destination,
                                    SGMIBSamplesLeft,
                                    TrackRecEff2ACS (Track, GE),
                                    SGMIBFlags[MTWT->ABUFF]
                                    );

                            Destination = (uint64 *)SGMIBBuffer [MTWT->ABUFF];
                        }

                    } else {

                        // Buffer is not looping, hooray!

                        Destination = (uint64 *)SGMIBBuffer[MTWT->ABUFF];

                    }

                    // Now just copy SamplesToMix samples

                    CopySoundData (
                            (void *)Destination,
                            SamplesToMix,
                            TrackRecEff2ACS (Track, GE),
                            SGMIBFlags[MTWT->ABUFF]
                            );

                    SGMIBFlags[MTWT->ABUFF] |= 1;

                }

            } else {

                // mix directly to the general effect

                for ( GE = 0 ; GE < GlobalEffectsMax.Size ; GE++ ) {

                    if ( TrackRecEff2ACS (Track, GE) != 0 ) {

                        // This is it!

                        GENumber = TrackRecEff1ACS ( Track, GE );
                        MTWT = GMPointers [ GEModule[GENumber] ];

                        mixchannel_Output = (void *)SGMIBBuffer[ MTWT->ABUFF ];

                        // Mix channel at NV*SV*TV*MV*GV*GEV / 134217728

                        MixPreVolume = (uint32)MChanRecVol2[MChan] * CurrModuleVolume;
                        MixPreVolume = ( (uint64)MixPreVolume * CurrGlobalVolume );
                        MixPreVolume = ( (uint64)MixPreVolume * TrackRec0[Track] ) >> 13;
                        MixPreVolume = ( (uint64)MixPreVolume * TrackRecEff2ACS (Track, GE) ) >> 7;
                        MixPreVolume = ( (uint64)MixPreVolume * MasterVolume ) >> 16;

                        MixLeftVolume = ( (uint64)MixPreVolume * MChanRecVol1[MChan] ) >> 7;

                        NewPan = (uint32)MChanRecPan1[MChan] - 64;

                        if ( variablesptr->F3 & 1 ) {

                            NewPan *= CurrPanSep;
                            NewPan *= Separation;

                        } else {

                            NewPan = 0;

                        }

                        NewPan += 1 << 21;

                        MixRightVolume = ((uint64)NewPan * MixLeftVolume) >> 22;
                        MixLeftVolume -= MixRightVolume;

                        // implement balance

                        if ( Balance != 128 ) {

                            MixRightVolume = ( (uint64)MixRightVolume * Balance ) >> 7;
                            MixLeftVolume = ( (uint64)MixLeftVolume * (256-Balance) ) >> 7;

                        }

                        mixchannel_Flags = SGMIBFlags[MTWT->ABUFF];

                        if ( MTWT->F & 2 ) {

                            // The buffer loops...

                            mixchannel_Output += SGMIBPointer[MTWT->ABUFF];

                            SGMIBSamplesLeft = SGMIBSize[MTWT->ABUFF] - SGMIBPointer[MTWT->ABUFF];

                            if ( SGMIBSamplesLeft < SamplesToMix ) {

                                // We must first mix just SGMIBSamplesLeft
                                // samples to mixchannel_Output

                                SamplesToMix -= SGMIBSamplesLeft;

                                mixchannel_Flags = SGMIBFlags[MTWT->ABUFF];

                                MixChannel (
                                        MChan,
                                        SGMIBSamplesLeft
                                        );

                                mixchannel_Output = (void *)SGMIBBuffer [MTWT->ABUFF];
                            }
                        }

                        // mix to mixchannel_Output, SamplesToMix samples

                        mixchannel_Flags = SGMIBFlags[MTWT->ABUFF];

                        MixChannel (
                                MChan,
                                SamplesToMix
                                );

                        SGMIBFlags[MTWT->ABUFF] |= 1;

                        break;

                    }
                }
            }
        }

        // Okay, now process all modules for SamplesToMix pixels...

        ProcessGlobalEffects ( SamplesToMixBackup );
}
