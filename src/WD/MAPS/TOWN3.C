// Code for the third town

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the Town 3 map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_TOWN3MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_TOWNGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_TOWN3MAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_TOWNGFX
                                )
                        );

                GE2D_AddNPC ( Town3NPC1 );
                GE2D_AddNPC ( Town3NPC2 );
                GE2D_AddNPC ( Town3NPC3 );
                GE2D_AddNPC ( Town3NPC4 );
                GE2D_AddNPC ( Town3NPC5 );
                GE2D_AddNPC ( Town3NPC6 );
                GE2D_AddNPC ( Town3NPC7 );
                GE2D_AddNPC ( Town3NPC8 );
                GE2D_AddNPC ( Town3NPC9 );

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_LEFT;
                Hero->Body.XPos = 55;
                Hero->Body.YPos = 14;

                g_DufusBoundary.Left = 12;
                g_DufusBoundary.Right = 55;
                g_DufusBoundary.Top = 7;
                g_DufusBoundary.Bottom = 45;

                JukeBox_SetNextSong (
                        1,
                        0
                        );

                GE2D_FadeOn ( 32 );

                break;

            case MAP_CONTINUE:

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_TOWNGFX
                        );

                Map->Surface = LOWOS_RegisterSurface (
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_TOWNGFX
                                ),
                        256,
                        256,
                        NULL
                        );

                JukeBox_SetNextSong (
                        1,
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
                        DATAID_TOWN3MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( (Hero->Body.XPos < 12) || (Hero->Body.YPos < 7) || (Hero->Body.XPos > 55) || (Hero->Body.YPos > 45) ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 80;
                    Hero->Body.YPos = 95;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                }

                break;
        }
}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the weapon salesman.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  MenuChoice;

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 45;
                npc->Body.YPos = 19;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_REDGUY
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_REDGUY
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

                GE2D_Say ( "'Today we are having a special on magic items!  What would you like to buy?'", FALSE );

                GE2D_ShowStatusPopup ();

                for ( ;; ) {

                    {	// port
                                static const int Goods[] = { 10, 15, 4, -3, -5, -6, -7 };
                                GE2D_SetMenuGoods ( Goods, 7 );
                            }

                            MenuChoice = GE2D_Menu (
                            "Magic Armor" "\2" "4000" "\1"
                            "Magic Shield" "\2" "2000" "\1"
                            "Diamond Edge" "\2" "4000" "\1"
                            "Elixir" "\2" "60" "\1"
                            "Boost" "\2" "12" "\1"
                            "Super Exploder" "\2" "100" "\1"
                            "Weaken" "\2" "80" "\1",
                            TRUE,
                            125,
                            10
                            );

                    if ( MenuChoice == 0 ) {

                        GE2D_Say ( "\1\1'We will NEVER be undersold.'", TRUE );
                        break;
                    }

                    switch ( MenuChoice ) {

                        case 1:

                            BuyArmor ( 10, 4000 );
                            break;

                        case 2:

                            BuyShield ( 15, 2000 );
                            break;

                        case 3:

                            BuyWeapon ( 4, 4000 );
                            break;

                        case 4:

                            BuyItem ( 3, 60 );
                            break;

                        case 5:

                            BuyItem ( 5, 12 );
                            break;

                        case 6:

                            BuyItem ( 6, 100 );
                            break;

                        case 7:

                            BuyItem ( 7, 80 );
                            break;

                    }

                    GE2D_Say ( "\1\1'Anything else you want to buy?'", FALSE );
                }

                break;
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the innkeeper.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  MenuChoice;
        HERO * Hero;
        uint32  Wait;

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 17;
                npc->Body.YPos = 18;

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

                GE2D_Say ( "'Rest your weary head on one of our fine cotton pillows, and smile the night away!  For only 35 gold!'", FALSE );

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

                    if ( Hero->Gold < 35 ) {

                        GE2D_Say ( "\1\1'Maybe you are looking for a cheaper place, like maybe a wet cardboard box!'", TRUE );
                        break;

                    } else {

                        GE2D_Say ( "\1\1'Pleasant dreams!'", TRUE );

                        GE2D_CloseDialogBox ();
                        GE2D_HideStatusPopup ();	// port: not over the dark screen

                        GE2D_FadeOff ( 32 );

                        PlaySoundEffect ( SFX_HEAL );

                        for ( Wait = 0 ; Wait < 40 ; Wait++ ) {

                            LOWOS_EndFrame ();
                        }

                        GE2D_FadeOn ( 32 );

                        Hero->Gold -= 35;
                        Hero->HitPoints = g_LevelList[ GE2D_GetLevel(Hero->Experience) ].MaxHitPoints;

                        GE2D_Say ( Port_WakeLine ( "'Good day!'" ), TRUE );

                    }

                } else {

                    GE2D_Say ( "\1\1'What do you mean \"No?\"'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 44;
                npc->Body.YPos = 14;

                npc->Body.Direction = FACING_RIGHT;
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

                GE2D_Say ( "'They say that even the magic weapons and armor in this town aren't the best in the land...  But only fools pay heed to rumors.'", TRUE );

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 28;
                npc->Body.YPos = 14;

                npc->Body.Direction = FACING_UP;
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

                GE2D_Say ( "'Ah, laddie, I remember ya since ya were a wee hatchling.  I fought next to your father in times of war, brave man, maybe a bit too brave in the end.  As much as I hate to see you follow in his tragic footsteps, I know that this quest is for no one but yerself, and dang it, we need ya.  Keep fightin', for all of us.'", TRUE );

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC5
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC5 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 27;
                npc->Body.YPos = 23;

                npc->Body.Direction = FACING_LEFT;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_REDGUY
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_REDGUY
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

                GE2D_Say ( "'Never before have I feared the humans until I witnessed a virulent hoard of them swarm my town, Allegard, and burn and destroy everything of our creation.  It was my home, built year after year with such care and attention to detail...  Now it is rubble and dirt.  Never before did I loathe the humans so...'", TRUE );

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC6
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC6 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 18;
                npc->Body.YPos = 32;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_BLUEWOMAN
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_BLUEWOMAN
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

                GE2D_Say ( "'I fled here from Allegard, a town east of here.  Once standing tall and proud next to the ocean, it is now demolished at the hands of the humans.  We were lucky to escape unhurt...  But for how long can we flee?'", TRUE );

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC7
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC7 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 37;
                npc->Body.YPos = 38;

                npc->Body.Direction = FACING_RIGHT;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_REDGUY
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_REDGUY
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

                GE2D_Say ( "'Miners used to dig in complex patterns in search of ore, which is why caves can seem like mazes.\2\1\1When in doubt, draw a map!'", TRUE );

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC8
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC8 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic person.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 52;
                npc->Body.YPos = 30;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_BLUEWOMAN
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_BLUEWOMAN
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

                GE2D_Say ( "'It's such a nice day outside today, isn't it?  It seems lately I've been appreciating the little things in life more...'", TRUE );

                break;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town3NPC9
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town3NPC9 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the sign near the entrance.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 53;
                npc->Body.YPos = 13;

                npc->Body.Direction = FACING_DOWN;
                npc->Body.PixelOffset = 0;

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_SIGN
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_SIGN
                                )
                        );

                break;

            case NPC_FREE:

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_FRAME:

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                GE2D_Say ( "The sign says \"Welcome to Prestia\".", TRUE );

                break;

        }

}


