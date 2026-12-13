void Port_RequestOptions(void);   // port
int Port_LastSave(void);          // port
const char * Port_SaveDate(int log);
int Port_TestDeath(void);         // port: tests only
int Port_TestTalk(void);
int Port_TestFight(void);
int Port_TakeEnding(void);
uint8 FightBoss ( uint32 Enemy, uint32 BackgroundGFXID, uint8 Chance, char * StartMessage, char * RunMessage, uint8 BGSong );
// High level routines for the main game loop.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MapGameLoop
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// port: a pause on the black and white screen of defeat
static uint32 g_DefeatFrames;
static uint8 g_SkipFade;       // the screen is black already

static uint8 TOPLEVEL DefeatPauseProc ( uint8 Quit, void * Instance ) {

        return Quit || ++g_DefeatFrames > 70;
}

uint8 TOPLEVEL MapGameLoop (
        uint8   Quit,           // TRUE if it should clean up and quit
        void * Instance         // Instance data (ignored, set to NULL)
        ) {


        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure for the map game.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Count;
        uint32 NPCIndex;

        uint8 Key;

        static  uint8   StatusPopupDelay = 0;

        uint8   MenuOption;
        uint8   SaveLog;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            g_Map.MapProc (
                    &g_Map,
                    MAP_FREE
                    );

            StatusPopupDelay = 0;

            LOWOS_UnregisterSurface ( g_Hero.Body.Surface );

            return TRUE;
        }

        for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

            if ( g_NPCList[Count].NPCProc ) {

                g_NPCList[Count].NPCProc (
                        &g_NPCList[Count],
                        Count,
                        NPC_FRAME
                        );
            }
        }


        if ( g_Hero.Body.PixelOffset ) {

            // Character is in middle of a movement

            g_Hero.Body.PixelOffset -= 1;

            if ( g_Hero.Body.PixelOffset == 0 ) {

                g_Map.MapProc (
                        &g_Map,
                        MAP_MOVE
                        );
            }

            StatusPopupDelay = 0;
            GE2D_HideStatusPopup ();

        } else {

            // Character is allowed to enter input

            for (;;) {

                if ( GE2D_CheckInput ( PRESSED_UP ) ) {

                    // User moved up

                    g_Hero.Body.Direction = FACING_UP;

                    Walk ( &g_Hero.Body );

                    break;
                }

                if ( GE2D_CheckInput ( PRESSED_DOWN ) ) {

                    // User moved down

                    g_Hero.Body.Direction = FACING_DOWN;

                    Walk ( &g_Hero.Body );

                    break;
                }

                if ( GE2D_CheckInput ( PRESSED_LEFT ) ) {

                    // User moved left

                    g_Hero.Body.Direction = FACING_LEFT;

                    Walk ( &g_Hero.Body );

                    break;
                }

                if ( GE2D_CheckInput ( PRESSED_RIGHT ) ) {

                    // User moved right

                    g_Hero.Body.Direction = FACING_RIGHT;

                    Walk ( &g_Hero.Body );

                    break;
                }


                Key = GE2D_GetInputAction ();

                if ( Key == PRESSED_START ) {

                    // User pushed button

                    NPCIndex = GetNPCAtSpot (
                            g_Hero.Body.XPos + g_DirectionOffsetX [ g_Hero.Body.Direction ],
                            g_Hero.Body.YPos + g_DirectionOffsetY [ g_Hero.Body.Direction ]
                            );

                    if ( NPCIndex != -1 ) {

                        g_NPCList[NPCIndex].NPCProc (
                                &g_NPCList[NPCIndex],
                                NPCIndex,
                                NPC_TALK
                                );

                    } else {

                        // Bring up main menu

                        GE2D_ShowStatusPopup ();

                        MenuOption = GE2D_Menu (
                                "Status\1Item\1Save\1Options\1Main menu\1Quit\1",	// port
                                TRUE,
                                230,
                                20
                                );

                        switch ( MenuOption ) {

                            case 1:

                                GE2D_ShowFullStatus ();

                                break;

                            case 2:

                                GE2D_UseItem ( NULL );

                                break;

                            case 3:

                                GE2D_Say ( "Save under which adventure log?", FALSE );

                                GE2D_ShowStatusPopup ();

                                {	// port: show what each log holds

                                    char Logs[256];
                                    uint32 Count;

                                    Logs[0] = 0;

                                    for ( Count = 1 ; Count <= 5 ; Count++ ) {

                                        const char * Chapter = Story_Chapter ( Count );

                                        sprintf ( Logs + strlen ( Logs ), "%u\2%s\2%s\1",
                                                Count, Chapter ? Chapter : " ",
                                                Chapter ? Port_SaveDate ( Count ) : " " );
                                    }

                                    SaveLog = GE2D_Menu ( Logs, TRUE, 90, 20 );
                                }

                                if ( SaveLog == 0 ) {

                                    GE2D_Say ( "\1\1Game was not saved.", TRUE );
                                    break;
                                }

                                sprintf (
                                        g_TextArea,
                                        T ( "\1\1Save to log %d, are you sure?" ),
                                        SaveLog
                                        );

                                GE2D_Say ( g_TextArea, FALSE );

                                MenuOption = GE2D_Menu (
                                        "Yes\1No\1",
                                        FALSE,
                                        150,
                                        96
                                        );

                                if ( MenuOption == 1 ) {

                                    SaveGame ( SaveLog );
                                    GE2D_Say ( "\1\1Game is saved.", TRUE );

                                } else {

                                    GE2D_Say ( "\1\1Game was not saved.", TRUE );
                                }

                                break;

                            case 4:	// port

                                Port_RequestOptions();
                                break;

                            case 5:	// port: back to the title

                                GE2D_Say (
                                		"Return to the main menu?"
                                		"\1\1Unsaved progress will be lost.",
                                		FALSE
                                		);

                                MenuOption = GE2D_Menu (
                                        "Yes\1No\1",
                                        FALSE,
                                        150,
                                        96
                                        );

                                if ( MenuOption == 1 ) {

                                    StatusPopupDelay = 0;
                                    GE2D_HideStatusPopup ();
                                    GE2D_CloseDialogBox ();
                                    return TRUE;
                                }

                                break;

                            case 6:

                                GE2D_Say (
                                		"Are you sure you want to quit?"
                                		"\1\1Make sure you have saved your game.",
                                		FALSE
                                		);

                                GE2D_ShowStatusPopup ();

                                MenuOption = GE2D_Menu (
                                        "Yes\1No\1",
                                        FALSE,
                                        150,
                                        96
                                        );

                                if ( MenuOption == 1 ) {

                                    GE2D_Say ( "\1\1Thanks for playing!\1Be sure to visit\1www.lumental.com !", TRUE );
                                    GE2D_Quit ();
                                }

                            	break;

                        }
                    }
                }

                break;

            }

            if ( StatusPopupDelay < 60 ) {

                StatusPopupDelay++;

            } else {

                GE2D_ShowStatusPopup ();
            }

        }

        GE2D_CloseDialogBox ();

