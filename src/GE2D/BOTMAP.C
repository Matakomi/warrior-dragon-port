// Bottom-level functions for handling maps

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawMap
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawMap (
        void * Instance         // Unused
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function draws the map pointed to by Map to the screen
        // according to the specified offsets.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

	sint32 X, Y;
	sint32 FirstX, LastX, FirstY, LastY;
	sint32 Margin;
	uint32 TileX, TileY;
	uint8 Tile;
	sint32 ScrollX;
	sint32 ScrollY;

        // АБВллллллллллллл CODE лллллллллллллВБА

        ScrollX = -( GetBodyX ( &g_Hero.Body ) - 152 );
        ScrollY = -( GetBodyY ( &g_Hero.Body ) - 92 );

	// port: walk the screen instead of the map, so that a wide view keeps
	// showing the border tiles where the map ends
	Margin = Screen_Margin ();
	FirstX = (-ScrollX - Margin + 4096) / 16 - 256;
	LastX = (-ScrollX + 319 + Margin + 4096) / 16 - 256;
	FirstY = (-ScrollY + 4096) / 16 - 256;
	LastY = (-ScrollY + 199 + 4096) / 16 - 256;

	Scene_Map ( g_Map.Tile, g_Map.XSize, g_Map.YSize, g_Map.Surface, ScrollX, ScrollY );
	Scene_World ( 1 );

	for ( Y = FirstY ; Y <= LastY ; Y++ ) {

	    for ( X = FirstX ; X <= LastX ; X++ ) {

		TileX = X < 0 ? 0 : X >= (sint32)g_Map.XSize ? g_Map.XSize - 1 : X;
		TileY = Y < 0 ? 0 : Y >= (sint32)g_Map.YSize ? g_Map.YSize - 1 : Y;
		Tile = g_Map.Tile[ TileX + (TileY * g_Map.XSize) ];

		LOWOS_BlitRegistered (
			16,
			16,
			(16 * X) + ScrollX,
			(16 * Y) + ScrollY,
			(Tile & 15) * 16,
			(Tile >> 4) * 16,
			g_Map.Surface
			);
	    }
	}

	Scene_World ( 0 );
}


