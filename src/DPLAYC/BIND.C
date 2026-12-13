// Binder for mixing and note reading routines

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BindMix
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 BindMix (
        uint8 * location,   // Location to mix to
        uint32 amount       // Amount of bytes to mix
        ) {

        // This will mix whatever's necessary until the next clock, then
        // process the next clock, then mix more, then do a clock, etc...

        // Expects location as the location to mix to and amount as the # of
        // bytes to mix.

        // Returns TRUE if failed.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 ByteToSampleShift;

        // АБВллллллллллллл CODE лллллллллллллВБА

        ByteToSampleShift = (MixingFlags & 1) + ( (MixingFlags & 2) >> 1 );

        amount >>= ByteToSampleShift;

        if ( (Playing & 1) == 0) {
            Mix ( location, amount );
            return 0;
        }

        // edx is amount of sound pixels

        for (;;) {

            if ( CloxelsLeft <= 65535 ) {

                CloxelsLeft += Cloxels;
                TocksLeft -= Tocks;

                for ( ; TocksLeft < 0 ; TocksLeft += 65536 ) {

                    DoTick ();
                }

                continue;
            }

            if ( amount < (CloxelsLeft >> 16) ) { break; }

            // Mix CloxelsLeft pixels, then loop back again

            Mix ( location, CloxelsLeft >> 16 );

            amount -= CloxelsLeft >> 16;
            location += (CloxelsLeft >> 16) << ByteToSampleShift;
            CloxelsLeft &= 0xFFFF;

        }

        // Mix amount pixels, then quit

        Mix ( location, amount );

        CloxelsLeft -= amount << 16;

        return 0;
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BindMixSplit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 BindMixSplit (
        uint8 * locationLeft,    // Location to write left channel data to
        uint8 * locationRight,   // Location to write right channel data to
        uint32 amount            // Amount of data to mix
        ) {

        // This will mix whatever's necessary until the next clock, then
        // process the next clock, then mix more, then do a clock, etc...

        // Returns TRUE if failed.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 ByteToSampleShift;

        // АБВллллллллллллл CODE лллллллллллллВБА

        ByteToSampleShift = MixingFlags & 1;

        amount >>= ByteToSampleShift;

        if ( (Playing & 1) == 0 ) {
            MixSplit ( locationLeft, locationRight, amount );
            return 0;
        }

        for (;;) {

            if ( CloxelsLeft <= 65535 ) {

                CloxelsLeft += Cloxels;
                TocksLeft -= Tocks;

                for ( ; TocksLeft < 0 ; TocksLeft += 65536 ) {
                    DoTick ();
                }

                continue;
            }

            if ( amount < (CloxelsLeft >> 16) ) { break; }

            // Mix CloxelsLeft pixels, then loop back again

            MixSplit ( locationLeft, locationRight, CloxelsLeft >> 16 );

            amount -= CloxelsLeft >> 16;
            locationLeft += ( CloxelsLeft >> 16 ) << ByteToSampleShift;
            locationRight += ( CloxelsLeft >> 16 ) << ByteToSampleShift;
            CloxelsLeft &= 0xFFFF;

        }

        // Mix amount pixels, then quit

        MixSplit ( locationLeft, locationRight, amount );
        CloxelsLeft -= amount << 16;

        return 0;
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ErasePCMBuffer
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void ErasePCMBuffer (
        uint8 * location,   // location of buffer
        uint32 amount       // Amount of bytes to clear
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 CenterPosition;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CenterPosition = 0;

        if ( (MixingFlags & 16) == 0 ) {
            CenterPosition = 0x80;
        }

        if ( MixingFlags & 1 ) {
            CenterPosition <<= 8;
            amount >>= 1;

            if ( MixingFlags & 32 ) {
                CenterPosition = BEND_UINT16 ( CenterPosition );
            } else {
                CenterPosition = LEND_UINT16 ( CenterPosition );
            }

            for ( ; amount > 0 ; amount-- ) {
                *((uint16 *)location) = CenterPosition;
                location += 2;
            }
            return;
        }

        for ( ; amount > 0 ; amount-- ) {
            *location = CenterPosition;
            location++;
        }

}
