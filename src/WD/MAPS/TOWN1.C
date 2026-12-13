// Code for the first town

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the Town 1 map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_TOWN1MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_TOWNGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_TOWN1MAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_TOWNGFX
                                )
                        );

                GE2D_AddNPC ( Town1NPC1 );
                GE2D_AddNPC ( Town1NPC2 );
                GE2D_AddNPC ( Town1NPC3 );
                GE2D_AddNPC ( Town1NPC4 );
                GE2D_AddNPC ( Town1NPC5 );
                GE2D_AddNPC ( Town1NPC6 );
                GE2D_AddNPC ( Town1NPC7 );
                GE2D_AddNPC ( Town1NPC8 );
                GE2D_AddNPC ( Town1NPC9 );

                if ( g_GeneralInfo.DoneIntroDialog ) {

                    Hero = GE2D_GetHero ();
                    // port: come in by the side one walked in from
                    switch ( Hero->Body.Direction ) {
                        case FACING_DOWN:       // from the north
                            Hero->Body.XPos = 22; Hero->Body.YPos = 8;
                            break;
                        case FACING_RIGHT:      // from the west
                            Hero->Body.XPos = 12; Hero->Body.YPos = 16;
                            break;
                        case FACING_LEFT:       // from the east
                            Hero->Body.XPos = 49; Hero->Body.YPos = 20;
                            break;
                        default:                // from the south
                            Hero->Body.XPos = 30; Hero->Body.YPos = 29;
                            break;
                    }
                }

                g_DufusBoundary.Left = 11;
                g_DufusBoundary.Right = 50;
                g_DufusBoundary.Top = 7;
                g_DufusBoundary.Bottom = 30;

                if ( g_GeneralInfo.DoneIntroDialog ) {

                    JukeBox_SetNextSong (
                            1,
                            0
                            );
                } else {

                    JukeBox_SetNextSong (
                            2,
                            0
                            );
                }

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
                        DATAID_TOWN1MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( (Hero->Body.XPos < 11) || (Hero->Body.YPos < 7) || (Hero->Body.XPos > 50) || (Hero->Body.YPos > 30) ) {

                    // port: and leave on that side of it on the world map
                    uint32 XOut = 114;
                    uint32 YOut = 29;

                    if ( Hero->Body.YPos < 7 ) {
                        YOut = 28; Hero->Body.Direction = FACING_UP;
                    } else if ( Hero->Body.YPos > 30 ) {
                        YOut = 30; Hero->Body.Direction = FACING_DOWN;
                    } else if ( Hero->Body.XPos < 11 ) {
                        XOut = 113; Hero->Body.Direction = FACING_LEFT;
                    } else {
                        XOut = 115; Hero->Body.Direction = FACING_RIGHT;
                    }

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = XOut;
                    Hero->Body.YPos = YOut;

                    GE2D_SetMap ( WorldMapFunction );
                }

                break;
        }
}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the whining woman in the first town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );


        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 29;
                npc->Body.YPos = 20;
                npc->Body.Direction = FACING_RIGHT;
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

                if ( g_GeneralInfo.DoneIntroDialog == FALSE ) {

                    GE2D_WaitForKeypress ();

                    GE2D_Say ( "'I know you are wondering why we have summoned you here... We would not have asked a favor from you if it was not of utmost importance. Your father before you was a great warrior dragon who defended us from the evil clutches of men. We can only hope that his son will live up to this tradition.\2", FALSE );
                    Hero = GE2D_GetHero ();

                    GE2D_Say ( "\1\1There is a warrior known as Dragon Slayer who is attacking our towns and kidnapping our children...  He proclaims that there will soon be a day when the land is free of dragons and is dominated by humans.  As defenseless townspeople we beg of you to help us.  You are our last hope.  We will give you 50 gold pieces, it is all we have.\2", FALSE );
                    Hero->Gold += 50;

                    GE2D_Say ( "\1\1Please find our children, and bring peace back to the land by destroying the Dragon Slayer!'", TRUE );

                    JukeBox_SetNextSong (
                            1,
                            0
                            );

                    g_GeneralInfo.DoneIntroDialog = TRUE;

                }

                if ( npc->Body.PixelOffset ) {

                    npc->Body.PixelOffset--;

                }

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                if ( g_GeneralInfo.FirstKidSaved && g_GeneralInfo.SecondKidSaved ) {

                    GE2D_Say ( "'Thank you for saving the children...  But we are not out of danger yet.  Please find the Dragon Slayer and bring an end to this threat once and for all!'", TRUE );

                } else {

                    GE2D_Say ( "'Please save our children. I am confident that you have what it takes to become the Warrior Dragon that your father once was.'", TRUE );
                }

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the first initial guy in the first town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                if ( g_GeneralInfo.DoneIntroDialog ) {

                    npc->Body.XPos = 24;
                    npc->Body.YPos = 15;

                } else {

                    npc->Body.XPos = 28;
                    npc->Body.YPos = 19;
                }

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

                if ( g_GeneralInfo.FirstKidSaved ) {

                    GE2D_Say ( "'I am so glad to have my son safe at home again...  Thank you... I will be more careful henceforth.'", TRUE );

                } else {

                    GE2D_Say ( "'My son vanished a few days ago... Is it just a coincidence, or was he kidnapped by this Dragon Slayer man? I don't know what to do!'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the second initial guy in the first town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                if ( g_GeneralInfo.DoneIntroDialog ) {

                    npc->Body.XPos = 24;
                    npc->Body.YPos = 27;

                } else {

                    npc->Body.XPos = 28;
                    npc->Body.YPos = 21;
                }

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

                GE2D_Say ( "'The Dragon Slayer told us that he was going to steal all of our children so that our race will die out.  What if he succeeds?'", TRUE );

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the paranoid kid in the first town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 47;
                npc->Body.YPos = 12;

                npc->Body.Direction = FACING_RIGHT;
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

                GE2D_Say ( "'Is it true that a bad man is going to take me away?'", TRUE );

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC5
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC5 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the other nameless guy in the first town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 41;
                npc->Body.YPos = 24;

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

                GE2D_Say ( "'There is a cave hidden in the forest west of here. If one were powerful enough to brave its dangers, we could look in it for this Dragon Slayer villain and maybe find the lost children.'", TRUE );

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC6
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC6 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the inn keeper.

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

                npc->Body.XPos = 36;
                npc->Body.YPos = 25;

                npc->Body.Direction = FACING_LEFT;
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

                GE2D_Say ( "'This is the inn.  You may stay here for 6 gold.  Shall I reserve a room for you?'", FALSE );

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

                        GE2D_Say ( "\1\1'Come back when you're richer!'", TRUE );
                        break;

                    } else {

                        GE2D_Say ( "\1\1'Now you better go to sleep, or I'll put you to sleep!'", TRUE );

                        GE2D_CloseDialogBox ();
                        GE2D_HideStatusPopup ();	// port: not over the dark screen

                        GE2D_FadeOff ( 32 );

                        PlaySoundEffect ( SFX_HEAL );

                        for ( Wait = 0 ; Wait < 40 ; Wait++ ) {

                            LOWOS_EndFrame ();
                        }

                        GE2D_FadeOn ( 32 );

                        Hero->Gold -= 6;
                        Hero->HitPoints = g_LevelList[ GE2D_GetLevel(Hero->Experience) ].MaxHitPoints;

                        GE2D_Say ( Port_WakeLine ( "'You're in my world now, granny!'" ), TRUE );

                    }

                } else {

                    GE2D_Say ( "\1\1'Come back soon!'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC7
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC7 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the salesman.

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

                npc->Body.XPos = 16;
                npc->Body.YPos = 11;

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

                GE2D_Say ( "'Might I interest you in some fine merchandise?'", FALSE );

                GE2D_ShowStatusPopup ();

                for ( ;; ) {

                    {	// port
                                static const int Goods[] = { 6, 7, 12, 13, 1, 2, -1, -4, -5 };
                                GE2D_SetMenuGoods ( Goods, 9 );
                            }

                            MenuChoice = GE2D_Menu (
                            "Cloth Armor" "\2" "30" "\1"
                            "Leather Armor" "\2" "80" "\1"
                            "Leather Shield" "\2" "50" "\1"
                            "Copper Shield" "\2" "100" "\1"
                            "Dagger" "\2" "25" "\1"
                            "Short Sword" "\2" "60" "\1"
                            "Small Potion" "\2" "10" "\1"
                            "Exploder" "\2" "8" "\1"
                            "Boost" "\2" "12" "\1",
                            TRUE,
                            125,
                            10
                            );

                    if ( MenuChoice == 0 ) {

                        GE2D_Say ( "\1\1'Goodbye!'", TRUE );
                        break;
                    }

                    switch ( MenuChoice ) {

                        case 1:

                            BuyArmor ( 6, 30 );
                            break;

                        case 2:

                            BuyArmor ( 7, 80 );
                            break;

                        case 3:

                            BuyShield ( 12, 50 );
                            break;

                        case 4:

                            BuyShield ( 13, 100 );
                            break;

                        case 5:

                            BuyWeapon ( 1, 25 );
                            break;

                        case 6:

                            BuyWeapon ( 2, 60 );
                            break;

                        case 7:

                            BuyItem ( 1, 10 );
                            break;

                        case 8:

                            BuyItem ( 4, 8 );
                            break;

                        case 9:

                            BuyItem ( 5, 12 );
                            break;

                    }

                    GE2D_Say ( "\1\1'Would you like anything else?'", FALSE );
                }

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC8
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC8 (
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

                npc->Body.XPos = 28;
                npc->Body.YPos = 27;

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

                GE2D_Say ( "The sign says \"Welcome to Dracoburgh\".", TRUE );

                break;

        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town1NPC9
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town1NPC9 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the rescued kid.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 23;
                npc->Body.YPos = 23;

                npc->Body.Direction = FACING_DOWN;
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

                if ( g_GeneralInfo.FirstKidSaved == FALSE ) {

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

                GE2D_Say ( "'I am happy to see daylight again!'", TRUE );
                break;
        }

}



