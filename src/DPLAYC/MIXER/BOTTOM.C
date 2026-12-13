
// 컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴
//               ZEROED OUTPUT (NO SOURCE)
// 컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴

void zero (
        uint32 * Destination
        ) {

        if ( MixCounter != 0 ) {

            memset (
                Destination,
                0,
                MixCounter * 8
                );

        }

}

// 컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴
//               BUMP SOURCE (NO OUTPUT)
// 컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴


void bumpchannel (
        uint32 MChan,
        uint32 Samples
        ) {

        // Don't mix the channel but pretend we did

        // 갚꾼栢栢栢栢栢栢 LOCAL VARIABLES 栢栢栢栢栢栢昉굅

        uint64 SamplesToSkip;
        uint32 LoopSize;
        uint32 LoopBegin;
        uint32 CurrPosInLoop;

        // 갚꾼栢栢栢栢栢栢 CODE 栢栢栢栢栢栢昉굅


        if ( MChanRecSmp4[MChan] & 128 ) {

            MChanFree ( MChan );
            return;

        }

        ModifyFrq3 ( MChan );

        SamplesToSkip = (uint64)Samples * ((MixStepInteger << 16) + MixStepFractional);
        MChanRecSmp1[MChan] += (uint16)SamplesToSkip;

        if ( MChanRecSmp1[MChan] < (uint16)SamplesToSkip ) {
            MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] + 1;
        }
        MChanRecSmp0[MChan] = (uint8 *)MChanRecSmp0[MChan] + (SamplesToSkip >> 16);

        if ( MChanRecSmp4[MChan] & 16 ) {

            // Find out where the end of the loop is

            if ( MChanRecSmp3[MChan] <= (uint32)MChanRecSmp0[MChan] ) {

                LoopSize = MChanRecSmp2[MChan];
                LoopBegin = MChanRecSmp3[MChan] - LoopSize;
                CurrPosInLoop = (uint32)MChanRecSmp0[MChan] - LoopBegin;

                // New position = LoopBegin + ( CurrPosInLoop % LoopSize )

                MChanRecSmp0[MChan] = (void *)(LoopBegin + ( CurrPosInLoop % LoopSize ));

            }

        } else {

            // If higher than end of sample, stop mixing

            if ( MChanRecSmp3[MChan] <= (uint32)MChanRecSmp0[MChan] ) {

                MChanFree ( MChan );

            }
        }

}

