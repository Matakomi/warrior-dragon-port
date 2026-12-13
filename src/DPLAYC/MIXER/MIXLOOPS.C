// Bottom layer mixer routines  (MIXLOOPS.C)
// CHECKED


// ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ
//               MIXING LOOPS FOR NORMAL MIXING
// ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ

uint64 mix8m (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSampleL;
        sint32 CurrSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision );
        }

        MixDataReady = MixType;

        CurrSampleL = Source[0] * MixLeftVolume;
        CurrSampleR = Source[0] * MixRightVolume;

        for ( ; MixCounter > 0 ; MixCounter-- ) {

            Destination[0] += CurrSampleL;
            Destination[1] += CurrSampleR;
            Destination += 2;

            SourcePrecision += MixStepFractional;

            if ( SourcePrecision < MixStepFractional ) {

                // We need to bump Source

                Source++;
                CurrSampleL = Source[0] * MixLeftVolume;
                CurrSampleR = Source[0] * MixRightVolume;

            }

        }

        MixLastOutput.Left = CurrSampleL;
        MixLastOutput.Right = CurrSampleR;

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 mix16m (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix8s (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16s (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 mix8mLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSample;
        uint32 MixCounterLocal;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {
            MixDataReady = MixType;
            MixDVA[2] = Source[0];
        }

        if ( MixCounter != 1 ) {

            MixCounterLocal = MixCounter - 1;

            for ( ; MixCounterLocal > 0 ; MixCounterLocal-- ) {

                // Get current position of wave in CurrSample

                CurrSample = MixDVA[2] - MixDVA[0];
                CurrSample *= SourcePrecision;
                CurrSample = (MixDVA[2] << 16) - CurrSample;

                // Multiply CurrSampleL by the volumes and add to output

                Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
                Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
                Destination += 2;

                SourcePrecision += MixStepFractional;

                if ( SourcePrecision < MixStepFractional ) {

                    Source++;
                    MixDVA[2] = MixDVA[0];
                    MixDVA[0] = Source[0];

                }
            }
        }

        // last time

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[0];
        CurrSample *= SourcePrecision;
        CurrSample = (MixDVA[2] << 16) - CurrSample;

        SourcePrecision += MixStepFractional;

        if ( SourcePrecision < MixStepFractional ) {

            Source++;
            MixDVA[2] = MixDVA[0];

        }

        Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;
        Destination += 2;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16mLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix8sLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16sLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix8mQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 QuadraticOffset;
        sint32 CurrSample;
        uint32 MixCounterLocal;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {

            MixDataReady = MixType;
            MixDVA[2] = MixDVA[0];
            MixDVA[4] = MixDVA[0];

        }

        if ( MixCounter != 1 ) {

            MixCounterLocal = MixCounter - 1;

            for ( ; MixCounterLocal > 0 ; MixCounterLocal-- ) {

                // Get current position of wave in CurrSample

                CurrSample = MixDVA[2] - MixDVA[4];
                CurrSample *= SourcePrecision;
                CurrSample += MixDVA[2] << 16;
                QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
                QuadraticOffset *= SourcePrecision;
                QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
                CurrSample += QuadraticOffset;

                Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
                Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
                Destination += 2;

                SourcePrecision += MixStepFractional;

                if ( SourcePrecision < MixStepFractional ) {

                    Source++;
                    MixDVA[4] = MixDVA[2];
                    MixDVA[2] = MixDVA[0];
                    MixDVA[0] = *Source;

                }
            }
        }

        // last time

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[4];
        CurrSample *= SourcePrecision;
        CurrSample += MixDVA[2] << 16;
        QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
        QuadraticOffset *= SourcePrecision;
        QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
        CurrSample += QuadraticOffset;

        SourcePrecision += MixStepFractional;

        if ( SourcePrecision < MixStepFractional ) {

            Source++;
            MixDVA[4] = MixDVA[2];
            MixDVA[2] = MixDVA[0];

        }

        Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;
        Destination += 2;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16mQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix8sQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16sQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 mix8mHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSampleL;
        sint32 CurrSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDataReady = MixType;

        if ( MixCounter != 1 ) {

            MixCounter--;

            for ( ; MixCounter > 0 ; MixCounter-- ) {

                Destination[0] += Source[0] * MixLeftVolume;
                Destination[1] += Source[0] * MixRightVolume;
                Destination += 2;

                SourcePrecision += MixStepFractional;
                if ( SourcePrecision < MixStepFractional ) {
                    Source++;
                }
                Source += Step;

            }

        }

        // Last time, so we store the results
        Destination[0] += Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] += Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;
        Destination += 2;

        SourcePrecision += MixStepFractional;
        if ( SourcePrecision < MixStepFractional ) {
            Source++;
        }
        Source += Step;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix8sHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16mHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 mix16sHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


// ---------------------------------------------------------------------

uint64 zmix8m (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSampleL;
        sint32 CurrSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDataReady = MixType;

        CurrSampleL = Source[0] * MixLeftVolume;
        CurrSampleR = Source[0] * MixRightVolume;

        for ( ; MixCounter > 0 ; MixCounter-- ) {

            Destination[0] = CurrSampleL;
            Destination[1] = CurrSampleR;
            Destination += 2;

            SourcePrecision += MixStepFractional;

            if ( SourcePrecision < MixStepFractional ) {

                // We need to bump Source

                Source++;
                CurrSampleL = Source[0] * MixLeftVolume;
                CurrSampleR = Source[0] * MixRightVolume;

            }

        }

        MixLastOutput.Left = CurrSampleL;
        MixLastOutput.Right = CurrSampleR;

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 zmix16m (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix8s (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16s (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 zmix8mLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSample;
        uint32 MixCounterLocal;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {
            MixDataReady = MixType;
            MixDVA[2] = Source[0];
        }

        if ( MixCounter != 1 ) {

            MixCounterLocal = MixCounter - 1;

            for ( ; MixCounterLocal > 0 ; MixCounterLocal-- ) {

                // Get current position of wave in CurrSample

                CurrSample = MixDVA[2] - MixDVA[0];
                CurrSample *= SourcePrecision;
                CurrSample = (MixDVA[2] << 16) - CurrSample;

                // Multiply CurrSampleL by the volumes and add to output

                Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
                Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
                Destination += 2;

                SourcePrecision += MixStepFractional;

                if ( SourcePrecision < MixStepFractional ) {

                    Source++;
                    MixDVA[2] = MixDVA[0];
                    MixDVA[0] = Source[0];

                }
            }
        }

        // last time

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[0];
        CurrSample *= SourcePrecision;
        CurrSample = (MixDVA[2] << 16) - CurrSample;

        SourcePrecision += MixStepFractional;

        if ( SourcePrecision < MixStepFractional ) {

            Source++;
            MixDVA[2] = MixDVA[0];

        }

        Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;
        Destination += 2;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16mLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix8sLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16sLI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix8mQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 QuadraticOffset;
        sint32 CurrSample;
        uint32 MixCounterLocal;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {

            MixDataReady = MixType;
            MixDVA[2] = MixDVA[0];
            MixDVA[4] = MixDVA[0];

        }

        if ( MixCounter != 1 ) {

            MixCounterLocal = MixCounter - 1;

            for ( ; MixCounterLocal > 0 ; MixCounterLocal-- ) {

                // Get current position of wave in CurrSample

                CurrSample = MixDVA[2] - MixDVA[4];
                CurrSample *= SourcePrecision;
                CurrSample += MixDVA[2] << 16;
                QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
                QuadraticOffset *= SourcePrecision;
                QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
                CurrSample += QuadraticOffset;

                Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
                Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
                Destination += 2;

                SourcePrecision += MixStepFractional;

                if ( SourcePrecision < MixStepFractional ) {

                    Source++;
                    MixDVA[4] = MixDVA[2];
                    MixDVA[2] = MixDVA[0];
                    MixDVA[0] = *Source;

                }
            }
        }

        // last time

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[4];
        CurrSample *= SourcePrecision;
        CurrSample += MixDVA[2] << 16;
        QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
        QuadraticOffset *= SourcePrecision;
        QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
        CurrSample += QuadraticOffset;

        SourcePrecision += MixStepFractional;

        if ( SourcePrecision < MixStepFractional ) {

            Source++;
            MixDVA[4] = MixDVA[2];
            MixDVA[2] = MixDVA[0];

        }

        Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;
        Destination += 2;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix8sQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16mQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16sQI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


uint64 zmix8mHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSampleL;
        sint32 CurrSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MixCounter == 0 ) {
            return ( ((uint64)Source << 32) + SourcePrecision);
        }

        MixDataReady = MixType;

        if ( MixCounter != 1 ) {

            MixCounter--;

            for ( ; MixCounter > 0 ; MixCounter-- ) {

                Destination[0] = Source[0] * MixLeftVolume;
                Destination[1] = Source[0] * MixRightVolume;
                Destination += 2;

                SourcePrecision += MixStepFractional;
                if ( SourcePrecision < MixStepFractional ) {
                    Source++;
                }
                Source += Step;

            }

        }

        // Last time, so we store the results
        Destination[0] = Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] = Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;
        Destination += 2;

        SourcePrecision += MixStepFractional;
        if ( SourcePrecision < MixStepFractional ) {
            Source++;
        }
        Source += Step;

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix8sHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16mHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}

uint64 zmix16sHI (
        sint8 * Source,
        sint32 * Destination,
        uint32 Step,
        uint16 SourcePrecision,
        uint8 MixType
        ) {

        return ( ((uint64)Source << 32) + SourcePrecision);

}


// ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ
//               MIXING LOOPS FOR VOLUME RAMPED
// ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ


void mix8mVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDataReady = MixType;

        Destination[0] += Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] += Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;

}

void mix16mVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix8sVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix16sVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix8mLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {
            MixDataReady = MixType;
            MixDVA[2] = Source[0];
        }

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[0];
        CurrSample *= SourcePrecision;
        CurrSample = (MixDVA[2] << 16) - CurrSample;

        // Multiply CurrSample by the volumes and add to output

        Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;

}

