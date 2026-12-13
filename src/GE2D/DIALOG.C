// Dialog box routines (menus, say, etc...)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_Menu
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// port: while a shop menu is open, say what the pointed thing does
static const int * g_Goods;	// equipment IDs, and minus item IDs
static uint8 g_GoodsAreBag;	// port: the hero's own bag, not a shop
static uint32 g_GoodsCount;
static uint8 g_ShopOpen;	// the vendor has been heard; the panel is up
static uint8 g_MenuExit;	// the pointer is on the box that leaves the menu

// lets the vendor be read before the list covers the words
static uint8 TOPLEVEL ShopWaitProc ( uint8 Quit, void * Instance ) {

        if ( Quit ) { return TRUE; }

        g_SayBox.Flash++;

        return GE2D_GetInputAction () != 0;
}

uint32 TOPLEVEL GE2D_Menu (
        char * Options,     // Formatted string of options
        uint8 Cancellable,  // TRUE if user is allowed to cancel
        uint32 XPos,        // Position of left side of box
        uint32 YPos         // Position of top side of box
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This creates a menu on the screen and allows the user to make
        // some selection.  If the user cancels, the return value is 0.
        // Otherwise it is 1 or higher, indicating which option was selected
        // from the list of options sent.

        // Format of Options:

        //      \0  End of string
        //      \1  Option separator
        //      \2  Tab

        // When tabs are found, the menu is automatically split up into
        // columns, and the tabs indicate to move to the next column.  Max
        // of 4 columns are allowed.


        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        char    Translated[1024];	// port
        uint8   ColumnAmount;
        uint32  ColumnSize[4];

        uint32  Char;
        uint32  Column;
        uint32  Size;

        char *  FirstChar;      // First character in measuring column
        char *  LastChar;       // Last character in measuring column
        char    OriginalChar;   // Character saved at LastChar

        MENU    Menu;           // Menu info to fill out before starting
                                // a new game loop

        uint32  DrawIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_SFXProc ( SFX_SEL );

        I18N_Menu ( Options, Translated, sizeof ( Translated ) );	// port
        Options = Translated;

        // Find out Menu.Selections and ColumnAmount

        Menu.Selections = 0;

        Column = 1;
        ColumnAmount = 0;

        for ( Char = 0 ; Options[Char] ; Char++ ) {

            if ( Options[Char] == 1 ) {

                if ( ColumnAmount < Column ) {

                    ColumnAmount = Column;
                }

                Column = 1;

                Menu.Selections++;
            }

            if ( Options[Char] == 2 ) {

                Column++;
            }
        }

        // Measure width of columns

        Column = 0;

        ZeroData ( ColumnSize );

        for ( FirstChar = Options ; *FirstChar ; FirstChar++ ) {

            // Look for first character

            if ( *FirstChar == 1 ) {

                Column = 0;
            }

            if ( *FirstChar == 2 ) {

                Column++;
            }

            if ( *FirstChar > 2 ) {

                // Ah-ha, here it is!  Now look for second character.

                for ( LastChar = FirstChar + 1 ; *LastChar > 2 ; LastChar++ ) {

                }

                // Found it.  Save original LastChar

                OriginalChar = *LastChar;

                // Get string length

                *LastChar = 0;

                Size = GFXUTILS_GetTextWidth (
                        g_Font,
                        FirstChar
                        );

                if ( ColumnSize[Column] < Size ) {

                    ColumnSize[Column] = Size;
                }

                *LastChar = OriginalChar;

                FirstChar = LastChar - 1;

            }
        }

        // Set BoxXSize and ColumnX

        memset (
                Menu.ColumnX,
                -1,
                sizeof ( Menu.ColumnX )
                );

        Menu.BoxXSize = MENU_LEFTMARGIN + MENU_RIGHTMARGIN;

	for ( Column = 0 ; Column < ColumnAmount ; Column++ ) {

	    Menu.BoxXSize += ColumnSize[ Column ] + MENU_AFTERCOLUMN;
	}

	if ( g_MenuSlim ) {	// port: no spare space on the right

	    Menu.BoxXSize -= MENU_AFTERCOLUMN;
	    g_MenuSlim = FALSE;
	}

	// port: translated options can be wider; keep the box on screen
	if ( XPos + Menu.BoxXSize > 318 ) {

	    XPos = Menu.BoxXSize < 316 ? 318 - Menu.BoxXSize : 2;
	}

	Size = MENU_LEFTMARGIN;

	for ( Column = 0 ; Column < ColumnAmount ; Column++ ) {

	    Menu.ColumnX[ Column ] = Size + XPos;

	    Size += ColumnSize[ Column ] + MENU_AFTERCOLUMN;
	}

	// port: a long list scrolls, clear of the description box
	{
	    uint32 Bottom = g_Goods ? 136 : 198;
	    uint32 Rows = ( Bottom - YPos - MENU_TOPSPACING - MENU_BOTTOMSPACING )
		    / ( MENU_FONTHEIGHT + MENU_AFTEROPTION );

	    Menu.Rows = (uint8) ( Menu.Selections < Rows ? Menu.Selections : Rows );
	    Menu.First = 0;
	}
	Menu.BoxYSize = MENU_TOPSPACING + MENU_BOTTOMSPACING;
        Menu.BoxYSize += Menu.Rows * ( MENU_FONTHEIGHT + MENU_AFTEROPTION );
        Menu.BoxXPos = XPos;
        Menu.BoxYPos = YPos;
        Menu.Options = Options;
        Menu.Choice = 0;
        Menu.Cancellable = Cancellable;
        Menu.Flash = 0;

        LOWOS_ClearKeyboard ();
        LOWOS_ClearJoystick ( 0 );
        g_MenuExit = FALSE;	// port

        if ( g_Goods && !g_GoodsAreBag && g_SayBox.Initialized ) {

            g_SayBox.Waiting = TRUE;
            g_SayBox.Flash = 0;
            LOWOS_ClearKeyboard ();
            LOWOS_ClearJoystick ( 0 );
            EnterGameLoop ( ShopWaitProc, NULL );
            g_SayBox.Waiting = FALSE;
        }

        g_ShopOpen = g_Goods != NULL;

        DrawIndex = AddDrawItem (
                DrawMenuProc,
                &Menu,
                7
                );

        EnterGameLoop (
                MenuLogicProc,
                &Menu
                );

        RemoveDrawItem ( DrawIndex );

        LOWOS_ClearKeyboard ();
        LOWOS_ClearJoystick ( 0 );

        if ( g_RequestedQuit ) { return 0; }

        g_Goods = NULL;	// port
        g_ShopOpen = FALSE;

        return ( Menu.Choice + 1 );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawMenuProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// port: while a shop menu is open, say what the pointed thing does

void TOPLEVEL GE2D_SetMenuGoods ( const int * Goods, uint32 Count ) {

        g_Goods = Goods;
        g_GoodsAreBag = FALSE;
        g_GoodsCount = Count;
}

static uint32 InfoLine ( uint32 DrawY, const char * Text ) {

        // writes with word wrap, returns where the next line goes
        char    Line[ SAYBOX_HCHARS ];
        const char * Word = Text;
        uint32  Length = 0;

        while ( *Word ) {

            uint32 Next = 0;
            uint32 Mark = Length;

            while ( Word[Next] && Word[Next] != ' ' ) { Next++; }
            if ( Length + Next + 2 >= sizeof ( Line ) ) { break; }
            if ( Length ) { Line[Length++] = ' '; }
            memcpy ( Line + Length, Word, Next );
            Length += Next;
            Line[Length] = 0;

            if ( Mark && GFXUTILS_GetTextWidth ( g_Font, Line )
                    > SAYBOX_WIDTH - 2 * SAYBOX_LRMARGIN ) {

                Line[Mark] = 0;
                GFXUTILS_WriteTextToScreen ( g_Font, SAYBOX_XPOS + SAYBOX_LRMARGIN,
                        DrawY, 0, 0, 0, 0, Line, NULL, 0 );
                DrawY += SAYBOX_TEXTHEIGHT;
                Length = 0;
                continue;
            }

            Word += Next;
            while ( *Word == ' ' ) { Word++; }
        }

        if ( Length ) {

            Line[Length] = 0;
            GFXUTILS_WriteTextToScreen ( g_Font, SAYBOX_XPOS + SAYBOX_LRMARGIN,
                    DrawY, 0, 0, 0, 0, Line, NULL, 0 );
            DrawY += SAYBOX_TEXTHEIGHT;
        }

        return DrawY;
}

static void SetMenuBag ( const int * Goods, uint32 Count ) {

        GE2D_SetMenuGoods ( Goods, Count );
        g_GoodsAreBag = TRUE;
}

static void DrawGoodsInfo ( uint32 Choice ) {

        static const char * const Effects[] = {
                "",
                "Restores 20 HP.",
                "Restores 80 HP.",
                "Restores 300 HP.",
                "In battle: 35 damage to the enemy.",
                "In battle: raises your attack until the fight ends.",
                "In battle: 90 damage to the enemy.",
                "In battle: weakens the enemy's attacks until the fight ends.",
                "South of Dragonfield Park...",
                "The cave south of Allegard.",
                "Lights the caves twice as far for 7 minutes.",
                "Lights the caves three times as far for 15 minutes."
                };

        char    Text[ SAYBOX_HCHARS ];
        uint32  DrawY = 141;	// below the tallest shop menu
        uint32  Count;
        uint32  Have = 0;
        int     Goods;

        if ( !g_Goods || Choice >= g_GoodsCount ) { return; }

        Goods = g_Goods[Choice];

        DrawDialogFrame ( SAYBOX_XPOS, 137, SAYBOX_WIDTH, 62 );

        if ( Goods < 0 ) {

            DrawY = InfoLine ( DrawY, T ( g_ItemList[-Goods].Name ) );

            if ( -Goods < (int) ( sizeof ( Effects ) / sizeof ( Effects[0] ) ) ) {

                DrawY = InfoLine ( DrawY, T ( Effects[-Goods] ) );
            }

            for ( Count = 0 ; Count < MAXITEMS ; Count++ ) {

                if ( g_Hero.Items[Count] == -Goods ) { Have++; }
            }

            sprintf ( Text, T ( "You carry: %d" ), Have );
            InfoLine ( DrawY + 4, Text );

        } else {

            uint32 Type = g_EquippedItemList[Goods].Type;
            uint32 Worn = Type == EQUITEM_WEAPON ? g_Hero.Weapon
                    : Type == EQUITEM_ARMOR ? g_Hero.Armor : g_Hero.Shield;
            int Change = (int) g_EquippedItemList[Goods].Enhance
                    - (int) g_EquippedItemList[Worn].Enhance;

            DrawY = InfoLine ( DrawY, T ( g_EquippedItemList[Goods].Name ) );

            sprintf ( Text, T ( Type == EQUITEM_WEAPON ? "Attack +%d" : "Defense +%d" ),
                    g_EquippedItemList[Goods].Enhance );
            DrawY = InfoLine ( DrawY, Text );

            DrawY = InfoLine ( DrawY + 4, T ( "Equipped now:" ) );
            sprintf ( Text, "%s +%d", T ( g_EquippedItemList[Worn].Name ),
                    g_EquippedItemList[Worn].Enhance );
            DrawY = InfoLine ( DrawY, Text );

            if ( Change > 0 ) {

                sprintf ( Text, T ( "Gain: +%d" ), Change );
                InfoLine ( DrawY, Text );

            } else {

                InfoLine ( DrawY, T ( Change ? "Weaker than yours." : "Same as yours." ) );
            }
        }
}

void Port_MoreArrow ( int x, int y, int up );

void TOPLEVEL DrawMenuProc (
        MENU * Menu             // Instance of menu to draw
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the draw function for menus.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        char *  NextText;
        char *  EndOfText;
        char    OriginalChar;
        uint32  Column;
        uint32  DrawY;
        uint32  Row;		// port

        // АБВллллллллллллл CODE лллллллллллллВБА

        DrawDialogFrame (
                Menu->BoxXPos,
                Menu->BoxYPos,
                Menu->BoxXSize,
                Menu->BoxYSize
                );

        // port: keep the pointed row in sight
        if ( Menu->Choice < Menu->Selections ) {
            if ( Menu->Choice < Menu->First ) { Menu->First = Menu->Choice; }
            if ( Menu->Choice >= Menu->First + Menu->Rows ) {
                Menu->First = Menu->Choice - Menu->Rows + 1;
            }
        }
        if ( Menu->First > 0 ) {
            Port_MoreArrow ( Menu->BoxXPos + Menu->BoxXSize / 2, Menu->BoxYPos + 2, TRUE );
        }
        if ( Menu->First + Menu->Rows < Menu->Selections ) {
            Port_MoreArrow ( Menu->BoxXPos + Menu->BoxXSize / 2,
                    Menu->BoxYPos + Menu->BoxYSize - 5, FALSE );
        }
        Row = 0;

        NextText = Menu->Options;
        DrawY = MENU_TOPSPACING + Menu->BoxYPos;
        Column = 0;

        while ( *NextText ) {

            if ( *NextText == 1 ) {

                // End of option.  Skip to next line

                Column = 0;
                if ( Row >= Menu->First ) { DrawY += MENU_AFTEROPTION + MENU_FONTHEIGHT; }
                Row++;
                NextText++;
            }

            if ( *NextText == 2 ) {

                Column++;
                NextText++;
            }

            if ( *NextText > 2 ) {

                EndOfText = NextText;

                while ( *EndOfText > 2 ) {

                    EndOfText++;
                }

                OriginalChar = *EndOfText;
                *EndOfText = 0;

                if ( Row >= Menu->First && Row < Menu->First + Menu->Rows )	// port
                GFXUTILS_WriteTextToScreen (
                        g_Font,
                        Menu->ColumnX[ Column ],
                        DrawY,
                        0, 0, 0, 0,
                        NextText,
                        NULL,
                        0
                        );

                *EndOfText = OriginalChar;

                NextText = EndOfText;

            }
        }

        DrawY = MENU_TOPSPACING + Menu->BoxYPos + ( MENU_FONTHEIGHT / 2 );
        DrawY += ( Menu->Choice - Menu->First ) * ( MENU_AFTEROPTION + MENU_FONTHEIGHT );
        DrawY -= 8;

        if ( (Menu->Flash & 16) == 0 && !g_MenuExit ) {

            LOWOS_BlitRegistered (
                    16, 16,
                    Menu->BoxXPos + MENU_SELECTX, DrawY,
                    40, 0,
                    g_DialogBox
                    );
        }

        // port: the box that leaves the menu
        if ( Menu->Cancellable ) {

            sint32 X = (sint32) Menu->BoxXPos - 70;	// to the left
            sint32 Y = Menu->BoxYPos + Menu->BoxYSize - 24;

            if ( X < 0 ) {

                X = Menu->BoxXPos + Menu->BoxXSize + 2;	// to the right

                if ( X + 68 > 320 ) {	// a wide menu: under it, or over it

                    X = Menu->BoxXPos;
                    Y = Menu->BoxYPos + Menu->BoxYSize;
                    if ( Y + 24 > 200 ) { Y = (sint32) Menu->BoxYPos - 24; }
                }
            }

            DrawDialogFrame ( X, Y, 68, 24 );
            GFXUTILS_WriteTextToScreen ( g_Font, X + 14, Y + 8, 0, 0, 0, 0,
                    T ( g_Goods && !g_GoodsAreBag ? "Leave" : "Back" ), NULL, 0 );

            if ( g_MenuExit && (Menu->Flash & 16) == 0 ) {

                LOWOS_BlitRegistered ( 16, 16, X, Y + 4, 40, 0, g_DialogBox );
            }
        }

        DrawGoodsInfo ( g_MenuExit ? g_GoodsCount : Menu->Choice );	// port

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// MenuLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL MenuLogicProc (
        uint8   Quit,      // TRUE if must quit
        MENU *  Menu       // Instance of menu to process
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic function for menus.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 Key;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            return TRUE;
        }

        Menu->Flash++;

        Key = GE2D_GetInputAction ();

        // port: left or right points at "leave", so one hand is enough
        if ( Menu->Cancellable && ( Key == PRESSED_LEFT || Key == PRESSED_RIGHT ) ) {

            g_MenuExit = !g_MenuExit;
            Menu->Flash = 0;
            return FALSE;
        }

        if ( g_MenuExit ) {

            if ( Key == PRESSED_UP || Key == PRESSED_DOWN ) {

                g_MenuExit = FALSE;
                Menu->Flash = 0;
                return FALSE;
            }

            if ( Key == PRESSED_START ) { Key = PRESSED_CANCEL; }
        }

        if ( Key == PRESSED_START ) {

            g_SFXProc ( SFX_SEL );

            return TRUE;
        }

        if ( Key == PRESSED_UP ) {

            if ( Menu->Choice > 0 ) {

                Menu->Choice -= 1;
                Menu->Flash = 0;
            }
        }

        if ( Key == PRESSED_DOWN ) {

            if ( Menu->Choice < (Menu->Selections - 1) ) {

                Menu->Choice += 1;
                Menu->Flash = 0;
            }
        }

        if ( Key == PRESSED_CANCEL && Menu->Cancellable ) {

            g_SFXProc ( SFX_SEL );

            Menu->Choice = -1;
            return TRUE;

        }

        return FALSE;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_Say
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_Say (
        char * String,      // String to say into main dialog box
        uint8 Wait          // True if should force a wait after saying
        ) {

	static char Local[4096];	// port

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This adds text to the dialog box at a controlled rate.  The
        // string is automatically word-wrapped when added to the text
        // box, but a few special control codes exist with special meanings:

        //      0 - End of string
        //      1 - Force line break
        //      2 - Write a "more" arrow and wait for user input

        // This function does not return until all of the text is said.
        // If the box did not exist, it creates it before saying the text
        // to it.  A newly created box will always be empty.


        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        // If dialog box isn't created, create it.

        if ( g_SayBox.Initialized == FALSE ) {

            g_SayBox.Initialized = TRUE;
            g_SayBox.DrawIndex = AddDrawItem (
                    DrawSayProc,
                    NULL,
                    7
                    );
            ZeroData ( g_SayBox.TextBuffer );
            g_SayBox.Line = 0;
            g_SayScroll = 0;	// port
        }

        g_SayBox.Waiting = FALSE;
        g_SayBox.LastSound = FALSE;
        // port: translate into a buffer of our own (the text gets patched in place)
        strncpy ( Local, T ( String ), sizeof ( Local ) - 1 );
        Local[ sizeof ( Local ) - 1 ] = 0;
        g_SayBox.AddingText = Local;
        g_SayBox.LinesSince = 0;
        g_SayBox.Wait = Wait;

        EnterGameLoop (
                SayLogicProc,
                NULL
                );

        g_SayBox.AddingText = NULL;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawSayProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawSayProc (
        void * Instance         // Ignored
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the draw function for the Say box.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  DrawY;
        uint32  Line;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( g_ShopOpen ) { return; }	// port: the shop panel takes its place

        DrawDialogFrame (
                SAYBOX_XPOS,
                SAYBOX_YPOS,
                SAYBOX_WIDTH,
                SAYBOX_HEIGHT
                );

        DrawY = SAYBOX_YPOS + SAYBOX_TBMARGIN;

        // port: the text scrolls up smoothly, cut off at the frame
        Port_SetClip ( SAYBOX_YPOS + 3, SAYBOX_YPOS + SAYBOX_HEIGHT - 3 );

        if ( g_SayScroll ) {

            GFXUTILS_WriteTextToScreen (
                    g_Font,
                    SAYBOX_XPOS + SAYBOX_LRMARGIN,
                    DrawY + g_SayScroll - SAYBOX_TEXTHEIGHT,
                    0, 0, 0, 0,
                    g_SayGone,
                    NULL,
                    0
                    );
        }

        DrawY += g_SayScroll;

        for ( Line = 0 ; Line < SAYBOX_VCHARS ; Line++ ) {

            GFXUTILS_WriteTextToScreen (
                    g_Font,
                    SAYBOX_XPOS + SAYBOX_LRMARGIN,
                    DrawY,
                    0, 0, 0, 0,
                    &g_SayBox.TextBuffer[ Line ][ 0 ],
                    NULL,
                    0
                    );

            DrawY += SAYBOX_TEXTHEIGHT;

        }

        Port_SetClip ( 0, 200 );	// port

        if ( g_SayBox.Waiting && ( ~g_SayBox.Flash & 16 ) ) {

            LOWOS_BlitRegistered (
                    16, 16,
                    152, SAYBOX_YPOS + SAYBOX_TBMARGIN + ( (g_SayBox.Line + 1) * SAYBOX_TEXTHEIGHT ),
                    40, 16,
                    g_DialogBox
                    );
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// SayLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static uint8 g_SayKey;		// port: the key SayStep is to see
static uint8 g_SayQuiet;	// port: no click per letter when skipping
static uint32 g_SayTick;	// port: frames since the last letter

static uint8 SayStep (
        uint8   Quit,      // TRUE if must quit
        void *  Instance   // Not used
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure for the Say box.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 Key;

        char *  LastChar;       // Second char for measurement
        char    OriginalChar;

        sint32  WordWidth;      // Horizontal width of adding word
        sint32  LineWidth;      // Width of existing line
        uint32  NewX;           // X position to add to in line


        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            return TRUE;
        }

        Key = g_SayKey;	// port


        g_SayBox.Flash++;

        if ( *g_SayBox.AddingText == 0 ) {

            if ( g_SayBox.LastSound == FALSE ) {

                g_SFXProc ( SFX_LASTLETTER );
                g_SayBox.LastSound = TRUE;
            }

            if ( g_SayBox.Wait ) {

                if ( Key == PRESSED_START ) {

                    return TRUE;

                } else {

                    return FALSE;
                }

            } else {

                return TRUE;
            }
        }

        if ( *g_SayBox.AddingText == 2 || g_SayBox.LinesSince == SAYBOX_VCHARS ) {

            if ( Key == PRESSED_START ) {


                g_SayBox.Waiting = FALSE;

                if ( *g_SayBox.AddingText == 2 ) {

                    g_SayBox.AddingText++;

                } else {

                    SayLineBreak ();
                }

                g_SayBox.LinesSince = 0;

                return FALSE;

            } else {

                if ( g_SayBox.Waiting == FALSE ) {

                    g_SFXProc ( SFX_LASTLETTER );

                    g_SayBox.Waiting = TRUE;
                    g_SayBox.Flash = 0;
                }

                return FALSE;

            }
        }

        if ( *g_SayBox.AddingText == 1 ) {

            g_SayBox.LinesSince++;

            if ( g_SayBox.LinesSince == SAYBOX_VCHARS ) {

                return FALSE;
            }

            // Force line break

            SayLineBreak ();

            g_SayBox.AddingText++;

            return FALSE;
        }

        if ( *g_SayBox.AddingText == 32 ) {

            NewX = strlen ( &g_SayBox.TextBuffer[ g_SayBox.Line ][ 0 ] );

            g_SayBox.TextBuffer[ g_SayBox.Line ][ NewX ] = *g_SayBox.AddingText;
            g_SayBox.AddingText++;
        }



        // Get WordWidth

        for ( LastChar = g_SayBox.AddingText ; *LastChar > 32 ; LastChar++ ) {

        }

        OriginalChar = *LastChar;
        *LastChar = 0;

        WordWidth = GFXUTILS_GetTextWidth (
                g_Font,
                g_SayBox.AddingText
                );

        *LastChar = OriginalChar;


        // Get LideWidth

        LineWidth = GFXUTILS_GetTextWidth (
                g_Font,
                &g_SayBox.TextBuffer[ g_SayBox.Line ][ 0 ]
                );


        if ( ( (SAYBOX_WIDTH - (SAYBOX_LRMARGIN * 2)) - LineWidth ) < WordWidth ) {

            // Must word-wrap.

            g_SayBox.LinesSince++;

            if ( g_SayBox.LinesSince == SAYBOX_VCHARS ) {

                return FALSE;
            }

            SayLineBreak ();

        }

        NewX = strlen ( &g_SayBox.TextBuffer[ g_SayBox.Line ][ 0 ] );

        g_SayBox.TextBuffer[ g_SayBox.Line ][ NewX ] = *g_SayBox.AddingText;
        g_SayBox.AddingText++;
        // port: finish a multi-byte UTF-8 character in the same step
        while ( ( *g_SayBox.AddingText & 0xC0 ) == 0x80 ) {
            g_SayBox.TextBuffer[ g_SayBox.Line ][ ++NewX ] = *g_SayBox.AddingText;
            g_SayBox.AddingText++;
        }

        if ( !g_SayQuiet ) { g_SFXProc ( SFX_LETTER ); }

        return FALSE;

}

// port: text speed, and any key shows the whole page at once
static uint8 SayTyping ( void ) {

        return *g_SayBox.AddingText != 0 && *g_SayBox.AddingText != 2
                && g_SayBox.LinesSince != SAYBOX_VCHARS;
}

uint8 TOPLEVEL SayLogicProc (
        uint8   Quit,      // TRUE if must quit
        void *  Instance   // Not used
        ) {

        uint8   Key;
        uint8   Typing;
        int     Speed;

        if ( Quit ) {

            return TRUE;
        }

        Key = GE2D_GetInputAction ();
        Speed = Port_TextSpeed ();
        Typing = SayTyping ();

        if ( g_SayScroll ) {

            g_SayScroll--;

            if ( !( Typing && Key ) ) { return FALSE; }
        }

        if ( Typing && ( Key || Speed == 3 ) ) {

            g_SayKey = 0;
            g_SayQuiet = TRUE;

            while ( SayTyping () ) {

                SayStep ( FALSE, NULL );
            }

            g_SayQuiet = FALSE;
            g_SayScroll = 0;
            g_SFXProc ( SFX_LETTER );

            return FALSE;
        }

        if ( Typing && ++g_SayTick < (uint32) ( 3 - Speed ) ) {

            return FALSE;
        }

        g_SayTick = 0;
        g_SayKey = Key;

        return SayStep ( FALSE, NULL );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_CloseDialogBox
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_CloseDialogBox ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // If the main dialog box is open, this closes it.  This is
        // automatically called before each logical frame of the normal
        // map game loop.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( g_SayBox.Initialized ) {

            g_SayBox.Initialized = FALSE;

            RemoveDrawItem ( g_SayBox.DrawIndex );
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_ShowStatusPopup
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ShowStatusPopup ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This shows the status popup which appears at the top left of
        // the screen and shows LVL, HP, GOLD, XP.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( g_StatusPopup.Initialized == FALSE ) {

            g_StatusPopup.Initialized = TRUE;

            g_StatusPopup.DrawIndex = AddDrawItem (
                    DrawStatusPopup,
                    NULL,
                    6
                    );

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_HideStatusPopup
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_HideStatusPopup ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This hides the pop up in the top left corner if it is not already
        // hidden.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( g_StatusPopup.Initialized ) {

            g_StatusPopup.Initialized = FALSE;

            RemoveDrawItem ( g_StatusPopup.DrawIndex );
        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawStatusPopup
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawStatusPopup (
        void * Instance             // Ignored
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the draw procedure for the status popup.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static char NumberString[11];

        // port: the box ends where the battle picture starts (x 80); gold goes
        // on a line of its own when it does not fit beside its name
        int GoldLong, XPRow;

        // АБВллллллллллллл CODE лллллллллллллВБА

        sprintf ( NumberString, "%ld", (uint32) g_Hero.Gold );
        GoldLong = strlen ( T ( "Gold" ) ) + strlen ( NumberString ) > 8;
        XPRow = GoldLong ? 48 : 60;

        DrawDialogFrame (
                0, 16,
                80, GoldLong ? 76 : 60
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                6, 24,
                0, 0, 0, 0,
                T ( "Lvl" ),
                NULL,
                0
                );


        GFXUTILS_WriteTextToScreen (
                g_Font,
                6, 36,
                0, 0, 0, 0,
                T ( "HP" ),
                NULL,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                6, GoldLong ? 60 : 48,
                0, 0, 0, 0,
                T ( "Gold" ),
                NULL,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                6, XPRow,
                0, 0, 0, 0,
                T ( "XP" ),
                NULL,
                0
                );

        sprintf (
                NumberString,
                "%ld",
                (uint32) GE2D_GetLevel ( g_Hero.Experience ) + 1
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                73, 24,
                0, 0, 0, 0,
                NumberString,
                GFXFF_RIGHT,
                0
                );

        sprintf (
                NumberString,
                "%ld",
                (uint32) g_Hero.HitPoints
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                73, 36,
                0, 0, 0, 0,
                NumberString,
                GFXFF_RIGHT,
                0
                );

        if ( g_Hero.HitPoints >= g_LevelList[ GE2D_GetLevel ( g_Hero.Experience ) ].MaxHitPoints ) {

            Port_Recolor ( 28, 34, 48, 12, 90, 255, 90 );	// port: full health

            if ( Port_ColorAid () ) {	// a mark too, not only the colour

                Port_Mark ( 31, 37 );
            }
        }

        sprintf (
                NumberString,
                "%ld",
                (uint32) g_Hero.Gold
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                73, GoldLong ? 72 : 48,
                0, 0, 0, 0,
                NumberString,
                GFXFF_RIGHT,
                0
                );


        sprintf (
                NumberString,
                "%ld",
                (uint32) g_Hero.Experience
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                73, XPRow,
                0, 0, 0, 0,
                NumberString,
                GFXFF_RIGHT,
                0
                );


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_ShowFullStatus
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ShowFullStatus () {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This shows the user the full status screen until they push enter.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  DrawIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА

        DrawIndex = AddDrawItem (
                DrawFullStatus,
                NULL,
                7
                );

        EnterGameLoop (
                FullStatusLogicProc,
                NULL
                );

        RemoveDrawItem ( DrawIndex );


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawFullStatus
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawFullStatus (
        void * Instance         // Unused
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the drawing procedure for the full status

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  Level;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Level = GE2D_GetLevel ( g_Hero.Experience );

        DrawDialogFrame (
                40, 50,
                264, 80
                );

        // MAX HP

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 56,
                0, 0, 0, 0,
                T ( "Maximum HP:" ),
                NULL,
                0
                );

        sprintf (
                g_TextArea,
                "%d",
                g_LevelList[Level].MaxHitPoints
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 56,
                0, 0, 0, 0,
                g_TextArea,
                GFXFF_RIGHT,
                0
                );

        // ATTACK

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 66,
                0, 0, 0, 0,
                T ( "Attack:" ),
                NULL,
                0
                );

        sprintf (
                g_TextArea,
                "%d",
                g_LevelList[Level].Attack + g_EquippedItemList[g_Hero.Weapon].Enhance
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 66,
                0, 0, 0, 0,
                g_TextArea,
                GFXFF_RIGHT,
                0
                );

        // DEFENSE

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 76,
                0, 0, 0, 0,
                T ( "Defense:" ),
                NULL,
                0
                );

        sprintf (
                g_TextArea,
                "%d",
                g_LevelList[Level].Defense + g_EquippedItemList[g_Hero.Armor].Enhance + g_EquippedItemList[g_Hero.Shield].Enhance
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 76,
                0, 0, 0, 0,
                g_TextArea,
                GFXFF_RIGHT,
                0
                );

        // XP FOR NEXT

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 116,
                0, 0, 0, 0,
                T ( "XP needed:" ),
                NULL,
                0
                );

        sprintf (
                g_TextArea,
                "%d",
                g_LevelList[Level+1].Experience - g_Hero.Experience
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 116,
                0, 0, 0, 0,
                g_LevelList[Level+1].MaxHitPoints ? g_TextArea : "MAX",
                GFXFF_RIGHT,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 86,
                0, 0, 0, 0,
                T ( "Weapon:" ),
                NULL,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 86,
                0, 0, 0, 0,
                T ( g_EquippedItemList[g_Hero.Weapon].Name ),
                GFXFF_RIGHT,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 96,
                0, 0, 0, 0,
                T ( "Armor:" ),
                NULL,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 96,
                0, 0, 0, 0,
                T ( g_EquippedItemList[g_Hero.Armor].Name ),
                GFXFF_RIGHT,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                46, 106,
                0, 0, 0, 0,
                T ( "Shield:" ),
                NULL,
                0
                );

        GFXUTILS_WriteTextToScreen (
                g_Font,
                296, 106,
                0, 0, 0, 0,
                T ( g_EquippedItemList[g_Hero.Shield].Name ),
                GFXFF_RIGHT,
                0
                );


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FullStatusLogicProc
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL FullStatusLogicProc (
        uint8 Quit,                 // TRUE if told to clean up
        void * Instance             // Unused
        ) {

        uint8 Key;	// port

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This is the logic procedure for the full status

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Quit ) {

            return TRUE;
        }

        Key = GE2D_GetInputAction ();	// port: the key that opened it may still be down

        if ( Key == PRESSED_START || Key == PRESSED_CANCEL ) {

            return TRUE;
        }

        return FALSE;

}




