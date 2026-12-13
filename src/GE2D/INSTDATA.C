// Top-level routines to handle instance data

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_AllocateInstanceData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * TOPLEVEL GE2D_AllocateInstanceData (
        uint32  Size
        ) {


        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // Allocates memory which will be saved when the game is saved

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        INSTANCEDATA * InstanceData;
        INSTANCEDATA ** InstanceDataSeekPtr;

        // АБВллллллллллллл CODE лллллллллллллВБА

        InstanceData = MemServe_Allocate (
                g_MemList,
                Size + sizeof ( INSTANCEDATA ),
                4,
                FALSE
                );

        InstanceData->Data = InstanceData + 1;
        InstanceData->Size = Size;
        InstanceData->Next = NULL;

        InstanceDataSeekPtr = &g_FirstInstanceData;

        while ( *InstanceDataSeekPtr ) {

            InstanceDataSeekPtr = &( (*InstanceDataSeekPtr)->Next );
        }

        *InstanceDataSeekPtr = InstanceData;

        return InstanceData->Data;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_FreeInstanceData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_FreeInstanceData (
        void * Instance
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // Frees a block allocated with GE2D_AllocateInstanceData

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        INSTANCEDATA * InstDataToFree;
        INSTANCEDATA ** InstanceDataSeekPtr;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Instance == NULL ) { return; }

        // Search for the entry which has the data and free it

        InstanceDataSeekPtr = &g_FirstInstanceData;

        BreakIf ( *InstanceDataSeekPtr == NULL )

        while ( (*InstanceDataSeekPtr)->Data != Instance ) {

            InstanceDataSeekPtr = &( (*InstanceDataSeekPtr)->Next );

            BreakIf ( *InstanceDataSeekPtr == NULL )
        }

        InstDataToFree = *InstanceDataSeekPtr;

        *InstanceDataSeekPtr = (*InstanceDataSeekPtr)->Next;

        MemServe_Free (
                g_MemList,
                InstDataToFree
                );
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_InstantiateData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_InstantiateData (
        void * Data,
        uint32 Size
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This takes an ordinary pointer and puts it on the instance data
        // list, so that it will be saved when the adventure is saved.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        INSTANCEDATA * InstanceData;
        INSTANCEDATA ** InstanceDataSeekPtr;

        // АБВллллллллллллл CODE лллллллллллллВБА

        InstanceData = MemServe_Allocate (
                g_MemList,
                sizeof ( INSTANCEDATA ),
                4,
                FALSE
                );

        InstanceData->Data = Data;
        InstanceData->Size = Size;
        InstanceData->Next = NULL;

        InstanceDataSeekPtr = &g_FirstInstanceData;

        while ( *InstanceDataSeekPtr ) {

            InstanceDataSeekPtr = &( (*InstanceDataSeekPtr)->Next );
        }

        *InstanceDataSeekPtr = InstanceData;

}

