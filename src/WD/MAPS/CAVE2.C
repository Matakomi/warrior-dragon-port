// Code for the second cave

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave2MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave2MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the second cave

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
                        DATAID_CAVE2MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CAVEGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_CAVE2MAP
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

                GE2D_AddNPC ( Cave2NPC1 );
                GE2D_AddNPC ( Cave2NPC2 );
                GE2D_AddNPC ( Cave2NPC3 );
                GE2D_AddNPC ( Cave2NPC4 );
                GE2D_AddNPC ( CopperKeyGate );

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_DOWN;
                Hero->Body.XPos = 12;
                Hero->Body.YPos = 26;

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
                        DATAID_CAVE2MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Hero->Body.XPos == 12 && Hero->Body.YPos == 25 ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 35;
                    Hero->Body.YPos = 141;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                    return;
                }

                for (;;) {

                    if ( Hero->Body.XPos == 32 && Hero->Body.YPos == 12 ) {


                        if ( g_GeneralInfo.SecondBossKilled == FALSE ) {

                            if ( FightBoss (
                                    26,
                                    DATAID_CAVEBG,
                                    255,
                                    "'I am under orders to guard this child!'\2\1\1A Grunger King is attacking!",
                                    NULL,
                                    6
                                    ) == 1 ) {

                                Hero->Body.Direction = FACING_LEFT;
                                GE2D_Walk ( &Hero->Body );

                            } else if ( Hero->HitPoints != 0 ) {	// port: not if it won

                                g_GeneralInfo.SecondBossKilled = TRUE;
                            }
                        }

                        break;
                    }

                    IncreaseGlobalFightProbability ();

                    if ( FightEnemy ( 18, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 17, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 19, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 20, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 25, DATAID_CAVEBG, 2 ) ) { break; }
                    if ( FightEnemy ( 2, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 8, DATAID_CAVEBG,  1 ) ) { break; }
                    if ( FightEnemy ( 10, DATAID_CAVEBG, 1 ) ) { break; }


                    break;

                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave2NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave2NPC1 (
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

                npc->Body.XPos = 33;
                npc->Body.YPos = 12;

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

                if ( g_GeneralInfo.SecondKidSaved ) {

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
                g_GeneralInfo.SecondKidSaved = TRUE;
                npc->NPCProc ( npc, Index, NPC_FREE );

                break;
        }

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave2NPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave2NPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 2;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindArmor ( 9 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 25;
                npc->Body.YPos = 36;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave2NPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave2NPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 3;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindShield ( 14 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 15;
                npc->Body.YPos = 34;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave2NPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave2NPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 4;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindMoney ( 200 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 40;
                npc->Body.YPos = 13;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CopperKeyGate
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CopperKeyGate (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the NPC procedure for the gate opened by the copper key.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 17;
                npc->Body.YPos = 28;
                npc->Body.Direction = FACING_UP;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_GATE
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_GATE
                                )
                        );

                npc->Body.PixelOffset = 0;

                break;

            case NPC_FREE:

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_TALK:

                GE2D_Say ( "There is a locked gate with a noticeable keyhole.\2\1\1", FALSE );

                GE2D_UseItem ( NULL );

                break;

            case NPC_PUSH:

                GE2D_Say ( "Your path is obstructed by a large metal gate.", TRUE );

                break;

            case NPC_FRAME:

                break;
        }

}


