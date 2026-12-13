
// Header file to be used by C programs using LOWOS


#ifndef LOWOS_EXTERN_AlreadyDefined
#define LOWOS_EXTERN_AlreadyDefined


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"
#include "..\memserve\extern.h"
#include "..\miscmath\extern.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define LOWOS_LDFILE        0   // Specifies that data is in its own file
#define LOWOS_LDRESOURCE    1   // Specifies that data is the app's resource

#define LOWOS_FULLSCREEN    1   // Requests full-screen mode
#define LOWOS_WINDOWED      2   // Requests windowed mode
#define LOWOS_TOGGLE        0   // Requests the opposite of current mode

#define LOWOS_SND16BIT          1
#define LOWOS_SNDSTEREO         2
#define LOWOS_SNDSIGNED         4
#define LOWOS_SNDLITTLEENDIAN   8

#define LOWOS_ANYRGB        1   // Specifies that the actual RGB format of the
                                // screen doesn't really matter
#define LOWOS_PAGEFLIPPING  2   // Specifies that two flipping surfaces should
                                // be created-- one to draw, one to regenerate
                                // the screen.
#define LOWOS_VSCREEN       4   // Specifies that the screen should be created
                                // with a virtual screen in system memory
                                // which is copied to the real screen during
                                // the call to LOWOS_EndFrame.  This virtual
                                // screen can be locked and written to.

#define LOWOS_CONVERTED     1   // Specifies that the image has been converted
                                // to the screen's optimal format (PDF)
#define LOWOS_ALPHA         2   // Specifies that the surface has 8 bits of
                                // alpha information before each pixel color.
#define LOWOS_OPACITY       4   // Specifies that the Opacity member is valid
                                // when blitting, or says that a surface should
                                // allow blitting with Opacity.
#define LOWOS_TRANSPARENT   8   // Specifies that a certain color (specified
                                // when registering the surface) is not to
                                // be copied.

#define LOWOS_ALLOWSILENCE  1   // A flag for sound output specifying that
                                // LOWOS should simulate sound output, for
                                // timing purposes, even if sound output fails.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
        uint8 red;
        uint8 green;
        uint8 blue;
        } LOWOS_PALETTE;            // Individual member of palette

typedef struct {
        struct {
                uint8 Bits;     // The amount of bits for this channel - 1
                uint8 Shift;    // The amount of bits following this channel
                } Red, Green, Blue;     // One for each channel
        } LOWOS_BITMASK;

typedef struct BANLIST_T {
    struct BANLIST_T * Next;
                        // Next structure in a linked list, or NULL if none
    uint32 ip;          // The IP address that is banned (network byte order)
    } LOWOS_BANLIST;

typedef void LOWOS_NWCB (
    uint32 ConnectionID,    // The ID of the connection that the message
                            // pertains to
    uint8 Message           // The message (see below)
    );                      // Network Callback


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void * LOWOS_SURFACE;

typedef struct {
        uint8 Locked;       // TRUE if mechanism is locked, FALSE otherwise
        } LOWOS_LOCK;       // A locking mechanism...  Applications should
                            // not attempt to access individual members of
                            // this structure.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CALLBACK FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void TOPLEVEL LOWOS_CBPAUSE (
        uint8 NewState          // New state (1 = paused, 0 = unpaused)
        );

typedef void TOPLEVEL LOWOS_CBREFRESH ();


typedef void TOPLEVEL LOWOS_CBDESTROY ();

typedef void TOPLEVEL LOWOS_CBSndStream (
        void * Buffer,      // Sound data area to fill
        uint32 BufferSize,  // Size of buffer (in bytes)
        uint16 HZ,          // Requested HZ of playback
        uint8 Format        // Requested format of data
        );





// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


