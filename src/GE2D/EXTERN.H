

// Header for C programs using the GE2D module


#ifndef GE2D_EXTERN_AlreadyDefined
#define GE2D_EXTERN_AlreadyDefined


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED EXTERNAL HEADERS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"
#include "..\memserve\extern.h"
#include "..\lowos\extern.h"
#include "..\dataserv\extern.h"
#include "..\gfxutils\extern.h"




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


#define FACING_UP       0
#define FACING_DOWN 1
#define FACING_LEFT 2
#define FACING_RIGHT    3

#define MAXITEMS        20     /* port: ten in the original rules */

#define NPC_INIT   0
#define NPC_FREE   1
#define NPC_TALK   2
#define NPC_PUSH   3
#define NPC_FRAME  4
#define NPC_CONTINUE    5       // User just loaded the game

#define MAP_INIT   0
#define MAP_FREE   1
#define MAP_MOVE   2    // Character just moved to a new tile
#define MAP_CONTINUE    3       // User just loaded the game

#define EQUITEM_WEAPON     1
#define EQUITEM_ARMOR      2
#define EQUITEM_SHIELD     3

#define PRESSED_UP       1
#define PRESSED_DOWN     2
#define PRESSED_LEFT     3
#define PRESSED_RIGHT    4
#define PRESSED_START    5
#define PRESSED_CANCEL   6

#define SFX_LETTER          0
#define SFX_LASTLETTER      1
#define SFX_HEAL            2
#define SFX_BUY             3
#define SFX_HIT             4
#define SFX_MISS            5
#define SFX_EHIT            6
#define SFX_EMISS           7
#define SFX_SEL             8
#define SFX_RECV            9
#define SFX_TCHEST          10

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION CALLBACKS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void TOPLEVEL NPCPROC (
    struct NPC_tag * npc,      // NPC to act on
    uint32  Index,      // Index identifier of NPC
    uint8   NPCMessage  // Message sent to NPC
    );

typedef void TOPLEVEL MAPPROC (
    struct MAP_tag * Map,      // Map to act on
    uint8   MapMessage  // Message determining how to behave
    );

typedef void TOPLEVEL ITEMPROC (
        uint32  Index,      // Index into inventory identifying object
        struct FIGHT_tag * Fight    // Structure describing current fight (NULL
                                    // = no battle)
        );

typedef uint8 TOPLEVEL LOGICPROC (
    uint8   Quit,           // TRUE if being called to forcefully clean all
                            // resources and quit
    void *  Instance        // Instance data
    );

typedef void TOPLEVEL DRAWITEMPROC (
        void * Instance         // Data about instance of object
        );

typedef void * TOPLEVEL GETPROCPTR (
        uint32  ID          // Identification of procedure
        );

typedef uint32 TOPLEVEL GETPROCID (
        void * Procedure        // Procedure to return identification of
        );

typedef void TOPLEVEL NEWGAMEPROC (
        uint8 Type          // 0 = Start new game
                            // 1 = Load new game
        );

typedef void TOPLEVEL SFXPROC (
        uint8   Type        // Type of sound effect to play
        );


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
    uint32  XPos;       // X position on map
    uint32  YPos;       // Y position on map
    sint8   PixelOffset;    // Offset of pixels in respect to direction
    uint8   Direction;  // Direction headed (FACING_UP, FACING_DOWN,
                // FACING_LEFT, FACING_RIGHT)
    uint32  DrawIndex;  // Index in drawing queue
    LOWOS_SURFACE Surface;
                // Surface of drawing images
    } BODY;

typedef struct {
    BODY    Body;       // General character data
    uint16  Experience; // Current amount of experience earned
    uint16  HitPoints;  // Amount of hit points remaining
    uint8   Weapon;     // Currently owned weapon ( 0 = none )
    uint8   Armor;      // Currently owned armor ( 0 = none )
    uint8   Shield;     // Currently owned shield ( 0 = none )
    uint8   Items[MAXITEMS];    // Currently owned items ( 0 = none )
    uint32  Gold;       // Amount of gold owned
    } HERO;

