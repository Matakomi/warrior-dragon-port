// Top level GE2D functions

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_StartGame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_StartGame (
	GFXUTILS_FONTHANDLE Font,
	LOWOS_SURFACE DialogBox,
	LEVEL * LevelList,
	ITEM * ItemList,
	EQUIPPEDITEM * EquippedItemList,
	LOGICPROC * TitleProc,	    // Callback for customizing title screen
	GETPROCID * GetProcID,	    // Gets a unique identifier for all
				    // callbacks for saving into a save
				    // game file where pointers are
				    // invalidated at load time
	GETPROCPTR * GetProcPtr,    // Callback for getting the address
				    // of a procedure ID code
	NEWGAMEPROC * NewGameProc,  // Procedure to call to initialize a
				    // new game
	SFXPROC * SFXProc,	    // Function to call to make a sound effect
	void * GeneralInfo,	    // General game info which can be saved
				    // in save game
	uint32 GeneralInfoSize,     // Size of general info
	LOWOS_PALETTE * Palette     // Palette for game
	) {


	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// Called once when starting the game.	This function does not
	// return until the OS requests that the application quit.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


	uint32 StartType;	// 0 = New game,
				// 1-5 = Load adventure log

	// АБВллллллллллллл CODE лллллллллллллВБА

	g_Font = Font;
	g_DialogBox = DialogBox;
	g_LevelList = LevelList;
	g_ItemList = ItemList;
	g_EquippedItemList = EquippedItemList;
	g_GeneralInfo = GeneralInfo;
	g_GeneralInfoSize = GeneralInfoSize;
	g_Palette = Palette;
	g_GetProcID = GetProcID;
	g_GetProcPtr = GetProcPtr;
	g_SFXProc = SFXProc;
	g_NewGame = NewGameProc;

	for (;;) {

	    ClearDrawItems ();

	    StartType = 0;

	    if ( g_NextStart >= 0 ) {	// port: reloading after death

		StartType = g_NextStart;
		g_NextStart = -1;

	    } else {

		EnterGameLoop (
			TitleProc,
			&StartType
			);

		if ( g_RequestedQuit ) { break; }	// port: Quit on the title
	    }

	    AddDrawItem (
		    DrawMap,
		    NULL,
		    0
		    );

	    AddDrawItem (
		    DrawBody,
		    &g_Hero.Body,
		    0
		    );

	    if ( StartType ) {

		g_NewGame ( 1 );

		LoadGame ( StartType );

	    } else {

		g_NewGame ( 0 );
	    }



	    EnterGameLoop (
		    MapGameLoop,
		    NULL
		    );

	    if ( g_RequestedQuit ) { break; }

	}

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_Quit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_Quit () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is called to signal that the operating system wants to shut
	// down.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	g_RequestedQuit = TRUE;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetMap
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

MAP * TOPLEVEL GE2D_GetMap ( void ) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns the pointer to the currently initialized map.  You
	// may modify the structure if done so responsibly.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	return &g_Map;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetHero
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

HERO * TOPLEVEL GE2D_GetHero ( void ) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns a pointer to the Hero data.  You may modify the
	// structure if done so responsibly.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	return &g_Hero;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_SetMap
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_SetMap (
	MAPPROC * MapProc	// Procedure of map to create
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This sets the current map.  The MAP_INIT functionality of the
	// MapProc will be used to initialize the map and load the appropriate
	// tile data.  BE SURE not to set a map until the current map has
	// been freed with Map->MapProc ( Map, MAP_FREE );.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	ZeroData ( g_Map );

	g_Map.MapProc = MapProc;
	g_Map.MapProc ( &g_Map, MAP_INIT );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_AddNPC
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GE2D_AddNPC (
	NPCPROC * NPCProc	// Procedure of NPC to create
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This creates a new NPC.  Typically called only during a map's
	// initialization function.  It returns an index which may be used
	// to get NPC info.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

	    if ( g_NPCList[Count].NPCProc == NULL ) { break; }
	}

	BreakIf ( Count == MAXNPCS )

	ZeroData ( g_NPCList[Count] );

	g_NPCList[Count].NPCProc = NPCProc;

	g_NPCList[Count].NPCProc (
		&g_NPCList[Count],
		Count,
		NPC_INIT
		);

	return Count;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetNPC
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

NPC * TOPLEVEL GE2D_GetNPC (
	uint32 Index	    // Index identifier of NPC
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns the address of an NPC based on its index identifier.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	return &g_NPCList[Index];

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_FreeNPCs
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_FreeNPCs () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This frees all NPC's by calling their FREE functions.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

	    if ( g_NPCList[Count].NPCProc ) {

		g_NPCList[Count].NPCProc (
			&g_NPCList[Count],
			Count,
			NPC_FREE
			);
	    }
	}

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_ConvertMapData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ConvertMapData (
	void * RawMap,		// Raw map as loaded from file
	void * TileSet		// Pointer to raw 256x256 tile set image
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is a time-saving function to convert a loaded map into a
	// useable tile pointer.  It sets the Tile, XSize and YSize members
	// of the current map.	It also takes the non-instantiated pointer
	// RawMap and instantiates it, so that it will be saved when the user
	// saves the game.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Count;
	LOADMAP * LoadMap;
	uint8 * Source;
	uint8 * Dest;
	uint32 MapSize;

	// АБВллллллллллллл CODE лллллллллллллВБА

	LoadMap = RawMap;

	MapSize = LoadMap->XSize * LoadMap->YSize;
	g_Map.XSize = LoadMap->XSize;
	g_Map.YSize = LoadMap->YSize;
	g_Map.Tile = RawMap;

	Source = &LoadMap->Tile;
	Dest = RawMap;

	for ( Count = 0 ; Count < MapSize ; Count++ ) {

	    *Dest = *Source;
	    Dest++;
	    Source++;
	}

	GE2D_InstantiateData (
		RawMap,
		MapSize
		);

	g_Map.Surface = LOWOS_RegisterSurface (
		TileSet,
		256,
		256,
		NULL
		);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_FreeMapData
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_FreeMapData () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This frees the resources allocated by GE2D_ConvertMapData.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	GE2D_FreeInstanceData ( g_Map.Tile );

	LOWOS_UnregisterSurface ( g_Map.Surface );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_CheckSpot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 GE2D_CheckSpot (
	uint32	XPos,	    // X position on map to check (in tiles)
	uint32	YPos	    // Y position on map to check (in tiles)
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This checks the specified position on the map to see if it's
	// possible to walk there.  It returns TRUE if the spot is empty,
	// or FALSE if there is something blocking it (impassable tile, hero,
	// or NPC).

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА


	return (
		CheckSpot (
			XPos,
			YPos
			)
		);

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_InitNPC
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_InitNPC (
	NPC * npc,	    // NPC to initialize
	void * RawImage     // Raw image of the NPC's frames
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is a time-saving function to call during NPC initialization.
	// It saves most of the repetitive initialization tasks.  It sets
	// Surface and DrawIndex of the NPC structure and adds the character
	// to the draw list.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	npc->Body.Surface = LOWOS_RegisterSurface (
		RawImage,
		48,
		64,
		LOWOS_TRANSPARENT
		);

	npc->Body.DrawIndex = AddDrawItem (
		DrawBody,
		&npc->Body,
		1
		);

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_UninitNPC
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_UninitNPC (
	NPC * npc	    // NPC to initialize
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This undoes the effects of GE2D_InitNPC.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА


	RemoveDrawItem ( npc->Body.DrawIndex );
	LOWOS_UnregisterSurface ( npc->Body.Surface );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_Walk
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_Walk (
	BODY * Body		// Body to start walking
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This makes the body specified try to walk in its direction

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	Walk ( Body );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetLevel
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GE2D_GetLevel (
	uint32	Experience	    // Amount of experience user has
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns the level a user would be at if he had a certain
	// amount of experience.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32	Level;

	// АБВллллллллллллл CODE лллллллллллллВБА

	for ( Level = 0 ; g_LevelList[Level].MaxHitPoints ; Level++ ) {

	    if ( g_LevelList[Level].Experience > Experience ) {

		return Level - 1;
	    }
	}

	return Level - 1;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_UseItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GE2D_UseItem (
	FIGHT * Fight	    // Information about the current fight (NULL =
			    // no fight happening)
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This gives the user a selection of items and lets him choose
	// one.  When choosing one it calls the appropriate item code.	The
	// function returns the ID of the item type used, or 0 if none was
	// used (user cancelled).

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32	ItemAmount;
	uint32	Count;

	uint32	Selection;
	uint8	ItemType;

	// АБВллллллллллллл CODE лллллллллллллВБА

	ItemAmount = 0;

	*g_TextArea = 0;

	for ( Count = 0 ; Count < MAXITEMS ; Count++ ) {

	    if ( g_Hero.Items[Count] ) {

		ItemAmount++;

		strcpy (
			g_TextArea + strlen ( g_TextArea ),
			g_ItemList[g_Hero.Items[Count]].Name
			);

		strcpy (
			g_TextArea + strlen ( g_TextArea ),
			"\1"
			);
	    }
	}

	if ( ItemAmount == 0 ) {

	    GE2D_Say ( "You do not have any items.", TRUE );

	    return FALSE;
	}

	{	// port: say what the pointed item does

	    static int Bag[MAXITEMS];
	    uint32 Slot;
	    uint32 Carried = 0;

	    for ( Slot = 0 ; Slot < MAXITEMS ; Slot++ ) {

		if ( g_Hero.Items[Slot] ) { Bag[Carried++] = -(int) g_Hero.Items[Slot]; }
	    }

	    SetMenuBag ( Bag, Carried );
	}

	Selection = GE2D_Menu (
		g_TextArea,
		TRUE,
		140,
		ItemAmount > 6 ? 2 : 40		// port: clear of the description
		);

	if ( Selection == 0 ) { return FALSE; }

	ItemAmount = 0;

	for ( Count = 0 ; Count < MAXITEMS ; Count++ ) {

	    if ( g_Hero.Items[Count] ) {

		ItemAmount++;

		if ( ItemAmount == Selection ) {

		    ItemType = g_Hero.Items[Count];

		    g_ItemList[ItemType].ItemProc (
			    Count,
			    Fight
			    );

		    break;
		}
	    }
	}

	return ( ItemType );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetRandom
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL GE2D_GetRandom () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This gets a random value from 0 to 255.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Random1;
	uint32 Random2;

	// АБВллллллллллллл CODE лллллллллллллВБА

	Random1 = rand();
	Random2 = rand();

	Random1 += LOWOS_GetTimerCount ();
	Random2 -= LOWOS_GetTimerCount ();

	__asm {
		mov	eax, Random1
		mov	cl,al
		ror	al,cl
		xor	eax, Random2
		add	al,ah
		mov	Random1,eax
		}

	return (uint8) Random1;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_WaitForKeypress
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_WaitForKeypress () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This enters a temporary game loop until a key is pressed.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


	// АБВллллллллллллл CODE лллллллллллллВБА

	EnterGameLoop (
		WaitForKeypressLogicProc,
		FALSE
		);

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// WaitForKeypressLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL WaitForKeypressLogicProc (
	uint8	Quit,	   // TRUE if must quit
	void *	Instance   // Not used
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is the logic procedure for waiting for a keypress.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


	// АБВллллллллллллл CODE лллллллллллллВБА

	if ( Quit ) {

	    return TRUE;
	}

	if ( GE2D_CheckInput ( PRESSED_START ) ) {

	    return TRUE;
	}

	return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_FadeOn
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_FadeOn (
	uint8	Speed		    // 4.4 fixed point speed of fading
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This fades on the palette from black.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	LOWOS_PALETTE * Palette;
	sint32 Frame;
	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	g_SkipFade = FALSE;	// port

	// Allocate some data for a temporary palette

	Palette = MemServe_Allocate (
		g_MemList,
		sizeof ( LOWOS_PALETTE ) * 256,
		4,
		1
		);

	DrawFrame ();
	LOWOS_EndFrame ();
	DrawFrame ();
	LOWOS_EndFrame ();

	for ( Frame = 0 ; Frame <= 64 * 16 ; Frame += Speed ) {

	    for ( Count = 0 ; Count < 256 ; Count++ ) {

		Palette[Count].red = ( (uint32)g_Palette[Count].red * Frame ) >> 10;
		Palette[Count].green = ( (uint32)g_Palette[Count].green * Frame ) >> 10;
		Palette[Count].blue = ( (uint32)g_Palette[Count].blue * Frame ) >> 10;
	    }

	    LOWOS_SetPalette (
		    Palette,
		    256,
		    0
		    );

	    if ( g_RequestedQuit ) { break; }

	    LOWOS_EndFrame ();
	}

	LOWOS_SetPalette (
		Palette,
		256,
		0
		);
	LOWOS_EndFrame ();
	LOWOS_SetPalette (
		Palette,
		256,
		0
		);
	LOWOS_EndFrame ();

	MemServe_Free (
		g_MemList,
		Palette
		);

	g_StartTime = LOWOS_GetTimerCount ();

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_FadeOff
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_FadeOff (
	uint8	Speed		    // 4.4 fixed point speed of fading
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This fades off the palette to black.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	LOWOS_PALETTE * Palette;
	sint32 Frame;
	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	// Allocate some data for a temporary palette

	if ( g_SkipFade ) { g_SkipFade = FALSE; return; }	// port

	Palette = MemServe_Allocate (
		g_MemList,
		sizeof ( LOWOS_PALETTE ) * 256,
		4,
		1
		);

	DrawFrame ();
	LOWOS_EndFrame ();
	DrawFrame ();
	LOWOS_EndFrame ();

	for ( Frame = 64 * 16 ; Frame >= 0 ; Frame -= Speed ) {

	    for ( Count = 0 ; Count < 256 ; Count++ ) {

		Palette[Count].red = ( (uint32)g_Palette[Count].red * Frame ) >> 10;
		Palette[Count].green = ( (uint32)g_Palette[Count].green * Frame ) >> 10;
		Palette[Count].blue = ( (uint32)g_Palette[Count].blue * Frame ) >> 10;
	    }

	    LOWOS_SetPalette (
		    Palette,
		    256,
		    0
		    );

	    if ( g_RequestedQuit ) { break; }

	    LOWOS_EndFrame ();
	}

	LOWOS_SetPalette (
		Palette,
		256,
		0
		);
	LOWOS_EndFrame ();
	LOWOS_SetPalette (
		Palette,
		256,
		0
		);
	LOWOS_EndFrame ();

	MemServe_Free (
		g_MemList,
		Palette
		);

	g_StartTime = LOWOS_GetTimerCount ();

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetInputAction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL GE2D_GetInputAction () {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns any of the PRESSED_* constants depending on what
	// the user pressed, or 0 if the user hasn't pressed anything.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint8 KeyCode;
	uint32 JoyCode;

	// АБВллллллллллллл CODE лллллллллллллВБА

	KeyCode = LOWOS_GetKey ();
	JoyCode = LOWOS_GetJoyEvent ( 0 );

	if ( KeyCode == 0xC8 || (JoyCode & 1) ) {

	    return PRESSED_UP;
	}

	if ( KeyCode == 0xCB || (JoyCode & 4) ) {

	    return PRESSED_LEFT;
	}

	if ( KeyCode == 0xCD || (JoyCode & 8) ) {

	    return PRESSED_RIGHT;
	}

	if ( KeyCode == 0xD0 || (JoyCode & 2) ) {

	    return PRESSED_DOWN;
	}

	if ( (KeyCode == 0x2A) || (KeyCode == 0x36) || (JoyCode & 32) ) {

	    return PRESSED_CANCEL;
	}

	if ( (KeyCode == 0x9D) || (KeyCode == 0x1D) || (JoyCode & 16) ) {

	    return PRESSED_START;
	}

	return 0;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_CheckInput
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL GE2D_CheckInput (
	uint8 InputCode     // One of the PRESSED_* constants
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This returns TRUE if the user is holding the key specified by
	// InputCode.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	if ( InputCode == PRESSED_UP ) {

	    if ( LOWOS_GetKeyState ( 0xC8 ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 1 ) { return TRUE; }
	}

	if ( InputCode == PRESSED_DOWN ) {

	    if ( LOWOS_GetKeyState ( 0xD0 ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 2 ) { return TRUE; }

	}

	if ( InputCode == PRESSED_LEFT ) {

	    if ( LOWOS_GetKeyState ( 0xCB ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 4 ) { return TRUE; }
	}

	if ( InputCode == PRESSED_RIGHT ) {

	    if ( LOWOS_GetKeyState ( 0xCD ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 8 ) { return TRUE; }
	}

	if ( InputCode == PRESSED_START ) {

	    if ( LOWOS_GetKeyState ( 0x1D ) ) { return TRUE; }
	    if ( LOWOS_GetKeyState ( 0x9D ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 16 ) { return TRUE; }
	}

	if ( InputCode == PRESSED_CANCEL ) {

	    if ( LOWOS_GetKeyState ( 0x2A ) ) { return TRUE; }
	    if ( LOWOS_GetKeyState ( 0x36 ) ) { return TRUE; }
	    if ( LOWOS_GetJoyState ( 0 ) & 32 ) { return TRUE; }
	}

	return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_EnterGameLoop
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_EnterGameLoop (
	LOGICPROC * LogicProc,	    // Procedure to call each logical frame
	void * Instance 	    // Instance data to pass to LogicProc
	) {


	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This enters a sub-game loop and returns either when the sub-loop
	// has finished naturally or when the OS requests termination.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	EnterGameLoop (
		LogicProc,
		Instance
		);

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_CheckForItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL GE2D_CheckForItem (
	uint32	Item		    // ID of item to check for
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This routine returns TRUE if the user has the specified item.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	for ( Count = 0 ; Count < MAXITEMS ; Count++ ) {

	    if ( g_Hero.Items[Count] == Item ) {

		return TRUE;
	    }
	}

	return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_GetNPCAtSpot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GE2D_GetNPCAtSpot (
	uint32	XPos,	    // X position on map to check (in tiles)
	uint32	YPos	    // Y position on map to check (in tiles)
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This checks the specified position on the map to see if it's
	// occupied by an NPC.	If it is, it returns the index identifier
	// of the NPC.	If not, it returns -1.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	return ( GetNPCAtSpot (
		XPos,
		YPos
		) );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_AddMapDrawItems
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_AddMapDrawItems ( void ) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// Before an NPC or Map procedure returns, there must be some map
	// initialized (even if quitting) and the draw items for the map
	// and hero must be present (only if game is continuing).  You may
	// remove the map and hero draw items with GE2D_ClearDrawItems
	// temporarily, but they must be restored with this function before
	// returning if the game isn't quitting.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	AddDrawItem (
		DrawMap,
		NULL,
		0
		);

	AddDrawItem (
		DrawBody,
		&g_Hero.Body,
		0
		);



}

// port: the game's colours at full strength, before the title has set them
void Port_GamePalette ( void ) {

	LOWOS_SetPalette ( g_Palette, 256, 0 );
}
