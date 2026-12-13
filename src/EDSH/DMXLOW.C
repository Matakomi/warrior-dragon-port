// Low level DMX routines



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DMX_GetSize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 DMX_GetSize (
        DMX_Description * UseMe,    // DMX to seek up
        uint8 Mode                  // bit 0:  0= Get Size      1= Get DataSize
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SizeCount;
        uint32 SizeX;
        uint32 SizeY;
        uint32 SizeZ;

        // АБВллллллллллллл CODE лллллллллллллВБА

        SizeCount = 0;

        // First, read header
        if ( Mode & 0 ) {
            SizeX = UseMe->Header.SizeX->DataSize;
        } else {
            SizeX = UseMe->Header.SizeX->Size;
        }

        UseMe = (DMX_Header *)UseMe + 1;

        for (;;) {

            if ( UseMe->Type.ArrayType == DMX_EOLL ) { break; }

            if ( UseMe->Type.ArrayType == DMX_SINGLEARRAY ) {
                // Align size to boundary of ElementType size
                Align32 ( SizeCount, UseMe->Single.ElementType );

                // Add the size of the array
                SizeCount += UseMe->Single.ElementType * SizeX;

                // Seek up UseMe
                UseMe = (DMX_Single *)UseMe + 1;

                continue;
            }

            if ( UseMe->Type.ArrayType == DMX_DOUBLEARRAY ) {
                // Align size to boundary of ElementType size
                Align32 ( SizeCount, UseMe->Double.ElementType );

                // Get array dimensions
                if ( Mode & 0 ) {
                    SizeY = UseMe->Double.SizeY->DataSize;
                } else {
                    SizeY = UseMe->Double.SizeY->Size;
                }

                // Add the size of the array
                SizeCount += SizeX * SizeY * UseMe->Double.ElementType;

                // Seek up UseMe
                UseMe = (DMX_Double *)UseMe + 1;

                continue;
            }

            if ( UseMe->Type.ArrayType == DMX_TRIPLEARRAY ) {
                // Align size to boundary of ElementType size
                Align32 ( SizeCount, UseMe->Triple.ElementType );

                // Get array dimensions
                if ( Mode & 0 ) {
                    SizeY = UseMe->Triple.SizeY->DataSize;
                    SizeZ = UseMe->Triple.SizeZ->DataSize;
                } else {
                    SizeY = UseMe->Triple.SizeY->Size;
                    SizeZ = UseMe->Triple.SizeZ->Size;
                }

                // Add the size of the array
                SizeCount += SizeX * SizeY * SizeZ * UseMe->Triple.ElementType;

                // Seek up UseMe
                UseMe = (DMX_Triple *)UseMe + 1;

                continue;
            }

        }

        return (SizeCount);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DMX_GetArrayPointer
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * DMX_GetArrayPointer (
        DMX_Description * UseMe     // DMX to get the array pointer from
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        DMX_Description * SeekUpDMX;

        // АБВллллллллллллл CODE лллллллллллллВБА

        SeekUpDMX = (DMX_Header *)UseMe + 1;

        for (;;) {

            if ( SeekUpDMX->Type.ArrayType == DMX_EOLL ) { return NULL; }

            if ( SeekUpDMX->Type.ArrayType == DMX_SINGLEARRAY ) {

                if ( *SeekUpDMX->Single.ArrayPtrLoc != NULL ) {
                    return ( *SeekUpDMX->Single.ArrayPtrLoc );
                }

                SeekUpDMX = (DMX_Single *)SeekUpDMX + 1;

            }

            if ( SeekUpDMX->Type.ArrayType == DMX_DOUBLEARRAY ) {

                if ( *SeekUpDMX->Double.ArrayPtrLoc != NULL ) {
                    return ( *SeekUpDMX->Double.ArrayPtrLoc );
                }

                SeekUpDMX = (DMX_Double *)SeekUpDMX + 1;

            }

            if ( SeekUpDMX->Type.ArrayType == DMX_TRIPLEARRAY ) {

                if ( *SeekUpDMX->Triple.ArrayPtrLoc != NULL ) {
                    return ( *SeekUpDMX->Triple.ArrayPtrLoc );
                }

                SeekUpDMX = (DMX_Triple *)SeekUpDMX + 1;

            }
        }
}

