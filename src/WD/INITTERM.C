// Initialization and termination routines for WD module

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// WD_Initialize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL WD_Initialize ( void ) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This function initializes the WD module.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	static	uint8	initialized = FALSE;

	char * CommandLine;

	// АБВллллллллллллл CODE лллллллллллллВБА


	// ллл Check if already initialized ллл

	if ( initialized == TRUE ) { return; }
	initialized = TRUE;


	// ллл Initialize required modules ллл

	GE2D_Initialize ();
	JukeBox_Initialize ();
	GFXUTILS_Initialize ();
	CLE_Initialize ();
	LOWOS_Initialize ();
	MemServe_Initialize ();
	DATASERV_Initialize ();

	// ллл Do additional initialization ллл

	srand ( LOWOS_GetTimerCount() );

	g_MemList = MemServe_CreateList ();

	if ( LOWOS_CreateScreen (
		2,
		CBRefresh,
		CBPause,
		CBDestroy,
		"Warrior Dragon",
		LOWOS_FULLSCREEN,
		LOWOS_PAGEFLIPPING
		) == 0 ) {

	    MemServe_DestroyList ( g_MemList );

	    exit ( 0 );

	}

	LOWOS_InitKeyboard ();
	LOWOS_InitJoystick ( 0 );

	// LOWOS_SetTypematic ( 300, 150 );

	DATASERV_InitList ( &g_DataList );
	DATASERV_InitDecoders ( &g_DecoderList );


	DATASERV_LoadData (
		DATATYPE_AUX,
		2,
		DATAID_FONT,
		DATAID_DIALOG
		);

	// port: same font plus accented letters
	g_Font = GameFont_Create (
		DATASERV_GetPointer (
			DATATYPE_AUX,
			DATAID_FONT
			)
		);

	LOWOS_SetTColor ( 255 );

	g_DialogBox = LOWOS_RegisterSurface (
		DATASERV_GetPointer (
			DATATYPE_AUX,
			DATAID_DIALOG
			),
		56, 40,
		LOWOS_TRANSPARENT
		);

	JukeBox_SetSongList (
		g_Songs,
		DATATYPE_MUSIC
		);

	JukeBox_SetQuality ( 1 );

	// Check if user specified -l command line for low quality sound

	CommandLine = LOWOS_GetCommandLine ();

	if ( CommandLine ) {

	    if (
		( CommandLine[0] == '-' && CommandLine[1] == 'l' ) ||
		( CommandLine[0] == '-' && CommandLine[1] == 'L' )
		) {

		JukeBox_SetQuality ( 0 );

	    }
	}

	JukeBox_StartOutput ();


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Terminate
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static void Terminate ( void ) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This function terminates the WD module.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	// АБВллллллллллллл CODE лллллллллллллВБА

	JukeBox_StopOutput ();

	LOWOS_UnregisterSurface ( g_DialogBox );

	GFXUTILS_DestroyFont ( g_Font );

	DATASERV_Flush ();
	DATASERV_UnInit ();

	LOWOS_FreeJoystick ( 0 );
	LOWOS_FreeKeyboard ();

	LOWOS_DestroyScreen ();

	if ( MemServe_DestroyList ( g_MemList ) == FALSE ) {

	    BreakReportIf ( TRUE, "Memory not freed in WD", 0 );

	    MemServe_Flush ( g_MemList );
	    MemServe_DestroyList ( g_MemList );
	}

}
