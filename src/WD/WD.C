// Main file for the WD (Warrior Dragon) module


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LIBRARIES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"
#include "..\memserve\extern.h"
#include "..\ge2d\extern.h"
#include "..\lowos\extern.h"
#include "..\dataserv\extern.h"
#include "..\gfxutils\extern.h"
#include "..\jukebox\extern.h"
#include "../../platform/i18n.h"
#include "../../platform/screen.h"
#include "../../platform/mods.h"
#include "..\dplayc\extern.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED HEADER FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "hiitems.h"

#include "hidecode.h"
#include "wd.h"
#include "port.h"
GFXUTILS_FONTHANDLE TOPLEVEL GameFont_Create ( void * Source );  // port
#include "maps\maps.h"
#include "low.h"
#include "hicallbk.h"
#include "hititle.h"
#include "hisfx.h"
#include "hiend.h"
#include "top.h"
#include "initterm.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED C FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\ge2d\herofile.h"
#include "maps\maps.c"
#include "low.c"
#include "hiitems.c"
#include "hicallbk.c"
#include "hititle.c"
#include "hidecode.c"
#include "hisfx.c"
#include "hiend.c"
#include "top.c"
#include "initterm.c"


/* port: how far the story had got when a log was written, NULL if the log
   does not exist: the two children, then Allegard, then the Dragon Slayer
   (from the day the elder hands over the gold key). */
const char * Story_Chapter ( uint32 Log ) {

    char Path[MAX_PATH];
    uint8 Info[256];
    uint32 InfoSize = 0;
    uint32 Size;
    uint32 Skip;
    uint32 Slot;
    MAP Map;
    HERO Hero;
    uint8 Late = FALSE;
    FILE * File;

    sprintf ( Path, "%sADVLOG%u.SAV", Mods_SaveFolder (), (unsigned) Log );

    File = fopen ( Path, "rb" );

    if ( File == NULL ) { return NULL; }

    memset ( Info, 0, sizeof ( Info ) );
    memset ( &Hero, 0, sizeof ( Hero ) );

    if ( fread ( &InfoSize, 4, 1, File ) == 1 && InfoSize <= sizeof ( Info )
	    && fread ( Info, 1, InfoSize, File ) == InfoSize
	    && fread ( &Map, sizeof ( Map ), 1, File ) == 1 ) {

	for ( Skip = 0 ; Skip < 2 ; Skip++ ) {

	    if ( fread ( &Size, 4, 1, File ) != 1 ) { break; }

	    fseek ( File, (long) Size, SEEK_CUR );
	}

	if ( ReadHero ( File, &Hero ) ) {

	    Late = (uint8) ( GetProcPtr ( (uint32) Map.MapProc ) == (void *) CastleMapFunction
		    || Hero.Weapon == 5 );

	    for ( Slot = 0 ; Slot < MAXITEMS ; Slot++ ) {

		if ( Hero.Items[Slot] == 9 ) { Late = TRUE; }
	    }
	}
    }

    fclose ( File );

#define KID(Name) Info[(uint8 *) &g_GeneralInfo.Name - (uint8 *) &g_GeneralInfo]

    if ( !KID ( FirstKidSaved ) ) { return "Dracoburgh"; }
    if ( !KID ( SecondKidSaved ) ) { return "Dragonfield"; }

#undef KID

    return Late ? "Dragon Slayer" : "Allegard";
}

/* port: once both children are home only the castle is left, and a storm
   gathers over the land. */
int Story_Storm ( void ) {
    return g_GeneralInfo.FirstKidSaved && g_GeneralInfo.SecondKidSaved;
}
