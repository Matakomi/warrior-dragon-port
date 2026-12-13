// This is the main file for the DPLAY.OBJ player module.



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LIBRARIES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#pragma pack (1)   // port: must come after the system headers

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"

#if CPU == INTEL386
    #include "..\dpmixer\extern.h"
#endif

#include "..\memserve\extern.h"
#include "..\edsh\extern.h"



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED HEADERS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


typedef uint64 qword;   // port: used only by the C mixer (CPU == OTHER)
#include "dplay.h"
#include "formats.h"
#include "dload.h"
#include "variable.h"
#include "tables.h"
#include "modio.h"
#include "chanrec.h"
#include "pbinit.h"
#include "bind.h"
#include "sfx.h"
#include "commands\commands.h"
#include "readtrak\readtrak.h"
#include "effects\effects.h"
#include "mixer\mixer.h"
#include "modio\modio.h"




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


#include "dload.c"
#include "chanrec.c"
#include "commands\commands.c"
#include "readtrak\readtrak.c"
#include "pbinit.c"
#include "effects\effects.c"
#include "modio.c"
#include "mixer\mixer.c"
#include "bind.c"
#include "seek.c"
#include "sfx.c"
#include "inter.c"
#include "modio\modio.c"