uint8 TOPLEVEL LOWOS_CreateScreen (
        uint8 Mode,                     // Mode number to switch to
        LOWOS_CBREFRESH * CBRefresh,    // Callback function when a screen
                                        // refresh is necessary
        LOWOS_CBPAUSE * CBPause,        // Callback function when a program is
                                        // paused or unpaused
        LOWOS_CBDESTROY * CBDestroy,    // Callback function when the screen
                                        // has been requested to terminate
        char * Name,                    // Pointer to ASCIIZ string for name
        uint8 Scope,                    // Desired screen scope
        uint8 Flags                     // Any combination of the following:
                                        // LOWOS_PAGEFLIPPING: Page Flipping
                                        //     is enabled
                                        // LOWOS_ANYRGB: If an RGB mode was
                                        //     selected, the actual RGB mode
                                        //     used might not be the same
                                        // LOWOS_VSCREEN: Create a virtual
                                        //     lockable screen in system mem
                                        //     that is copied to real screen
                                        //     during LOWOS_EndFrame
        );

extern void TOPLEVEL LOWOS_DestroyScreen ();

extern void TOPLEVEL LOWOS_SetCallbacks (
        LOWOS_CBREFRESH * CBRefresh,    // Callback function when a screen
                                        // refresh is necessary
        LOWOS_CBPAUSE * CBPause,        // Callback function when a program is
                                        // paused or unpaused
        LOWOS_CBDESTROY * CBDestroy     // Callback function when the app.
                                        // has been requested to terminate
        );

uint8 TOPLEVEL LOWOS_GetConvertedMode (
        LOWOS_BITMASK * BitMaskAWP,     // The Bit Mask is written to this
                                        // address
        uint16 * Horizontal,            // Horizontal resolution (pixels per
                                        // row) is written to this address
        uint16 * Vertical               // Vertical resolution (amount of rows)
                                        // is written to this address
        );
uint8 TOPLEVEL LOWOS_GetDesiredMode (
        LOWOS_BITMASK * BitMaskAWP,     // The Bit Mask is written to this
                                        // address
        uint16 * Horizontal,            // Horizontal resolution (pixels per
                                        // row) is written to this address
        uint16 * Vertical               // Vertical resolution (amount of rows)
                                        // is written to this address
        );

void * TOPLEVEL LOWOS_LockVScreen (
        uint32 * StrideAWP              // Location to write the stride (the
                                        // width of each raster line)
        );
void TOPLEVEL LOWOS_UnlockVScreen ();

void TOPLEVEL LOWOS_EndFrame ();

uint8 TOPLEVEL LOWOS_ScreenScope (
        uint8 NewScope      // Desired screen scope
        );

void TOPLEVEL LOWOS_Blit (
        uint32 SizeX,           // Total pixels to copy per raster line
        uint32 SizeY,           // Total raster lines to copy
        sint32 DestX,           // Destination X position on screen
        sint32 DestY,           // Destination Y position on screen
        uint32 SourceX,         // Source X position on surface
        uint32 SourceY,         // Source Y position on surface
        uint32 SourceStride,    // Width of source surface in bytes
        void * SourceImage,     // Pointer to source surface
        uint8 Flags,            // Any combination of the following:
                                // LOWOS_CONVERTED: Surface has been
                                //     preconverted to screen's optimal mode.
                                // LOWOS_ALPHA: Each pixel of surface data
                                //     follows 8 bits of Alpha channel info
                                //     (RGB mode only)
                                // LOWOS_TRANSPARENT: Colors matching the
                                //     TColor parameter will not be copied.
                                // LOWOS_OPACITY: Specifies that the Opacity
                                //     parameter is valid.
        uint8 Opacity           // Opacity level, 0 to 255 (RGB mode only)
        );

void TOPLEVEL LOWOS_BlitRegistered (
        uint32 SizeX,               // Total pixels to copy per raster line
        uint32 SizeY,               // Total raster lines to copy
        sint32 DestX,               // Destination X position on screen
        sint32 DestY,               // Destination Y position on screen
        uint32 SourceX,             // Source X position on surface
        uint32 SourceY,             // Source Y position on surface
        LOWOS_SURFACE SourceSurface // Registered Source Surface
        );

