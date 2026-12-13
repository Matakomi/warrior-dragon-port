// Main file for GE2D module


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LIBRARIES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED EXTERNAL HEADERS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"
#include "..\memserve\extern.h"
#include "..\lowos\extern.h"
#include "..\dataserv\extern.h"
#include "..\gfxutils\extern.h"
#include "..\jukebox\extern.h"
#include "../../platform/i18n.h"
#include "../../platform/screen.h"
#include "../../platform/mods.h"
#include "../../platform/scene.h"
void Port_SetClip(int top, int bottom);
int Port_TextSpeed(void);
int Port_ColorAid(void);
int Port_ReduceFlashes(void);
int Port_ReduceShake(void);
#include "../../platform/cheats.h"
const char * Story_Chapter ( uint32 Log );	// WD.C
void Port_SetGray(int on);
void Port_Recolor(int left, int top, int w, int h, int r, int g, int b);
void Port_Mark(int left, int top);
static unsigned char g_MenuSlim;	// port: next menu without right padding
int Port_StormBattle(void);
void Port_StormRain(int w, int h, int dx, int dy);
void Port_BlitStorm(int w, int h, int dx, int dy, LOWOS_SURFACE surface);

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED HEADER FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "ge2d.h"
#include "bottom.h"
#include "botlayrs.h"
#include "botmap.h"
#include "botchar.h"
#include "low.h"
#include "himgl.h"
#include "dialog.h"
#include "layers.h"
#include "instdata.h"
#include "fight.h"
#include "top.h"
#include "initterm.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED C FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "herofile.h"
#include "bottom.c"
#include "botlayrs.c"
#include "botmap.c"
#include "botchar.c"
#include "low.c"
#include "himgl.c"
#include "dialog.c"
#include "layers.c"
#include "instdata.c"
#include "fight.c"
#include "top.c"
#include "initterm.c"



