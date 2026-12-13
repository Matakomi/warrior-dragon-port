#include "../../platform/cheats.h"
// Low level functions for WD module



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// IncreaseGlobalFightProbability
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void IncreaseGlobalFightProbability () {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // After a fight occurs, the Global Fight Probability goes to 0.
        // Every time the player takes a step, this probability should
        // increase.  The Global Fight Probability is a value from 0 to 100
        // which is multiplied by the fight probability before dividing by
        // 100.  If the fight probability is 255 (100%) then the Global Fight
        // Probability is not applied.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_GeneralInfo.GlobalFightProbability += 3;

        if ( g_GeneralInfo.GlobalFightProbability > 100 ) {

            g_GeneralInfo.GlobalFightProbability = 100;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FightEnemy
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 FightEnemy (
        uint32  Enemy,              // Actual enemy index number
        uint32  BackgroundGFXID,    // ID of background graphic in data loader
        uint8   Chance              // Chance of encounter out of 255
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function causes an enemy to attack.  Returns 0 if no fight
        // occurred, 1 if it did occur but the player ran, 2 if it occurred
        // and the player won, or 3 if it occurred and the player died.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        LOWOS_SURFACE   EnemyGFX;
        LOWOS_SURFACE   BackgroundGFX;

        HERO * Hero;
        uint32 OldXP;

        uint32  ModifiedChance;     // New chance of meeting enemy after
                                    // global fight probability is factored in

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        OldXP = Hero->Experience;

        ModifiedChance = Chance;

        if ( Chance < 255 ) {

            ModifiedChance *= g_GeneralInfo.GlobalFightProbability;
            ModifiedChance /= 100;
        }

        if ( Chance < 255 && Port_Cheat ( CHEAT_NO_FIGHTS ) ) { return 0; }	// port

        if ( ModifiedChance == 0 ) { return 0; }

        if ( GE2D_GetRandom () > ModifiedChance ) { return 0; }

        g_GeneralInfo.GlobalFightProbability = 0;

        JukeBox_PushSong ();
        JukeBox_ZeroVolume ();

        JukeBox_SetNextSong (
                6,
                0
                );

        DATASERV_ChangeData (
                DATATYPE_BGGFX,
                1,
                BackgroundGFXID
                );

        BackgroundGFX = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_BGGFX,
                        BackgroundGFXID
                        ),
                160,
                0,
                NULL
                );

        DATASERV_ChangeData (
                DATATYPE_ENEMYGFX,
                1,
                g_EnemyGFXIDList[Enemy]
                );

        EnemyGFX = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_ENEMYGFX,
                        g_EnemyGFXIDList[Enemy]
                        ),
                160,
                0,
                LOWOS_TRANSPARENT
                );

        GE2D_EnterBattle (
                BackgroundGFX,
                EnemyGFX,
                &g_EnemyList[Enemy],
                NULL,
                NULL
                );

        LOWOS_UnregisterSurface ( BackgroundGFX );
        LOWOS_UnregisterSurface ( EnemyGFX );

        if ( Hero->Experience != OldXP ) {

            return 2;
        }

        if ( Hero->HitPoints == 0 ) {

            return 3;
        }

        return 1;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FightBoss
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 FightBoss (
        uint32  Enemy,              // Actual enemy index number
        uint32  BackgroundGFXID,    // ID of background graphic in data loader
        uint8   Chance,             // Chance of encounter out of 255
        char *  StartMessage,       // Special starting message
        char *  RunMessage,         // Special message when running
        uint8   BGSong              // Song to play in background
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function causes a boss to attack.  Returns 0 if no fight
        // occurred, 1 if it did occur but the player ran, 2 if it occurred
        // and the player won, or 3 if it occurred and the player died.
        // (This function is exactly like FightEnemy but allows the extra
        // string parameters and custom music).

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        LOWOS_SURFACE   EnemyGFX;
        LOWOS_SURFACE   BackgroundGFX;

        HERO * Hero;
        uint32 OldXP;

        uint32  ModifiedChance;     // New chance of meeting enemy after
                                    // global fight probability is factored in

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        OldXP = Hero->Experience;

        ModifiedChance = Chance;

        if ( Chance < 255 ) {

            ModifiedChance *= g_GeneralInfo.GlobalFightProbability;
            ModifiedChance /= 100;
        }

        if ( GE2D_GetRandom () > ModifiedChance ) { return 0; }

        g_GeneralInfo.GlobalFightProbability = 0;

        JukeBox_PushSong ();
        JukeBox_ZeroVolume ();

        JukeBox_SetNextSong (
                BGSong,
                0
                );

        DATASERV_ChangeData (
                DATATYPE_BGGFX,
                1,
                BackgroundGFXID
                );

        BackgroundGFX = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_BGGFX,
                        BackgroundGFXID
                        ),
                160,
                0,
                NULL
                );

        DATASERV_ChangeData (
                DATATYPE_ENEMYGFX,
                1,
                g_EnemyGFXIDList[Enemy]
                );

        EnemyGFX = LOWOS_RegisterSurface (
                DATASERV_GetPointer (
                        DATATYPE_ENEMYGFX,
                        g_EnemyGFXIDList[Enemy]
                        ),
                160,
                0,
                LOWOS_TRANSPARENT
                );

        GE2D_EnterBattle (
                BackgroundGFX,
                EnemyGFX,
                &g_EnemyList[Enemy],
                StartMessage,
                RunMessage
                );

        LOWOS_UnregisterSurface ( BackgroundGFX );
        LOWOS_UnregisterSurface ( EnemyGFX );

        if ( Hero->Experience != OldXP ) {

            return 2;
        }

        if ( Hero->HitPoints == 0 ) {

            return 3;
        }

        return 1;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NPCDufusAI
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void NPCDufusAI (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a set of standard NPC message handlers for NPC's equipped
        // with DUFUS AI.  This AI lets the user walk around randomly, within
        // the bounds of the area, and allows them to move out of the way
        // when pushed.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        DUFUSAIINSTANCEDATA * InstanceData;
        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Instance = GE2D_AllocateInstanceData (
                        sizeof ( DUFUSAIINSTANCEDATA )
                        );

                InstanceData = npc->Instance;

                ZeroDataPtr ( InstanceData );

                InstanceData->PushFrames = 40;

                break;

            case NPC_FREE:

                GE2D_FreeInstanceData ( npc->Instance );

                break;

            case NPC_TALK:

                Hero = GE2D_GetHero ();

                if ( npc->Body.PixelOffset == 0 ) {

                    if ( Hero->Body.XPos < npc->Body.XPos ) {

                        npc->Body.Direction = FACING_LEFT;
                    }

                    if ( Hero->Body.XPos > npc->Body.XPos ) {

                        npc->Body.Direction = FACING_RIGHT;
                    }

                    if ( Hero->Body.YPos < npc->Body.YPos ) {

                        npc->Body.Direction = FACING_UP;
                    }

                    if ( Hero->Body.YPos > npc->Body.YPos ) {

                        npc->Body.Direction = FACING_DOWN;
                    }
                }

                break;

            case NPC_PUSH:

                InstanceData = npc->Instance;

                InstanceData->PushFrames -= 2;

                if ( InstanceData->PushFrames < 0 ) {

                    if ( (npc->Body.PixelOffset == 0) && (npc->Body.XPos > g_DufusBoundary.Left) ) {
                        InstanceData->PushFrames = 40;
                        npc->Body.Direction = FACING_LEFT;
                        GE2D_Walk ( &npc->Body );
                    }

                    if ( (npc->Body.PixelOffset == 0) && (npc->Body.XPos < g_DufusBoundary.Right) ) {
                        npc->Body.Direction = FACING_RIGHT;
                        GE2D_Walk ( &npc->Body );
                    }

                    if ( (npc->Body.PixelOffset == 0) && (npc->Body.YPos > g_DufusBoundary.Top) ) {
                        npc->Body.Direction = FACING_UP;
                        GE2D_Walk ( &npc->Body );
                    }

                    if ( (npc->Body.PixelOffset == 0) && (npc->Body.YPos < g_DufusBoundary.Bottom) ) {
                        npc->Body.Direction = FACING_DOWN;
                        GE2D_Walk ( &npc->Body );
                    }

                    InstanceData->PushFrames = 40;
                }

                break;

            case NPC_FRAME:

                InstanceData = npc->Instance;

                if ( InstanceData->Frames == 0 ) {

                    if ( InstanceData->Direction > 3 ) {

                        InstanceData->Direction = GE2D_GetRandom () & 3;
                        InstanceData->Frames = GE2D_GetRandom () & 63;
                        InstanceData->Frames += 30;

                    } else {

                        InstanceData->Direction = 4;
                        InstanceData->Frames = GE2D_GetRandom () & 127;
                        InstanceData->Frames += 120;
                    }
                }

                InstanceData->Frames--;

                if ( InstanceData->Direction < 4 ) {

                    if ( npc->Body.PixelOffset == 0 ) {

                        npc->Body.Direction = InstanceData->Direction;

                        switch ( npc->Body.Direction ) {

                            case FACING_UP:

                                if ( npc->Body.YPos > g_DufusBoundary.Top ) {
                                    GE2D_Walk ( &npc->Body );
                                }
                                break;

                            case FACING_DOWN:

                                if ( npc->Body.YPos < g_DufusBoundary.Bottom ) {
                                    GE2D_Walk ( &npc->Body );
                                }
                                break;

                            case FACING_LEFT:

                                if ( npc->Body.XPos > g_DufusBoundary.Left ) {
                                    GE2D_Walk ( &npc->Body );
                                }
                                break;

                            case FACING_RIGHT:

                                if ( npc->Body.XPos < g_DufusBoundary.Right ) {
                                    GE2D_Walk ( &npc->Body );
                                }
                                break;
                        }
                    }
                }

                if ( InstanceData->PushFrames < 40 ) {

                    InstanceData->PushFrames++;
                }

                break;

        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NPCLookTalkAI
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void NPCLookTalkAI (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a set of standard NPC message handlers for NPC's equipped
        // with LOOKTALK AI.  This AI doesn't make the person do anything
        // but look at the character when talked to.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                break;

            case NPC_FREE:

                break;

            case NPC_TALK:

                Hero = GE2D_GetHero ();

                if ( npc->Body.PixelOffset == 0 ) {

                    if ( Hero->Body.XPos < npc->Body.XPos ) {

                        npc->Body.Direction = FACING_LEFT;
                    }

                    if ( Hero->Body.XPos > npc->Body.XPos ) {

                        npc->Body.Direction = FACING_RIGHT;
                    }

                    if ( Hero->Body.YPos < npc->Body.YPos ) {

                        npc->Body.Direction = FACING_UP;
                    }

                    if ( Hero->Body.YPos > npc->Body.YPos ) {

                        npc->Body.Direction = FACING_DOWN;
                    }
                }

                break;

            case NPC_PUSH:

                break;

            case NPC_FRAME:

                break;
        }
}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BuyWeapon
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void BuyWeapon (
        uint32 Weapon,          // Weapon ID
        uint32 Price            // Price of weapon
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of buying weapons from an
        // NPC.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32  MenuChoice;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        if ( g_EquippedItemList[Hero->Weapon].Enhance == g_EquippedItemList[Weapon].Enhance ) {

            GE2D_Say ( "\1\1'You already have one of those.'", FALSE );

            return;
        }

        if ( g_EquippedItemList[Hero->Weapon].Enhance > g_EquippedItemList[Weapon].Enhance ) {

            GE2D_Say ( "\1\1'What you have is better than that.'", FALSE );

            return;
        }

        if ( Hero->Gold < Price ) {

            GE2D_Say ( "\1\1'You don't seem to have enough to purchase this.'", FALSE );
            return;
        }

        sprintf (
                g_TextArea,
                TF ( "\1\1'Are you sure you want to buy the %s?'", g_EquippedItemList[Weapon].Name, NULL ),
                T ( g_EquippedItemList[Weapon].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        MenuChoice = GE2D_Menu (
                "Yes\1No\1",
                FALSE,
                150,
                96
                );

        if ( MenuChoice == 2 ) { return; }

        Hero->Gold -= Price;
        Hero->Weapon = Weapon;

        PlaySoundEffect ( SFX_BUY );

        GE2D_Say ( "\1\1'Thanks!'", FALSE );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BuyArmor
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void BuyArmor (
        uint32 Armor,           // Armor ID
        uint32 Price            // Price of armor
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of buying armor from an
        // NPC.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32  MenuChoice;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        if ( g_EquippedItemList[Hero->Armor].Enhance == g_EquippedItemList[Armor].Enhance ) {

            GE2D_Say ( "\1\1'You already have one of those.'", FALSE );

            return;
        }

        if ( g_EquippedItemList[Hero->Armor].Enhance > g_EquippedItemList[Armor].Enhance ) {

            GE2D_Say ( "\1\1'What you have is better than that.'", FALSE );

            return;
        }

        if ( Hero->Gold < Price ) {

            GE2D_Say ( "\1\1'You don't seem to have enough to purchase this.'", FALSE );
            return;
        }

        sprintf (
                g_TextArea,
                TF ( "\1\1'Are you sure you want to buy the %s?'", g_EquippedItemList[Armor].Name, NULL ),
                T ( g_EquippedItemList[Armor].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        MenuChoice = GE2D_Menu (
                "Yes\1No\1",
                FALSE,
                150,
                96
                );

        if ( MenuChoice == 2 ) { return; }

        Hero->Gold -= Price;
        Hero->Armor = Armor;

        PlaySoundEffect ( SFX_BUY );

        GE2D_Say ( "\1\1'Thanks!'", FALSE );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BuyShield
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void BuyShield (
        uint32 Shield,           // Shield ID
        uint32 Price            // Price of shield
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of buying shields from an
        // NPC.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32  MenuChoice;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        if ( g_EquippedItemList[Hero->Shield].Enhance == g_EquippedItemList[Shield].Enhance ) {

            GE2D_Say ( "\1\1'You already have one of those.'", FALSE );

            return;
        }

        if ( g_EquippedItemList[Hero->Shield].Enhance > g_EquippedItemList[Shield].Enhance ) {

            GE2D_Say ( "\1\1'What you have is better than that.'", FALSE );

            return;
        }

        if ( Hero->Gold < Price ) {

            GE2D_Say ( "\1\1'You don't seem to have enough to purchase this.'", FALSE );
            return;
        }

        sprintf (
                g_TextArea,
                TF ( "\1\1'Are you sure you want to buy the %s?'", g_EquippedItemList[Shield].Name, NULL ),
                T ( g_EquippedItemList[Shield].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        MenuChoice = GE2D_Menu (
                "Yes\1No\1",
                FALSE,
                150,
                96
                );

        if ( MenuChoice == 2 ) { return; }

        Hero->Gold -= Price;
        Hero->Shield = Shield;

        PlaySoundEffect ( SFX_BUY );

        GE2D_Say ( "\1\1'Thanks!'", FALSE );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BuyItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void BuyItem (
        uint32 Item,           // Item ID
        uint32 Price            // Price of item
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of buying items from an
        // NPC.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32  MenuChoice;
        uint32  Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        for ( Count = 0 ; Count < BAGSIZE ; Count++ ) {

            if ( Hero->Items[Count] == 0 ) {

                break;
            }
        }

        if ( Count == BAGSIZE ) {

            GE2D_Say ( "\1\1'You cannot carry any more.'", FALSE );
            return;
        }

        if ( Hero->Gold < Price ) {

            GE2D_Say ( "\1\1'You don't seem to have enough to purchase this.'", FALSE );
            return;
        }

        sprintf (
                g_TextArea,
                TF ( "\1\1'Are you sure you want to buy the %s?'", g_ItemList[Item].Name, NULL ),
                T ( g_ItemList[Item].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        MenuChoice = GE2D_Menu (
                "Yes\1No\1",
                FALSE,
                150,
                96
                );

        if ( MenuChoice == 2 ) { return; }

        Hero->Gold -= Price;
        Hero->Items[Count] = Item;

        PlaySoundEffect ( SFX_BUY );

        GE2D_Say ( "\1\1'Thanks!'", FALSE );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindWeapon
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FindWeapon (
        uint32 Weapon           // Weapon ID
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of finding a weapon in a
        // treasure chest.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        sprintf (
                g_TextArea,
                TF ( "You found a %s!\2", g_EquippedItemList[Weapon].Name, NULL ),
                T ( g_EquippedItemList[Weapon].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        if ( g_EquippedItemList[Hero->Weapon].Enhance == g_EquippedItemList[Weapon].Enhance ) {

            GE2D_Say ( "\1\1But you already have one, so you discard it.", TRUE );

            return;
        }

        if ( g_EquippedItemList[Hero->Weapon].Enhance > g_EquippedItemList[Weapon].Enhance ) {

            GE2D_Say ( "\1\1But you already have something better, so you discard it.", TRUE );

            return;
        }

        PlaySoundEffect ( SFX_RECV );

        if ( Hero->Weapon ) {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You throw away your %s and take the %s.", g_EquippedItemList[Hero->Weapon].Name, g_EquippedItemList[Weapon].Name ),
                    T ( g_EquippedItemList[Hero->Weapon].Name ),
                    T ( g_EquippedItemList[Weapon].Name )
                    );

        } else {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You take the %s and equip it.", g_EquippedItemList[Weapon].Name, NULL ),
                    T ( g_EquippedItemList[Weapon].Name )
                    );

        }

        GE2D_Say ( g_TextArea, TRUE );

        Hero->Weapon = Weapon;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindArmor
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FindArmor (
        uint32 Armor            // Armor ID
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of finding armor in a
        // treasure chest.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        sprintf (
                g_TextArea,
                TF ( "You found a %s!\2", g_EquippedItemList[Armor].Name, NULL ),
                T ( g_EquippedItemList[Armor].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        if ( g_EquippedItemList[Hero->Armor].Enhance == g_EquippedItemList[Armor].Enhance ) {

            GE2D_Say ( "\1\1But you already have one, so you discard it.", TRUE );

            return;
        }

        if ( g_EquippedItemList[Hero->Armor].Enhance > g_EquippedItemList[Armor].Enhance ) {

            GE2D_Say ( "\1\1But you already have something better, so you discard it.", TRUE );

            return;
        }

        PlaySoundEffect ( SFX_RECV );

        if ( Hero->Armor ) {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You throw away your %s and take the %s.", g_EquippedItemList[Hero->Armor].Name, g_EquippedItemList[Armor].Name ),
                    T ( g_EquippedItemList[Hero->Armor].Name ),
                    T ( g_EquippedItemList[Armor].Name )
                    );

        } else {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You take the %s and wear it.", g_EquippedItemList[Armor].Name, NULL ),
                    T ( g_EquippedItemList[Armor].Name )
                    );

        }


        GE2D_Say ( g_TextArea, TRUE );

        Hero->Armor = Armor;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindShield
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FindShield (
        uint32 Shield           // Shield ID
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of finding a shield in a
        // treasure chest.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        sprintf (
                g_TextArea,
                TF ( "You found a %s!\2", g_EquippedItemList[Shield].Name, NULL ),
                T ( g_EquippedItemList[Shield].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );

        if ( g_EquippedItemList[Hero->Shield].Enhance == g_EquippedItemList[Shield].Enhance ) {

            GE2D_Say ( "\1\1But you already have one, so you discard it.", TRUE );

            return;
        }

        if ( g_EquippedItemList[Hero->Shield].Enhance > g_EquippedItemList[Shield].Enhance ) {

            GE2D_Say ( "\1\1But you already have something better, so you discard it.", TRUE );

            return;
        }

        PlaySoundEffect ( SFX_RECV );

        if ( Hero->Shield ) {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You throw away your %s and take the %s.", g_EquippedItemList[Hero->Shield].Name, g_EquippedItemList[Shield].Name ),
                    T ( g_EquippedItemList[Hero->Shield].Name ),
                    T ( g_EquippedItemList[Shield].Name )
                    );

        } else {

            sprintf (
                    g_TextArea,
                    TF ( "\1\1You take the %s and equip it.", g_EquippedItemList[Shield].Name, NULL ),
                    T ( g_EquippedItemList[Shield].Name )
                    );

        }

        GE2D_Say ( g_TextArea, TRUE );

        Hero->Shield = Shield;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 FindItem (
        uint32 Item            // Item ID
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of finding an item in a
        // treasure chest.  If the user doesn't pick it up, the function
        // returns FALSE, or else it returns TRUE.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;
        uint32  Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        for ( Count = 0 ; Count < BAGSIZE ; Count++ ) {

            if ( Hero->Items[Count] == 0 ) {

                break;
            }
        }

        if ( Count != BAGSIZE ) {

            PlaySoundEffect ( SFX_RECV );
        }

        sprintf (
                g_TextArea,
                TF ( "You found a %s!", g_ItemList[Item].Name, NULL ),
                T ( g_ItemList[Item].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );


        if ( Count == BAGSIZE ) {

            GE2D_Say ( "\2\1\1But you cannot carry any more.", TRUE );
            return FALSE;
        } else {

            GE2D_WaitForKeypress ();
        }

        Hero->Items[Count] = Item;

        return TRUE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GiveItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GiveItem (
        uint32 Item            // Item ID
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of an NPC giving a user an
        // item.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        uint32 ItemAmount;
        uint32 Count;

        uint32 Selection;
        uint32 YesNoSelection;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        for ( Count = 0 ; Count < BAGSIZE ; Count++ ) {

            if ( Hero->Items[Count] == 0 ) {

                break;
            }
        }

        PlaySoundEffect ( SFX_RECV );

        sprintf (
                g_TextArea,
                TF ( "You received the %s!", g_ItemList[Item].Name, NULL ),
                T ( g_ItemList[Item].Name )
                );

        GE2D_Say ( g_TextArea, FALSE );


        if ( Count == BAGSIZE ) {

            GE2D_Say ( "\2\1\1But you cannot carry any more.  Choose an item to drop.", TRUE );


            ItemAmount = 0;

            *g_TextArea = 0;

            for ( Count = 0 ; Count < BAGSIZE ; Count++ ) {

                if ( Hero->Items[Count] ) {

                    ItemAmount++;

                    strcpy (
                            g_TextArea + strlen ( g_TextArea ),
                            g_ItemList[Hero->Items[Count]].Name
                            );

                    strcpy (
                            g_TextArea + strlen ( g_TextArea ),
                            "\1"
                            );
                }
            }

            for ( ;; ) {

                Selection = GE2D_Menu (
                        g_TextArea,
                        FALSE,
                        140,
                        40
                        );

                if ( Selection == 0 ) { return; }

                ItemAmount = 0;

                for ( Count = 0 ; Count < BAGSIZE ; Count++ ) {

                    if ( Hero->Items[Count] ) {

                        ItemAmount++;

                        if ( ItemAmount == Selection ) {


                            if ( g_ItemList[ Hero->Items[Count] ].Crucial ) {

                                GE2D_Say ( "\1\1This item is too important to discard!  Please choose another one.", FALSE );
                                break;

                            } else {

                                sprintf (
                                        g_TextArea2,
                                        TF ( "\1\1Are you sure you want to drop the %s?", g_ItemList[ Hero->Items[Count] ].Name, NULL ),
                                        T ( g_ItemList[ Hero->Items[Count] ].Name )
                                        );

                                GE2D_Say ( g_TextArea2, FALSE );

                                YesNoSelection = GE2D_Menu (
                                        "Yes\1No\1",
                                        FALSE,
                                        150,
                                        96
                                        );

                                if ( YesNoSelection == 0 ) { return; }

                                if ( YesNoSelection == 1 ) {

                                    sprintf (
                                            g_TextArea2,
                                            TF ( "\1\1The %s is dropped and the %s is received.", g_ItemList[ Hero->Items[Count] ].Name, g_ItemList[Item].Name ),
                                            T ( g_ItemList[ Hero->Items[Count] ].Name ),
                                            T ( g_ItemList[Item].Name )
                                            );

                                    GE2D_Say ( g_TextArea2, TRUE );

                                    Hero->Items[Count] = Item;
                                    return;

                                } else {

                                    GE2D_Say ( "\1\1Choose an item to drop.", FALSE );
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        GE2D_Say ( "", TRUE );
        Hero->Items[Count] = Item;

        return;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FindMoney
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void FindMoney (
        uint32 Amount          // Amount of money
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function speeds up the process of finding money in a
        // treasure chest.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        GE2D_ShowStatusPopup ();

        PlaySoundEffect ( SFX_RECV );

        sprintf (
                g_TextArea,
                T ( "You found %d gold pieces!" ),
                Amount
                );

        GE2D_Say ( g_TextArea, FALSE );

        Hero->Gold += Amount;

        GE2D_WaitForKeypress ();

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawCaveDarkness
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void Port_Darkness ( const unsigned char * Circle, int Times );     // port

void TOPLEVEL DrawCaveDarkness (
        LOWOS_SURFACE Instance          // Surface of black area
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This draws the black area and torch light in a cave.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Port_Cheat ( CHEAT_LIGHT ) ) { return; }	// port

        LOWOS_BlitRegistered (
                320, 200,
                0, 0,
                0, 0,
                Instance
                );
	Screen_FillSides ( *(uint8 *)DATASERV_GetPointer ( DATATYPE_AUX, DATAID_CIRCLE ) );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NPCTreasure
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 NPCTreasure (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage, // Message sent to NPC
        uint8   ID          // Unique treasure chest ID, 0 to 255
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a template handler for treasure chest NPC's.  Returns
        // TRUE if user opened the chest.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

            case NPC_CONTINUE:

                if ( g_GeneralInfo.TreasureState[ID>>3] & ( 1 << (ID & 7) ) ) {

                    // Chest is opened

                    npc->Body.Direction = FACING_RIGHT;

                } else {

                    // Chest is closed

                    npc->Body.Direction = FACING_UP;
                }

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_TREASURE
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_TREASURE
                                )
                        );

                npc->Body.PixelOffset = 0;

                break;

            case NPC_FREE:

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_TALK:


                if ( ~g_GeneralInfo.TreasureState[ID>>3] & ( 1 << (ID & 7) ) ) {

                    PlaySoundEffect ( SFX_TCHEST );

                    GE2D_EnterGameLoop (
                            TreasureLogicProc,
                            npc
                            );

                    g_GeneralInfo.TreasureState[ID>>3] |= 1 << (ID & 7);

                    return TRUE;

                }

                break;

            case NPC_PUSH:

                break;

            case NPC_FRAME:

                break;
        }

        return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TreasureLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL TreasureLogicProc (
        uint8   Quit,       // TRUE if being called to forcefully clean all
                            // resources and quit
        NPC * npc           // NPC of treasure chest
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure used for the "open-treasure chest"
        // animation.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static  uint8   Frame = 0;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            Frame = 0;

            return TRUE;
        }

        Frame++;

        switch ( Frame >> 3 ) {

            case 0:

                npc->Body.Direction = FACING_DOWN;
                break;

            case 1:

                npc->Body.Direction = FACING_LEFT;
                break;

            case 2:

                npc->Body.Direction = FACING_RIGHT;
                return TRUE;

        }

        return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// NPCTorch
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL NPCTorch (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the handling function for a torch.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Instance = GE2D_AllocateInstanceData ( 1 );

                *( (uint8 *) npc->Instance ) = GE2D_GetRandom ();

            case NPC_CONTINUE:

                DATASERV_LoadData (
                        DATATYPE_NPCGFX,
                        1,
                        DATAID_CASTLETORCH
                        );

                GE2D_InitNPC (
                        npc,
                        DATASERV_GetPointer (
                                DATATYPE_NPCGFX,
                                DATAID_CASTLETORCH
                                )
                        );

                npc->Body.PixelOffset = 0;

                break;

            case NPC_FREE:

                GE2D_FreeInstanceData ( npc->Instance );

                GE2D_UninitNPC ( npc );
                npc->NPCProc = NULL;

                break;

            case NPC_TALK:

                break;

            case NPC_PUSH:

                break;

            case NPC_FRAME:

                *( (uint8 *) npc->Instance ) += 1;

                npc->Body.Direction = ( *( (uint8 *) npc->Instance ) >> 3 ) & 3;

                break;
        }

        return;

}


