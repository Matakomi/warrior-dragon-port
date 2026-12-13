// Code for the fourth town

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town4MapFunction
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town4MapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function provides action for the Town 4 map

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        HERO * Hero;

        // АБВллллллллллллл CODE лллллллллллллВБА

        switch ( MapMessage ) {

            case MAP_INIT:

                DATASERV_ChangeData (
                        DATATYPE_MAP,
                        1,
                        DATAID_TOWN4MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_TILESET,
                        1,
                        DATAID_TOWNGFX
                        );

                GE2D_ConvertMapData (
                        DATASERV_GetPointer (
                                DATATYPE_MAP,
                                DATAID_TOWN4MAP
                                ),
                        DATASERV_GetPointer (
                                DATATYPE_TILESET,
                                DATAID_TOWNGFX
                                )
                        );

                GE2D_AddNPC ( Town4NPC1 );

                Hero = GE2D_GetHero ();
                Hero->Body.Direction = FACING_RIGHT;
                Hero->Body.XPos = 12;
                Hero->Body.YPos = 18;

                g_DufusBoundary.Left = 12;
                g_DufusBoundary.Right = 57;
                g_DufusBoundary.Top = 9;
                g_DufusBoundary.Bottom = 28;

                JukeBox_SetNextSong (
                        2,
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
                        2,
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
                        DATAID_TOWN4MAP
                        );

                DATASERV_ChangeData (
                        DATATYPE_NPCGFX,
                        0
                        );

                break;

            case MAP_MOVE:

                Hero = GE2D_GetHero ();

                if ( (Hero->Body.XPos < 12) || (Hero->Body.YPos < 8) || (Hero->Body.XPos > 57) || (Hero->Body.YPos > 28) ) {

                    Map->MapProc ( Map, MAP_FREE );

                    Hero->Body.XPos = 121;
                    Hero->Body.YPos = 111;
                    Hero->Body.Direction = FACING_DOWN;

                    GE2D_SetMap ( WorldMapFunction );

                }

                break;
        }
}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Town4NPC1
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL Town4NPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the function for the guy standing in middle of the town.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        NPCLookTalkAI (
                npc,
                Index,
                NPCMessage
                );

        switch ( NPCMessage ) {

            case NPC_INIT:

                npc->Body.XPos = 27;
                npc->Body.YPos = 18;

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

                if ( g_GeneralInfo.FirstKidSaved && g_GeneralInfo.SecondKidSaved ) {

                    if ( GE2D_CheckForItem ( 9 ) ) {

                        GE2D_Say ( "'The gold key is for the cave to the south, which travels under the river to the other side.  That is where your quest leads you.'", TRUE );

                    } else {

                        GE2D_Say ( "'Here it is...  Allegard, once the home of many proud dragons, reduced to nothingness by unprovoked enemies.\1I know a lot about you and who you are.  Because of your courageous deeds I believe you will be our saviour...  Which is why I will entrust this to you:  The key to the southern cave which travels under the river.'\2\1\1", FALSE );
                        GiveItem ( 9 );
                        GE2D_Say ( "\2\1\1'Now go.  You haven't got a moment to lose!'", TRUE );
                    }


                } else {

                    GE2D_Say ( "'Here it is...  Allegard, once the home of many proud dragons, reduced to nothingness by unprovoked enemies.\1I know a lot about you and who you are.  The children you are looking for are probably kept captive in the caves of this land.  Find them and return them to their families, and then come talk to me.'", TRUE );
                }

                break;
        }

}

