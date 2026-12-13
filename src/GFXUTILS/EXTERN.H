
// Header file to be used by C programs using GFXUTILS


#ifndef GFXUTILS_EXTERN_AlreadyDefined
#define GFXUTILS_EXTERN_AlreadyDefined

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\memserve\extern.h"
#include "..\lowos\extern.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void * GFXUTILS_FONTHANDLE;



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GFXUTILS_Initialize ( void );

GFXUTILS_FONTHANDLE TOPLEVEL GFXUTILS_CreateFont (
        void * Source,          // Location of source bitmap data
        uint32 SourceStride,    // Stride of source bitmap data
        uint32 SourceHeight,    // Height of source bitmap data
        char * ASCIITable,      // Accompanying ASCII table
        uint32 Separator,       // Color that signifies new font
        uint16 SpaceSize,       // Pixels to skip when using undefined letters
        uint16 Tracking,        // Space between each letter
        uint8 Flags             // Flags for extra information
        );


extern void TOPLEVEL GFXUTILS_DestroyFont (
        GFXUTILS_FONTHANDLE DestroyMe   // Font to destroy
        );

void TOPLEVEL GFXUTILS_WriteTextToScreen (
        GFXUTILS_FONTHANDLE UseMe,  // Font to use
        sint32 DestX,               // X location of left/right/center position
        sint32 DestY,               // Y location of the top of the text
        uint16 BoundaryX,           // X location of bounding rectangle
        uint16 BoundaryY,           // Y location of bounding rectangle
        uint16 BoundaryWidth,       // Width of bounding rectangle
        uint16 BoundaryHeight,      // Height of bounding rectangle
        char * Text,                // ASCIIZ text to display
        uint8 Flags,                // Flags to determine behavior:
                                    // GFXFF_CENTERED:  DestX is the center of
                                    // the text
                                    // GFXFF_RIGHT:  DestX is the right of the
                                    // text
                                    // GFXFF_OPACITY:  Opacity parameter is
                                    // valid
        uint8 Opacity               // Value from 0 to 255, transparency (high
                                    // color mode only)
        );


extern void TOPLEVEL GFXUTILS_ClearPalette ();

extern uint8 TOPLEVEL GFXUTILS_LoadSurface (
        void * Surface,             // Pointer to surface's pixel data
        uint32 SurfaceSize,         // Amount of pixels in the surface
        LOWOS_PALETTE * Palette,    // Pointer to the surface's palette data
        uint8 LastColor     // Last color number which represents a real color
        );

uint32 TOPLEVEL GFXUTILS_GetTextWidth (
        GFXUTILS_FONTHANDLE UseMe,      // Font to use
        char * Text                     // ASCIIZ text to return width of
        );

uint32 TOPLEVEL GFXUTILS_GetLetterWidth (
        GFXUTILS_FONTHANDLE UseMe,      // Font to use
        uint8 Letter                    // ASCII character to return width of
        );

extern void TOPLEVEL GFXUTILS_DrawTexturedTriangle ();
extern void TOPLEVEL GFXUTILS_DrawTexturedTriangle32 ();

void TOPLEVEL GFXUTILS_DrawLine (
        sint32 Point1x,         // X position of the first point, 16.16 format
        sint32 Point1y,         // Y position of the first point, 16.16 format
        sint32 Point2x,         // X position of the second point, 16.16 format
        sint32 Point2y,         // Y position of the second point, 16.16 format
        uint32 Color            // The color of the line
        );



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define GFXFF_CENTERED      1
#define GFXFF_RIGHT         2
#define GFXFF_OPACITY       4

#define GFXFF_TRANSPARENT   1
#define GFXFF_ALPHA         2


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

extern uint32 tm_screen_width;
extern uint32 tm_screen_height;
extern uint16 vertex1_x;
extern uint16 vertex1_y;
extern uint16 vertex2_x;
extern uint16 vertex2_y;
extern uint16 vertex3_x;
extern uint16 vertex3_y;
extern uint16 readver1_x;
extern uint16 readver1_y;
extern uint16 readver2_x;
extern uint16 readver2_y;
extern uint16 readver3_x;
extern uint16 readver3_y;
extern void * textureloc;
extern void * videoloc;


#endif
