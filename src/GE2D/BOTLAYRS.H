// Header for BOTLAYRS.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define MAXDRAWITEMS    32


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

struct {
        uint8 Layer;                // Anything from 0 to 7
        void * Instance;            // Instance data
        DRAWITEMPROC * DrawItemProc;// Location of callback function
        } g_DrawItems[MAXDRAWITEMS];


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ClearDrawItems ( void );

uint8 AddDrawItem (
        DRAWITEMPROC * DrawItemProc,    // Function to call to draw
        void * Instance,                // Instance data to pass to call
        uint8 Layer                     // Layer number, 0 to 7
        );

void RemoveDrawItem (
        uint8 Index             // Index to delete
        );

void DrawFrame ( void );

