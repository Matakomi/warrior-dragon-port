// Code for the third cave, top floor

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aMapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the third cave, top floor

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
                        DATAID_CAVE3AMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CAVEGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_CAVE3AMAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CAVEGFX
                                )
                        );

                GE2D_AddNPC ( Cave3aNPC1 );
                GE2D_AddNPC ( Cave3aNPC2 );
                GE2D_AddNPC ( Cave3aNPC3 );
                GE2D_AddNPC ( Cave3aNPC4 );
                GE2D_AddNPC ( Cave3aNPC5 );
                GE2D_AddNPC ( Cave3aNPC6 );
                GE2D_AddNPC ( GoldKeyGate );

                Hero = GE2D_GetHero ();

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
                        NULL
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

                JukeBox_SetNextSong (
                        4,
                        0
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_FREE:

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
                        DATAID_CAVE3AMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Hero->Body.XPos == 15 && Hero->Body.YPos == 70 ) {

                    JukeBox_NoSong ();

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 120;
                    Hero->Body.YPos = 141;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                    return;
                }

                if ( Hero->Body.XPos == 38 && Hero->Body.YPos == 16 ) {

                    JukeBox_NoSong ();

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 143;
                    Hero->Body.YPos = 87;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                    return;
                }

                if ( Map->Tile[ Hero->Body.XPos + ( Hero->Body.YPos * Map->XSize ) ] == 4 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Cave3bMapFunction );
                    break;
                }

                for (;;) {

                    IncreaseGlobalFightProbability ();

                    if ( FightEnemy ( 18, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 20, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 22, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 24, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 14, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 11, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 9, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 2, DATAID_CAVEBG, 3 ) ) { break; }


                    break;

                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the main character's father.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 32;
                npc->Body.YPos = 23;

                npc->Body.Direction = FACING_LEFT;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_OLDMAN
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_OLDMAN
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

                GE2D_Say ( "'Hello son!  It's me, your legendary father! I didn't die, I just got lost in this damn cave!\2\1\1Now listen carefully.  If you want to defeat the Dragon Slayer, you will need the Dragon Flame, which has been hidden very carefully somewhere in the Dragon Slayer's lair.  I searched for it myself but I wasn't able to find it.  It must be a well hidden secret.'", TRUE );
                break;
        }

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 5;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            if ( FindItem ( 3 ) == FALSE ) {

                g_GeneralInfo.TreasureState[ID>>3] &= ~(1 << (ID & 7));
                npc->Body.Direction = FACING_UP;
            }


        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 20;
                npc->Body.YPos = 55;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 6;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            if ( FindItem ( 6 ) == FALSE ) {

                g_GeneralInfo.TreasureState[ID>>3] &= ~(1 << (ID & 7));
                npc->Body.Direction = FACING_UP;
            }


        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 55;
                npc->Body.YPos = 36;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 7;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindItem ( 3 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 56;
                npc->Body.YPos = 40;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC5
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC5 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 8;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindMoney ( 500 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 38;
                npc->Body.YPos = 12;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3aNPC6
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3aNPC6 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 9;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindItem ( 3 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 34;
                npc->Body.YPos = 23;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GoldKeyGate
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GoldKeyGate (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the NPC procedure for the gate opened by the gold key.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 25;
                npc->Body.YPos = 59;
                npc->Body.Direction = FACING_DOWN;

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