struct NPC_tag {
    BODY    Body;       // General character data
    void *  Instance;   // Instance data
    NPCPROC * NPCProc;  // Procedure to call to send messages to an NPC
    };

typedef struct NPC_tag NPC;

struct MAP_tag {
    uint32 XSize;       // Horizontal size of map
    uint32 YSize;       // Vertical size of map
    LOWOS_SURFACE Surface;
                        // Surface of the source tile set
    void * Instance;    // Instance data
    MAPPROC * MapProc;  // Procedure to call to send messages to a map
    uint8 * Tile;       // Location of tile grid
    };

typedef struct MAP_tag MAP;

typedef struct {
    uint32 Attack;      // Attack power
    uint32 Defense;     // Defense power
    uint32 Weapon;      // Weapon power
    uint32 Shield;      // Shield power
    uint16 MaxHitPoints;    // Maximum hit points
    uint32 Gold;        // Gold rewarded for defeat
    uint32 Experience;  // Experience rewarded for defeat
    char Name[16];      // Name of enemy
    } ENEMY;

typedef struct {
    uint32  Attack;     // Attack power
    uint32  Defense;    // Defense power
    uint16  MaxHitPoints;   // maximum hit points, NULL = end of list
    uint32  Experience; // Experience required
    } LEVEL;

typedef struct {
    uint32  Enhance;    // Amount to enhance attack or defense
    char    Name[16];   // ASCIIZ of item name
    uint8   Type;       // Type of item
                        // NULL = end of list
    } EQUIPPEDITEM;

typedef struct {
    char    Name[16];       // ASCIIZ of item name
    ITEMPROC * ItemProc; // Procedure called when item is used
                        // NULL = end of list
    uint8   Crucial;        // TRUE if user is allowed to drop it
    } ITEM;

struct FIGHT_tag {
        uint32  EnemyHP;            // Enemy's hit points
        sint32  EnemyAttackBonus;   // Enemy's attack bonus
        sint32  EnemyDefenseBonus;  // Enemy's defense bonus
        sint32  HeroAttackBonus;    // Hero's attack bonus
        sint32  HeroDefenseBonus;   // Hero's defense bonus
        ENEMY * Enemy;              // Enemy
        };

typedef struct FIGHT_tag FIGHT;

typedef struct {
        uint32 XSize;               // Horizontal size of map
        uint32 YSize;               // Vertical size of map
        void * Unused;              // Unused
        uint8 Tile[];               // Tile types
        } LOADMAP;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ClearDrawItems ( void );

uint8 TOPLEVEL GE2D_AddDrawItem (
        DRAWITEMPROC * Callback,        // Function to call to draw
        void * Instance,                // Instance data to pass to call
        uint8 Layer                     // Layer number, 0 to 7
        );

void TOPLEVEL GE2D_RemoveDrawItem (
        uint8 Index             // Index to delete
        );

void TOPLEVEL GE2D_DrawFrame ( void );

void TOPLEVEL GE2D_StartGame (
        GFXUTILS_FONTHANDLE Font,
        LOWOS_SURFACE DialogBox,
        LEVEL * LevelList,
        ITEM * ItemList,
        EQUIPPEDITEM * EquippedItemList,
        LOGICPROC * TitleProc,      // Callback for customizing title screen
        GETPROCID * GetProcID,          // Gets a unique identifier for all
                                        // callbacks for saving into a save
                                        // game file where pointers are
                                        // invalidated at load time
        GETPROCPTR * GetProcPtr,        // Callback for getting the address
                                        // of a procedure ID code
        NEWGAMEPROC * NewGameProc,  // Procedure to call to initialize a
                                    // new game
        SFXPROC * SFXProc,          // Function to call to make a sound effect
        void * GeneralInfo,         // General game info which can be saved
                                    // in save game
        uint32 GeneralInfoSize,     // Size of general info
        LOWOS_PALETTE * Palette     // Palette for game
        );


void TOPLEVEL GE2D_Quit ();

void TOPLEVEL GE2D_Initialize ( void );

