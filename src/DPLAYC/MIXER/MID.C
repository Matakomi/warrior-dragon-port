// Middle layer mixer routines  (MID.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixChannel
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void MixChannel (
        uint32 MChan,
        uint32 SamplesToMix
        ) {

        // Mix channel to its appropriate input buffers

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 * Destination;
        uint32 NewSamplesToMix;
        sint32 TrailDisplacementLeft;
        sint32 TrailDisplacementRight;
        sint32 TrailDeltaLeft;
        sint32 TrailDeltaRight;

        sint32 MixLeftVolumeBackup;
        sint32 MixRightVolumeBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Destination = (void *)mixchannel_Output;

        if ( (MChanRecSmp4[MChan] & 128) == 0 ) {

            ModifyFrq3 ( MChan );

        }

        for ( ; SamplesToMix > 0 ; ) {

            if ( MChanRecSmp4[MChan] & 128 ) {

                // GETQUEUEDSFX STUFF

                if (    ( MChanDisplacement[MChan].Left != 0 ) ||
                        ( MChanDisplacement[MChan].Right != 0 )
                        ) {

                    goto mixchannel_trailchannel;

                }

                MChanFree ( MChan );

                if ( (mixchannel_Flags & 1) == 0 ) {

                    mixchannel_Flags |= 1;

                    MixCounter = SamplesToMix;
                    zero ( (void *)Destination );

                }

                return;

            }

            // Set the current channel volumes accordingly

            if (    (MChanDestVolume[MChan].Left != MixLeftVolume) ||
                    (MChanDestVolume[MChan].Right != MixRightVolume)
                    ) {

                        MChanDestVolume[MChan].Left = MixLeftVolume;
                        MChanDestVolume[MChan].Right = MixRightVolume;
                        MChanDeltaVolume[MChan].Left = 0;
                        MChanDeltaVolume[MChan].Right = 0;

            }

            // Was the channel just initialized?

            if ( MChanCurrentVolume[MChan].Left == 0xFFFFFFFF ) {

                // Make sure it will not do any volume ramping
                MChanCurrentVolume[MChan].Left = MixLeftVolume;
                MChanCurrentVolume[MChan].Right = MixRightVolume;

            }

            // Are CurrentVolume and DestVolume the same?

            if (    ( MChanCurrentVolume[MChan].Left == MixLeftVolume ) &&
                    ( MChanCurrentVolume[MChan].Right == MixRightVolume )
                    ) {

                // Set Delta to zero

                MChanDeltaVolume[MChan].Left = 0;
                MChanDeltaVolume[MChan].Right = 0;

            } else {

                // If there isn't already a delta volume, calculate it

                if ( MChanDeltaVolume[MChan].Left == 0 ) {

                    if ( MChanDeltaVolume[MChan].Right == 0 ) {

                        // Calculate DeltaVolume

                        MChanDeltaVolume[MChan].Left = CalculateDeltaVolume (
                                MChanDestVolume[MChan].Left - MChanCurrentVolume[MChan].Left
                                );

                        MChanDeltaVolume[MChan].Right = CalculateDeltaVolume (
                                MChanDestVolume[MChan].Right - MChanCurrentVolume[MChan].Right
                                );
                    }
                }
            }

            if (    ( MChanDeltaVolume[MChan].Left != 0 ) ||
                    ( MChanDeltaVolume[MChan].Right != 0 )
                    ) {

                // Volume Ramping

                MixLeftVolumeBackup = MixLeftVolume;
                MixRightVolumeBackup = MixRightVolume;

                NewSamplesToMix = MixChunk_VolumeRamping (
                        MChan,
                        Destination,
                        SamplesToMix
                        );

                MixLeftVolume = MixLeftVolumeBackup;
                MixRightVolume = MixRightVolumeBackup;

                Destination += ( SamplesToMix - NewSamplesToMix ) * 2;

                SamplesToMix = NewSamplesToMix;

            } else {

                // Normal mixing

                NewSamplesToMix = MixChunk_Normal (
                        MChan,
                        (void*)Destination,
                        SamplesToMix
                        );

                Destination += ( SamplesToMix - NewSamplesToMix ) * 2;

                SamplesToMix = NewSamplesToMix;
            }
        }

        return;

        // ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ
        // This is the interpolation trail to reset displacement to zero...

mixchannel_trailchannel:

        // Mix SamplesToMix samples of channel MChan to the appropriate buffers

        MChanDisplacement[MChan].Left = 0;
        MChanDisplacement[MChan].Right = 0;
        MChanVelocity[MChan].Left = 0;
        MChanVelocity[MChan].Right = 0;
        MChanAcceleration[MChan].Left = 0;
        MChanAcceleration[MChan].Right = 0;

        if ( SamplesToMix == 0 ) { return; }

        TrailDisplacementLeft = MChanLastOutput[MChan].Left;
        TrailDisplacementRight = MChanLastOutput[MChan].Right;

        #define trailspeed 100000

        TrailDeltaLeft = trailspeed;
        TrailDeltaRight = trailspeed;

        if ( TrailDisplacementLeft > 0 ) {

            TrailDeltaLeft = 0-TrailDeltaLeft;

        }

        if ( TrailDisplacementRight > 0 ) {

            TrailDeltaRight = 0-TrailDeltaRight;

        }



        if ( mixchannel_Flags & 1 ) {

            // Additive trail mixing

            for ( ; SamplesToMix > 0 ; SamplesToMix-- ) {

                Destination[0] += TrailDisplacementLeft;
                Destination[1] += TrailDisplacementRight;
                Destination += 2;

                if ( (uint32)(TrailDisplacementLeft + trailspeed) <= (trailspeed*2) ) {

                    TrailDisplacementLeft = 0;
                    TrailDeltaLeft = 0;

                    if ( (uint32)(TrailDisplacementRight + trailspeed) <= (trailspeed*2) ) {

                        MChanLastOutput[MChan].Left = 0;
                        MChanLastOutput[MChan].Right = 0;

                        MChanFree ( MChan );

                        return;

                    }

                } else {

                    if ( (uint32)(TrailDisplacementRight + trailspeed) <= (trailspeed*2) ) {

                        TrailDisplacementRight = 0;
                        TrailDeltaRight = 0;

                    }
                }

                TrailDisplacementLeft += TrailDeltaLeft;
                TrailDisplacementRight += TrailDeltaRight;

            }

            MChanLastOutput[MChan].Left = TrailDisplacementLeft;
            MChanLastOutput[MChan].Right = TrailDisplacementRight;

            return;

        } else {

            // Zeroed trail mixing

            for ( ; SamplesToMix > 0 ; SamplesToMix-- ) {

                Destination[0] = TrailDisplacementLeft;
                Destination[1] = TrailDisplacementRight;
                Destination += 2;

                if ( (uint32)(TrailDisplacementLeft + trailspeed) <= (trailspeed*2) ) {

                    TrailDisplacementLeft = 0;
                    TrailDeltaLeft = 0;

                    if ( (uint32)(TrailDisplacementRight + trailspeed) <= (trailspeed*2) ) {

                        if ( SamplesToMix > 1 ) {

                            memset (
                                    Destination,
                                    0,
                                    (SamplesToMix - 1) << 3
                                    );

                        }

                        MChanLastOutput[MChan].Left = 0;
                        MChanLastOutput[MChan].Right = 0;

                        MChanFree ( MChan );

                        mixchannel_Flags |= 1;

                        return;

                    }

                } else {

                    if ( (uint32)(TrailDisplacementRight + trailspeed) <= (trailspeed*2) ) {

                        TrailDisplacementRight = 0;
                        TrailDeltaRight = 0;

                    }
                }

                TrailDisplacementLeft += TrailDeltaLeft;
                TrailDisplacementRight += TrailDeltaRight;

            }

            MChanLastOutput[MChan].Left = TrailDisplacementLeft;
            MChanLastOutput[MChan].Right = TrailDisplacementRight;

            mixchannel_Flags |= 1;

            return;

        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CopySoundData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CopySoundData (
        sint32 * Destination,
        uint32 SamplesToCopy,
        uint8 Volume,
        uint8 BufferFlag
        ) {

        // This copies sound data from mixchannel_Output to Destination

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА


        if ( SamplesToCopy == 0 ) { return; }

        // Do we have to do volume rescaling or not?

        SamplesToCopy *= 2;

        if ( Volume != 128 ) {

            // Yes, we have to do volume rescaling.

            // Do we have to overwrite or add the data?

            if ( BufferFlag & 1 ) {

                // ADD

                for ( ; SamplesToCopy > 0 ; SamplesToCopy-- ) {

                    Destination[0] += (mixchannel_Output[0] * (uint64)Volume) >> 7;
                    Destination++;
                    mixchannel_Output++;

                }

            } else {

                // MOV

                for ( ; SamplesToCopy > 0 ; SamplesToCopy-- ) {

                    Destination[0] = (mixchannel_Output[0] * (uint64)Volume) >> 7;
                    Destination++;
                    mixchannel_Output++;

                }

            }

        } else {

            // No, we don't have to do volume rescaling.

            // Do we have to overwrite or add the data?

            if ( BufferFlag & 1 ) {

                // ADD

                for ( ; SamplesToCopy > 0 ; SamplesToCopy-- ) {

                    Destination[0] += mixchannel_Output[0];
                    Destination++;
                    mixchannel_Output++;

                }

            } else {

                // MOV

                for ( ; SamplesToCopy > 0 ; SamplesToCopy-- ) {

                    Destination[0] = mixchannel_Output[0];
                    Destination++;
                    mixchannel_Output++;

                }
            }
        }

}
