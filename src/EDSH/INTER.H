
// This is full of all of the interfacing routines

uint8 EDSH_CreateDMX (
        DMX_Description * UseMe,        // This points to the description list
        MEMSERVE_LISTHANDLE MemList,    // This is the memory list for arrays
        uint8 TempFlag                   // TRUE = Memory is flagged as TEMP
        );
uint8 EDSH_ResizeDMX (
        DMX_Description * UseMe,        // This points to the description list
        MEMSERVE_LISTHANDLE MemList,    // This is the memory list for arrays
        uint8 TempFlag                   // TRUE = Memory is flagged as TEMP
        );
void EDSH_DestroyDMX (
        DMX_Description * UseMe,        // This points to the description list
        MEMSERVE_LISTHANDLE MemList     // This is the memory list for arrays
        );
void EDSH_ClearDMX (
        DMX_Description * UseMe         // This points to the description list
        );