MAP * TOPLEVEL GE2D_GetMap ( void );
HERO * TOPLEVEL GE2D_GetHero ( void );
void TOPLEVEL GE2D_SetMap (
        MAPPROC * MapProc       // Procedure of map to create
        );
uint32 TOPLEVEL GE2D_AddNPC (
        NPCPROC * NPCProc       // Procedure of NPC to create
        );
NPC * TOPLEVEL GE2D_GetNPC (
        uint32 Index        // Index identifier of NPC
        );
void TOPLEVEL GE2D_FreeNPCs ();

void TOPLEVEL GE2D_ConvertMapData (
        void * RawMap,          // Raw map as loaded from file
        void * TileSet          // Pointer to raw 256x256 tile set image
        );

void TOPLEVEL GE2D_FreeMapData ();


void * TOPLEVEL GE2D_AllocateInstanceData (
        uint32  Size
        );

void TOPLEVEL GE2D_FreeInstanceData (
        void * Instance
        );

void TOPLEVEL GE2D_InstantiateData (
        void * Data,
        uint32 Size
        );

void TOPLEVEL GE2D_InitNPC (
        NPC * npc,          // NPC to initialize
        void * RawImage     // Raw image of the NPC's frames
        );

void TOPLEVEL GE2D_UninitNPC (
        NPC * npc           // NPC to initialize
        );

void TOPLEVEL GE2D_Walk (
        BODY * Body             // Body to start walking
        );

uint32 TOPLEVEL GE2D_Menu (
        char * Options,     // Formatted string of options
        uint8 Cancellable,  // TRUE if user is allowed to cancel
        uint32 XPos,        // Position of left side of box
        uint32 YPos         // Position of top side of box
        );

void TOPLEVEL GE2D_Say (
        char * String,      // String to say into main dialog box
        uint8 Wait          // True if should force a wait after saying
        );

void TOPLEVEL GE2D_CloseDialogBox ( void );

void TOPLEVEL GE2D_ShowStatusPopup ( void );

// port: describe what the next menu sells
void TOPLEVEL GE2D_SetMenuGoods ( const int * Goods, uint32 Count );

void TOPLEVEL GE2D_HideStatusPopup ( void );

uint32 TOPLEVEL GE2D_GetLevel (
        uint32  Experience          // Amount of experience user has
        );

void TOPLEVEL GE2D_EnterBattle (
        LOWOS_SURFACE BackgroundGFX,    // Background for battle
        LOWOS_SURFACE EnemyGFX,         // Picture of enemy
        ENEMY * Enemy,                  // Structure describing enemy
        char * StartMessage,            // Special starting message (NULL to
                                        // use "Enemy Attacks")
        char * RunMessage               // Special run message (or NULL--
                                        // player can't run if message is used)
        );


void TOPLEVEL GE2D_ShowFullStatus ();

uint32 TOPLEVEL GE2D_UseItem (
        FIGHT * Fight       // Information about the current fight (NULL =
                            // no fight happening)
        );

uint8 TOPLEVEL GE2D_GetRandom ();

void TOPLEVEL GE2D_WaitForKeypress ();

void TOPLEVEL GE2D_FadeOn (
        uint8   Speed               // 4.4 fixed point speed of fading
        );

void TOPLEVEL GE2D_FadeOff (
        uint8   Speed               // 4.4 fixed point speed of fading
        );

uint8 TOPLEVEL GE2D_CheckInput (
        uint8 InputCode     // One of the PRESSED_* constants
        );

uint8 TOPLEVEL GE2D_GetInputAction ();

void TOPLEVEL GE2D_EnterGameLoop (
        LOGICPROC * LogicProc,      // Procedure to call each logical frame
        void * Instance             // Instance data to pass to LogicProc
        );

uint8 TOPLEVEL GE2D_CheckForItem (
        uint32  Item                // ID of item to check for
        );

uint32 TOPLEVEL GE2D_GetNPCAtSpot (
        uint32  XPos,       // X position on map to check (in tiles)
        uint32  YPos        // Y position on map to check (in tiles)
        );

void TOPLEVEL GE2D_AddMapDrawItems ( void );

#endif
