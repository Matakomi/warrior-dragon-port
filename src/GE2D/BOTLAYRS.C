// Routines for a layering system

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ClearDrawItems
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ClearDrawItems ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This clears the buffer of draw items.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        memset (
                g_DrawItems,
                0,
                sizeof ( g_DrawItems )
                );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// AddDrawItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 AddDrawItem (
        DRAWITEMPROC * DrawItemProc,    // Function to call to draw
        void * Instance,                // Instance data to pass to call
        uint8 Layer                     // Layer number, 0 to 7
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This adds an object to the draw list.  Returns the index
        // that identifies the entry.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32  Count;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( Count = 0 ; Count < MAXDRAWITEMS ; Count++ ) {

            if ( g_DrawItems[Count].DrawItemProc == NULL ) {

                g_DrawItems[Count].Layer = Layer;
                g_DrawItems[Count].Instance = Instance;
                g_DrawItems[Count].DrawItemProc = DrawItemProc;

                return Count;
            }
        }

        BreakIf ( Count == MAXDRAWITEMS );

        return Count;

}





// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// RemoveDrawItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void RemoveDrawItem (
        uint8 Index             // Index to delete
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This removes the specified entry from the draw list.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        g_DrawItems[Index].DrawItemProc = NULL;


}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DrawFrame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void DrawFrame ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This goes through the list and draws the items in the right
        // order depending on the layer.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 Layer;
        uint32 Count;

        // АБВллллллллллллл CODE лллллллллллллВБА


        for ( Layer = 0 ; Layer < 8 ; Layer++ ) {

            for ( Count = 0 ; Count < MAXDRAWITEMS ; Count++ ) {

                if ( g_DrawItems[Count].Layer == Layer ) {

                    if ( g_DrawItems[Count].DrawItemProc != NULL ) {

                        g_DrawItems[Count].DrawItemProc (
                                g_DrawItems[Count].Instance
                                );
                    }
                }
            }
        }

}
