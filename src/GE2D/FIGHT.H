// Header file for FIGHT.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_EnterBattle (
        LOWOS_SURFACE BackgroundGFX,    // Background for battle
        LOWOS_SURFACE EnemyGFX,         // Picture of enemy
        ENEMY * Enemy,                  // Structure describing enemy
        char * StartMessage,            // Special starting message (NULL to
                                        // use "Enemy Attacks")
        char * RunMessage               // Special run message (or NULL--
                                        // player can't run if message is used)
        );

void TOPLEVEL DrawBattle (
        ENEMY * Enemy               // Enemy to draw
        );

uint8 TOPLEVEL BattleLogicProc (
        uint8   Quit,      // TRUE if must quit
        ENEMY * Enemy      // Enemy to fight against
        );


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static LOWOS_SURFACE g_BackgroundGFX;       // Background for current fight
static LOWOS_SURFACE g_EnemyGFX;            // Enemy picture for current fight

static sint32 g_BGShakeX;           // Amount to shake background
static sint32 g_BGShakeY;           // Amount to shake background
static sint32 g_EnemyShakeX;        // Amount to shake enemy
static sint32 g_EnemyShakeY;        // Amount to shake enemy
static char * g_StartMessage;       // Special start message for fight
static char * g_RunMessage;         // Special run message for fight


