// Header file for BOTTOM.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CheckSpot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 CheckSpot (
        uint32  XPos,       // X position on map to check (in tiles)
        uint32  YPos        // Y position on map to check (in tiles)
        );

uint32 GetNPCAtSpot (
        uint32  XPos,       // X position on map to check (in tiles)
        uint32  YPos        // Y position on map to check (in tiles)
        );

void SaveInstanceData (
        FILE * File,            // File to write to
        void * Instance         // Pointer to instance data to save
        );

void * LoadInstanceData (
        FILE * File             // File to write to
        );