void mix16mLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void mix8sLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void mix16sLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void mix8mQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 QuadraticOffset;
        sint32 CurrSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {

            MixDataReady = MixType;
            MixDVA[2] = Source[0];
            MixDVA[4] = Source[0];

        }

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[4];
        CurrSample *= SourcePrecision;
        CurrSample += MixDVA[2] << 16;
        QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
        QuadraticOffset *= SourcePrecision;
        QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
        CurrSample += QuadraticOffset;

        Destination[0] += ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] += ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;

}

void mix8sQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix16mQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix16sQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix8mHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        MixDataReady = MixType;

        Destination[0] += Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] += Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;


}

void mix8sHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}


void mix16mHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void mix16sHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}


// ----------------------------------------------------------------------


void zmix8mVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDataReady = MixType;

        Destination[0] = Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] = Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;

}

void zmix16mVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix8sVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix16sVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix8mLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {
            MixDataReady = MixType;
            MixDVA[2] = Source[0];
        }

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[0];
        CurrSample *= SourcePrecision;
        CurrSample = (MixDVA[2] << 16) - CurrSample;

        // Multiply CurrSample by the volumes and add to output

        Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;

}

void zmix16mLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void zmix8sLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void zmix16sLIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {
}

void zmix8mQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 QuadraticOffset;
        sint32 CurrSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        MixDVA[0] = Source[0];

        if ( MixDataReady != MixType ) {

            MixDataReady = MixType;
            MixDVA[2] = Source[0];
            MixDVA[4] = Source[0];

        }

        // Get current position of wave in CurrSample

        CurrSample = MixDVA[2] - MixDVA[4];
        CurrSample *= SourcePrecision;
        CurrSample += MixDVA[2] << 16;
        QuadraticOffset = MixDVA[4] + MixDVA[0] - (MixDVA[2] * 2);
        QuadraticOffset *= SourcePrecision;
        QuadraticOffset = ((uint64)QuadraticOffset * SourcePrecision) >> 17;
        CurrSample += QuadraticOffset;

        Destination[0] = ((uint64)CurrSample * MixLeftVolume) >> 16;
        MixLastOutput.Left = ((uint64)CurrSample * MixLeftVolume) >> 16;
        Destination[1] = ((uint64)CurrSample * MixRightVolume) >> 16;
        MixLastOutput.Right = ((uint64)CurrSample * MixRightVolume) >> 16;

}

