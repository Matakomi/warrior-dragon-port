// Low layer mixer routines (LOW.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CalculateDeltaVolume
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 CalculateDeltaVolume (
        sint32 TotalChange  // Total volume change
        ) {

        // Calculates the delta volume for volume ramping

        // Returns value:   Delta volume

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 Divisor;
        sint32 Delta;
        sint32 Remainder;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Find out how much to divide TotalChange by

        Divisor = PlaybackHZ / ( 44100 / 60 );

        if ( Divisor == 0 ) {
            Divisor = 1;
        }

        Delta = TotalChange / Divisor;
        Remainder = TotalChange % Divisor;

        if ( Delta == 0 ) {

            // Uh oh, we need to set it to *something*...

            if ( Remainder > 0 ) {

                // Delta is not signed, increase by 1 (for safety)
                Delta++;

            } else {

                // Delta is signed, decrease by 1
                Delta--;

            }
        }
        return (Delta);

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixChunk_Normal
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 MixChunk_Normal (
        uint32 MChan,           // Channel to mix
        void * Destination,     // Location to mix to
        uint32 SamplesToMix     // Amount of samples to mix
        ) {

        // Return value:    Amount of samples left to mix.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 OutLeft;
        uint64 InLeft;

        uint8 MixType;

        uint64 NewSource;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (MixLeftVolume == 0) && (MixRightVolume == 0) ) {

            bumpchannel (
                    MChan,
                    SamplesToMix
                    );

            MChanDisplacement[MChan].Left = 0;
            MChanDisplacement[MChan].Right = 0;
            MChanVelocity[MChan].Left = 0;
            MChanVelocity[MChan].Right = 0;
            MChanAcceleration[MChan].Left = 0;

            if ( (mixchannel_Flags & 1) == 0 ) {

                MixCounter = SamplesToMix;
                zero ( Destination );

                mixchannel_Flags |= 1;

            }

            return 0;

        }

        // Check how many output pixels before the end of sample will be
        // reached:  this equals (EndOfSample<<16-CurrSample.16) / step

        InLeft = (uint64) MChanRecSmp3[MChan] << 16;
        InLeft -= ( (uint64)MChanRecSmp0[MChan] << 16 ) + MChanRecSmp1[MChan];
        InLeft += ( MixStepInteger << 16 ) + MixStepFractional - 1;

        if ( InLeft >= 0x8000000000000000 ) {

            if ( MChanRecSmp4[MChan] & 16 ) {

                // Looping!
                for (;;) {

                    MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] - MChanRecSmp2[MChan];

                    if ( (uint32)MChanRecSmp0[MChan] < MChanRecSmp3[MChan] ) {
                        break;
                    }
                }
                return SamplesToMix;

            }

            // GETQUEUEDSFX

            MChanStopMixing ( MChan );
            return SamplesToMix;

        }

        OutLeft = InLeft / (( MixStepInteger << 16 ) + MixStepFractional);

        // OutLeft is samples left before end, SamplesToMix is amount to mix

        // Clear temporary channel physics

        MixDVA[0] = MChanDisplacement[MChan].Left;
        MixDVA[1] = MChanDisplacement[MChan].Right;
        MixDVA[2] = MChanVelocity[MChan].Left;
        MixDVA[3] = MChanVelocity[MChan].Right;
        MixDVA[4] = MChanAcceleration[MChan].Left;
        MixDVA[5] = MChanAcceleration[MChan].Right;

        MixLastOutput.Left = MChanLastOutput[MChan].Left;
        MixLastOutput.Right = MChanLastOutput[MChan].Right;


        // Set other variables used by the mixing loop

        MixDataReady = MChanDataReady[MChan];

        MixType = MChanRecSmp4[MChan] & 3;

        if ( MixStepInteger > 0 ) {

            MixType |= 12;

        } else {

            MixType |= MixingFlags & 12;

        }

        if ( SamplesToMix < OutLeft ) {

            // Mix SamplesToMix samples and then ret

            MixCounter = SamplesToMix;

            if ( mixchannel_Flags & 1 ) {

                // Additive mixing

                NewSource = addmixtable [MixType] (
                        MChanRecSmp0 [MChan],
                        Destination,
                        MixStepInteger,
                        MChanRecSmp1 [MChan],
                        MixType
                        );

                MChanRecSmp1 [MChan] = NewSource;
                MChanRecSmp0 [MChan] = (void *)(NewSource >> 32);

                MChanDisplacement[MChan].Left = MixDVA[0];
                MChanDisplacement[MChan].Right = MixDVA[1];
                MChanVelocity[MChan].Left = MixDVA[2];
                MChanVelocity[MChan].Right = MixDVA[3];
                MChanAcceleration[MChan].Left = MixDVA[4];
                MChanAcceleration[MChan].Right = MixDVA[5];

                MChanLastOutput[MChan].Left = MixLastOutput.Left;
                MChanLastOutput[MChan].Right = MixLastOutput.Right;

                MChanDataReady[MChan] = MixDataReady;

                return 0;

            } else {

                // zeroed mixing
                NewSource = zeromixtable [MixType] (
                        MChanRecSmp0 [MChan],
                        Destination,
                        MixStepInteger,
                        MChanRecSmp1 [MChan],
                        MixType
                        );

                MChanRecSmp1 [MChan] = NewSource;
                MChanRecSmp0 [MChan] = (void *)(NewSource >> 32);

                MChanDisplacement[MChan].Left = MixDVA[0];
                MChanDisplacement[MChan].Right = MixDVA[1];
                MChanVelocity[MChan].Left = MixDVA[2];
                MChanVelocity[MChan].Right = MixDVA[3];
                MChanAcceleration[MChan].Left = MixDVA[4];
                MChanAcceleration[MChan].Right = MixDVA[5];
                MChanLastOutput[MChan].Left = MixLastOutput.Left;
                MChanLastOutput[MChan].Right = MixLastOutput.Right;

                MChanDataReady[MChan] = MixDataReady;

                mixchannel_Flags |= 1;

                return 0;

            }

        } else {

            // The end is near!  Mix OutLeft pixels, then either loop or stop
            // mixing.  If stop mixing, check to see if general buffer was
            // touched.  If not, zero out the rest.

            MixCounter = OutLeft;
            SamplesToMix -= OutLeft;

            if ( mixchannel_Flags & 1 ) {

                // additive mixing

                NewSource = addmixtable [MixType] (
                        MChanRecSmp0 [MChan],
                        Destination,
                        MixStepInteger,
                        MChanRecSmp1 [MChan],
                        MixType
                        );

                Destination = (uint8 *)Destination + (OutLeft << 3);

                MChanRecSmp1 [MChan] = NewSource;
                MChanRecSmp0 [MChan] = (void *)(NewSource >> 32);

                // Is looping enabled?  If not, the sample is done

                if ( (MChanRecSmp4[MChan] & 16) == 0 ) {

                    // Shut off the channel and quit

                    MChanStopMixing ( MChan );
                    return 0;

                } else {

                    // Looping!  We'll readjust the sample pointer and
                    // loop back

                    for (;;) {

                        MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] - MChanRecSmp2[MChan];

                        if ( (uint32)MChanRecSmp0[MChan] < MChanRecSmp3[MChan] ) {
                            break;
                        }
                    }

                    MChanDisplacement[MChan].Left = MixDVA[0];
                    MChanDisplacement[MChan].Right = MixDVA[1];
                    MChanVelocity[MChan].Left = MixDVA[2];
                    MChanVelocity[MChan].Right = MixDVA[3];
                    MChanAcceleration[MChan].Left = MixDVA[4];
                    MChanAcceleration[MChan].Right = MixDVA[5];
                    MChanLastOutput[MChan].Left = MixLastOutput.Left;
                    MChanLastOutput[MChan].Right = MixLastOutput.Right;

                    MChanDataReady[MChan] = MixDataReady;

                    return SamplesToMix;

                }

            } else {

                // zero mixing

                NewSource = zeromixtable [MixType] (
                        MChanRecSmp0 [MChan],
                        Destination,
                        MixStepInteger,
                        MChanRecSmp1 [MChan],
                        MixType
                        );

                Destination = (uint8 *)Destination + (OutLeft << 3);

                MChanRecSmp1 [MChan] = NewSource;
                MChanRecSmp0 [MChan] = (void *)(NewSource >> 32);

                // Is looping enabled?  If not, the sample is done

                if ( (MChanRecSmp4[MChan] & 16) == 0 ) {

                    // No looping-- Zero out everything else and quit

                    MixCounter = SamplesToMix;
                    zero ( Destination );
                    MChanStopMixing ( MChan );
                    return 0;

                } else {

                    // Looping!  We'll readjust the sample pointer and
                    // loop back

                    for (;;) {

                        MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] - MChanRecSmp2[MChan];

                        if ( (uint32)MChanRecSmp0[MChan] < MChanRecSmp3[MChan] ) {
                            break;
                        }
                    }

                    MChanDisplacement[MChan].Left = MixDVA[0];
                    MChanDisplacement[MChan].Right = MixDVA[1];
                    MChanVelocity[MChan].Left = MixDVA[2];
                    MChanVelocity[MChan].Right = MixDVA[3];
                    MChanAcceleration[MChan].Left = MixDVA[4];
                    MChanAcceleration[MChan].Right = MixDVA[5];
                    MChanLastOutput[MChan].Left = MixLastOutput.Left;
                    MChanLastOutput[MChan].Right = MixLastOutput.Right;

                    MChanDataReady[MChan] = MixDataReady;

                    return SamplesToMix;

                }
            }
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixChunk_VolumeRamping
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 MixChunk_VolumeRamping (
        uint32 MChan,            // Channel to mix
        void * Destination,     // Location to mix to
        uint32 SamplesToMix      // Amount of samples to mix
        ) {

        // Return value:    Amount of samples left to mix.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 MixType;

        void * OldOffset;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Clear temporary channel physics

        MixDVA[0] = MChanDisplacement[MChan].Left;
        MixDVA[1] = MChanDisplacement[MChan].Right;
        MixDVA[2] = MChanVelocity[MChan].Left;
        MixDVA[3] = MChanVelocity[MChan].Right;
        MixDVA[4] = MChanAcceleration[MChan].Left;
        MixDVA[5] = MChanAcceleration[MChan].Right;

        MixLastOutput.Left = MChanLastOutput[MChan].Left;
        MixLastOutput.Right = MChanLastOutput[MChan].Right;

        MixDataReady = MChanDataReady[MChan];

        MixType = MChanRecSmp4[MChan] & 3;

        if ( MixStepInteger > 0 ) {

            MixType |= 12;

        } else {

            MixType |= MixingFlags & 12;

        }


        for ( ; SamplesToMix > 0 ; ) {

            // Keep looping until:
            //   - sample ends or loops
            //   - SamplesToMix is zero
            //   - MChanDestVolume is reached

            MixLeftVolume = MChanCurrentVolume[MChan].Left;
            MixRightVolume = MChanCurrentVolume[MChan].Right;

            if ( mixchannel_Flags & 1 ) {

                addmixtableVR [MixType] (
                        MixType,
                        MChanRecSmp0[MChan],
                        Destination,
                        MChanRecSmp1[MChan]
                        );

            } else {

                zeromixtableVR [MixType] (
                        MixType,
                        MChanRecSmp0[MChan],
                        Destination,
                        MChanRecSmp1[MChan]
                        );

            }

            SamplesToMix--;
            Destination = (uint8 *)Destination + 8;

            // Advance source counter

            OldOffset = MChanRecSmp0[MChan];

            MChanRecSmp1[MChan] += MixStepFractional;

            if ( MChanRecSmp1[MChan] < MixStepFractional ) {
                MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] + 1;
            }

            MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] + MixStepInteger;

            if ( OldOffset != MChanRecSmp0[MChan] ) {
                adjustmixtableVR [MixType] ();
            }

            // Has the sample ended/looped?

            if ( MChanRecSmp3[MChan] <= (uint32)MChanRecSmp0[MChan] ) {

                // Well, the sample ended somehow.  Now it must loop or cut.

                if ( MChanRecSmp4[MChan] & 16 ) {

                    // Sample looped!

                    for (;;) {
                        MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] - MChanRecSmp2[MChan];

                        if ( MChanRecSmp3[MChan] > (uint32)MChanRecSmp0[MChan] ) {
                            break;
                        }
                    }
                } else {

                    // Sample not looped-- shut off the channel and quit

                    MChanStopMixing ( MChan );

                    if ( (mixchannel_Flags & 1) == 0 ) {

                        MixCounter = SamplesToMix;
                        zero ( Destination );

                    }

                    MChanDisplacement[MChan].Left = MixDVA[0];
                    MChanDisplacement[MChan].Right = MixDVA[1];
                    MChanVelocity[MChan].Left = MixDVA[2];
                    MChanVelocity[MChan].Right = MixDVA[3];
                    MChanAcceleration[MChan].Left = MixDVA[4];
                    MChanAcceleration[MChan].Right = MixDVA[5];
                    MChanLastOutput[MChan].Left = MixLastOutput.Left;
                    MChanLastOutput[MChan].Right = MixLastOutput.Right;

                    MChanDataReady[MChan] = MixDataReady;

                    return 0;

                }

            }

            // Add Delta Volumes

            MChanCurrentVolume[MChan].Left += MChanDeltaVolume[MChan].Left;
            MChanCurrentVolume[MChan].Right += MChanDeltaVolume[MChan].Right;

            // Did the volume finally reach or surpass the destination?

            if ( MChanDeltaVolume[MChan].Left < 0 ) {

                // Volume for left channel was ramping down

                if ( MChanCurrentVolume[MChan].Left <= MChanDestVolume[MChan].Left ) {

                    // At least one channel surpassed.

                    // Reset the volume to the destination
                    MChanCurrentVolume[MChan].Left = MChanDestVolume[MChan].Left;
                    MChanDeltaVolume[MChan].Left = 0;

                    // Now test the other channel...

                    if ( MChanDeltaVolume[MChan].Right < 0 ) {

                        // Volume for right channel was ramping down

                        if ( MChanCurrentVolume[MChan].Right <= MChanDestVolume[MChan].Right ) {

                            // BOTH channels surpassed-- quitting time!

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                            MChanDisplacement[MChan].Left = MixDVA[0];
                            MChanDisplacement[MChan].Right = MixDVA[1];
                            MChanVelocity[MChan].Left = MixDVA[2];
                            MChanVelocity[MChan].Right = MixDVA[3];
                            MChanAcceleration[MChan].Left = MixDVA[4];
                            MChanAcceleration[MChan].Right = MixDVA[5];
                            MChanLastOutput[MChan].Left = MixLastOutput.Left;
                            MChanLastOutput[MChan].Right = MixLastOutput.Right;

                            MChanDataReady[MChan] = MixDataReady;

                            return SamplesToMix;

                        }

                    } else {

                        // Volume for right channel was ramping up

                        if ( MChanCurrentVolume[MChan].Right >= MChanDestVolume[MChan].Right ) {

                            // BOTH channels surpassed-- quitting time!

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                            MChanDisplacement[MChan].Left = MixDVA[0];
                            MChanDisplacement[MChan].Right = MixDVA[1];
                            MChanVelocity[MChan].Left = MixDVA[2];
                            MChanVelocity[MChan].Right = MixDVA[3];
                            MChanAcceleration[MChan].Left = MixDVA[4];
                            MChanAcceleration[MChan].Right = MixDVA[5];
                            MChanLastOutput[MChan].Left = MixLastOutput.Left;
                            MChanLastOutput[MChan].Right = MixLastOutput.Right;

                            MChanDataReady[MChan] = MixDataReady;

                            return SamplesToMix;

                        }
                    }

                } else {

                    if ( MChanDeltaVolume[MChan].Right < 0 ) {

                        // Right channel is ramping down

                        if ( MChanCurrentVolume[MChan].Right <= MChanDestVolume[MChan].Right ) {

                            // Only one channel surpassed

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                        }

                    } else {

                        // Right channel is ramping up

                        if ( MChanCurrentVolume[MChan].Right >= MChanDestVolume[MChan].Right ) {

                            // Only one channel surpassed

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                        }
                    }
                }

            } else {

                // Volume for left channel was ramping up

                if ( MChanCurrentVolume[MChan].Left >= MChanDestVolume[MChan].Left ) {

                    // At least one channel surpassed.

                    // Reset the volume to the destination
                    MChanCurrentVolume[MChan].Left = MChanDestVolume[MChan].Left;
                    MChanDeltaVolume[MChan].Left = 0;

                    // Now test the other channel...

                    if ( MChanDeltaVolume[MChan].Right < 0 ) {

                        // Volume for right channel was ramping down

                        if ( MChanCurrentVolume[MChan].Right <= MChanDestVolume[MChan].Right ) {

                            // BOTH channels surpassed-- quitting time!

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                            MChanDisplacement[MChan].Left = MixDVA[0];
                            MChanDisplacement[MChan].Right = MixDVA[1];
                            MChanVelocity[MChan].Left = MixDVA[2];
                            MChanVelocity[MChan].Right = MixDVA[3];
                            MChanAcceleration[MChan].Left = MixDVA[4];
                            MChanAcceleration[MChan].Right = MixDVA[5];
                            MChanLastOutput[MChan].Left = MixLastOutput.Left;
                            MChanLastOutput[MChan].Right = MixLastOutput.Right;

                            MChanDataReady[MChan] = MixDataReady;

                            return SamplesToMix;

                        }

                    } else {

                        // Volume for right channel was ramping up

                        if ( MChanCurrentVolume[MChan].Right >= MChanDestVolume[MChan].Right ) {

                            // BOTH channels surpassed-- quitting time!

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                            MChanDisplacement[MChan].Left = MixDVA[0];
                            MChanDisplacement[MChan].Right = MixDVA[1];
                            MChanVelocity[MChan].Left = MixDVA[2];
                            MChanVelocity[MChan].Right = MixDVA[3];
                            MChanAcceleration[MChan].Left = MixDVA[4];
                            MChanAcceleration[MChan].Right = MixDVA[5];
                            MChanLastOutput[MChan].Left = MixLastOutput.Left;
                            MChanLastOutput[MChan].Right = MixLastOutput.Right;

                            MChanDataReady[MChan] = MixDataReady;

                            return SamplesToMix;

                        }
                    }

                } else {

                    if ( MChanDeltaVolume[MChan].Right < 0 ) {

                        // Right channel is ramping down

                        if ( MChanCurrentVolume[MChan].Right <= MChanDestVolume[MChan].Right ) {

                            // Only one channel surpassed

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                        }

                    } else {

                        // Right channel is ramping up

                        if ( MChanCurrentVolume[MChan].Right >= MChanDestVolume[MChan].Right ) {

                            // Only one channel surpassed

                            MChanCurrentVolume[MChan].Right = MChanDestVolume[MChan].Right;
                            MChanDeltaVolume[MChan].Right = 0;

                        }
                    }
                }
            }
        }

        MChanDisplacement[MChan].Left = MixDVA[0];
        MChanDisplacement[MChan].Right = MixDVA[1];
        MChanVelocity[MChan].Left = MixDVA[2];
        MChanVelocity[MChan].Right = MixDVA[3];
        MChanAcceleration[MChan].Left = MixDVA[4];
        MChanAcceleration[MChan].Right = MixDVA[5];
        MChanLastOutput[MChan].Left = MixLastOutput.Left;
        MChanLastOutput[MChan].Right = MixLastOutput.Right;

        MChanDataReady[MChan] = MixDataReady;

        return 0;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ModifyFrq3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ModifyFrq3 (
        uint32 MChan
        ) {

        // This procedure is used to modify Frq3 based on modifiers in the
        // commands.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentHZ;
        static uint8 FrqModifyTable[] = {

                // 0= do nothing
                // 1= first value is to HZ modify in terms of HZ
                // 2= first value is to HZ modify in terms of period
                // 3= first value is to HZ modify in terms of *factor/10000h
                // 4= first value is to volume modify in terms of volume
                // 5= first value is to volume modify in terms of *factor/10000h

                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,3,2,0,3,0,0,0,0,0,
                0,0,4,0,0,2,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
                0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

                };

        uint32 Track;

        sint32 StaticVolumeChange;
        sint32 StaticPanningChange;
        uint32 NewVolume;
        sint32 NewPan;
        uint8 CMDType;
        uint32 CMDSlot;
        uint32 HZOffset;
        uint32 VolRatio;

        uint8 FixVolume;

        uint64 TotalStep;


        // АБВллллллллллллл CODE лллллллллллллВБА

        FixVolume = FALSE;
        NewVolume = MChanRecVol1[MChan];
        NewPan = MChanRecPan1[MChan];
        VolRatio = 0x10000;

        // Change volume/panning according to TrackRecCCm8/TrackRecCCm9 if
        // nonzero

        Track = MChanRec0 [MChan];

        if ( (TrackRecCCm3[Track] & 32) == 0 ) {

            // Crap.  Tremor is causing this to be silenced
            MixLeftVolume = 0;
            MixRightVolume = 0;
            return;

        }

        StaticVolumeChange = TrackRecCCm8[Track];
        StaticPanningChange = TrackRecCCm9[Track];

        if ( StaticVolumeChange || StaticPanningChange ) {

            NewVolume += StaticVolumeChange;

            NewVolume &= (uint16)~NewVolume >> 8;

            if ( NewVolume >= 128 ) {
                NewVolume = 128;
            }

            // Implement panning with PanSep

            NewPan += StaticPanningChange;

            NewPan &= (uint16)~NewPan >> 8;

            if ( NewPan >= 128 ) {
                NewPan = 128;
            }

            FixVolume = TRUE;


        }

        MixStepFractional = MChanRecFrq3[MChan];
        MixStepInteger = MChanRecFrq3[MChan] >> 16;

        CurrentHZ = MChanRecFrq2[MChan];

        for ( CMDSlot = 0 ; CMDSlot < CommandsMax.Size ; CMDSlot++ ) {

            CMDType = MChanRecCom1ACS ( MChan, CMDSlot );
            HZOffset = MChanRecCom3ACS ( MChan, CMDSlot );

            switch ( FrqModifyTable[CMDType] ) {

                case 1:     // Add first extra value in terms of HZ

                    CurrentHZ += HZOffset << 8;
                    break;

                case 2:     // Add first extra value in terms of period

                    CurrentHZ = 3665166336 / CurrentHZ;
                    CurrentHZ += HZOffset;

                    CurrentHZ = ITEmulationApplyLimit ( CurrentHZ );

                    if ( CurrentHZ ) {
                        CurrentHZ = 3665166336 / CurrentHZ;
                    }

                    break;

                case 3:     // Use first extra value as a multiplier, 16.16

                    CurrentHZ = ( (uint64)CurrentHZ * HZOffset ) >> 16;

                    break;

                case 4:     // Use first extra value as vol modifier

                    NewVolume += HZOffset;

                    NewVolume &= (uint16)~NewVolume >> 8;

                    if ( NewVolume >= 128 ) {
                        NewVolume = 128;
                    }

                    FixVolume = TRUE;

                    break;

                case 5:     // Use first extra value as vol ratio 16.16

                    VolRatio = ((uint64)VolRatio * HZOffset) >> 16;

                    break;

            }

            if ( CurrentHZ == 0 ) {

                MChanStopMixing ( MChan );
                return;

            }

        }

        // Fix volume if necessary

        if ( FixVolume == TRUE ) {

            MixLeftVolume = ( (uint64)MixPreVolume * NewVolume ) >> 7;

            NewPan -= 64;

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
        }

        if ( VolRatio != 0x10000 ) {

            MixLeftVolume = ((uint64)VolRatio * MixLeftVolume) >> 16;
            MixRightVolume = ((uint64)VolRatio * MixRightVolume) >> 16;

        }

        // Apply the appropriate pitch limit

        if ( CurrentHZ <= variablesptr->LPLM ) {
            CurrentHZ = variablesptr->LPLM;
        }

        if ( CurrentHZ >= variablesptr->UPLM ) {
            CurrentHZ = variablesptr->UPLM;
        }

        if ( CurrentHZ < 256 ) {
            MChanStopMixing ( MChan );
            return;
        }

        if ( CurrentHZ != MChanRecFrq2[MChan] ) {

            // calculate MixStepInteger and MixStepFractional based on CurrentHZ

            TotalStep = ( (uint64)CurrentHZ << 8 ) / PlaybackHZ;

            MixStepFractional = TotalStep;
            MixStepInteger = TotalStep >> 16;

        }

}
