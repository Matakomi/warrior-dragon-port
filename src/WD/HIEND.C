// End animation routines

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EndAnimation
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// port: set when a key at THE END asks for the title screen
static int g_EndDone;

int Port_TakeEnding ( void ) { int Done = g_EndDone; g_EndDone = 0; return Done; }

void EndAnimation () {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This initiates the end of game animation.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 DrawIndex;
        uint32 Frame;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Frame = 0;

        DATASERV_LoadData (
                DATATYPE_AUX,
                1,
                DATAID_ENDBG
                );

        g_EndScreenSurface = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_AUX,
                        DATAID_ENDBG
                        ),
                320, 200,
                NULL
                );


        DrawIndex = GE2D_AddDrawItem (
                DrawEndAnimation,
                &Frame,
                0
                );

        GE2D_EnterGameLoop (
                EndAnimationLogicProc,
                &Frame
                );

        GE2D_RemoveDrawItem ( DrawIndex );

        LOWOS_UnregisterSurface ( g_EndScreenSurface );


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawEndAnimation
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawEndAnimation (
        uint32 * Frame          // Current frame
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the draw procedure for the end animation.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Brightness;
        static LOWOS_PALETTE Palette[256];
        uint32 Count;

        static uint8    LastBrightness = 64;

        static char Text[] = "Every day is someone's night\0Each delight is other's plight\0Darkness springs from every light\0Unless we summon wit and might\0And fight for what is right.\0 \0 \0 \0----------\0 \0 \0 \0Credits:\0 \0 \0Graphics and Design:\0Snake Grunger\0 \0 \0Programming, Music and Design:\0The Hornet\0 \0 \0 \0 \0 \0 \0 \0THE END\0";

        uint32 DrawY;

        char * NextLine;        // Next line to draw

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Process fading

        if ( *Frame > 128 ) {

            Brightness = 64;

        } else {

            Brightness = *Frame / 2;
        }

        if ( LastBrightness != Brightness ) {

            for ( Count = 0 ; Count < 256 ; Count++ ) {

                Palette[Count].red = ( (uint32)g_Palette[Count].red * Brightness ) >> 6;
                Palette[Count].green = ( (uint32)g_Palette[Count].green * Brightness ) >> 6;
                Palette[Count].blue = ( (uint32)g_Palette[Count].blue * Brightness ) >> 6;
            }

            LOWOS_SetPalette (
                    Palette,
                    256,
                    0
                    );
        }

        LastBrightness = Brightness;

        LOWOS_BlitRegistered (
                320, 200,
                0, 0,
                0, 0,
                g_EndScreenSurface
                );
	Screen_FillSides ( *(uint8 *)DATASERV_GetPointer ( DATATYPE_AUX, DATAID_ENDBG ) );

        DrawY = 290 - ( *Frame / 6 );

        if ( *Frame > (3852) ) {

            DrawY = 290 - (3852 / 6);
        }

        NextLine = Text;

        while ( *NextLine ) {

            GFXUTILS_WriteTextToScreen (
                    g_Font,
                    160,
                    DrawY,
                    0, 0, 0, 0,
                    T ( NextLine ),
                    GFXFF_CENTERED,
                    0
                    );

            NextLine += strlen ( NextLine ) + 1;

            DrawY += 16;
        }


}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EndAnimationLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL EndAnimationLogicProc (
        uint8   Quit,      // TRUE if must quit
        uint32 * Frame     // Current frame
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure for the end animation.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            return TRUE;
        }

        if ( *Frame < 1000000 ) {

            *Frame += 1;
        }

        // port: once THE END has stopped, any key or button goes to the title

        if ( *Frame == 3852 ) {

            LOWOS_ClearKeyboard ();
            LOWOS_ClearJoystick ( 0 );

        } else if ( *Frame > 3852 && ( LOWOS_GetKey () || LOWOS_GetJoyEvent ( 0 ) ) ) {

            g_EndDone = TRUE;
            return TRUE;
        }

        return FALSE;

}





