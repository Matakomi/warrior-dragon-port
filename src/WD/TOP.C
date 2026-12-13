// Top level Warrior Dragon functions

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// StartApplication
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL StartApplication ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function is called by LOWOS when the application starts.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 * LoadedPalette;

        uint32  Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        WD_Initialize ();

        DATASERV_LoadData (
                DATATYPE_AUX,
                1,
                DATAID_PALETTE
                );

        LoadedPalette = DATASERV_GetPointer (
                DATATYPE_AUX,
                DATAID_PALETTE
                );

        for ( Count = 0 ; Count < 256 ; Count++ ) {

            g_Palette[Count].red = LoadedPalette[0];
            g_Palette[Count].green = LoadedPalette[1];
            g_Palette[Count].blue = LoadedPalette[2];

            LoadedPalette += 3;

        }

        DATASERV_FreeData (
                DATATYPE_AUX,
                1,
                DATAID_PALETTE
                );


        GE2D_StartGame (
                g_Font,
                g_DialogBox,
                &g_LevelList,
                &g_ItemList,
                &g_EquippedItemList,
                TitleProc,
                GetProcID,
                GetProcPtr,
                NewGame,
                PlaySoundEffect,
                &g_GeneralInfo,
                sizeof ( g_GeneralInfo ),
                g_Palette
                );

        DATASERV_FreeData (
                DATATYPE_AUX,
                1,
                DATAID_PALETTE
                );

        Terminate ();


}


