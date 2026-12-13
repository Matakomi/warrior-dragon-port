// Header file for HITITLE.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TitleProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL TitleProc (
        uint8 Quit,     // forced clean-up
        void * Instance // Instance data (ignored)
        );

void TOPLEVEL DrawCopyright (
        uint32 * Frame          // Current drawing frame
        );

void TOPLEVEL DrawTitleScreen (
        uint32 * Frame          // Current drawing frame
        );


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


LOWOS_SURFACE g_TitleScreenSurface = NULL;
GFXUTILS_FONTHANDLE g_TitleScreenFont = NULL;
static uint8 g_LastTitleBrightness = 164;
