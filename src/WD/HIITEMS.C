
// High level ITEM callback routines

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ProcessItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL ProcessItem (
        uint32  Index,      // Index into inventory identifying object
        FIGHT * Fight       // Structure describing current fight (NULL
                            // = no battle)
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is a callback function which is set to handle all items.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 Item;
        HERO * Hero;
        uint32 MaxHitPoints;

        uint32 YesNoSelection;

        uint32 Attack;
        uint32 Defense;

        uint32 NPCIndex;
        NPC * npc;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Hero = GE2D_GetHero ();

        Item = Hero->Items[Index];
        MaxHitPoints = g_LevelList[ GE2D_GetLevel ( Hero->Experience ) ].MaxHitPoints;

        switch ( Item ) {

            case 1:

                GE2D_Say ( "You drink the small potion and begin to feel better.", FALSE );

                Hero->HitPoints += 20;

                PlaySoundEffect ( SFX_HEAL );

                if ( Hero->HitPoints > MaxHitPoints ) {

                    Hero->HitPoints = MaxHitPoints;
                }

                GE2D_Say ( "", TRUE );

                Hero->Items[Index] = 0;

                break;

            case 2:

                GE2D_Say ( "You drink the medium potion and begin to feel better.", FALSE );

                Hero->HitPoints += 80;

                PlaySoundEffect ( SFX_HEAL );

                if ( Hero->HitPoints > MaxHitPoints ) {

                    Hero->HitPoints = MaxHitPoints;
                }

                GE2D_Say ( "", TRUE );

                Hero->Items[Index] = 0;

                break;

            case 3:

                GE2D_Say ( "You drink the elixir and begin to feel better.", FALSE );

                Hero->HitPoints += 300;

                PlaySoundEffect ( SFX_HEAL );

                if ( Hero->HitPoints > MaxHitPoints ) {

                    Hero->HitPoints = MaxHitPoints;
                }

                GE2D_Say ( "", TRUE );

                Hero->Items[Index] = 0;

                break;

            case 4:

                if ( Fight == NULL ) {

                    GE2D_Say ( "You can only use this during a battle.  Would you like to discard this object now?", FALSE );

                    YesNoSelection = GE2D_Menu (
                            "Yes\1No\1",
                            FALSE,
                            150,
                            96
                            );

                    if ( YesNoSelection == 0 ) { return; }

                    if ( YesNoSelection == 1 ) {

                        GE2D_Say ( "\1\1The Exploder is discarded.", TRUE );
                        Hero->Items[Index] = 0;
                    }
                } else {

                    GE2D_Say ( "You hurl the Exploder at the enemy.", FALSE );

                    Fight->EnemyHP -= 35;
                    Hero->Items[Index] = 0;
                }

                break;

            case 5:

                if ( Fight == NULL ) {

                    GE2D_Say ( "You can only use this during a battle.  Would you like to discard this object now?", FALSE );

                    YesNoSelection = GE2D_Menu (
                            "Yes\1No\1",
                            FALSE,
                            150,
                            96
                            );

                    if ( YesNoSelection == 0 ) { return; }

                    if ( YesNoSelection == 1 ) {

                        GE2D_Say ( "\1\1The Boost is discarded.", TRUE );
                        Hero->Items[Index] = 0;
                    }
                } else {

                    GE2D_Say ( "You drink the boost potion and immediately feel stronger.\2", FALSE );

                    Attack = g_LevelList[ GE2D_GetLevel ( Hero->Experience ) ].Attack;

                    if ( Attack < 3 ) { Attack = 3; }
                    if ( Defense < 3 ) { Defense = 3; }

                    if ( Fight->HeroAttackBonus == 0 ) {

                        Fight->HeroAttackBonus = Attack;

                    } else {

                        Fight->HeroAttackBonus += Fight->HeroAttackBonus / 8;
                    }

                    Hero->Items[Index] = 0;
                }

                break;

            case 6:

                if ( Fight == NULL ) {

                    GE2D_Say ( "You can only use this during a battle.  Would you like to discard this object now?", FALSE );

                    YesNoSelection = GE2D_Menu (
                            "Yes\1No\1",
                            FALSE,
                            150,
                            96
                            );

                    if ( YesNoSelection == 0 ) { return; }

                    if ( YesNoSelection == 1 ) {

                        GE2D_Say ( "\1\1The Super Exploder is discarded.", TRUE );
                        Hero->Items[Index] = 0;
                    }
                } else {

                    GE2D_Say ( "You hurl the Super Exploder at the enemy.", FALSE );

                    Fight->EnemyHP -= 90;
                    Hero->Items[Index] = 0;
                }

                break;

            case 7:

                if ( Fight == NULL ) {

                    GE2D_Say ( "You can only use this during a battle.  Would you like to discard this object now?", FALSE );

                    YesNoSelection = GE2D_Menu (
                            "Yes\1No\1",
                            FALSE,
                            150,
                            96
                            );

                    if ( YesNoSelection == 0 ) { return; }

                    if ( YesNoSelection == 1 ) {

                        GE2D_Say ( "\1\1The Weaken is discarded.", TRUE );
                        Hero->Items[Index] = 0;
                    }
                } else {

                    GE2D_Say ( "You splash the Weaken potion on the enemy.\2", FALSE );

                    Attack = Fight->Enemy->Attack;

                    if ( Fight->EnemyAttackBonus == 0 ) {

                        Fight->EnemyAttackBonus = -Attack;

                    } else {

                        Fight->EnemyAttackBonus += Fight->EnemyAttackBonus / 8;
                    }


                    Hero->Items[Index] = 0;
                }

                break;

            case 8:

                NPCIndex = GE2D_GetNPCAtSpot (
                        Hero->Body.XPos + g_DirectionOffsetX[Hero->Body.Direction],
                        Hero->Body.YPos + g_DirectionOffsetY[Hero->Body.Direction]
                        );

                if ( NPCIndex != -1 ) {

                    npc = GE2D_GetNPC ( NPCIndex );

                    if ( npc->NPCProc == GoldKeyGate ) {

                        GE2D_Say ( "The key does not fit in this keyhole.", TRUE );
                        break;
                    }

                    if ( npc->NPCProc == CopperKeyGate ) {

                        GE2D_Say ( "You slide the key into the keyhole and unlock the door.", FALSE );

                        npc->NPCProc ( npc, NPCIndex, NPC_FREE );
                        GE2D_Say ( "", TRUE );
                        break;

                    }
                }

                GE2D_Say ( "There isn't anything here to use the key in.", TRUE );

                break;

            case 9:

                NPCIndex = GE2D_GetNPCAtSpot (
                        Hero->Body.XPos + g_DirectionOffsetX[Hero->Body.Direction],
                        Hero->Body.YPos + g_DirectionOffsetY[Hero->Body.Direction]
                        );

                if ( NPCIndex != -1 ) {

                    npc = GE2D_GetNPC ( NPCIndex );

                    if ( npc->NPCProc == CopperKeyGate ) {

                        GE2D_Say ( "The key does not fit in this keyhole.", TRUE );
                        break;
                    }

                    if ( npc->NPCProc == GoldKeyGate ) {

                        GE2D_Say ( "You slide the key into the keyhole and unlock the door.", FALSE );

                        npc->NPCProc ( npc, NPCIndex, NPC_FREE );
                        GE2D_Say ( "", TRUE );
                        break;

                    }
                }

                GE2D_Say ( "There isn't anything here to use the key in.", TRUE );

                break;

        }

}
