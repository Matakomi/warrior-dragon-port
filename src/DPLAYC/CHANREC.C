// All data that has to do with the channel records


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ChanRecAdjust
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 ChanRecAdjust () {

        // This will readjust the data size of all channel records according
        // to its expected size.

        // Returns TRUE if failed, FALSE if succeeded.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        // ллл Resize or create TrackRec ллл

        if ( TrackRecFlag == FALSE ) {

            if ( EDSH_CreateDMX (&TrackRec, MemoryList, FALSE) ) {
                return TRUE;
            }
            TrackRecFlag = TRUE;

        } else {

            if ( EDSH_ResizeDMX (&TrackRec, MemoryList, FALSE) ) {
                return TRUE;
            }

        }


        // ллл Resize or create MChanRec ллл

        if ( MChanRecFlag == FALSE ) {

            if ( EDSH_CreateDMX (&MChanRec, MemoryList, FALSE) ) {
                return TRUE;
            }
            MChanRecFlag = TRUE;

        } else {

            if ( EDSH_ResizeDMX (&MChanRec, MemoryList, FALSE) ) {
                return TRUE;
            }

        }


        // ллл Resize or create GComRec ллл

        if ( GComRecFlag == FALSE ) {

            if ( EDSH_CreateDMX (&GComRec, MemoryList, FALSE) ) {
                return TRUE;
            }
            GComRecFlag = TRUE;

        } else {

            if ( EDSH_ResizeDMX (&GComRec, MemoryList, FALSE) ) {
                return TRUE;
            }

        }
        return FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ChanRecUnInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ChanRecUnInit () {

        // This routine destroys all channel record DMX's.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        EDSH_DestroyDMX ( &TrackRec, MemoryList );
        EDSH_DestroyDMX ( &MChanRec, MemoryList );
        EDSH_DestroyDMX ( &GComRec, MemoryList );

        TrackRecFlag = FALSE;
        MChanRecFlag = FALSE;
        GComRecFlag = FALSE;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ChanRecClear
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ChanRecClear () {

        // This zeros out the contents of the channel records.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        EDSH_ClearDMX ( &TrackRec );
        EDSH_ClearDMX ( &MChanRec );
        EDSH_ClearDMX ( &GComRec );

}
