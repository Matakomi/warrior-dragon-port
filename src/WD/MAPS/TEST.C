// TEST MAP

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TestMapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL TestMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the TEST map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        0
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        0
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                0
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                0
                                )
                        );

                GE2D_AddNPC ( DorkHead );

                break;

            case MAP_FREE:

                GE2D_FreeMapData ();

                GE2D_FreeNPCs ();

                DATASERV_FreeData (
                        DATATYPE_MAP,
                        1,
                        0
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Hero->Body.XPos == 114 && Hero->Body.YPos == 29 ) {

                    FightEnemy (
                            0,
                            DATAID_GRASSBG
                            );
                }

                if ( Hero->Body.XPos == 114 && Hero->Body.YPos == 27 ) {

                    FightEnemy (
                            1,
                            DATAID_GRASSBG
                            );
                }

                if ( Hero->Body.XPos == 114 && Hero->Body.YPos == 25 ) {

                    FightEnemy (
                            2,
                            DATAID_GRASSBG
                            );
                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DorkHead
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DorkHead (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is Dork Head's function.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  MenuChoice;
        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        0
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                0
                                )
                        );

                npc->Body.XPos = 119;
                npc->Body.YPos = 40;
                npc->Body.Direction = FACING_LEFT;
                npc->Body.PixelOffset = 0;

                break;

            case NPC_FREE:

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_FRAME:

                if ( npc->Body.PixelOffset ) {

                    npc->Body.PixelOffset--;

                } else {

                    GE2D_Walk (
                            &npc->Body
                            );
                }

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                GE2D_Say ( "I'll heal you for 6 gold, okay?", FALSE );

                GE2D_ShowStatusPopup ();

                MenuChoice = GE2D_Menu (
                        "Yes\1No\1",
                        FALSE,
                        150,
                        96
                        );

                if ( MenuChoice == 0 ) { break; }

                if ( MenuChoice == 1 ) {

                    Hero = GE2D_GetHero ();

                    if ( Hero->Gold < 6 ) {

                        GE2D_Say ( "\1\1Come back when you're richer!", TRUE );
                        break;

                    } else {

                        Hero->Gold -= 6;
                        Hero->HitPoints = g_LevelList[ GE2D_GetLevel(Hero->Experience) ].MaxHitPoints;
                        GE2D_Say ( "\1\1Pleasure doing business with you!", TRUE );

                    }

                } else {

                    GE2D_Say ( "\1\1Well if you change your mind, I'll be here, running to the left for no reason.", TRUE );
                }


                break;

        }

}
