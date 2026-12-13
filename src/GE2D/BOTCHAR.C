// Bottom level character related functions

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetBodyX
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 GetBodyX (
        BODY * Body
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This returns the map position in pixels for the body on the X axis.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Body->Direction == FACING_UP ) {

            return ( Body->XPos * 16 );
        }

        if ( Body->Direction == FACING_DOWN ) {

            return ( Body->XPos * 16 );
        }

        if ( Body->Direction == FACING_LEFT ) {

            return ( (Body->XPos * 16) + Body->PixelOffset );
        }

        return ( (Body->XPos * 16) - Body->PixelOffset );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GetBodyY
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint32 GetBodyY (
        BODY * Body
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This returns the map position in pixels for the body on the Y axis.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( Body->Direction == FACING_UP ) {

            return ( (Body->YPos * 16) + Body->PixelOffset  );
        }

        if ( Body->Direction == FACING_DOWN ) {

            return ( (Body->YPos * 16) - Body->PixelOffset  );
        }

        if ( Body->Direction == FACING_LEFT ) {

            return ( Body->YPos * 16 );
        }

        return ( Body->YPos * 16 );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawBody
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DrawBody (
        BODY * Body              // Body to draw
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This draws the body pointed to by Body on the screen.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  HeroX;
        uint32  HeroY;

        uint32  WalkFrame;

        // АБВллллллллллллл CODE лллллллллллллВБА

        HeroX = GetBodyX ( &g_Hero.Body );
        HeroY = GetBodyY ( &g_Hero.Body );

        WalkFrame = 0;

        if ( Body->Direction == FACING_UP || Body->Direction == FACING_DOWN ) {

            if ( Body->PixelOffset > 7 ) {

                if ( Body->YPos & 1 ) {

                    WalkFrame = 16;
                } else {

                    WalkFrame = 32;
                }
            }

        } else {

            if ( Body->PixelOffset > 7 ) {

                if ( Body->XPos & 1 ) {

                    WalkFrame = 16;
                } else {

                    WalkFrame = 32;
                }
            }
        }


        // port: the fallen hero is gone from the map
        if ( Body == &g_Hero.Body && g_Hero.HitPoints == 0 ) { return; }

        Scene_Sprite ( Body->Surface, WalkFrame, 16 * Body->Direction,
                       GetBodyX ( Body ), GetBodyY ( Body ) );
        Scene_World ( 1 );

        LOWOS_BlitRegistered (
                16,
                16,
                GetBodyX ( Body ) - ( HeroX - 152 ),
                GetBodyY ( Body ) - ( HeroY - 92 ),
                WalkFrame,
                16 * Body->Direction,
                Body->Surface
                );

        Scene_World ( 0 );

}