extern void TOPLEVEL LOWOS_SetTColor (
        uint32 TColor           // New transparent color
        );

LOWOS_SURFACE TOPLEVEL LOWOS_RegisterSurface (
        void * ImageData,       // A pointer to the surface's pixel data.
        uint32 Stride,          // The amount of bytes per raster line.
        uint32 Lines,           // The amount of raster lines in the surface.
        uint8 Flags             // Any combination of the following:
                                // LOWOS_CONVERTED: Surface was converted
                                //     to primary display format.
                                // LOWOS_ALPHA: Each pixel of surface data
                                //     follows 8 bits of Alpha channel info.
                                // LOWOS_OPACITY: Surface can be drawn with
                                //     differing Opacity.
                                // LOWOS_TRANSPARENT: Colors matching the
                                //     TColor parameter will not be copied.
        );

extern void TOPLEVEL LOWOS_UnregisterSurface (
        LOWOS_SURFACE Surface       // Surface to un-register
        );



extern void TOPLEVEL LOWOS_SetPalette (
        LOWOS_PALETTE * PaletteEntries, // A list of palette entries
        uint32 Amount,                  // Amount of entries to overwrite
        uint32 First                    // First entry to overwrite
        );

extern void TOPLEVEL LOWOS_GetPalette (
        LOWOS_PALETTE * PaletteEntries, // A list of palette entries
        uint32 Amount,                  // Amount of entries to overwrite
        uint32 First                    // First entry to overwrite
        );

extern void TOPLEVEL LOWOS_EndFrame ();

extern void TOPLEVEL LOWOS_Poll ();

extern uint32 TOPLEVEL LOWOS_LoadData (
        uint32 * LocalData,     // Pointer to 4 uint32's of localized data
        char * DataName,        // Pointer to the ASCIIZ file or resource name
        uint32 FirstByte,       // First byte in file to start reading from
        uint32 Size,            // Amount of bytes to read from the file
        void ** Location,       // Place to write the location of the data
        uint8 Flags             // Extra flags
        );

extern void TOPLEVEL LOWOS_FreeData (
        uint32 * LocalData      // Pointer to 4 uint32's of localized data
        );

extern uint8 TOPLEVEL LOWOS_InitKeyboard ();

extern void TOPLEVEL LOWOS_SetTypematic (
        uint32 InitWait,    // Initial wait before first repetition in ms
        uint32 Wait         // Wait between each repetition in ms
        );

extern uint8 TOPLEVEL LOWOS_GetKeyState (
        uint8 KeyCode           // PC standard keycode
        );

extern void TOPLEVEL LOWOS_SetKeyTypematicMask (
        uint32 KeyTypematicMask[8]  // Mask of keys affected by typematic
        );

extern uint8 TOPLEVEL LOWOS_GetKey ();

extern void TOPLEVEL LOWOS_ClearKeyboard ();

extern void TOPLEVEL LOWOS_FreeKeyboard ();

uint8 TOPLEVEL LOWOS_InitJoystick (
        uint8 JoystickID            // Which joystick to initialize
        );

void TOPLEVEL LOWOS_FreeJoystick (
        uint8 JoystickID            // Which joystick to free
        );

void TOPLEVEL LOWOS_ClearJoystick (
        uint8 JoystickID            // Which joystick to clear
        );

uint32 TOPLEVEL LOWOS_GetJoyState (
        uint8 JoystickID        // Which joystick to check
        );

uint8 TOPLEVEL LOWOS_GetJoyEvent (
        uint8 JoystickID        // Which joystick to check
        );


uint8 TOPLEVEL LOWOS_StartStreamedOutput (
        LOWOS_CBSndStream StreamFunction,   // Callback to make more
                                            // streamed data
        uint8 Flags             // A combination of the following flags:
                                //      LOWOS_ALLOWSILENCE
        );

