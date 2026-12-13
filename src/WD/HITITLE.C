int Port_FileUsed(int number);
const char * Port_FileLabel(int number);
const char * Port_SaveDate(int log);
int Port_AskName(int number);
void Port_EraseSaves(int number);
int Port_FileNamed(int number);
void Port_DeleteFile(int number);
const char * Story_Chapter ( uint32 Log );
void Port_OptionsMenu(void);   // port
// High-level routines for title screen customization

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TitleProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL TitleProc (
	uint8 Quit,			// forced clean-up
	uint32 * StartType		// set to 0 for new game, or 1
					// to 5 for loading a log
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is the LOGICPROC which allows our game to make a customized
	// title screen process.

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	static uint32 Frame = 0;
	static uint32 CopyrightDrawIndex = 0;
	static uint32 ScreenDrawIndex = 0;

	uint32	MenuChoice;

	FILE * File;	    // Temporary file to see if adventure file is there

	// АБВллллллллллллл CODE лллллллллллллВБА

	if ( Quit ) {

	    // Clean up stuff

	    Frame = 0;
	    CopyrightDrawIndex = 0;
	    ScreenDrawIndex = 0;

	    GE2D_ClearDrawItems ();

	    if ( g_TitleScreenSurface ) {

		LOWOS_UnregisterSurface ( g_TitleScreenSurface );
		g_TitleScreenSurface = NULL;
	    }

	    if ( g_TitleScreenFont ) {

		GFXUTILS_DestroyFont ( g_TitleScreenFont );
		g_TitleScreenFont = NULL;
	    }


	    DATASERV_FreeData (
		    DATATYPE_AUX,
		    2,
		    DATAID_TITLE,
		    DATAID_LUMFONT
		    );

	    return TRUE;

	}

	if ( Frame == 0 ) {

	    Port_Intro ();		// port: language, notice and accessibility

	    LOWOS_ClearKeyboard ();
	    LOWOS_ClearJoystick ( 0 );

	    g_LastTitleBrightness = 164;

	    GE2D_ClearDrawItems ();
	    CopyrightDrawIndex = GE2D_AddDrawItem (
		    DrawCopyright,
		    &Frame,
		    1
		    );
	    ScreenDrawIndex = GE2D_AddDrawItem (
		    DrawTitleScreen,
		    &Frame,
		    0
		    );

	    DATASERV_LoadData (
		    DATATYPE_AUX,
		    2,
		    DATAID_TITLE,
		    DATAID_LUMFONT
		    );

	    g_TitleScreenSurface = LOWOS_RegisterSurface (
		    DATASERV_GetPointer (
			    DATATYPE_AUX,
			    DATAID_TITLE
			    ),
		    320, 200,
		    NULL
		    );

	    g_TitleScreenFont = GFXUTILS_CreateFont (
		    DATASERV_GetPointer (
			    DATATYPE_AUX,
			    DATAID_LUMFONT
			    ),
		    59, 8,
		    "\4" "20Lumental",
		    254,
		    5,
		    1,
		    GFXFF_TRANSPARENT
		    );

	    JukeBox_SetNextSong (
		    0,
		    0
		    );

	}

	if ( GE2D_GetInputAction () == PRESSED_START ) {

	    Frame = 260;
	}

	if ( Frame < 260 ) { Frame++; }

	if ( Frame == 260 ) {

	    GE2D_WaitForKeypress ();

	    // port: play or not, then which of three files, then go on or start afresh
	    for (;;) {

		uint32 Title;
		uint32 File_;
		uint32 Count;
		uint8 Used;

		Title = GE2D_Menu ( "Play\1Options\1Quit\1", FALSE, 112, 128 );

		if ( Title == 0 ) { return TRUE; }

		if ( Title == 2 ) {

		    Port_OptionsMenu ();
		    continue;
		}

		if ( Title == 3 ) {

		    GE2D_Quit ();
		    return TRUE;
		}

		for (;;) {

		    {
		        char Files[160];
		        sprintf ( Files, "%s\1%s\1%s\1", Port_FileLabel ( 1 ),
		    	    Port_FileLabel ( 2 ), Port_FileLabel ( 3 ) );
		        File_ = GE2D_Menu ( Files, TRUE, 112, 128 );
		    }

		    if ( File_ == 0 ) { break; }

		    Used = (uint8) Port_FileUsed ( File_ );	// also selects it

		    for (;;) {

			char Logs[256];
			uint8 Slot[6];
			uint32 Saved = 0;

			MenuChoice = GE2D_Menu (
				Used ? "Continue\1New game\1Rename\1Delete\1"
				     : Port_FileNamed ( File_ ) ? "New game\1Delete\1" : "New game\1",
				TRUE,
				108,
				Used ? 128 : 140
				);

			if ( MenuChoice == 0 ) { break; }

			// port: delete the file, after asking
			if ( MenuChoice == ( Used ? 4u : 2u ) && ( Used || Port_FileNamed ( File_ ) ) ) {

			    uint32 Erase;

			    GE2D_Say ( "Delete this file?  Its name and all its saved games will be lost.", FALSE );
			    Erase = GE2D_Menu (
				    "Keep it\1Delete it\1",
				    TRUE,
				    90,
				    80
				    );
			    GE2D_CloseDialogBox ();

			    if ( Erase != 2 ) { continue; }

			    Port_DeleteFile ( File_ );
			    break;
			}

			if ( Used && MenuChoice == 3 ) {	// port

			    Port_AskName ( File_ );
			    break;
			}

			if ( !Used || MenuChoice == 2 ) {

			    // port: a new game clears the file, so ask first
			    if ( Used ) {

				uint32 Erase;

				GE2D_Say ( "This file already has saved games.  Starting a new game erases all of them.", FALSE );
				Erase = GE2D_Menu (
					"Keep them\1Erase and start\1",
					TRUE,
					90,
					80
					);
				GE2D_CloseDialogBox ();

				if ( Erase != 2 ) { continue; }
			    }

			    if ( !Port_AskName ( File_ ) ) { continue; }	// Esc on the name

			    if ( MenuChoice == 0 ) { break; }

			    if ( Used ) { Port_EraseSaves ( File_ ); }

			    JukeBox_NoSong ();
			    GE2D_FadeOff ( 32 );
			    *StartType = 0;
			    return TRUE;
			}

			Logs[0] = 0;

			for ( Count = 1 ; Count <= 5 ; Count++ ) {

			    const char * Chapter = Story_Chapter ( Count );

			    if ( Chapter == NULL ) { continue; }

			    sprintf ( Logs + strlen ( Logs ), "%u\2%s\2%s\1",
				    Count, Chapter, Port_SaveDate ( Count ) );

			    Slot[++Saved] = (uint8) Count;
			}

			MenuChoice = GE2D_Menu ( Logs, TRUE, 90, 115 );

			if ( MenuChoice == 0 ) { continue; }

			JukeBox_NoSong ();
			GE2D_FadeOff ( 32 );
			*StartType = Slot[MenuChoice];
			return TRUE;
		    }
		}
	    }
	}

	return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawCopyright
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawCopyright (
	uint32 * Frame		// Current drawing frame
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is the drawing procedure for the copyright logo

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	static char Text[] = "\4 Lumental 2000";

	// АБВллллллллллллл CODE лллллллллллллВБА

	sprintf (
		Text,
		"\4 Lumental 2000"
		);

	if ( *Frame <= 60 ) {

	    Text[0] = 0;
	}

	if ( *Frame > 60 && *Frame < 120 ) {

	    Text[ (*Frame - 60) >> 2 ] = 0;
	}

	GFXUTILS_WriteTextToScreen (
		g_TitleScreenFont,
		15, 185,
		0, 0, 0, 0,
		Text,
		NULL,
		0
		);

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawTitleScreen
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawTitleScreen (
	uint32 * Frame		// Current drawing frame
	) {

	// АБВллллллллллллл DESCRIPTION лллллллллллллВБА

	// This is the drawing procedure for the title screen

	// АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	uint32 Brightness;
	static LOWOS_PALETTE Palette[256];
	uint32 Count;

	// АБВллллллллллллл CODE лллллллллллллВБА

	// Process fading

	if ( *Frame < ( 260 - 64 ) ) {

	    Brightness = 0;

	} else {

	    Brightness = 64 - ( 260 - *Frame );
	}

	if ( g_LastTitleBrightness != Brightness ) {

	    for ( Count = 0 ; Count < 256 ; Count++ ) {

		Palette[Count].red = ( (uint32)g_Palette[Count].red * Brightness ) >> 6;
		Palette[Count].green = ( (uint32)g_Palette[Count].green * Brightness ) >> 6;
		Palette[Count].blue = ( (uint32)g_Palette[Count].blue * Brightness ) >> 6;
	    }

	    Palette[239].red = g_Palette[239].red;
	    Palette[239].green = g_Palette[239].green;
	    Palette[239].blue = g_Palette[239].blue;

	    LOWOS_SetPalette (
		    Palette,
		    256,
		    0
		    );
	}

	g_LastTitleBrightness = Brightness;

	LOWOS_BlitRegistered (
		320, 200,
		0, 0,
		0, 0,
		g_TitleScreenSurface
		);
	Screen_FillSides ( *(uint8 *)DATASERV_GetPointer ( DATATYPE_AUX, DATAID_TITLE ) );

}


