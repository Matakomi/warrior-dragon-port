// Code for the overworld

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// WorldMapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL WorldMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the overworld map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        static  LOADMAP * EnemyMap;
        uint8 FightCode;

        uint32 BackgroundID;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_WORLDMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_WORLDGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_WORLDMAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_WORLDGFX
                                )
                        );

                GE2D_AddNPC ( WorldNPC1 );

                JukeBox_SetNextSong (
                        3,
                        0
                        );

                DATASERV_LoadData (
                        DATATYPE_AUX,
                        1,
                        DATAID_WORLDBATTLEMAP
                        );

                EnemyMap = DATASERV_GetPointer (
                        DATATYPE_AUX,
                        DATAID_WORLDBATTLEMAP
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_CONTINUE:

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_WORLDGFX
                        );

                Map->Surface = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_WORLDGFX
                                ),
                        256,
                        256,
                        NULL
                        );

                JukeBox_SetNextSong (
                        3,
                        0
                        );

                DATASERV_LoadData (
                        DATATYPE_AUX,
                        1,
                        DATAID_WORLDBATTLEMAP
                        );

                EnemyMap = DATASERV_GetPointer (
                        DATATYPE_AUX,
                        DATAID_WORLDBATTLEMAP
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_FREE:

                JukeBox_NoSong ();

                GE2D_FadeOff ( 32 );

                GE2D_FreeMapData ();

                GE2D_FreeNPCs ();

                DATASERV_FreeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_WORLDMAP
                        );

                DATASERV_FreeData (
                        DATATYPE_AUX,
                        1,
                        DATAID_WORLDBATTLEMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:


                Hero = GE2D_GetHero ();


                if ( Hero->Body.XPos == 114 && Hero->Body.YPos == 29 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Town1MapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 12 && Hero->Body.YPos == 24 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Town2MapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 80 && Hero->Body.YPos == 95 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Town3MapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 121 && Hero->Body.YPos == 111 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Town4MapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 76 && Hero->Body.YPos == 46 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Cave1MapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 35 && Hero->Body.YPos == 141 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Cave2MapFunction );
                    return;
                }

                if (
                        ( Hero->Body.XPos >= 134 && Hero->Body.XPos <= 135 ) &&
                        ( Hero->Body.YPos >= 14 && Hero->Body.YPos <= 15 )
                        ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( CastleMapFunction );
                    return;

                }

                if ( Hero->Body.XPos == 120 && Hero->Body.YPos == 141 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    Hero->Body.XPos = 16;
                    Hero->Body.YPos = 70;
                    Hero->Body.Direction = FACING_RIGHT;

                    JukeBox_SetNextSong (
                            4,
                            0
                            );

                    GE2D_SetMap ( Cave3aMapFunction );
                    return;
                }

                if ( Hero->Body.XPos == 143 && Hero->Body.YPos == 87 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    Hero->Body.XPos = 38;
                    Hero->Body.YPos = 17;
                    Hero->Body.Direction = FACING_DOWN;

                    JukeBox_SetNextSong (
                            4,
                            0
                            );

                    GE2D_SetMap ( Cave3aMapFunction );
                    return;
                }

                FightCode = EnemyMap->Tile[ Hero->Body.XPos + ( Hero->Body.YPos * EnemyMap->XSize ) ] - 80;

                BackgroundID = DATAID_GRASSBG;

                switch ( Map->Tile[ Hero->Body.XPos + ( Hero->Body.YPos * Map->XSize ) ] ) {

                    case 6:
                    case 7:
                    case 8:
                    case 20:
                    case 23:
                    case 24:
                    case 25:
                    case 36:
                    case 39:
                    case 40:
                    case 41:
                    case 43:
                    case 55:
                    case 56:
                    case 57:
                    case 71:
                    case 72:
                    case 73:

                        BackgroundID = DATAID_DESERTBG;

                }

                IncreaseGlobalFightProbability ();

                switch ( FightCode ) {

                    case 0:

                        // Near town

                        if ( FightEnemy ( 21, BackgroundID, 11 ) ) { break; }
                        if ( FightEnemy ( 5, BackgroundID, 11 ) ) { break; }

                        break;

                    case 1:

                        // Close to town

                        if ( FightEnemy ( 21, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 5, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 0, BackgroundID, 8 ) ) { break; }

                        break;

                    case 2:

                        // First part of north forest

                        if ( FightEnemy ( 0, BackgroundID, 7 ) ) { break; }
                        if ( FightEnemy ( 21, BackgroundID, 7 ) ) { break; }
                        if ( FightEnemy ( 5, BackgroundID, 7 ) ) { break; }
                        if ( FightEnemy ( 3, BackgroundID, 7 ) ) { break; }

                        break;

                    case 3:

                        // Second part of north forest

                        if ( FightEnemy ( 0, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 1, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 3, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 4, BackgroundID, 6 ) ) { break; }

                        break;

                    case 4:

                        // Just outside north forest near north desert

                        if ( FightEnemy ( 1, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 3, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 22, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 2 ) ) { break; }
                        if ( FightEnemy ( 4, BackgroundID, 5 ) ) { break; }

                        break;

                    case 5:

                        // Top side of north desert

                        if ( FightEnemy ( 10, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 22, BackgroundID, 4 ) ) { break; }
                        if ( FightEnemy ( 2, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 8, BackgroundID, 3 ) ) { break; }

                        break;

                    case 6:

                        // Bottom side of north desert

                        if ( FightEnemy ( 10, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 4 ) ) { break; }
                        if ( FightEnemy ( 22, BackgroundID, 2 ) ) { break; }
                        if ( FightEnemy ( 2, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 8, BackgroundID, 4 ) ) { break; }

                        break;

                    case 7:

                        // Field area to the right of desert

                        if ( FightEnemy ( 8, BackgroundID, 4 ) ) { break; }
                        if ( FightEnemy ( 4, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 7, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 2, BackgroundID, 6 ) ) { break; }

                        break;

                    case 8:

                        // Between south forest and desert

                        if ( FightEnemy ( 25, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 8, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 4, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 7, BackgroundID, 5 ) ) { break; }

                        break;

                    case 9:

                        // First part of south forest

                        if ( FightEnemy ( 25, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 8, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 7, BackgroundID, 6 ) ) { break; }

                        break;

                    case 10:

                        // Second part of south forest

                        if ( FightEnemy ( 25, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 8, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 6, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 7, BackgroundID, 6 ) ) { break; }

                        break;

                    case 11:

                        // Field left of south river

                        if ( FightEnemy ( 8, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 9, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 25, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 11, BackgroundID, 6 ) ) { break; }

                        break;

                    case 12:

                        // Prestia Field

                        if ( FightEnemy ( 8, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 9, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 10, BackgroundID, 5 ) ) { break; }
                        if ( FightEnemy ( 25, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 11, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 13, BackgroundID, 2 ) ) { break; }

                        break;

                    case 13:

                        // First half of south desert

                        if ( FightEnemy ( 9, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 11, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 13, BackgroundID, 2 ) ) { break; }


                        break;

                    case 14:

                        // Second half of south desert

                        if ( FightEnemy ( 9, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 11, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 13, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 14, BackgroundID, 2 ) ) { break; }

                        break;

                    case 15:

                        // Castle valley

                        if ( FightEnemy ( 14, BackgroundID, 6 ) ) { break; }
                        if ( FightEnemy ( 12, BackgroundID, 7 ) ) { break; }
                        if ( FightEnemy ( 11, BackgroundID, 8 ) ) { break; }
                        if ( FightEnemy ( 13, BackgroundID, 3 ) ) { break; }
                        if ( FightEnemy ( 9, BackgroundID, 4 ) ) { break; }
                        if ( FightEnemy ( 24, BackgroundID, 5 ) ) { break; }

                        break;

                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// WorldNPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL WorldNPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the insane sand sucker.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 MenuChoice;

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 24;
                npc->Body.YPos = 30;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_BROWNGUY
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_BROWNGUY
                                )
                        );

                break;

            case NPC_FREE:

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_FRAME:

                if ( npc->Body.PixelOffset ) {

                    npc->Body.PixelOffset--;

                }

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                if ( g_GeneralInfo.GuyInDesert == 0 ) {

                    GE2D_Say ( "'Kalama, Kahalamala!  And everybody's suckin' sand?'", TRUE );
                    g_GeneralInfo.GuyInDesert += 1;
                    break;
                }

                if ( g_GeneralInfo.GuyInDesert == 1 ) {

                    GE2D_Say ( "'Why don't you get yourself a horse and go live in the mountains where you can't bother anybody?'", TRUE );
                    g_GeneralInfo.GuyInDesert += 1;
                    break;
                }

                if ( g_GeneralInfo.GuyInDesert == 2 ) {

                    if ( GE2D_CheckForItem ( 8 ) == FALSE ) {

                        GE2D_Say ( "'Kalama, Kahalamala!  And everybody's suckin' sand?'", TRUE );
                        GE2D_Say ( "\2\1\1Hey, you're a fat guy, want a brownie?", FALSE );

                        MenuChoice = GE2D_Menu (
                                "Yes\1No\1",
                                FALSE,
                                150,
                                96
                                );

                        if ( MenuChoice == 0 ) { return; }

                        if ( MenuChoice == 1 ) {

                            GE2D_Say ( "\1\1Eat up, tubby!'\2", FALSE );

                            GE2D_Say ( "\1\1The brownie is delicious, but you chip a tooth on the baked-in surprise!\2", FALSE );
                            GE2D_Say ( "\1\1", FALSE );

                            GiveItem ( 8 );

                        } else {

                            GE2D_Say ( "\1\1Ridiculous!  Absolutely ridiculous!'", TRUE );

                        }

                    } else {

                        GE2D_Say ( "'Kalama, Kahalamala!  And everybody's suckin' sand?'", TRUE );
                    }
                }



                break;

        }

}