extern void TOPLEVEL LOWOS_StopStreamedOutput ();

uint64 TOPLEVEL LOWOS_GetTimerFrequency ();
uint64 TOPLEVEL LOWOS_GetTimerCount ();

char * TOPLEVEL LOWOS_GetCommandLine ( void );

void TOPLEVEL LOWOS_Initialize ( void );

void TOPLEVEL LOWOS_ConvertBitmap (
        LOWOS_BITMASK * BitMaskSrc,
                                // Pointer to a LOWOS_BITMASK structure
                                // that describes the source image
        LOWOS_BITMASK * BitMaskDest,
                                // Pointer to a LOWOS_BITMASK structure
                                // that describes the destination image
        void * Dest,            // Pointer to the destination screen
                                // image
        void * Src,             // Pointer to the source screen image
        uint32 SizeY,           // Vertical lines to copy
        uint32 SizeX,           // Pixels to copy
        uint32 DestPitch,       // Pitch of destination screen
        uint32 SrcPitch,        // Pitch of source screen
        uint8  Flags,           // Any combination of the following:
                                // LOWOS_ALPHA: Each pixel of surface data
                                //    follows 8 bits of Alpha channel info.
                                // LOWOS_TRANSPARENT: Colors matching the
                                //    TColor parameter will not be copied.
        uint8  SrcBPP,          // Amount of bytes per pixel in source
                                // image (excluding alpha byte)
        uint8  DestBPP          // Amount of bytes per pixel in dest
                                // image (excluding alpha byte)
        );

void TOPLEVEL LOWOS_BlitBitmap (
        LOWOS_BITMASK * BitMaskSrc,
                                // Pointer to a LOWOS_BITMASK structure
                                // that describes the source image
        LOWOS_BITMASK * BitMaskDest,
                                // Pointer to a LOWOS_BITMASK structure
                                // that describes the destination image
        void * Dest,            // Pointer to the destination screen
                                // image
        void * Src,             // Pointer to the source screen image
        uint32 SizeY,           // Vertical lines to copy
        uint32 SizeX,           // Pixels to copy
        uint32 DestPitch,       // Pitch of destination screen
        uint32 SrcPitch,        // Pitch of source screen
        uint8  Flags,           // Any combination of the following:
                                // LOWOS_ALPHA: Each pixel of surface data
                                //    follows 8 bits of Alpha channel info.
                                // LOWOS_TRANSPARENT: Colors matching the
                                //    TColor parameter will not be copied.
                                // LOWOS_OPACITY: Specifies that the Opacity
                                //    parameter is valid.
        uint8  SrcBPP,          // Amount of bytes per pixel in source
                                // image (excluding alpha byte)
        uint8  DestBPP,         // Amount of bytes per pixel in dest
                                // image (excluding alpha byte)
        uint32 TColor,          // Transparent color not to copy
        LOWOS_BITMASK * BitMaskTColor,
                                // Pointer to a LOWOS_BITMASK structure
                                // that describes the transparent color (or
                                // NULL if no TColor)
        uint8  Opacity          // A value between 0 and 255 that shows the
                                // global transparency level.  255 = totally
                                // opaque, 0 = not drawn.
        );

uint8 TOPLEVEL LOWOS_BeginThread (
        uint32 (* StartAddress) (void *),
                            // Function that is called by the new thread (the
                            // entry point)
        uint32 StackSize,   // Size of the stack to allocate for the new thread
        void * Parameter    // A pointer that is passed to the StartAddress
                            // function
        );
void TOPLEVEL LOWOS_Lock (
        LOWOS_LOCK * Lock       // Mechanism which is to be locked
        );
void TOPLEVEL LOWOS_Unlock (
        LOWOS_LOCK * Lock       // Mechanism which is to be unlocked
        );
void TOPLEVEL LOWOS_InitLock (
        LOWOS_LOCK * Lock       // Mechanism which is to be initialized
        );





#endif
