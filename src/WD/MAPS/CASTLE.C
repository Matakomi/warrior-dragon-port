// Code for the castle

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CastleMapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the castle

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32 NPCIndex;    // Index of new NPC
        NPC * npc;          // Address of new NPC

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_CASTLEMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CASTLEGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_CASTLEMAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CASTLEGFX
                                )
                        );

                JukeBox_SetNextSong (
                        7,
                        0
                        );

                GE2D_AddNPC ( CastleNPC1 );
                GE2D_AddNPC ( CastleNPC2 );
                GE2D_AddNPC ( CastleNPC3 );
                GE2D_AddNPC ( CastleNPC4 );

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 28;
                npc->Body.YPos = 34;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 26;
                npc->Body.YPos = 34;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 51;
                npc->Body.YPos = 16;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 59;
                npc->Body.YPos = 16;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 82;
                npc->Body.YPos = 32;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 79;
                npc->Body.YPos = 41;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 75;
                npc->Body.YPos = 41;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 84;
                npc->Body.YPos = 70;

                NPCIndex = GE2D_AddNPC ( NPCTorch );
                npc = GE2D_GetNPC ( NPCIndex );
                npc->Body.XPos = 85;
                npc->Body.YPos = 70;

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_UP;
                Hero->Body.XPos = 85;
                Hero->Body.YPos = 79;

                GE2D_FadeOn ( 32 );

                break;

            case MAP_CONTINUE:

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_CASTLEGFX
                        );

                Map->Surface = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_CASTLEGFX
                                ),
                        256,
                        256,
                        NULL
                        );

                JukeBox_SetNextSong (
                        7,
                        0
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
                        DATAID_CASTLEMAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( Hero->Body.YPos > 79 ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 135;
                    Hero->Body.YPos = 16;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                    return;
                }

                for (;;) {

                    IncreaseGlobalFightProbability ();

                    if ( FightEnemy ( 9, DATAID_CASTLEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 12, DATAID_CASTLEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 15, DATAID_CASTLEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 14, DATAID_CASTLEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 24, DATAID_CASTLEBG, 4 ) ) { break; }
                    if ( FightEnemy ( 26, DATAID_CASTLEBG, 5 ) ) { break; }
                    if ( FightEnemy ( 25, DATAID_CASTLEBG, 4 ) ) { break; }

                    break;

                }

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CastleNPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleNPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the Dragon Slayer.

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

                npc->Body.XPos = 17;
                npc->Body.YPos = 26;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_DRAGONSLAYERNPC
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_DRAGONSLAYERNPC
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

                GE2D_Say ( "'Many foolish lizards have tried to stop my conquest, but you have come the furthest.\2\1\1A thousand of my minions weren't enough to stop you.\2\1\1The power of dragons makes men fear for their lives, and we know that fear has a way of progressing to hatred.\2\1\1You come parading in here with your swords and armor, thinking you are the hero, but are you really?  No, it is I, the great Dragon Slayer, who is the hero!  A hero for vanquishing the dragons and creating a safe world for people to live in.  Do you really want to be the villain and attack me?", FALSE );

                MenuChoice = GE2D_Menu (
                        "Yes\1No\1",
                        FALSE,
                        150,
                        96
                        );

                if ( MenuChoice == 0 ) { return; }

                if ( MenuChoice == 1 ) {

                    GE2D_Say ( "\1\1It's your species or mine, Dragon.  Let's determine the future.'\2\1\1", FALSE );

                    JukeBox_ClearCurrentSong ();

                    if ( FightBoss (
                            23,
                            DATAID_CASTLEBG,
                            255,
                            "The Dragon Slayer is attacking!",
                            "\1\1'You cannot run away from destiny!'\2",
                            8
                            ) == 3 ) {

                        return;

                    } else {

                        // Ending sequence

                        npc->NPCProc ( npc, Index, NPC_FREE );

                        GE2D_Say ( "\1The battle is over.\2\1\1Dragons everywhere can rebuild their shattered lives and look forward to a safe future.\2\1\1To make war or peace with the humans is no longer a choice that has been made for us.", TRUE );

                        GE2D_FadeOff ( 8 );

                        JukeBox_SetNextSong (
                                5,
                                0
                                );

                        GE2D_ClearDrawItems ();

                        EndAnimation ();

                    }

                } else {

                    GE2D_Say ( "\1\1It is good to see you accept your fate so easily.  Run home, coward, before you have no home left to run to.'", TRUE );
                }

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CastleNPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleNPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 14;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindArmor ( 11 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 84;
                npc->Body.YPos = 51;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CastleNPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleNPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 15;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindWeapon ( 5 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 47;
                npc->Body.YPos = 49;

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CastleNPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleNPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a function for a treasure chest

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static uint8    ID = 16;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( NPCTreasure (
                npc,
                Index,
                NPCMessage,
                ID
                ) ) {

            FindShield ( 16 );

        }

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 79;
                npc->Body.YPos = 25;

                break;
        }
}

