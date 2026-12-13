// High level callbacks from LOWOS and GE2D


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CBDestroy
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CBDestroy () {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is called when LOWOS wants to destroy the module.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        GE2D_Quit ();

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CBPause
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CBPause (
        uint8   NewState        // TRUE if paused, FALSE if unpaused
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is called when LOWOS requests the application pause itself.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CBRefresh
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CBRefresh () {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is called when LOWOS requests that the application repaint
        // the screen.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetProcID
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 TOPLEVEL GetProcID (
        void *  Procedure       // Procedure to return ID of
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This returns a unique ID identifier for any callback pointer.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  ID;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( ID = 0 ; CallbackTable[ID] != Procedure ; ID++ ) {

            BreakIf ( CallbackTable[ID] == NULL )

        }

        return ID;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetProcPtr
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * TOPLEVEL GetProcPtr (
        uint32  ID              // Identification of procedure
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This returns the address of an ID.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        return CallbackTable[ID];

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NewGame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL NewGame (
        uint8 Type          // 0 = Start new game
                            // 1 = Load new game
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This initializes a new game by setting the map, setting initial
        // hero position, registering the hero surface, and setting initial
        // general info.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // Set hero

        Hero = GE2D_GetHero ();

        DATASERV_LoadData (
                DATATYPE_AUX,
                1,
                DATAID_HERO
                );

        ZeroDataPtr ( Hero );
        Hero->Body.Surface = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_AUX,
                        DATAID_HERO
                        ),
                48,
                64,
                LOWOS_TRANSPARENT
                );

        if ( Type == 1 ) { return; }

        Hero->Body.XPos = 30;
        Hero->Body.YPos = 20;
        Hero->Body.PixelOffset = 0;
        Hero->Body.Direction = FACING_LEFT;

        // Initialize global general data

        ZeroData ( g_GeneralInfo );

        Hero->HitPoints = g_LevelList[0].MaxHitPoints;


        // Set map

        GE2D_SetMap ( Town1MapFunction );

        return;

}

