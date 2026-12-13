// Header file for GE2D module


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
#define MAP_MOVE   2   // Character just moved to a new tile
#define MAP_CONTINUE    3       // User just loaded the game

#define EQUITEM_WEAPON     1
#define EQUITEM_ARMOR      2
#define EQUITEM_SHIELD     3

#define MAXNPCS 32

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
    struct NPC_tag * npc,       // NPC to act on
    uint32  Index,      // Index identifier of NPC
    uint8   NPCMessage  // Message sent to NPC
    );

typedef void TOPLEVEL MAPPROC (
    struct MAP_tag * Map,       // Map to act on
    uint8   MapMessage  // Message determining how to behave
    );

typedef uint8 TOPLEVEL LOGICPROC (
    uint8   Quit,           // TRUE if being called to forcefully clean all
                            // resources and quit
    void *  Instance        // Instance data
    );

typedef void TOPLEVEL ITEMPROC (
        uint32  Index,      // Index into inventory identifying object
        struct FIGHT_tag * Fight    // Structure describing current fight (NULL
                                    // = no battle)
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

struct INSTANCEDATA_tag {
        void * Data;    // Pointer to instance data
        uint32 Size;    // Size of instance data
        struct INSTANCEDATA_tag * Next;     // Pointer to next instance
                                            // data record
        };

typedef struct INSTANCEDATA_tag INSTANCEDATA;

typedef struct {
        uint32 XSize;               // Horizontal size of map
        uint32 YSize;               // Vertical size of map
        void * Unused;              // Unused
        uint8 Tile[];               // Tile types
        } LOADMAP;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static GFXUTILS_FONTHANDLE g_Font;          // Font for dialog boxes
static LOWOS_SURFACE g_DialogBox;           // Surface with dialog box tiles
static LEVEL * g_LevelList;                 // List of level information
static ITEM * g_ItemList;                   // List of item information
static EQUIPPEDITEM * g_EquippedItemList;   // List of equippable item info
static void * g_GeneralInfo;                // General info about game to
                                            // get saved and loaded with
                                            // the quest
static uint32 g_GeneralInfoSize;            // Size of info pointed to by
                                            // g_GeneralInfo
static LOWOS_PALETTE * g_Palette;           // Palette for game
static GETPROCID * g_GetProcID;             // Address of procedure to get
                                            // unique ID's for callbacks
static GETPROCPTR * g_GetProcPtr;           // Address of prcoedure to get
                                            // location of procs by ID
static NEWGAMEPROC * g_NewGame;             // Procedure to call to initialize
                                            // a new game
static SFXPROC * g_SFXProc;                 // Procedure to play a sound effect

static uint8 g_RequestedQuit = FALSE;       // TRUE when OS requests quit
static int g_NextStart = -1;                // port: log to load without the title

INSTANCEDATA * g_FirstInstanceData = NULL;  // Beginning of linked list of
                                            // instance data records

static MEMSERVE_LISTHANDLE g_MemList;       // Memory list

static MAP g_Map;                           // Current map
static HERO g_Hero;                         // Data about hero
static NPC g_NPCList[MAXNPCS];              // List of currently created NPC's

static sint32 g_DirectionOffsetX[] = {      // Table of pixel offsets for
        0, 0, -1, 1                         // each direction
        };

static sint32 g_DirectionOffsetY[] = {      // Table of pixel offsets for
        -1, 1, 0, 0                         // each direction
        };

static char g_TextArea[4096];

static  uint64  g_StartTime;    // Last time reading for EnterGameLoop

