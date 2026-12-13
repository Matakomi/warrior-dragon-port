// Low level routines for GE2D


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EnterGameLoop
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void EnterGameLoop (
        LOGICPROC * LogicProc,      // Procedure to call each logical frame
        void * Instance             // Instance data to pass to LogicProc
        ) {


        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This enters a sub-game loop and returns either when the sub-loop
        // has finished naturally or when the OS requests termination.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint64  FrameTime;
        uint64  ThisTime;

        uint64  FramesToDo;

        uint8   LogicProcDone;

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_StartTime = LOWOS_GetTimerCount ();
        FrameTime = LOWOS_GetTimerFrequency () / 70;

        for ( ;; ) {

            ThisTime = LOWOS_GetTimerCount ();

            if ( ThisTime < g_StartTime ) {

                // Adjust for eventuality of looping
                ThisTime -= 0x80000000;
                g_StartTime -= 0x80000000;
            }

            FramesToDo = (ThisTime - g_StartTime) / FrameTime;
            g_StartTime += FramesToDo * FrameTime;

            LogicProcDone = FALSE;

            while ( FramesToDo ) {

                LogicProcDone = LogicProc (
                        FALSE,
                        Instance
                        );

                if ( LogicProcDone || g_RequestedQuit ) { break; }

                FramesToDo--;

            }

            if ( LogicProcDone || g_RequestedQuit ) { break; }

            LOWOS_EndFrame ();
            DrawFrame ();
        }

        LogicProc (
                TRUE,
                Instance
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Walk
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Walk (
        BODY * Body             // Body to start walking
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This makes the body specified try to walk in its direction

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 NPCIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (Body->XPos <= 10) && (Body->Direction == FACING_LEFT) ) {

            return;
        }

        if ( (Body->XPos >= (g_Map.XSize - 11)) && (Body->Direction == FACING_RIGHT) ) {

            return;
        }

        if ( (Body->YPos <= 6) && (Body->Direction == FACING_UP) ) {

            return;
        }

        if ( (Body->YPos >= (g_Map.YSize - 7)) && (Body->Direction == FACING_DOWN) ) {

            return;
        }


        if ( Body->PixelOffset == 0 ) {

            // port: the hero may walk through walls, but not through people
            // (doors and the like answer to being pushed)
            if ( CheckSpot (
                    Body->XPos + g_DirectionOffsetX[ Body->Direction ],
                    Body->YPos + g_DirectionOffsetY[ Body->Direction ]
                    ) || ( Body == &g_Hero.Body && Port_Cheat ( CHEAT_WALLS )
                           && GetNPCAtSpot (
                                   Body->XPos + g_DirectionOffsetX[ Body->Direction ],
                                   Body->YPos + g_DirectionOffsetY[ Body->Direction ]
                                   ) == -1 ) ) {

                Body->XPos += g_DirectionOffsetX[ Body->Direction ];
                Body->YPos += g_DirectionOffsetY[ Body->Direction ];
                Body->PixelOffset = 15;

            } else {

                NPCIndex = GetNPCAtSpot (
                        Body->XPos + g_DirectionOffsetX[ Body->Direction ],
                        Body->YPos + g_DirectionOffsetY[ Body->Direction ]
                        );

                if ( NPCIndex != -1 ) {

                    g_NPCList[NPCIndex].NPCProc (
                            &g_NPCList[NPCIndex],
                            NPCIndex,
                            NPC_PUSH
                            );
                }
            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawDialogFrame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * Port_BoxSkin ( void * Box );

void DrawDialogFrame (
        uint32  XPos,       // Left edge of dialog box
        uint32  YPos,       // Top edge of dialog box
        uint32  XSize,      // Horizontal size of dialog box
        uint32  YSize       // Vertical size of dialog box
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This draws the dialog frame according to the given dimensions.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrXTile;
        uint32 CurrYTile;
        LOWOS_SURFACE Box = Port_BoxSkin ( g_DialogBox );	// port: its colour

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Round sizes up by 8 and make sure they are at least 32

        XSize += 7;
        XSize &= ~7;

        YSize += 7;
        YSize &= ~7;

        if ( XSize < 32 ) { XSize = 32; }
        if ( YSize < 32 ) { YSize = 32; }

        // Convert X and Y sizes to be measured in pixels of 8x8

        XSize -= 16;
        YSize -= 16;

        // ллл Draw top line ллл

        LOWOS_BlitRegistered (
                16, 16,
                XPos, YPos,
                0, 0,
                Box
                );              // Top left tile

        for ( CurrXTile = 0 ; CurrXTile < (XSize - 16) ; CurrXTile += 8 ) {

            LOWOS_BlitRegistered (
                    8, 16,
                    XPos + CurrXTile + 16, YPos,
                    16, 0,
                    Box
                    );              // Top middle tile
        }

        LOWOS_BlitRegistered (
                16, 16,
                XPos + CurrXTile + 16, YPos,
                24, 0,
                Box
                );              // Top right tile

        // ллл Draw middle lines ллл

        for ( CurrYTile = 0 ; CurrYTile < (YSize - 16 ) ; CurrYTile += 8 ) {

            LOWOS_BlitRegistered (
                    16, 8,
                    XPos, YPos + CurrYTile + 16,
                    0, 16,
                    Box
                    );              // Center left tile

            for ( CurrXTile = 0 ; CurrXTile < (XSize - 16 ) ; CurrXTile += 8 ) {

                LOWOS_BlitRegistered (
                        8, 8,
                        XPos + CurrXTile + 16, YPos + CurrYTile + 16,
                        16, 16,
                        Box
                        );              // Center middle tile
            }

            LOWOS_BlitRegistered (
                    16, 8,
                    XPos + CurrXTile + 16, YPos + CurrYTile + 16,
                    24, 16,
                    Box
                    );              // Center right tile
        }

        // ллл Draw bottom line ллл

        LOWOS_BlitRegistered (
                16, 16,
                XPos, YPos + CurrYTile + 16,
                0, 24,
                Box
                );              // Bottom left tile

        for ( CurrXTile = 0 ; CurrXTile < (XSize - 16) ; CurrXTile += 8 ) {

            LOWOS_BlitRegistered (
                    8, 16,
                    XPos + CurrXTile + 16, YPos + CurrYTile + 16,
                    16, 24,
                    Box
                    );              // Bottom middle tile
        }

        LOWOS_BlitRegistered (
                16, 16,
                XPos + CurrXTile + 16, YPos + CurrYTile + 16,
                24, 24,
                Box
                );              // Bottom right tile

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SayLineBreak
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static uint32 g_SayScroll;			// port: pixels still to scroll
static char g_SayGone[ SAYBOX_HCHARS ];	// port: the line scrolling away

void SayLineBreak ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This causes a line-break to appear in the Say dialog box.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_SayBox.Line++;

        if ( g_SayBox.Line >= SAYBOX_VCHARS ) {

            g_SayBox.Line--;

            // Must scroll

            memcpy ( g_SayGone, &g_SayBox.TextBuffer[0][0], SAYBOX_HCHARS );	// port
            g_SayScroll = SAYBOX_TEXTHEIGHT;

            memcpy (
                    &g_SayBox.TextBuffer[0][0],
                    &g_SayBox.TextBuffer[1][0],
                    ( SAYBOX_VCHARS - 1 ) * SAYBOX_HCHARS
                    );

            memset (
                    &g_SayBox.TextBuffer[ SAYBOX_VCHARS - 1 ][ 0 ],
                    0,
                    SAYBOX_HCHARS
                    );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SaveGame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void SaveGame (
        uint8   Log         // Adventure log number
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This saves a user's game.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        FILE * File;

        uint32  Count;
        void * ProcAddress;

        // АБВллллллллллллл CODE лллллллллллллВБА

        sprintf (
                g_TextArea,
                "%sADVLOG%d.SAV",
                Mods_SaveFolder (),
                (uint32) Log
                );

        File = fopen ( g_TextArea, "wb" );

        // ллл Save general info ллл

        fwrite (
                &g_GeneralInfoSize,
                4,
                1,
                File
                );

        fwrite (
                g_GeneralInfo,
                1,
                g_GeneralInfoSize,
                File
                );

        // ллл Save map ллл

        ProcAddress = g_Map.MapProc;

        g_Map.MapProc = (void *) g_GetProcID ( ProcAddress );

        fwrite (
                &g_Map,
                1,
                sizeof ( g_Map ),
                File
                );

        SaveInstanceData (
                File,
                g_Map.Instance
                );

        SaveInstanceData (
                File,
                g_Map.Tile
                );

        g_Map.MapProc = ProcAddress;

        // ллл Save Hero ллл

        g_Hero.Experience = 13832 - g_Hero.Experience;
        g_Hero.Gold = 7342 - g_Hero.Gold;

        {	// port
            HEROFILE Written;
            uint32 Mark = BAGMARK;

            HeroToFile ( &Written, &g_Hero );
            fwrite ( &Written, 1, sizeof ( Written ), File );
            fwrite ( &Mark, 4, 1, File );
            fwrite ( g_Hero.Items + FILEITEMS, 1, MAXITEMS - FILEITEMS, File );
        }

        g_Hero.Experience = 13832 - g_Hero.Experience;
        g_Hero.Gold = 7342 - g_Hero.Gold;

        // ллл Save NPC's ллл

        for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

            if ( g_NPCList[Count].NPCProc ) {

                ProcAddress = g_NPCList[Count].NPCProc;

                g_NPCList[Count].NPCProc = (void *) g_GetProcID ( ProcAddress );

                fwrite (
                        &g_NPCList[Count],
                        1,
                        sizeof ( NPC ),
                        File
                        );

                SaveInstanceData (
                        File,
                        g_NPCList[Count].Instance
                        );

                g_NPCList[Count].NPCProc = ProcAddress;
            }
        }

        fclose ( File );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LoadGame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void LoadGame (
        uint8   Log         // Adventure log number
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This loads an adventure log and initializes the map, npc's, hero
        // data and general data.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        FILE * File;
        LOWOS_SURFACE   OldHeroSurface;

        uint32  FileSize;
        uint32  Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        sprintf (
                g_TextArea,
                "%sADVLOG%d.SAV",
                Mods_SaveFolder (),
                (uint32) Log
                );

        File = fopen ( g_TextArea, "rb" );

        fseek (
                File,
                0,
                SEEK_END
                );

        FileSize = ftell ( File );

        fseek (
                File,
                0,
                SEEK_SET
                );

        // ллл Load general info ллл

        fread (
                &g_GeneralInfoSize,
                4,
                1,
                File
                );

        fread (
                g_GeneralInfo,
                1,
                g_GeneralInfoSize,
                File
                );


        // ллл Load map ллл

        fread (
                &g_Map,
                1,
                sizeof ( g_Map ),
                File
                );

        g_Map.MapProc = g_GetProcPtr ( (uint32) g_Map.MapProc );

        g_Map.Instance = LoadInstanceData ( File );
        g_Map.Tile = LoadInstanceData ( File );



        // ллл Load Hero ллл

        OldHeroSurface = g_Hero.Body.Surface;

        ReadHero ( File, &g_Hero );	// port

        g_Hero.Experience = 13832 - g_Hero.Experience;
        g_Hero.Gold = 7342 - g_Hero.Gold;
        g_Hero.Body.Surface = OldHeroSurface;

        // ллл Load NPC's ллл

        for ( Count = 0 ; Count < MAXNPCS ; Count++ ) {

            if ( ftell ( File ) == FileSize ) { break; }

            fread (
                    &g_NPCList[Count],
                    1,
                    sizeof ( NPC ),
                    File
                    );

            g_NPCList[Count].NPCProc = g_GetProcPtr ( (uint32) g_NPCList[Count].NPCProc );

            g_NPCList[Count].Instance = LoadInstanceData ( File );

            g_NPCList[Count].NPCProc (
                    &g_NPCList[Count],
                    Count,
                    NPC_CONTINUE
                    );
        }

        g_Map.MapProc ( &g_Map, MAP_CONTINUE );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ApplyDefense
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

double ApplyDefense (
        double Damage,          // Damage being caused
        double Defense          // Defense score of defending person
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This takes a raw damage score and adjusts it for the defending
        // player or enemy.  It also adds a random factor to the damage.  If
        // the damage returned is zero, then the player or enemy missed.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        double AdvantagePercentage;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Damage > 0 ) {

            if ( Defense < (Damage / 3) ) {
                Defense = Damage / 3;
            }

            if ( Defense > (Damage * 3) ) {
                Defense = Damage * 3;
            }

            AdvantagePercentage = log10 ( Damage / Defense );
            AdvantagePercentage *= 62.87709822;
            AdvantagePercentage += 50;

            // Advantage percentage is between 80 for good attacker
            // advantage, and 20 for bad attacker advantage

        } else {

            AdvantagePercentage = 0;
        }

        if ( (((uint32)GE2D_GetRandom () * 80L) / 255L) > AdvantagePercentage ) {

            AdvantagePercentage = 0;
        }

        // Add random factor into damage

        Damage *= 255 - (GE2D_GetRandom () & 127);
        Damage /= 255;

        // Add advantage percentage into damage

        Damage *= AdvantagePercentage / 100;

        return Damage;

}

