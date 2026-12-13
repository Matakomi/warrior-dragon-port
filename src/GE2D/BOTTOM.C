// General bottom level functions.

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CheckSpot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 CheckSpot (
        uint32  XPos,       // X position on map to check (in tiles)
        uint32  YPos        // Y position on map to check (in tiles)
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This checks the specified position on the map to see if it's
        // possible to walk there.  It returns TRUE if the spot is empty,
        // or FALSE if there is something blocking it (impassable tile, hero,
        // or NPC).

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Count;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // Return if tile is impassable

        if ( g_Map.Tile[ XPos + ( YPos * g_Map.XSize ) ] >= 128) {

            return FALSE;
        }


        // Return if hero is in the tile

        if ( (g_Hero.Body.XPos == XPos) && (g_Hero.Body.YPos == YPos) ) {

            return FALSE;
        }


        // Search through NPC's

        for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

            if ( g_NPCList[Count].NPCProc ) {

                if ( g_NPCList[Count].Body.XPos == XPos && g_NPCList[Count].Body.YPos == YPos ) {

                    return FALSE;
                }
            }
        }

        return TRUE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetNPCAtSpot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 GetNPCAtSpot (
        uint32  XPos,       // X position on map to check (in tiles)
        uint32  YPos        // Y position on map to check (in tiles)
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This checks the specified position on the map to see if it's
        // occupied by an NPC.  If it is, it returns the index identifier
        // of the NPC.  If not, it returns -1.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Search through NPC's

        for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

            if ( g_NPCList[Count].NPCProc ) {

                if ( g_NPCList[Count].Body.XPos == XPos && g_NPCList[Count].Body.YPos == YPos ) {

                    return Count;
                }
            }
        }

        return -1;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SaveInstanceData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SaveInstanceData (
        FILE * File,            // File to write to
        void * Instance         // Pointer to instance data to save
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This saves a uint32 denoting the size of the instance data, followed
        // by the instance data itself.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        INSTANCEDATA * InstanceData;

        static uint32   Zero = 0;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Search for instance data in list

        InstanceData = g_FirstInstanceData;

        for ( ; InstanceData ; InstanceData = InstanceData->Next ) {

            if ( InstanceData->Data == Instance ) {

                fwrite (
                        &InstanceData->Size,
                        4,
                        1,
                        File
                        );

                fwrite (
                        Instance,
                        1,
                        InstanceData->Size,
                        File
                        );

                return;
            }
        }

        fwrite (
                &Zero,
                4,
                1,
                File
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LoadInstanceData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * LoadInstanceData (
        FILE * File             // File to write to
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This loads instance data from the file, where the file format
        // is:  uint32 Size; char Data[Size];

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Size;

        void * Data;

        // АБВллллллллллллл CODE лллллллллллллВБА

        fread (
                &Size,
                4,
                1,
                File
                );

        if ( Size == 0 ) { return NULL; }

        Data = GE2D_AllocateInstanceData ( Size );

        fread (
                Data,
                1,
                Size,
                File
                );

        return Data;

}




