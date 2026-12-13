// Routines for a layering system

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_ClearDrawItems
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_ClearDrawItems ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This clears the buffer of draw items.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА


        // АБВллллллллллллл CODE лллллллллллллВБА

        ClearDrawItems ();

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_AddDrawItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL GE2D_AddDrawItem (
        DRAWITEMPROC * DrawItemProc,    // Function to call to draw
        void * Instance,                // Instance data to pass to call
        uint8 Layer                     // Layer number, 0 to 7
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This adds an object to the draw list.  Returns the index
        // that identifies the entry.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        return ( AddDrawItem (
                DrawItemProc,
                Instance,
                Layer
                ) );

}





// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_RemoveDrawItem
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_RemoveDrawItem (
        uint8 Index             // Index to delete
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This removes the specified entry from the draw list.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        RemoveDrawItem ( Index );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_DrawFrame
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_DrawFrame ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This goes through the list and draws the items in the right
        // order depending on the layer.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        DrawFrame ();

}
