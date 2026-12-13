// Initialization and termination routines for JukeBox module

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// JukeBox_Initialize
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL JukeBox_Initialize ( void ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This function initializes the JukeBox module.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static  uint8   Initialized = FALSE;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл Check if already initialized ллл

        if ( Initialized == TRUE ) { return; }
        Initialized = TRUE;


        // ллл Initialize required modules ллл

        CLE_Initialize ();
        MemServe_Initialize ();
        LOWOS_Initialize ();
        DATASERV_Initialize ();

        // ллл Do additional initialization ллл

        Report ( "Initializing JukeBox", 0 );

        g_MemList = MemServe_CreateList ();


        DPLAY_BasicInit (
                &dplayc_allocmem,
                &dplayc_report,
                &dplayc_freemem,
                &dplayc_openfile,
                &dplayc_loadfile,
                &dplayc_closefile,
                &dplayc_random
                );

        Playback_Initialize ( 32, 1, 1, 0, 0, 8, 45*8 );

        g_Song.Status = SONG_EMPTY;
        g_Song.Volume = 0;

        g_NextSong.Status = SONG_NOTHING;

        ModIO_NewModule ( 0 );
        Playback_Prepare ( 0 );
        Playback_SetParams ( 0, -1, 0, 3, 0, 0, 256, 128 );
        Playback_Silence ();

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

        // This function terminates the JukeBox module.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        Report ( "Terminating JUKEBOX", 0 );

        // Free current song

        Playback_UnPrepare ();
        if ( g_Song.Status == SONG_EMPTY ) {

            ModIO_FreeModule ( 0 );
        }

        DPLAY_BasicUnInit();

        if ( MemServe_DestroyList ( g_MemList ) == FALSE ) {

            BreakReportIf ( TRUE, "Memory not freed in JUKEBOX", 0 );

            MemServe_Flush ( g_MemList );
            MemServe_DestroyList ( g_MemList );
        }

}

