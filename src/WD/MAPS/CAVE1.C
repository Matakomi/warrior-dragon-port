// Code for the first cave

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave1MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave1MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the first cave

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        static uint32 DarknessIndex;

        static LOWOS_SURFACE Circle;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_CAVE1MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CAVEGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_CAVE1MAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CAVEGFX
                                )
                        );

                JukeBox_SetNextSong (
                        4,
                        0
                        );

                GE2D_AddNPC ( Cave1NPC1 );
                GE2D_AddNPC ( Cave1NPC2 );
                GE2D_AddNPC ( Cave1NPC3 );

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_RIGHT;
                Hero->Body.XPos = 13;
                Hero->Body.YPos = 19;

                DATASERV_LoadData (
                        DATATYPE_AUX,
                        1,
                        DATAID_CIRCLE
                        );

                Circle = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_AUX,
                                DATAID_CIRCLE
                                ),
                        320, 200,
                        LOWOS_TRANSPARENT
                        );

                DarknessIndex = GE2D_AddDrawItem (
                        DrawCaveDarkness,
                        Circle,
                        2
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_CONTINUE:

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CAVEGFX
                        );

                Map->Surface = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CAVEGFX
                                ),
                        256,
                        256,
                        LOWOS_TRANSPARENT
                        );

                JukeBox_SetNextSong (
                        4,
                        0
                        );

                DATASERV_LoadData (
                        DATATYPE_AUX,
                        1,
                        DATAID_CIRCLE
                        );

                Circle = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_AUX,
                                DATAID_CIRCLE
                                ),
                        320, 200,
                        LOWOS_TRANSPARENT
                        );

                DarknessIndex = GE2D_AddDrawItem (
                        DrawCaveDarkness,
                        Circle,
                        2
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_FREE:

                JukeBox_NoSong ();

                GE2D_FadeOff ( 32 );

                GE2D_RemoveDrawItem ( DarknessIndex );

                LOWOS_UnregisterSurface ( Circle );

                DATASERV_FreeData (
                        DATATYPE_AUX,
                        1,
                        DATAID_CIRCLE
                        );

                GE2D_FreeMapData ();

                GE2D_FreeNPCs ();

                DATASERV_FreeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_CAVE1MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Hero->Body.XPos == 12 && Hero->Body.YPos == 19 ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 76;
                    Hero->Body.YPos = 46;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                    return;
                }

                for (;;) {

                    if ( Hero->Body.XPos == 38 && Hero->Body.YPos == 16 ) {


                        if ( g_GeneralInfo.FirstBossKilled == FALSE ) {

                            if ( FightBoss (
                                    24,
                                    DATAID_CAVEBG,
                                    255,
                                    "'If you've come for the child, you'll have to go through me first!'\2\1\1A Snake Grunger is attacking!",
                                    NULL,
                                    6
                                    ) == 1 ) {

                                Hero->Body.Direction = FACING_DOWN;
                                GE2D_Walk ( &Hero->Body );

                            } else if ( Hero->HitPoints != 0 ) {	// port: not if it won

                                g_GeneralInfo.FirstBossKilled = TRUE;
                            }
                        }

                        break;
                    }

                    IncreaseGlobalFightProbability ();

                    if ( FightEnemy ( 21, DATAID_CAVEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 16, DATAID_CAVEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 19, DATAID_CAVEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 17, DATAID_CAVEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 0, DATAID_CAVEBG, 5 ) ) { break; }


                    break;

                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave1NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave1NPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the captured kid.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 39;
                npc->Body.YPos = 16;

                npc->Body.Direction = FACING_LEFT;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_GREENKID
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_GREENKID
                                )
                        );

                if ( g_GeneralInfo.FirstKidSaved ) {

                    npc->NPCProc ( npc, Index, NPC_FREE );
                    return;
                }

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

                GE2D_Say ( "'Thank you for rescuing me!'", TRUE );
                g_GeneralInfo.FirstKidSaved = TRUE;
                npc->NPCProc ( npc, Index, NPC_FREE );

                break;
        }

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave1NPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave1NPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 0;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            if ( FindItem ( 4 ) == FALSE ) {

                g_GeneralInfo.TreasureState[ID>>3] &= ~(1 << (ID & 7));
                npc->Body.Direction = FACING_UP;
            }



        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 33;
                npc->Body.YPos = 10;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave1NPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave1NPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 1;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindMoney ( 100 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 31;
                npc->Body.YPos = 23;

                break;
        }
}





