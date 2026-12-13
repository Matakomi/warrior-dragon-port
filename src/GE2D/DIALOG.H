// Header for DIALOG.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define MENU_LEFTMARGIN     16
#define MENU_RIGHTMARGIN    8
#define MENU_AFTERCOLUMN    16

#define MENU_TOPSPACING     8
#define MENU_AFTEROPTION    4
#define MENU_BOTTOMSPACING  0
#define MENU_FONTHEIGHT     8

#define MENU_SELECTX        0

#define SAYBOX_HCHARS       200      // Characters per horizontal line (bytes of UTF-8)
#define SAYBOX_VCHARS       6       // Lines in dialog box
#define SAYBOX_LRMARGIN     12
#define SAYBOX_TBMARGIN     6
#define SAYBOX_TEXTHEIGHT   10
#define SAYBOX_WIDTH        208
#define SAYBOX_HEIGHT       ( SAYBOX_TEXTHEIGHT * SAYBOX_VCHARS + 2 * SAYBOX_TBMARGIN )
#define SAYBOX_XPOS         160 - ( SAYBOX_WIDTH / 2 )
#define SAYBOX_YPOS         196 - SAYBOX_HEIGHT




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
        uint32 BoxXSize;    // X size of dialog box
        uint32 BoxYSize;    // Y size of dialog box
        uint32 BoxXPos;     // X position of dialog box
        uint32 BoxYPos;     // Y position of dialog box
        char * Options;     // Pointer to formatted option string
        uint8  Selections;  // Amount of selections
        uint32 Choice;      // Current choice (0= first selection)
        uint8  Cancellable; // TRUE if user is allowed to cancel
        uint32 ColumnX[4];  // X positions on screen of each column
                            // (where -1 means no such column)
        uint8  Flash;       // Counter for flashing
        uint32 First;       // port: the row at the top of a long menu
        uint8  Rows;        // port: how many rows are shown
        } MENU;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

struct {
        uint8   Initialized;        // TRUE if shown on screen
        uint32  DrawIndex;          // Drawing index
        char    TextBuffer[SAYBOX_VCHARS][SAYBOX_HCHARS];
                                    // Buffer of displayed text
        char *  AddingText;         // Pointer to text being added, NULL if
                                    // no text is being added
        uint8   Line;               // Line to add to
        uint8   Waiting;            // TRUE if in waiting mode
        uint8   Flash;              // Counter for flashing
        uint8   LinesSince;         // Lines since started writing
        uint8   Wait;               // TRUE if should force a wait after saying
        uint8   LastSound;          // TRUE if made the last letter sound
        } g_SayBox;

struct {
        uint8   Initialized;        // TRUE if shown on screen
        uint32  DrawIndex;          // Drawing index
        } g_StatusPopup;



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GE2D_Menu (
        char * Options,     // Formatted string of options
        uint8 Cancellable,  // TRUE if user is allowed to cancel
        uint32 XPos,        // Position of left side of box
        uint32 YPos         // Position of top side of box
        );

void TOPLEVEL DrawMenuProc (
        MENU * Instance         // Instance of menu to draw
        );

uint8 TOPLEVEL MenuLogicProc (
        uint8   Quit,      // TRUE if must quit
        MENU *  Instance   // Instance of menu to process
        );

void TOPLEVEL GE2D_Say (
        char * String,      // String to say into main dialog box
        uint8 Wait          // True if should force a wait after saying
        );

void TOPLEVEL DrawSayProc (
        void * Instance         // Ignored
        );

uint8 TOPLEVEL SayLogicProc (
        uint8   Quit,      // TRUE if must quit
        void *  Instance   // Not used
        );

void TOPLEVEL GE2D_CloseDialogBox ( void );

void TOPLEVEL GE2D_ShowStatusPopup ( void );

void TOPLEVEL GE2D_HideStatusPopup ( void );

void TOPLEVEL DrawStatusPopup (
        void * Instance             // Ignored
        );

void TOPLEVEL GE2D_ShowFullStatus ();

void TOPLEVEL DrawFullStatus (
        void * Instance         // Unused
        );

uint8 TOPLEVEL FullStatusLogicProc (
        uint8 Quit,                 // TRUE if told to clean up
        void * Instance             // Unused
        );


