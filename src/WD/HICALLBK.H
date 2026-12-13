// Header file for HICALLBK.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CBDestroy ();
void TOPLEVEL CBPause (
	uint8	NewState	// TRUE if paused, FALSE if unpaused
	);
void TOPLEVEL CBRefresh ();

uint32 TOPLEVEL GetProcID (
	void *	Procedure	// Procedure to return ID of
	);
void * TOPLEVEL GetProcPtr (
	uint32	ID		// Identification of procedure
	);
void TOPLEVEL NewGame ();


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * CallbackTable[] = {
	ProcessItem,
	Town1MapFunction,
	Town1NPC1,
	Town1NPC2,
	Town1NPC3,
	Town1NPC4,
	Town1NPC5,
	Town1NPC6,
	Town1NPC7,
	Town1NPC8,
	Town1NPC9,
	Town2MapFunction,
	Town2NPC1,
	Town2NPC2,
	Town2NPC3,
	Town2NPC4,
	Town2NPC5,
	Town2NPC6,
	Town2NPC7,
	Town2NPC8,
	Town2NPC9,
	Town2NPC10,
	Town3MapFunction,
	Town3NPC1,
	Town3NPC2,
	Town3NPC3,
	Town3NPC4,
	Town3NPC5,
	Town3NPC6,
	Town3NPC7,
	Town3NPC8,
	Town3NPC9,
	Town4MapFunction,
	Town4NPC1,
	WorldMapFunction,
	WorldNPC1,
	Cave1MapFunction,
	Cave1NPC1,
	Cave1NPC2,
	Cave1NPC3,
	Cave2MapFunction,
	Cave2NPC1,
	Cave2NPC2,
	Cave2NPC3,
	Cave2NPC4,
	CopperKeyGate,
	Cave3aMapFunction,
	Cave3aNPC1,
	Cave3aNPC2,
	Cave3aNPC3,
	Cave3aNPC4,
	Cave3aNPC5,
	Cave3aNPC6,
	GoldKeyGate,
	Cave3bMapFunction,
	Cave3bNPC1,
	Cave3bNPC2,
	Cave3bNPC3,
	Cave3bNPC4,
	CastleMapFunction,
	CastleNPC1,
	CastleNPC2,
	CastleNPC3,
	CastleNPC4,
	NPCTorch,
	NULL
	};
