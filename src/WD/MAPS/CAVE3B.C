// Code for the third cave, bottom floor

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3bMapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3bMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the third cave, bottom floor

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
                        DATAID_CAVE3BMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CAVEGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_CAVE3BMAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CAVEGFX
                                )
                        );

                GE2D_AddNPC ( Cave3bNPC1 );
                GE2D_AddNPC ( Cave3bNPC2 );
                GE2D_AddNPC ( Cave3bNPC3 );
                GE2D_AddNPC ( Cave3bNPC4 );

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
                        DATAID_CAVE3BMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Map->Tile[ Hero->Body.XPos + ( Hero->Body.YPos * Map->XSize ) ] == 20 ) {

                    Map->MapProc ( Map, MAP_FREE );
                    GE2D_SetMap ( Cave3aMapFunction );
                    break;
                }

                IncreaseGlobalFightProbability ();

                for (;;) {

                    if ( FightEnemy ( 18, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 26, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 22, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 24, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 14, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 11, DATAID_CAVEBG, 3 ) ) { break; }
                    if ( FightEnemy ( 9, DATAID_CAVEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 2, DATAID_CAVEBG, 4 ) ) { break; }


                    break;

                }

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3bNPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3bNPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 10;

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

                npc->Body.XPos = 22;
                npc->Body.YPos = 48;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3bNPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3bNPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 11;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            if ( FindItem ( 7 ) == FALSE ) {

                g_GeneralInfo.TreasureState[ID>>3] &= ~(1 << (ID & 7));
                npc->Body.Direction = FACING_UP;
            }


        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 28;
                npc->Body.YPos = 56;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3bNPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3bNPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 12;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            if ( FindItem ( 5 ) == FALSE ) {

                g_GeneralInfo.TreasureState[ID>>3] &= ~(1 << (ID & 7));
                npc->Body.Direction = FACING_UP;
            }


        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 58;
                npc->Body.YPos = 30;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Cave3bNPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Cave3bNPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 13;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindShield ( 15 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 48;
                npc->Body.YPos = 53;

                break;
        }
}




