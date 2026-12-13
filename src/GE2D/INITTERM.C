// Initialization and termination routines for GE2D module

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GE2D_Initialize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL GE2D_Initialize ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function initializes the GE2D module.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static  uint8   initialized = FALSE;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл Check if already initialized ллл

        if ( initialized == TRUE ) { return; }
        initialized = TRUE;


        // ллл Initialize required modules ллл

        JukeBox_Initialize ();
        GFXUTILS_Initialize ();
        CLE_Initialize ();
        LOWOS_Initialize ();
        MemServe_Initialize ();
        DATASERV_Initialize ();

        // ллл Do additional initialization ллл

        g_MemList = MemServe_CreateList ();

        ZeroData ( g_Map );
        ZeroData ( g_Hero );
        ZeroData ( g_NPCList );
        ZeroData ( g_SayBox );

        // ллл Add termination routine to exit list ллл

        atexit ( Terminate );



}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// Terminate
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static void Terminate ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function terminates the GE2D module.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( MemServe_DestroyList ( g_MemList ) == FALSE ) {

            BreakReportIf ( TRUE, "Memory not freed in GE2D", 0 );

            MemServe_Flush ( g_MemList );
            MemServe_DestroyList ( g_MemList );
        }

}
