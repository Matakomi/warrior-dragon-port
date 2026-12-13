// Header file for LOW.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
        uint8 Direction;        // > 3 means stopped
        uint32 Frames;          // Frames before next action
        sint32 PushFrames;      // Frames before being pushed
        } DUFUSAIINSTANCEDATA;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void IncreaseGlobalFightProbability ();

uint8 FightEnemy (
        uint32  Enemy,              // Actual enemy index number
        uint32  BackgroundGFXID,    // ID of background graphic in data loader
        uint8   Chance              // Chance of encounter out of 255
        );

uint8 FightBoss (
        uint32  Enemy,              // Actual enemy index number
        uint32  BackgroundGFXID,    // ID of background graphic in data loader
        uint8   Chance,             // Chance of encounter out of 255
        char *  StartMessage,       // Special starting message
        char *  RunMessage,         // Special message when running
        uint8   BGSong              // Song to play in background
        );


void NPCDufusAI (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

void NPCLookTalkAI (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

void BuyWeapon (
        uint32 Weapon,          // Weapon ID
        uint32 Price            // Price of weapon
        );

void BuyArmor (
        uint32 Armor,           // Armor ID
        uint32 Price            // Price of armor
        );

void BuyShield (
        uint32 Shield,          // Shield ID
        uint32 Price            // Price of shield
        );

void BuyItem (
        uint32 Item,            // Item ID
        uint32 Price            // Price of item
        );

void FindWeapon (
        uint32 Weapon           // Weapon ID
        );

void FindArmor (
        uint32 Armor            // Armor ID
        );

void FindShield (
        uint32 Shield           // Shield ID
        );

uint8 FindItem (
        uint32 Item            // Item ID
        );

void GiveItem (
        uint32 Item            // Item ID
        );

void FindMoney (
        uint32 Amount          // Amount of money
        );


void TOPLEVEL DrawCaveDarkness (
        LOWOS_SURFACE Instance          // Surface of black area
        );

uint8 NPCTreasure (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage, // Message sent to NPC
        uint8   ID          // Unique treasure chest ID, 0 to 255
        );

uint8 TOPLEVEL TreasureLogicProc (
        uint8   Quit,       // TRUE if being called to forcefully clean all
                            // resources and quit
        NPC * npc           // NPC of treasure chest
        );

void TOPLEVEL NPCTorch (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

