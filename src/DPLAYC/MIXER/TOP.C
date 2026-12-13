// Top-level (externally interfacing) mixing routines (TOP.C)
// CHECKED



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Mix
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Mix (
        void * location,
        uint32 amount
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SampleSize;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Tell output to use interlaced buffer
        GMOutputLocation.Right = 0;

        SampleSize = ((MixingFlags & 1) + ((MixingFlags & 2) >> 1));

        // Break up the mixing into chunks of InputSize if necessary

        for (;;) {

            if ( amount == 0 ) {
                return;
            }

            // Is amount bigger than InputSize?  If so, process blocks of size
            // InputSize until it is smaller.

            if ( amount < InputSize ) {

                // Process all remaining data

                GMOutputLocation.Interlaced = location;

                MixInputSize ( amount );

                return;

            } else {

                GMOutputLocation.Interlaced = location;

                MixInputSize ( InputSize );

                amount -= InputSize;
                location = (uint8 *)location + (InputSize << SampleSize);

            }
        }

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MixSplit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void MixSplit (
        void * locationLeft,
        void * locationRight,
        uint32 amount
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SampleSize;

        // АБВллллллллллллл CODE лллллллллллллВБА

        SampleSize = MixingFlags & 1;

        // Break up the mixing into chunks of InputSize if necessary

        for (;;) {

            if ( amount == 0 ) {
                return;
            }

            // Is EDX bigger than InputSize?  If so, process blocks of size
            // InputSize until it is smaller.

            if ( amount < InputSize ) {

                // Process all remaining data

                GMOutputLocation.Left = locationLeft;
                GMOutputLocation.Right = locationRight;

                MixInputSize ( amount );

            } else {

                GMOutputLocation.Left = locationLeft;
                GMOutputLocation.Right = locationRight;

                MixInputSize ( InputSize );

                amount -= InputSize;
                locationLeft = (uint8 *)locationLeft + (InputSize << SampleSize);
                locationRight = (uint8 *)locationRight + (InputSize << SampleSize);

            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BumpAllChannels
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void BumpAllChannels (
        uint32 amount
        ) {

        // Bumps all active mixing channels for amount pixels

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА


        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            if ( (MChanRecSmp4[MChan] & 192) == 0 ) {

                bumpchannel (
                        MChan,
                        amount
                        );

            }
        }
}
