// Header file for TOP.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_StartGame (
        GFXUTILS_FONTHANDLE Font,
        LOWOS_SURFACE DialogBox,
        LEVEL * LevelList,
        ITEM * ItemList,
        EQUIPPEDITEM * EquippedItemList,
        LOGICPROC * TitleProc,      // Callback for customizing title screen
        GETPROCID * GetProcID,      // Gets a unique identifier for all
                                    // callbacks for saving into a save
                                    // game file where pointers are
                                    // invalidated at load time
        GETPROCPTR * GetProcPtr,    // Callback for getting the address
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

uint32 TOPLEVEL GE2D_GetLevel (
        uint32  Experience          // Amount of experience user has
        );

uint32 TOPLEVEL GE2D_UseItem (
        FIGHT * Fight       // Information about the current fight (NULL =
                            // no fight happening)
        );

uint8 TOPLEVEL GE2D_GetRandom ( void );

void TOPLEVEL GE2D_WaitForKeypress ( void );

uint8 TOPLEVEL WaitForKeypressLogicProc (
        uint8   Quit,      // TRUE if must quit
        void *  Instance   // Not used
        );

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