void zmix8sQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix16mQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix16sQIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix8mHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

        MixDataReady = MixType;

        Destination[0] = Source[0] * MixLeftVolume;
        MixLastOutput.Left = Source[0] * MixLeftVolume;
        Destination[1] = Source[0] * MixRightVolume;
        MixLastOutput.Right = Source[0] * MixRightVolume;


}

void zmix8sHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}


void zmix16mHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}

void zmix16sHIVR (
        uint8 MixType,
        sint8 * Source,
        sint32 * Destination,
        uint16 SourcePrecision
        ) {

}


// ---------------------------------------------------------------------

void amix8mVR () {
}

void amix16mVR () {
}

void amix8sVR () {
}

void amix16sVR () {
}

void amix8mLIVR () {

        MixDVA[2] = MixDVA[0];

}

void amix16mLIVR () {
}

void amix8sLIVR () {
}

void amix16sLIVR () {
}

void amix8mQIVR () {

        MixDVA[4] = MixDVA[2];
        MixDVA[2] = MixDVA[0];

}

void amix8sQIVR () {
}

void amix16mQIVR () {
}

void amix16sQIVR () {
}

void amix8mHIVR () {
}

void amix8sHIVR () {
}

void amix16mHIVR () {
}

void amix16sHIVR () {
}