// port: cheats
        if ( Port_Cheat ( CHEAT_HP ) ) {

            g_Hero.HitPoints = g_LevelList[ GE2D_GetLevel ( g_Hero.Experience ) ].MaxHitPoints;
        }

        if ( Port_Cheat ( CHEAT_GOLD ) ) { g_Hero.Gold = 99999; }

#ifdef WD_TESTHOOKS
        if ( Port_TestDeath () ) { g_Hero.HitPoints = 0; }
        {
            int Enemy = Port_TestFight ();
            if ( Enemy >= 100 ) { Enemy -= 100; g_Hero.Weapon = 5; }
            if ( Enemy >= 0 ) { FightBoss ( Enemy, 1, 255, NULL, NULL, 9 ); }
        }
        {
            int Talk = Port_TestTalk ();
            if ( Talk >= 0 && g_NPCList[Talk].NPCProc ) {
                g_NPCList[Talk].NPCProc ( &g_NPCList[Talk], Talk, NPC_TALK );
            }
        }
#endif

        if ( Port_TakeEnding () ) {	// port: back to the title after THE END

            StatusPopupDelay = 0;
            GE2D_HideStatusPopup ();
            GE2D_CloseDialogBox ();
            JukeBox_NoSong ();
            GE2D_FadeOff ( 32 );
            return TRUE;
        }

        if ( g_Hero.HitPoints == 0 ) {

            StatusPopupDelay = 0;
            GE2D_HideStatusPopup ();

            // port: the world loses its colour, then the player chooses
            {
                Port_SetGray ( TRUE );
                g_DefeatFrames = 0;
                EnterGameLoop ( DefeatPauseProc, NULL );

                Count = Port_LastSave ();

                if ( GE2D_Menu (
                        Count ? "Load last save\1Main menu\1" : "Main menu\1",
                        FALSE,
                        80,
                        80
                        ) == 1 && Count ) {

                    g_NextStart = Count;
                }

                // port: darken once, still without colour, and let the map
                // that is left behind not fade a second time
                JukeBox_NoSong ();
                GE2D_FadeOff ( 32 );
                g_SkipFade = TRUE;
                Port_SetGray ( FALSE );
            }

            return TRUE;
        }

        return FALSE;

}
