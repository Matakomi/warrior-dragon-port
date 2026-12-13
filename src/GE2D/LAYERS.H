// Header for LAYERS.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ClearDrawItems ( void );

uint8 TOPLEVEL GE2D_AddDrawItem (
        DRAWITEMPROC * DrawItemProc,    // Function to call to draw
        void * Instance,                // Instance data to pass to call
        uint8 Layer                     // Layer number, 0 to 7
        );

void TOPLEVEL GE2D_RemoveDrawItem (
        uint8 Index             // Index to delete
        );

void TOPLEVEL GE2D_DrawFrame ( void );

