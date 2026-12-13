// Top level (externally interfacing) DMX routines


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EDSH_CreateDMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 EDSH_CreateDMX (
        DMX_Description * UseMe,        // This points to the description list
        MEMSERVE_LISTHANDLE MemList,    // This is the memory list for arrays
        uint8 TempFlag                   // TRUE = Memory is flagged as TEMP
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 TotalSize;
        uint32 SizeX;
        uint32 SizeY;
        uint32 SizeZ;

        uint8 * ArrayLocation;

        DMX_Description * SeekUpDMX;
        uint8 * SeekUpData;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // ллл Figure out the total size of the array ллл

        TotalSize = DMX_GetSize ( UseMe, 0 );

        // ллл Allocate the space and zero it out ллл

        if ( TotalSize > 0 ) {

            ArrayLocation = MemServe_Allocate (
                    MemList,
                    TotalSize,
                    8,
                    TempFlag
                    );
            if ( ArrayLocation == NULL ) { return TRUE; }

            memset (
                    ArrayLocation,
                    0,
                    TotalSize
                    );

        } else {

            ArrayLocation = NULL;

        }

        // ллл Set all the valid pointers and set DataSize entries ллл

        SeekUpDMX = UseMe;
        SeekUpData = ArrayLocation;

        SizeX = SeekUpDMX->Header.SizeX->Size;      // Get SizeX.Size
        SeekUpDMX->Header.SizeX->DataSize = SizeX;  // Set SizeX.DataSize
        SeekUpDMX = (DMX_Header *)SeekUpDMX + 1;    // Skip header

        // Process each node one by one
        for (;;) {

            if ( SeekUpDMX->Type.ArrayType == DMX_EOLL ) { break; }

            if ( SeekUpDMX->Type.ArrayType == DMX_SINGLEARRAY ) {
                // Align size to boundary of ElementType size
                AlignPtr ( SeekUpData, SeekUpDMX->Single.ElementType );

                // Set Array Location
                * SeekUpDMX->Single.ArrayPtrLoc = SeekUpData;

                // Seek up Array Data
                SeekUpData += SeekUpDMX->Single.ElementType * SizeX;

                // Seek up SeekUpDMX
                SeekUpDMX = (DMX_Single *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_DOUBLEARRAY ) {
                // Align size to boundary of ElementType size
                AlignPtr ( SeekUpData, SeekUpDMX->Double.ElementType );

                // Set Array Location
                * SeekUpDMX->Double.ArrayPtrLoc = SeekUpData;

                // Get SizeY.Size and set SizeY.DataSize
                SizeY = SeekUpDMX->Double.SizeY->Size;
                SeekUpDMX->Double.SizeY->DataSize = SizeY;

                // Seek up Array Data
                SeekUpData += SeekUpDMX->Double.ElementType * SizeX * SizeY;

                // Seek up SeekUpDMX
                SeekUpDMX = (DMX_Double *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_TRIPLEARRAY ) {
                // Align size to boundary of ElementType size
                AlignPtr ( SeekUpData, SeekUpDMX->Triple.ElementType );

                // Set Array Location
                * SeekUpDMX->Triple.ArrayPtrLoc = SeekUpData;

                // Get SizeY.Size and set SizeY.DataSize
                SizeY = SeekUpDMX->Triple.SizeY->Size;
                SeekUpDMX->Triple.SizeY->DataSize = SizeY;

                // Get SizeZ.Size and set SizeZ.DataSize
                SizeZ = SeekUpDMX->Triple.SizeZ->Size;
                SeekUpDMX->Triple.SizeZ->DataSize = SizeZ;

                // Seek up Array Data
                SeekUpData += SeekUpDMX->Triple.ElementType * SizeX * SizeY * SizeZ;

                // Seek up SeekUpDMX
                SeekUpDMX = (DMX_Triple *)SeekUpDMX + 1;

                continue;
            }
        }

        return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EDSH_DestroyDMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void EDSH_DestroyDMX (
        DMX_Description * UseMe,    // This points to the description list
        MEMSERVE_LISTHANDLE MemList // This is the memory list for the arrays
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        DMX_Description * SeekUpDMX;
        void * ArrayMemory;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // ллл Deallocate the memory ллл

        ArrayMemory = DMX_GetArrayPointer ( UseMe );

        if ( ArrayMemory != NULL) {
            MemServe_Free (
                    MemList,
                    ArrayMemory
                    );
        }


        // ллл Zero out DataSize and array pointers ллл

        UseMe->Header.SizeX->DataSize = 0;
        SeekUpDMX = (DMX_Header *)UseMe + 1;

        for (;;) {

            if ( SeekUpDMX->Type.ArrayType == DMX_EOLL ) { break; }

            if ( SeekUpDMX->Type.ArrayType == DMX_SINGLEARRAY ) {
                * SeekUpDMX->Single.ArrayPtrLoc = NULL;

                SeekUpDMX = (DMX_Single *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_DOUBLEARRAY ) {
                * SeekUpDMX->Double.ArrayPtrLoc = NULL;
                SeekUpDMX->Double.SizeY->DataSize = 0;

                SeekUpDMX = (DMX_Double *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_TRIPLEARRAY ) {
                * SeekUpDMX->Triple.ArrayPtrLoc = NULL;
                SeekUpDMX->Triple.SizeY->DataSize = 0;
                SeekUpDMX->Triple.SizeZ->DataSize = 0;

                SeekUpDMX = (DMX_Triple *)SeekUpDMX + 1;

                continue;
            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EDSH_ResizeDMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 EDSH_ResizeDMX (
        DMX_Description * UseMe,        // This points to the description list
        MEMSERVE_LISTHANDLE MemList,    // This is the memory list for arrays
        uint8 TempFlag                  // TRUE = Memory is flagged as TEMP
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        DMX_Description * SeekUpDMX;
        uint32 NewSize;
        uint8 * NewArrayData;
        uint8 * OldArrayData;

        uint32 NewSizeX;
        uint32 NewSizeY;
        uint32 NewSizeZ;

        uint32 OldSizeX;
        uint32 OldSizeY;
        uint32 OldSizeZ;

        uint32 LowestSizeX;
        uint32 LowestSizeY;
        uint32 LowestSizeZ;

        uint8 * NewDataSeek;
        uint8 * NewDataSeek_XIndex;
        uint8 * NewDataSeek_YIndex;

        uint8 * OldDataSeek_XIndex;
        uint8 * OldDataSeek_YIndex;

        uint32 CountX;
        uint32 CountY;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // ллл Get size of new array data ллл

        NewSize = DMX_GetSize ( UseMe, 0 );

        // ллл Allocate and zero out new array data (if it exists) ллл

        if ( NewSize > 0 ) {
            NewArrayData = MemServe_Allocate (
                    MemList,
                    NewSize,
                    8,
                    TempFlag
                    );
            if ( NewArrayData == NULL ) { return TRUE; }

            memset (
                    NewArrayData,
                    0,
                    NewSize
                    );
        } else {

            NewArrayData = NULL;

        }

        // ллл Save address of old data (if it exists) ллл

        SeekUpDMX = (DMX_Header *)UseMe + 1;

        for (;;) {

            if ( SeekUpDMX->Type.ArrayType == DMX_EOLL ) {
                OldArrayData = NULL;
                break;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_SINGLEARRAY ) {
                OldArrayData = * SeekUpDMX->Single.ArrayPtrLoc;
                break;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_DOUBLEARRAY ) {
                OldArrayData = * SeekUpDMX->Double.ArrayPtrLoc;
                break;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_TRIPLEARRAY ) {
                OldArrayData = * SeekUpDMX->Triple.ArrayPtrLoc;
                break;
            }
        }

        // ллл Copy old data to new data (if they both exist) ллл

        NewDataSeek = NewArrayData;

        OldSizeX = UseMe->Header.SizeX->DataSize;
        NewSizeX = UseMe->Header.SizeX->Size;
        UseMe->Header.SizeX->DataSize = NewSizeX;

        SeekUpDMX = (DMX_Header *)UseMe + 1;

        if ( OldSizeX > NewSizeX ) {
            LowestSizeX = NewSizeX;
        } else {
            LowestSizeX = OldSizeX;
        }

        for (;;) {

            if ( SeekUpDMX->Type.ArrayType == DMX_EOLL ) { break; }

            if ( SeekUpDMX->Type.ArrayType == DMX_SINGLEARRAY ) {

                // Align NewDataSeek
                AlignPtr ( NewDataSeek, SeekUpDMX->Single.ElementType );

                // Copy from old data location to new data location
                if ( SeekUpDMX->Single.ElementType > 0 ) {

                    if ( LowestSizeX > 0 ) {
                        memcpy (
                                NewDataSeek,
                                * SeekUpDMX->Single.ArrayPtrLoc,
                                LowestSizeX * SeekUpDMX->Single.ElementType
                                );
                    }
                }

                // Store new array location
                * SeekUpDMX->Single.ArrayPtrLoc = NewDataSeek;

                // Seek up NewDataSeek
                NewDataSeek += SeekUpDMX->Single.ElementType * NewSizeX;

                // Seek to next DMX block
                SeekUpDMX = (DMX_Single *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_DOUBLEARRAY ) {

                // Align NewDataSeek
                AlignPtr ( NewDataSeek, SeekUpDMX->Double.ElementType );

                OldSizeY = SeekUpDMX->Double.SizeY->DataSize;
                NewSizeY = SeekUpDMX->Double.SizeY->Size;

                // Copy from old data location to new data location
                if ( SeekUpDMX->Double.ElementType > 0 ) {

                    if ( OldSizeY > NewSizeY ) {
                        LowestSizeY = NewSizeY;
                    } else {
                        LowestSizeY = OldSizeY;
                    }

                    NewDataSeek_XIndex = NewDataSeek;
                    OldDataSeek_XIndex = * SeekUpDMX->Double.ArrayPtrLoc;

                    for ( CountX = 0 ; CountX < LowestSizeX ; CountX++ ) {

                        if ( LowestSizeY > 0 ) {
                            memcpy (
                                    NewDataSeek_XIndex,
                                    OldDataSeek_XIndex,
                                    LowestSizeY * SeekUpDMX->Double.ElementType
                                    );
                        }

                        OldDataSeek_XIndex += OldSizeY * SeekUpDMX->Double.ElementType;
                        NewDataSeek_XIndex += NewSizeY * SeekUpDMX->Double.ElementType;
                    }

                }

                // Store new array location
                * SeekUpDMX->Double.ArrayPtrLoc = NewDataSeek;

                // Seek up NewDataSeek
                NewDataSeek += SeekUpDMX->Double.ElementType * NewSizeX * NewSizeY;

                // Set DataSize properly
                SeekUpDMX->Triple.SizeY->DataSize = NewSizeY;

                // Seek up to next DMX block
                SeekUpDMX = (DMX_Double *)SeekUpDMX + 1;

                continue;
            }

            if ( SeekUpDMX->Type.ArrayType == DMX_TRIPLEARRAY ) {

                // Align NewDataSeek
                AlignPtr ( NewDataSeek, SeekUpDMX->Triple.ElementType );

                OldSizeY = SeekUpDMX->Triple.SizeY->DataSize;
                NewSizeY = SeekUpDMX->Triple.SizeY->Size;

                OldSizeZ = SeekUpDMX->Triple.SizeZ->DataSize;
                NewSizeZ = SeekUpDMX->Triple.SizeZ->Size;

                // Copy from old data location to new data location
                if ( SeekUpDMX->Triple.ElementType > 0 ) {

                    if ( OldSizeY > NewSizeY ) {
                        LowestSizeY = NewSizeY;
                    } else {
                        LowestSizeY = OldSizeY;
                    }

                    if ( OldSizeZ > NewSizeZ ) {
                        LowestSizeZ = NewSizeZ;
                    } else {
                        LowestSizeZ = OldSizeZ;
                    }

                    NewDataSeek_XIndex = NewDataSeek;
                    OldDataSeek_XIndex = * SeekUpDMX->Triple.ArrayPtrLoc;

                    for ( CountX = 0 ; CountX < LowestSizeX ; CountX++ ) {

                        NewDataSeek_YIndex = NewDataSeek_XIndex;
                        OldDataSeek_YIndex = OldDataSeek_XIndex;

                        for ( CountY = 0 ; CountY < LowestSizeY ; CountY++ ) {

                            if ( LowestSizeY > 0 ) {
                                memcpy (
                                        NewDataSeek_YIndex,
                                        OldDataSeek_YIndex,
                                        LowestSizeZ * SeekUpDMX->Triple.ElementType
                                        );
                            }

                            OldDataSeek_YIndex += OldSizeZ * SeekUpDMX->Triple.ElementType;
                            NewDataSeek_YIndex += NewSizeZ * SeekUpDMX->Triple.ElementType;

                        }

                        OldDataSeek_XIndex += OldSizeY * OldSizeZ * SeekUpDMX->Triple.ElementType;
                        NewDataSeek_XIndex += NewSizeY * NewSizeZ * SeekUpDMX->Triple.ElementType;

                    }

                }

                // Store new array location
                * SeekUpDMX->Triple.ArrayPtrLoc = NewDataSeek;

                // Seek up NewDataSeek
                NewDataSeek += SeekUpDMX->Triple.ElementType * NewSizeX * NewSizeY * NewSizeZ;

                // Set DataSizes properly
                SeekUpDMX->Triple.SizeY->DataSize = NewSizeY;
                SeekUpDMX->Triple.SizeZ->DataSize = NewSizeZ;

                // Seek up to next DMX block
                SeekUpDMX = (DMX_Triple *)SeekUpDMX + 1;
                continue;
            }

        }

        // ллл Free old data (if it exists) ллл

        if ( OldArrayData != NULL ) {
            MemServe_Free (
                MemList,
                OldArrayData
            );
        }
        return FALSE;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EDSH_ClearDMX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void EDSH_ClearDMX (
        DMX_Description * UseMe         // This points to the description list
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 TotalSize;
        void * ArrayMemory;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // ллл Get the size of the record data ллл

        TotalSize = DMX_GetSize ( UseMe, 1 );
        if ( TotalSize == 0 ) { return; }

        // ллл Find the start of the memory and clear it ллл

        ArrayMemory = DMX_GetArrayPointer ( UseMe );

        if ( ArrayMemory != NULL ) {
            memset (
                    ArrayMemory,
                    0,
                    TotalSize
                    );
        }

}

