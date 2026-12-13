
// Effect Type 2:  OUTPUT

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// OUTPUT PROCEDURE MACROS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define clip32r(sample)                                         \
        if ( sample > 0x7FFF ) { sample = 0x7FFF; }             \
        if ( sample < -0x8000 ) { sample = -0x8000; }

#define clip32h(sample)                                         \
        if ( sample > 0x7FFFFF ) { sample = 0x7FFFFF; }         \
        if ( sample < -0x800000 ) { sample = -0x800000; }       \
        sample >>= 8;

#define clip16r(sample)                                         \
        if ( sample > 0x7F ) { sample = 0x7F; }                 \
        if ( sample < -0x80 ) { sample = -0x80; }


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INTERLACED OUTPUT PROCEDURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void OUT_8MU (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            *OutBuffer = (CurrentSample >> 8) + 128;
            SourceBuffer += 2;
            OutBuffer++;

        }
}


void OUT_16MUL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer            // Location to output to
        ) {

        // 16 bit little endian, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            *OutBuffer = LEND_UINT16 ( CurrentSample + (128 * 256) );
            SourceBuffer += 2;
            OutBuffer++;

        }
}

void OUT_8SUL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBuffer[0] = CurrentSampleL + 128;
            OutBuffer[1] = CurrentSampleR + 128;
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16SULL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit little endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = LEND_UINT16 ( CurrentSampleL + (128 * 256) );
            OutBuffer[1] = LEND_UINT16 ( CurrentSampleR + (128 * 256) );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}


void OUT_8MS (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, mono, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBuffer[0] = CurrentSample >> 8;
            SourceBuffer += 2;
            OutBuffer++;

        }
}

void OUT_16MSL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit little endian, mono, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBuffer[0] = LEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBuffer++;

        }
}


void OUT_8SSL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBuffer[0] = CurrentSampleL;
            OutBuffer[1] = CurrentSampleR;
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}


void OUT_16SSLL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit little endian, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = LEND_UINT16 ( CurrentSampleL );
            OutBuffer[1] = LEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}


void OUT_16MUB (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            CurrentSample += 128 * 256;
            OutBuffer[0] = BEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBuffer++;

        }
}

void OUT_16SUBL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            CurrentSampleL += 128 * 256;
            CurrentSampleR += 128 * 256;
            OutBuffer[0] = BEND_UINT16 ( CurrentSampleL );
            OutBuffer[1] = BEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16MSB (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBuffer[0] = BEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBuffer++;

        }
}

void OUT_16SSBL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = BEND_UINT16 ( CurrentSampleL );
            OutBuffer[1] = BEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_8SUR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBuffer[0] = CurrentSampleR + 128;
            OutBuffer[1] = CurrentSampleL + 128;
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16SULR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit little endian, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = LEND_UINT16 ( CurrentSampleR + (128 * 256) );
            OutBuffer[1] = LEND_UINT16 ( CurrentSampleL + (128 * 256) );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_8SSR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBuffer           // Location to output to
        ) {

        // 8 bit, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBuffer[0] = CurrentSampleR;
            OutBuffer[1] = CurrentSampleL;
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16SSLR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit little endian, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = LEND_UINT16 ( CurrentSampleR );
            OutBuffer[1] = LEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16SUBR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            CurrentSampleL += 128 * 256;
            CurrentSampleR += 128 * 256;
            OutBuffer[0] = BEND_UINT16 ( CurrentSampleR );
            OutBuffer[1] = BEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}

void OUT_16SSBR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBuffer          // Location to output to
        ) {

        // 16 bit big endian, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBuffer[0] = BEND_UINT16 ( CurrentSampleR );
            OutBuffer[1] = BEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBuffer += 2;

        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SPLIT OUTPUT PROCEDURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void OUTS_8MU (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            *OutBufferLeft = (CurrentSample >> 8) + 128;
            *OutBufferRight = (CurrentSample >> 8) + 128;
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}


void OUTS_16MUL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            *OutBufferLeft = LEND_UINT16 ( CurrentSample + (128 * 256) );
            *OutBufferRight = LEND_UINT16 ( CurrentSample + (128 * 256) );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_8SUL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSampleL + 128 );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSampleR + 128 );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SULL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSampleL + (128 * 256) );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSampleR + (128 * 256) );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}


void OUTS_8MS (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, mono, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBufferLeft[0] = CurrentSample >> 8;
            OutBufferRight[0] = CurrentSample >> 8;
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16MSL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, mono, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSample );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}


void OUTS_8SSL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBufferLeft[0] = CurrentSampleL;
            OutBufferRight[0] = CurrentSampleR;
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}


void OUTS_16SSLL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSampleL );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}


void OUTS_16MUB (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, mono, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            CurrentSample += 128 * 256;
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSample );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SUBL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            CurrentSampleL += 128 * 256;
            CurrentSampleR += 128 * 256;
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSampleL );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16MSB (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, stereo LR, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSample;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSample = SourceBuffer[0] + SourceBuffer[1];
            CurrentSample >>= 9;
            clip32r (CurrentSample)
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSample );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSample );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SSBL (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, stereo LR, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSampleL );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSampleR );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_8SUR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBufferLeft[0] = CurrentSampleR + 128;
            OutBufferRight[0] = CurrentSampleL + 128;
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SULR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSampleR + (128 * 256) );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSampleL + (128 * 256) );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_8SSR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint8 * OutBufferLeft,      // Location to output left channel to
        uint8 * OutBufferRight      // Location to output right channel to
        ) {

        // 8 bit, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint16 CurrentSampleL;
        sint16 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0] >> 16;
            CurrentSampleR = SourceBuffer[1] >> 16;
            clip16r (CurrentSampleL)
            clip16r (CurrentSampleR)
            OutBufferLeft[0] = CurrentSampleR;
            OutBufferRight[0] = CurrentSampleL;
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SSLR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit little endian, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = LEND_UINT16 ( CurrentSampleR );
            OutBufferRight[0] = LEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SUBR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, stereo RL, unsigned

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            CurrentSampleL += 128 * 256;
            CurrentSampleR += 128 * 256;
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSampleR );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}

