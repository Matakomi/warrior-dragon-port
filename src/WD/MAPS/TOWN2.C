// Code for the second town

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the Town 2 map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_TOWN2MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_TOWNGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_TOWN2MAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_TOWNGFX
                                )
                        );

                GE2D_AddNPC ( Town2NPC1 );
                GE2D_AddNPC ( Town2NPC2 );
                GE2D_AddNPC ( Town2NPC3 );
                GE2D_AddNPC ( Town2NPC4 );
                GE2D_AddNPC ( Town2NPC5 );
                GE2D_AddNPC ( Town2NPC6 );
                GE2D_AddNPC ( Town2NPC7 );
                GE2D_AddNPC ( Town2NPC8 );
                GE2D_AddNPC ( Town2NPC9 );
                GE2D_AddNPC ( Town2NPC10 );

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_RIGHT;
                Hero->Body.XPos = 12;
                Hero->Body.YPos = 16;

                g_DufusBoundary.Left = 11;
                g_DufusBoundary.Right = 43;
                g_DufusBoundary.Top = 7;
                g_DufusBoundary.Bottom = 36;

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
                        DATAID_TOWN2MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( (Hero->Body.XPos < 11) || (Hero->Body.YPos < 7) || (Hero->Body.XPos > 43) || (Hero->Body.YPos > 36) ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 12;
                    Hero->Body.YPos = 24;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );


                }

                break;
        }
}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the weapon salesmen.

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

                npc->Body.XPos = 19;
                npc->Body.YPos = 12;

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

                GE2D_Say ( "'Step right up, we have the lowest prices in town!'", FALSE );

                GE2D_ShowStatusPopup ();

                for ( ;; ) {

                    {	// port
                                static const int Goods[] = { 8, 9, 13, 14, 3, -1, -2, -5, -7 };
                                GE2D_SetMenuGoods ( Goods, 9 );
                            }

                            MenuChoice = GE2D_Menu (
                            "Studded Armor" "\2" "300" "\1"
                            "Iron Armor" "\2" "1500" "\1"
                            "Copper Shield" "\2" "100" "\1"
                            "Iron Shield" "\2" "500" "\1"
                            "Steel Sword" "\2" "400" "\1"
                            "Small Potion" "\2" "10" "\1"
                            "Medium Potion" "\2" "30" "\1"
                            "Boost" "\2" "12" "\1"
                            "Weaken" "\2" "80" "\1",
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

                            BuyArmor ( 8, 300 );
                            break;

                        case 2:

                            BuyArmor ( 9, 1500 );
                            break;

                        case 3:

                            BuyShield ( 13, 100 );
                            break;

                        case 4:

                            BuyShield ( 14, 500 );
                            break;

                        case 5:

                            BuyWeapon ( 3, 400 );
                            break;

                        case 6:

                            BuyItem ( 1, 10 );
                            break;

                        case 7:

                            BuyItem ( 2, 30 );
                            break;

                        case 8:

                            BuyItem ( 5, 12 );
                            break;

                        case 9:

                            BuyItem ( 7, 80 );
                            break;

                    }

                    GE2D_Say ( "\1\1'Would you like anything else?'", FALSE );
                }

                break;
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC2
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC2 (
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

                npc->Body.XPos = 35;
                npc->Body.YPos = 19;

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

                GE2D_Say ( "'Welcome to my inn!  Will you stay?  The cost is 20 gold.'", FALSE );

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

                    if ( Hero->Gold < 20 ) {

                        GE2D_Say ( "\1\1'Nobody gets into these premium silk beds for free!'", TRUE );
                        break;

                    } else {

                        GE2D_Say ( "\1\1'Have fun in bed!'", TRUE );

                        GE2D_CloseDialogBox ();
                        GE2D_HideStatusPopup ();	// port: not over the dark screen

                        GE2D_FadeOff ( 32 );

                        PlaySoundEffect ( SFX_HEAL );

                        for ( Wait = 0 ; Wait < 40 ; Wait++ ) {

                            LOWOS_EndFrame ();
                        }

                        GE2D_FadeOn ( 32 );

                        Hero->Gold -= 20;
                        Hero->HitPoints = g_LevelList[ GE2D_GetLevel(Hero->Experience) ].MaxHitPoints;

                        GE2D_Say ( Port_WakeLine ( "'I knew you'd have fun in bed!'" ), TRUE );

                    }

                } else {

                    GE2D_Say ( "\1\1'That's okay, I was hoping you wouldn't stay anyway.'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC3
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the woman who whines about her missing
        // kid.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 16;
                npc->Body.YPos = 30;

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

                if ( npc->Body.PixelOffset ) {

                    npc->Body.PixelOffset--;

                }

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                if ( g_GeneralInfo.SecondKidSaved ) {

                    GE2D_Say ( "'Thank you so much for returning my daughter here safely!  How can I ever repay you?'", TRUE );

                } else {

                    GE2D_Say ( "'My daughter is missing!  Please rescue her!'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC4
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the lost daughter's brother

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

           case NPC_INIT:

                npc->Body.XPos = 35;
                npc->Body.YPos = 30;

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

                if ( g_GeneralInfo.SecondKidSaved ) {

                    GE2D_Say ( "'Hooray!'", TRUE );

                } else {

                    GE2D_Say ( "'I saw a big man with a black helmet and a gold shield grab my sister and run south.  He sure was scary.'", TRUE );
                }

                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC5
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC5 (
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

                npc->Body.XPos = 33;
                npc->Body.YPos = 24;

                npc->Body.Direction = FACING_UP;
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

                GE2D_Say ( "'Exploders and super exploders are great for damaging an enemy in battle.  A boost potion gives you extra power, but you lose it when the fight is over.'", TRUE );

                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC6
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC6 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic guy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCDufusAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 36;
                npc->Body.YPos = 14;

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

                GE2D_Say ( "'To the south is a big forest maze with an old abandoned mine somewhere in it. East of that forest is the largest town in the land, Prestia, where they sell magic items.'", TRUE );
                break;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC7
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC7 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic guy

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
                npc->Body.YPos = 14;

                npc->Body.Direction = FACING_UP;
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

                GE2D_Say ( "'Sometimes you find people in the desert who are lonely and need someone to talk to.'", TRUE );
                break;
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC8
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC8 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for a generic guy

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

                npc->Body.XPos = 19;
                npc->Body.YPos = 23;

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

                if ( npc->Body.PixelOffset ) {

                    npc->Body.PixelOffset--;

                }

                break;

            case NPC_PUSH:

                break;

            case NPC_TALK:

                GE2D_Say ( "'Do you fear dragon extinction?'", FALSE );

                MenuChoice = GE2D_Menu (
                        "Yes\1No\1",
                        FALSE,
                        150,
                        96
                        );

                if ( MenuChoice == 0 ) { break; }

                if ( MenuChoice == 1 ) {

                    GE2D_Say ( "\1\1'It is one thing to die when your legacy does not... It is another when not even the results of your actions live on.'", TRUE );

                } else {

                    GE2D_Say ( "\1\1'You are lucky... In times like this some of us are nearly paralyzed in fear of it.'", TRUE );
                }

                npc->Body.Direction = FACING_RIGHT;

                break;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC9
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC9 (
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

                npc->Body.XPos = 15;
                npc->Body.YPos = 18;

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

                GE2D_Say ( "The sign says \"Welcome to Dragonfield Park\".", TRUE );

                break;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town2NPC10
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town2NPC10 (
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

                npc->Body.XPos = 28;
                npc->Body.YPos = 28;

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

                if ( g_GeneralInfo.SecondKidSaved == FALSE ) {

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

                GE2D_Say ( "'You certainly are a hero!'", TRUE );
                break;
        }

}




