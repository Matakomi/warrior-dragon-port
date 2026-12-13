
// Fighting routines


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_EnterBattle
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_EnterBattle (
        LOWOS_SURFACE BackgroundGFX,    // Background for battle
        LOWOS_SURFACE EnemyGFX,         // Picture of enemy
        ENEMY * Enemy,                  // Structure describing enemy
        char * StartMessage,            // Special starting message (NULL to
                                        // use "Enemy Attacks")
        char * RunMessage               // Special run message (or NULL--
                                        // player can't run if message is used)
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This starts a new game loop with a battle.  The battle engine
        // automatically adjusts hit points, gold, experience, etc..  To
        // know if the player died, check if his hit points are zero.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  DrawIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_BackgroundGFX = BackgroundGFX;
        g_EnemyGFX = EnemyGFX;

        g_StartMessage = StartMessage;
        g_RunMessage = RunMessage;

        DrawIndex = AddDrawItem (
                DrawBattle,
                Enemy,
                4
                );

        EnterGameLoop (
                BattleLogicProc,
                Enemy
                );

        RemoveDrawItem ( DrawIndex );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawBattle
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawBattle (
        ENEMY * Enemy               // Enemy to draw
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the draw procedure for battles.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Port_StormBattle () ) {	// port

            Port_BlitStorm ( 160, 100, 80 + g_BGShakeX, 21 + g_BGShakeY, g_BackgroundGFX );

        } else {

            LOWOS_BlitRegistered (
                    160, 100,
                    80 + g_BGShakeX, 21 + g_BGShakeY,
                    0, 0,
                    g_BackgroundGFX
                    );
        }

        LOWOS_BlitRegistered (
                160, 100,
                80 + g_EnemyShakeX, 21 + g_EnemyShakeY,
                0, 0,
                g_EnemyGFX
                );

        if ( Port_StormBattle () ) {	// port: rain in front of the enemy

            Port_StormRain ( 160, 100, 80 + g_BGShakeX, 21 + g_BGShakeY );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// BattleLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL BattleLogicProc (
        uint8   Quit,      // TRUE if must quit
        ENEMY * Enemy      // Enemy to fight against
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure for battles.


        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static struct {
                uint8   Type;       // 0 = Wait at beginning
                                    // 1 = Announce who is attacking
                                    // 2 = Ask for turn
                                    // 3 = Enemy getting ass kicked
                                    // 4 = Player getting ass kicked
                uint32  Frame;      // Frame of animation
                } Animation = { 0, 0 };

        uint32 MenuSelection;

        static  FIGHT   Fight;

        static  uint32  Damage;
        static  uint32  Defense;

        uint32  OldLevel;
        uint32  NewLevel;

        static  uint32  AttackItem;     // 0 if normal weapon, or item used
                                    // to attack
        uint32  OldEnemyHP;         // Old enemy HP before item is used


        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            Animation.Type = 0;
            Animation.Frame = 0;

            return TRUE;
        }


        switch ( Animation.Type ) {


            case 0:

                if ( Animation.Frame == 0 ) {

                    // Perform initialization

                    ZeroData ( Fight );

                    Fight.EnemyHP = Enemy->MaxHitPoints;
                    Fight.Enemy = Enemy;
                    g_BGShakeX = 0;
                    g_BGShakeY = 0;
                    g_EnemyShakeX = 0;
                    g_EnemyShakeY = 0;

                }

                if ( Animation.Frame < 40 ) { break; }

                Animation.Type = 1;
                Animation.Frame = 0;

                break;

            case 1:

                if ( g_StartMessage ) {

                    GE2D_Say ( g_StartMessage, FALSE );

                } else {

                    sprintf (
                            g_TextArea,
                            TF ( "A %s is attacking!", Enemy->Name, NULL ),
                            T ( Enemy->Name )
                            );

                    GE2D_Say ( g_TextArea, FALSE );
                }

                GE2D_ShowStatusPopup ();

                Animation.Type = 2;
                Animation.Frame = 0;

                break;

            case 2:

                GE2D_Say ( "\1\1Command?", FALSE );

                g_MenuSlim = TRUE;	// port: clear of the battle picture

                MenuSelection = GE2D_Menu (
                        "Attack\1Item\1\Run\1",
                        FALSE,
                        241,
                        20
                        );

                switch ( MenuSelection ) {

                    case 0:

                        return TRUE;

                    case 1:

                        // Attack
                        sprintf (
                                g_TextArea,
                                TF ( "\1\1You strike at the %s.", Enemy->Name, NULL ),
                                T ( Enemy->Name )
                                );

                        GE2D_Say ( g_TextArea, FALSE );

                        AttackItem = 0;

                        Damage = g_EquippedItemList[g_Hero.Weapon].Enhance;
                        Damage += g_LevelList[ GE2D_GetLevel ( g_Hero.Experience ) ].Attack;
                        Damage += Fight.HeroAttackBonus;

                        Animation.Type = 3;
                        Animation.Frame = 0;

                        break;

                    case 2:

                        // Item

                        GE2D_Say ( "\1\1", FALSE );

                        OldEnemyHP = Fight.EnemyHP;

                        AttackItem = GE2D_UseItem ( &Fight );

                        if ( AttackItem ) {

                            if ( OldEnemyHP == Fight.EnemyHP ) {

                                Animation.Type = 4;
                                Animation.Frame = 0;

                            } else {

                                Damage = OldEnemyHP - Fight.EnemyHP;
                                Fight.EnemyHP = OldEnemyHP;

                                Animation.Type = 3;
                                Animation.Frame = 0;
                            }

                        } else {

                            Animation.Type = 2;
                            Animation.Frame = 0;
                        }

                        break;

                    case 3:

                        // Run

                        if ( g_RunMessage ) {

                            GE2D_Say ( g_RunMessage, FALSE );

                            Animation.Type = 4;
                            Animation.Frame = 0;
                            break;

                        }

                        if ( ( GE2D_GetRandom () & 15) < 8 ) {

                            sprintf (
                                    g_TextArea,
                                    TF ( "\1\1You run away from the %s.", Enemy->Name, NULL ),
                                    T ( Enemy->Name )
                                    );

                            GE2D_Say ( g_TextArea, TRUE );

                            JukeBox_PopSong ();

                            return TRUE;

                        } else {

                            sprintf (
                                    g_TextArea,
                                    TF ( "\1\1The %s prevents you from escaping.\2", Enemy->Name, NULL ),
                                    T ( Enemy->Name )
                                    );

                            GE2D_Say ( g_TextArea, FALSE );

                            Animation.Type = 4;
                            Animation.Frame = 0;

                        }

                        break;

                }

                break;

            case 3:

                if ( Animation.Frame == 1 ) {

                    Defense = Enemy->Shield;
                    Defense += Enemy->Defense;
                    Defense += Fight.EnemyDefenseBonus;

                    Damage = ApplyDefense (
                            Damage,
                            Defense
                            );

                    if ( Port_Cheat ( CHEAT_KILL ) ) { Damage = Fight.EnemyHP; }	// port

                    if ( Damage == 0 ) {

                        g_SFXProc ( SFX_MISS );

                        if ( AttackItem == 0 ) {

                            GE2D_Say ( "\1\1You missed!", FALSE );

                        } else {

                            sprintf (
                                    g_TextArea,
                                    TF ( "\1\1The %s causes no damage.", g_ItemList[AttackItem].Name, NULL ),
                                    T ( g_ItemList[AttackItem].Name )
                                    );

                            GE2D_Say ( g_TextArea, FALSE );
                        }

                        g_EnemyShakeX = 0;
                        g_EnemyShakeY = 0;
                        Animation.Type = 4;
                        Animation.Frame = 0;

                        break;

                    } else {

                        g_SFXProc ( SFX_HIT );
                    }

                }

                if ( Animation.Frame < 16 && (Animation.Frame & 1) == 0 ) {

                    g_EnemyShakeX = (GE2D_GetRandom () & 3);
                    g_EnemyShakeY = (GE2D_GetRandom () & 3);

                    g_EnemyShakeX -= 2;
                    g_EnemyShakeY -= 2;
                    if ( Port_ReduceShake () ) { g_EnemyShakeX = g_EnemyShakeY = 0; }	// port

                }

                if ( Animation.Frame >= 16 ) { g_EnemyShakeX = g_EnemyShakeY = 0; }

                if ( Animation.Frame == 30 ) {

                    g_EnemyShakeX = 0;
                    g_EnemyShakeY = 0;

                    if ( AttackItem == 0 ) {

                        sprintf (
                                g_TextArea,
                                TF ( "\1\1You hit the %s and caused %d %s of damage.", Enemy->Name, NULL ),
                                T ( Enemy->Name ),
                                Damage,
                                Damage == 1 ? T ( "point" ) : T ( "points" )
                                );
                    } else {

                        sprintf (
                                g_TextArea,
                                TF ( "\1\1The %s causes %d %s of damage to the %s.", g_ItemList[AttackItem].Name, Enemy->Name ),
                                T ( g_ItemList[AttackItem].Name ),
                                Damage,
                                Damage == 1 ? T ( "point" ) : T ( "points" ),
                                T ( Enemy->Name )
                                );
                    }

                    GE2D_Say ( g_TextArea, FALSE );

                    if ( Damage >= Fight.EnemyHP ) {

                        JukeBox_PopSong ();

                        sprintf (
                                g_TextArea,
                                TF ( "\1You have slain the %s!", Enemy->Name, NULL ),
                                T ( Enemy->Name )
                                );

                        GE2D_Say ( g_TextArea, FALSE );

                        g_EnemyShakeX += 2000;      // port: off any screen width

                        GE2D_Say ( "\1", FALSE );

                        OldLevel = GE2D_GetLevel ( g_Hero.Experience );

                        g_Hero.Gold += Enemy->Gold;
                        if ( Port_Cheat ( CHEAT_GOLD ) ) { g_Hero.Gold = 99999; }	// port
                        g_Hero.Experience += Enemy->Experience * ( Port_Cheat ( CHEAT_XP ) ? 5 : 1 );

                        if ( g_Hero.Experience > 50000 ) {
                            g_Hero.Experience = 50000;
                        }

                        if ( Enemy->Gold && Enemy->Experience ) {

                            sprintf (
                                    g_TextArea,
                                    TF ( "\2\1The %s had %d gold, and you gained %d experience.", Enemy->Name, NULL ),
                                    T ( Enemy->Name ),
                                    Enemy->Gold,
                                    Enemy->Experience
                                    );

                            GE2D_Say ( g_TextArea, FALSE );

                        } else {

                            if ( Enemy->Experience ) {

                                sprintf (
                                        g_TextArea,
                                        T ( "\2\1You gained %d experience." ),
                                        Enemy->Experience
                                        );

                                GE2D_Say ( g_TextArea, FALSE );

                            }

                            if ( Enemy->Gold ) {

                                sprintf (
                                        g_TextArea,
                                        TF ( "\2\1The %s had %d gold.", Enemy->Name, NULL ),
                                        T ( Enemy->Name ),
                                        Enemy->Gold
                                        );

                                GE2D_Say ( g_TextArea, FALSE );
                            }
                        }

                        NewLevel = GE2D_GetLevel ( g_Hero.Experience );

                        if ( OldLevel != NewLevel ) {	// port: a new level heals

                            g_Hero.HitPoints = g_LevelList[NewLevel].MaxHitPoints;
                        }

                        while ( OldLevel != NewLevel ) {

                            g_SFXProc ( SFX_RECV );

                            GE2D_Say ( "\2\1\1You have gained a level!\1", FALSE );

                            if ( g_LevelList[OldLevel].Attack != g_LevelList[OldLevel+1].Attack ) {

                                sprintf (
                                        g_TextArea,
                                        T ( "\1Your attack has improved by %d %s." ),
                                        g_LevelList[OldLevel+1].Attack - g_LevelList[OldLevel].Attack,
                                        (g_LevelList[OldLevel+1].Attack - g_LevelList[OldLevel].Attack) == 1 ? T ( "point" ) : T ( "points" )
                                        );

                                GE2D_Say ( g_TextArea, TRUE );
                            }

                            if ( g_LevelList[OldLevel].Defense != g_LevelList[OldLevel+1].Defense ) {

                                sprintf (
                                        g_TextArea,
                                        T ( "\1Your defense has improved by %d %s." ),
                                        g_LevelList[OldLevel+1].Defense - g_LevelList[OldLevel].Defense,
                                        (g_LevelList[OldLevel+1].Defense - g_LevelList[OldLevel].Defense) == 1 ? T ( "point" ) : T ( "points" )
                                        );

                                GE2D_Say ( g_TextArea, TRUE );
                            }

                            if ( g_LevelList[OldLevel].MaxHitPoints != g_LevelList[OldLevel+1].MaxHitPoints ) {

                                sprintf (
                                        g_TextArea,
                                        T ( "\1You have %d more maximum hit %s." ),
                                        (uint32) (g_LevelList[OldLevel+1].MaxHitPoints - g_LevelList[OldLevel].MaxHitPoints),
                                        (g_LevelList[OldLevel+1].MaxHitPoints - g_LevelList[OldLevel].MaxHitPoints) == 1 ? T ( "point" ) : T ( "points" )
                                        );

                                GE2D_Say ( g_TextArea, TRUE );
                            }

                            OldLevel++;

                        }

                        GE2D_Say ( "", TRUE );

                        return TRUE;

                    }

                    Fight.EnemyHP -= Damage;

                    Animation.Type = 4;
                    Animation.Frame = 0;
                }

                break;

            case 4:

                if ( Animation.Frame == 1 ) {

                    sprintf (
                            g_TextArea,
                            TF ( "\1\1The %s attacks!", Enemy->Name, NULL ),
                            T ( Enemy->Name )
                            );

                    GE2D_Say ( g_TextArea, FALSE );


                    Defense = g_EquippedItemList[g_Hero.Armor].Enhance;
                    Defense += g_EquippedItemList[g_Hero.Shield].Enhance;
                    Defense += g_LevelList[ GE2D_GetLevel ( g_Hero.Experience ) ].Defense;
                    Defense += Fight.HeroDefenseBonus;

                    Damage = Enemy->Weapon;
                    Damage += Enemy->Attack;
                    Damage += Fight.EnemyDefenseBonus;

                    Damage = ApplyDefense (
                            Damage,
                            Defense
                            );

                    if ( Port_Cheat ( CHEAT_HP ) ) { Damage = 0; }	// port

                    if ( Damage == 0 ) {

                        g_SFXProc ( SFX_EMISS );

                        sprintf (
                                g_TextArea,
                                TF ( "\1\1The %s missed!", Enemy->Name, NULL ),
                                T ( Enemy->Name )
                                );

                        GE2D_Say ( g_TextArea, FALSE );

                        g_EnemyShakeX = 0;
                        g_EnemyShakeY = 0;
                        g_BGShakeX = 0;
                        g_BGShakeY = 0;
                        Animation.Type = 2;
                        Animation.Frame = 0;

                        break;

                    } else {

                        g_SFXProc ( SFX_EHIT );
                    }

                }

                if ( (Animation.Frame & 1) == 0 ) {

                    g_EnemyShakeX = (GE2D_GetRandom () & 3);
                    g_EnemyShakeY = (GE2D_GetRandom () & 3);
                    g_EnemyShakeX -= 2;
                    g_EnemyShakeY -= 2;
                    if ( Port_ReduceShake () ) { g_EnemyShakeX = g_EnemyShakeY = 0; }	// port

                    g_BGShakeX = g_EnemyShakeX;
                    g_BGShakeY = g_EnemyShakeY;

                }

                if ( Animation.Frame == 15 ) {

                    g_EnemyShakeX = 0;
                    g_EnemyShakeY = 0;
                    g_BGShakeX = 0;
                    g_BGShakeY = 0;

                    sprintf (
                            g_TextArea,
                            TF ( "\1\1The %s has hit you for %d %s of damage.", Enemy->Name, NULL ),
                            T ( Enemy->Name ),
                            Damage,
                            Damage == 1 ? T ( "point" ) : T ( "points" )
                            );

                    GE2D_Say ( g_TextArea, FALSE );

                    if ( Damage >= g_Hero.HitPoints ) {

                        Port_SetGray ( TRUE );	// port
                        g_Hero.HitPoints = 0;

                        JukeBox_ZeroVolume ();
                        JukeBox_SetNextSong (
                                9,
                                0
                                );

                        sprintf (
                                g_TextArea,
                                T ( "\1You have been defeated.\2\1\1The adventure is over." )
                                );

                        GE2D_Say ( g_TextArea, TRUE );

                        return TRUE;
                    }

                    g_Hero.HitPoints -= Damage;

                    Animation.Type = 2;
                    Animation.Frame = 0;
                }

                break;

            case 5:

                Animation.Type = 2;
                Animation.Frame = 0;

                break;

        }

        Animation.Frame++;

        return FALSE;

}