void OUTS_16SSBR (
        uint32 SamplesToProcess,    // Amount of samples to process
        sint32 * SourceBuffer,      // Location of source data
        uint16 * OutBufferLeft,     // Location to output left channel to
        uint16 * OutBufferRight     // Location to output right channel to
        ) {

        // 16 bit big endian, stereo RL, signed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        sint32 CurrentSampleL;
        sint32 CurrentSampleR;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ; SamplesToProcess > 0 ; SamplesToProcess-- ) {

            CurrentSampleL = SourceBuffer[0];
            CurrentSampleR = SourceBuffer[1];
            clip32h (CurrentSampleL)
            clip32h (CurrentSampleR)
            OutBufferLeft[0] = BEND_UINT16 ( CurrentSampleR );
            OutBufferRight[0] = BEND_UINT16 ( CurrentSampleL );
            SourceBuffer += 2;
            OutBufferLeft++;
            OutBufferRight++;

        }
}





// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JUMP TABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


        // Jump table for all possible types of PCM output

void ( *OutputTable[] ) (
        uint32 SamplesToProcess,    // Amount of samples to process
        void * SourceBuffer,        // Location of source data
        void * OutBuffer            // Location to output to
        ) = {

        OUT_8MU, OUT_16MUL, OUT_8SUL, OUT_16SULL, OUT_8MS, OUT_16MSL,
        OUT_8SSL, OUT_16SSLL, OUT_8MU, OUT_16MUB, OUT_8SUL, OUT_16SUBL,
        OUT_8MS, OUT_16MSB, OUT_8SSL, OUT_16SSBL, OUT_8MU, OUT_16MUL,
        OUT_8SUR, OUT_16SULR, OUT_8MS, OUT_16MSL, OUT_8SSR, OUT_16SSLR,
        OUT_8MU, OUT_16MUB, OUT_8SUR, OUT_16SUBR, OUT_8MS, OUT_16MSB,
        OUT_8SSR, OUT_16SSBR

        };



        // Jump table for all possible types of split wave output

void ( *OutputTableSplit[] ) (
        uint32 SamplesToProcess,    // Amount of samples to process
        void * SourceBuffer,        // Location of source data
        void * OutBufferLeft,       // Location to output left channel to
        void * OutBufferRight       // Location to output right channel to
        ) = {

        OUTS_8MU, OUTS_16MUL, OUTS_8SUL, OUTS_16SULL, OUTS_8MS, OUTS_16MSL,
        OUTS_8SSL, OUTS_16SSLL, OUTS_8MU, OUTS_16MUB, OUTS_8SUL, OUTS_16SUBL,
        OUTS_8MS, OUTS_16MSB, OUTS_8SSL, OUTS_16SSBL, OUTS_8MU, OUTS_16MUL,
        OUTS_8SUR, OUTS_16SULR, OUTS_8MS, OUTS_16MSL, OUTS_8SSR, OUTS_16SSLR,
        OUTS_8MU, OUTS_16MUB, OUTS_8SUR, OUTS_16SUBR, OUTS_8MS, OUTS_16MSB,
        OUTS_8SSR, OUTS_16SSBR

        };


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GMOutput
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GMOutput (
        uint32 SamplesToProcess,    // Amount of samples to process
        uint32 GM,                  // Number ID of General Module
        internalmodule * Module     // Points to internal module to act on
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        void * SourceBuffer;
        uint8 ModuleFlags;
        uint32 OutputType;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Output sound!

        if ( Module->F & 1 ) {

            // Uses Specific Buffer
            SourceBuffer = SGMIBBuffer [Module->ABUFF];
            ModuleFlags = SGMIBFlags [Module->ABUFF];

        } else {

            // Uses General Buffer
            SourceBuffer = GGMIBBuffer [Module->ABUFF];
            ModuleFlags = GGMIBFlags [Module->ABUFF];

        }

        if ( ModuleFlags & 1 ) {

            // Output SamplesToProcess from SourceBuffer to GMOutputLocation

            OutputType = (MixingFlags & (16+32+64)) >> 2;
            OutputType |= MixingFlags & (1+2);

            if ( GMOutputLocation.Right == NULL ) {

                // Output interlaced

                OutputTable [OutputType] (
                    SamplesToProcess,
                    SourceBuffer,
                    GMOutputLocation.Interlaced
                    );

            } else {

                // Output split

                OutputTableSplit [OutputType] (
                    SamplesToProcess,
                    SourceBuffer,
                    GMOutputLocation.Left,
                    GMOutputLocation.Right
                    );

            }

        } else {

            // Output SamplesToProcess of zeros to GMOutputLocation

            if ( GMOutputLocation.Right == NULL ) {

                if ( MixingFlags & 1 ) {
                    SamplesToProcess <<= 1;
                }

                if ( MixingFlags & 2 ) {
                    SamplesToProcess <<= 1;
                }

                ErasePCMBuffer (
                        GMOutputLocation.Interlaced,
                        SamplesToProcess
                        );

            } else {

                if ( MixingFlags & 1 ) {
                    SamplesToProcess <<= 1;
                }

                ErasePCMBuffer (
                        GMOutputLocation.Left,
                        SamplesToProcess
                        );

                ErasePCMBuffer (
                        GMOutputLocation.Right,
                        SamplesToProcess
                        );

            }
        }

}



