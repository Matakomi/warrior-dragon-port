// Header for the WD module

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// Data type categories

#define DATATYPE_AUX	0
#define DATATYPE_MUSIC	1
#define DATATYPE_SFX	2
#define DATATYPE_TILESET    3
#define DATATYPE_MAP	4
#define DATATYPE_BGGFX	5
#define DATATYPE_ENEMYGFX   6
#define DATATYPE_NPCGFX 7

// Auxiliary ID's

#define DATAID_FONT	0
#define DATAID_DIALOG	1
#define DATAID_PALETTE	2
#define DATAID_HERO	3
#define DATAID_TITLE	4
#define DATAID_LUMFONT	5
#define DATAID_CIRCLE	6
#define DATAID_WORLDBATTLEMAP	7
#define DATAID_ENDBG	8


// Enemy graphic ID's

#define DATAID_WOODGRIP     0
#define DATAID_TREECLAW     1
#define DATAID_STONEFIST    2
#define DATAID_BLUBBO	    3
#define DATAID_SUPERBLUBBO  4
#define DATAID_YELLOWJACKET 5
#define DATAID_HORNET	    6
#define DATAID_STEELHORNET  7
#define DATAID_HUNTER	    8
#define DATAID_FIGHTER	    9
#define DATAID_EVILMONK     10
#define DATAID_DARKPREACHER 11
#define DATAID_SORCERER     12
#define DATAID_PEGASUS	    13
#define DATAID_GREATPEGASUS 14
#define DATAID_GOLDPEGASUS  15
#define DATAID_CRAWLER	    16
#define DATAID_TUNNELLER    17
#define DATAID_PARASITE     18
#define DATAID_SPIDER	    19
#define DATAID_METALSPIDER  20
#define DATAID_BLUESLIME    21
#define DATAID_GREYSLIME    22
#define DATAID_DRAGONSLAYER 23
#define DATAID_SNAKEGRUNGER 24
#define DATAID_GOBLIN	    25
#define DATAID_GRUNGERKING  26


// Background graphic ID's

#define DATAID_GRASSBG	    0
#define DATAID_CAVEBG	    1
#define DATAID_CASTLEBG     2
#define DATAID_DESERTBG     3


// Maps

#define DATAID_TOWN1MAP     0
#define DATAID_TOWN2MAP     1
#define DATAID_TOWN3MAP     2
#define DATAID_TOWN4MAP     3
#define DATAID_WORLDMAP     4
#define DATAID_CAVE1MAP     5
#define DATAID_CAVE2MAP     6
#define DATAID_CAVE3AMAP    7
#define DATAID_CAVE3BMAP    8
#define DATAID_CASTLEMAP    9


// NPC graphics

#define DATAID_BROWNGUY     0
#define DATAID_REDGUY	    1
#define DATAID_BLUEWOMAN    2
#define DATAID_GREENKID     3
#define DATAID_OLDMAN	    4
#define DATAID_DRAGONSLAYERNPC	5
#define DATAID_SIGN	    6
#define DATAID_TREASURE     7
#define DATAID_GATE	    8
#define DATAID_CASTLETORCH  9


// Tile set graphics

#define DATAID_TOWNGFX	    0
#define DATAID_WORLDGFX     1
#define DATAID_CAVEGFX	    2
#define DATAID_CASTLEGFX    3


// Music

#define DATAID_TITLEMUSIC   0
#define DATAID_TOWNMUSIC    1
#define DATAID_SADMUSIC     2
#define DATAID_WORLDMUSIC   3
#define DATAID_CAVEMUSIC    4
#define DATAID_BATTLEMUSIC  5
#define DATAID_CASTLEMUSIC  6
#define DATAID_BOSSMUSIC    7


// Sound Effects

#define DATAID_SFXEHIT	    0
#define DATAID_SFXEMISS     1
#define DATAID_SFXHEAL	    2
#define DATAID_SFXHIT	    3
#define DATAID_SFXLETTER1   4
#define DATAID_SFXLETTER2   5
#define DATAID_SFXMISS	    6
#define DATAID_SFXRECV	    7
#define DATAID_SFXSEL	    8
#define DATAID_SFXBUY	    9
#define DATAID_SFXTCHEST    10


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

static MEMSERVE_LISTHANDLE g_MemList;
static GFXUTILS_FONTHANDLE g_Font;
static LOWOS_SURFACE g_DialogBox;
static LOWOS_PALETTE g_Palette[256];

static sint32 g_DirectionOffsetX[] = {	    // Table of pixel offsets for
	0, 0, -1, 1			    // each direction
	};

static sint32 g_DirectionOffsetY[] = {	    // Table of pixel offsets for
	-1, 1, 0, 0			    // each direction
	};


/*  UNCOMMENT THIS BLOCK FOR RAW DATA

static DATASERV_List g_DataList[] = {

	// AUXILIARY DATA

      { DATASERV_FileSRC,
	"FONT.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_FONT,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"PALETTE.PAL",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_AUX, DATAID_PALETTE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"DIALOG.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_DIALOG,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_HERO,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TITLE06.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_TITLE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"FONT-LUM.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_LUMFONT,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CIRCLE.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_CIRCLE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"WORLDBTM.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_AUX, DATAID_WORLDBATTLEMAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"END-07.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_AUX, DATAID_ENDBG,
	NULL, 0, 0, 0, 0, 0
	},


	// MUSIC DATA

      { DATASERV_FileSRC,
	"TITLE.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_TITLEMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TOWN.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_TOWNMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"SADNESS.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_SADMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"OVRWORLD.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_WORLDMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CAVE.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_CAVEMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"BATTLE.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_BATTLEMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CASTLE.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_CASTLEMUSIC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"BOSS.S3M",
	0, 0,
	DATASERV_CUSTOMDCD,
	DATATYPE_MUSIC, DATAID_BOSSMUSIC,
	NULL, 0, 0, 0, 0, 0
	},


	// SOUND EFFECTS DATA

      { DATASERV_FileSRC,
	"EHIT.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXEHIT,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"EMISS.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXEMISS,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"HEAL.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXHEAL,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"HIT.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXHIT,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"LETTER1.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXLETTER1,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"LETTER2.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXLETTER2,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MISS.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXMISS,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"RECV.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXRECV,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"SEL.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXSEL,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"BUY.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXBUY,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TCHEST.PCM",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_SFX, DATAID_SFXTCHEST,
	NULL, 0, 0, 0, 0, 0
	},


	// MAP DATA

      { DATASERV_FileSRC,
	"TOWN1.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_TOWN1MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TOWN2.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_TOWN2MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TOWN3.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_TOWN3MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"DESTROY.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_TOWN4MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"WORLD.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_WORLDMAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CAVE1.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_CAVE1MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CAVE2.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_CAVE2MAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CAVE3A.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_CAVE3AMAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CAVE3B.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_CAVE3BMAP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CASTLE.MAP",
	0, 0,
	DATASERV_RAWDCD,
	DATATYPE_MAP, DATAID_CASTLEMAP,
	NULL, 0, 0, 0, 0, 0
	},



	// TILE SET DATA

      { DATASERV_FileSRC,
	"TILESET3.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_TILESET, DATAID_TOWNGFX,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TILESET.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_TILESET, DATAID_WORLDGFX,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TILESET2.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_TILESET, DATAID_CAVEGFX,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"TILESET4.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_TILESET, DATAID_CASTLEGFX,
	NULL, 0, 0, 0, 0, 0
	},

	// NPC GFX DATA

      { DATASERV_FileSRC,
	"CHAR-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_BROWNGUY,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_REDGUY,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-04.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_BLUEWOMAN,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-05.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_GREENKID,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-OLD.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_OLDMAN,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-06.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_DRAGONSLAYERNPC,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHARSIGN.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_SIGN,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-TR.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_TREASURE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHAR-G8.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_GATE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"CHARTRCH.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_NPCGFX, DATAID_CASTLETORCH,
	NULL, 0, 0, 0, 0, 0
	},

	// BACKGROUND GFX DATA

      { DATASERV_FileSRC,
	"FGHT1.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_BGGFX, DATAID_GRASSBG,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"FGHT2.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_BGGFX, DATAID_CAVEBG,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"FGHT3.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_BGGFX, DATAID_CASTLEBG,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"FGHT4-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_BGGFX, DATAID_DESERTBG,
	NULL, 0, 0, 0, 0, 0
	},

	// ENEMY GFX DATA

      { DATASERV_FileSRC,
	"MON3-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_WOODGRIP,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON3-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_TREECLAW,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON3-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_STONEFIST,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON1-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_BLUBBO,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON1-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_SUPERBLUBBO,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON2-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_YELLOWJACKET,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON2-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_HORNET,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON2-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_STEELHORNET,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON4-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_HUNTER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON4-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_FIGHTER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON5-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_EVILMONK,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON5-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_DARKPREACHER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON5-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_SORCERER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON6-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_PEGASUS,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON6-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_GREATPEGASUS,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON6-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_GOLDPEGASUS,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON7-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_CRAWLER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON7-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_TUNNELLER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON7-03.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_PARASITE,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON8-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_SPIDER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON8-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_METALSPIDER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON9-01.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_BLUESLIME,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MON9-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_GREYSLIME,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MONA-02.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_DRAGONSLAYER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MONB-05.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_SNAKEGRUNGER,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MONC-011.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_GOBLIN,
	NULL, 0, 0, 0, 0, 0
	},

      { DATASERV_FileSRC,
	"MONB-06.PCX",
	0, 0,
	DATASERV_PCXDCD,
	DATATYPE_ENEMYGFX, DATAID_GRUNGERKING,
	NULL, 0, 0, 0, 0, 0
	},

	// END OF LIST

      { DATASERV_EOL,
	"",
	0, 0,
	NULL,
	0, 0,
	NULL, 0, 0, 0, 0, 0
	} };

*/

// COMMENT OUT THIS INCLUDE FOR COMPILED DATA

#include "datalist.h"




static	DATASERV_Decoder g_DecoderList[] = {

	{   DecodeS3M,	    ReleaseS3M	},
	{   NULL,	    NULL	}
	};


//	    Attack  Defense MaxHP   XP Needed

static LEVEL g_LevelList[33] = {
	{   3,	    3,	    12,     0	    },
	{   5,	    4,	    16,     10	    },
	{   8,	    6,	    22,     30	    },
	{   12,    10,	    28,     60	    },
	{   16,    14,	    35,    120	    },
	{   20,    18,	    38,    200	    },
	{   20,    20,	    42,    300	    },
	{   22,    20,	    45,    425	    },
	{   24,    22,	    50,    575	    },
	{   28,    22,	    55,    775	    },
	{   32,    24,	    68,   1200	    },
	{   35,    24,	    75,   1300	    },
	{   37,    26,	    92,   1700	    },
	{   40,    26,	   102,   2150	    },
	{   44,    30,	   108,   2650	    },
	{   45,    33,	   112,   3250	    },
	{   46,    35,	   125,   3950	    },
	{   48,    37,	   146,   4700	    },
	{   48,    39,	   158,   5500	    },
	{   48,    42,	   178,   6350	    },
	{   50,    44,	   185,   7200	    },
	{   50,    45,	   198,   8100	    },
	{   50,    46,	   220,   9050	    },
	{   50,    48,	   230,  10000	    },
	{   50,    50,	   250,  12500	    },
	{    0,     0,	     0,      0	    },
	};

static ITEM g_ItemList[] = {
	{   "Nothing",		    NULL,		FALSE	},
	{   "Small potion",	    ProcessItem,	FALSE	},
	{   "Medium potion",	    ProcessItem,	FALSE	},
	{   "Elixir",		    ProcessItem,	FALSE	},
	{   "Exploder", 	    ProcessItem,	FALSE	},
	{   "Boost",		    ProcessItem,	FALSE	},
	{   "Super Exploder",	    ProcessItem,	FALSE	},
	{   "Weaken",		    ProcessItem,	FALSE	},
	{   "Copper Key",	    ProcessItem,	TRUE	},
	{   "Gold Key", 	    ProcessItem,	TRUE	},

	{   "", 		    NULL	    }
	};

static EQUIPPEDITEM g_EquippedItemList [] = {
	{   0,	    "Nothing",		0,			},

	{   4,	    "Dagger",		EQUITEM_WEAPON		},
	{   8,	    "Short Sword",	EQUITEM_WEAPON		},
	{   20,     "Steel Sword",	EQUITEM_WEAPON		},
	{   60,     "Diamond Edge",	EQUITEM_WEAPON		},
	{   100,    "Dragon Flame",	EQUITEM_WEAPON		},

	{   2,	    "Cloth Armor",	EQUITEM_ARMOR		},
	{   6,	    "Leather Armor",	EQUITEM_ARMOR		},
	{   12,     "Studded Armor",	EQUITEM_ARMOR		},
	{   25,     "Iron Armor",	EQUITEM_ARMOR		},
	{   40,     "Magic Armor",	EQUITEM_ARMOR		},
	{   65,     "Dragon Armor",	EQUITEM_ARMOR		},

	{   3,	    "Leather Shield",	EQUITEM_SHIELD		},
	{   6,	    "Copper Shield",	EQUITEM_SHIELD		},
	{   12,     "Iron Shield",	EQUITEM_SHIELD		},
	{   25,     "Magic Shield",	EQUITEM_SHIELD		},
	{   45,     "Dragon Shield",	EQUITEM_SHIELD		},

	{   0,	    "", 		0			}
	};

//	    Attack  Defense Weapon  Shield  MaxHP   Gold    XP

static ENEMY g_EnemyList[] = {
	{   2,	    1,	    8,	    4,	     8,      3,      2,
	    "Wood grip" 					},
	{   6,	    3,	   10,	    11,      16,     9,      8,
	    "Tree claw" 					},
	{   12,     6,	    16,     20,      40,    35,     28,
	    "Stone fist"					},
	{   3,	    2,	   10,	    6,	     12,     5,      3,
	    "Blubbo"						},
	{   4,	    3,	    20,     13,      20,    15,     11,
	    "Super Blubbo"					},
	{   1,	    1,	     6,      2,       6,     2,      1,
	    "Yellow Jacket"					},
	{   7,	    3,	    14,     20,      20,    16,      6,
	    "Hornet"						},
	{   12,     4,	    18,     30,      30,    35,     25,
	    "Steel Hornet"					},
	{   12,     12,     20,     20,      50,    40,     35,
	    "Hunter"						},
	{   25,     20,     46,     40,     125,   120,     50,
	    "Fighter"						},
	{   20,     6,	    30,     10,      40,    65,     23,
	    "Evil Monk" 					},
	{   30,     12,     60,     20,      80,   135,     45,
	    "Dark Preacher"					},
	{   40,     18,     90,     30,     120,   165,     62,
	    "Sorcerer"						},
	{   15,     15,     60,     70,      50,    65,     35,
	    "Pegasus"						},
	{   25,     25,     80,     70,      80,    90,     48,
	    "Great Pegasus"					},
	{   45,     45,    100,    100,     150,   175,     82,
	    "Gold Pegasus"					},
	{   5,	    4,	    13,      7,      13,     6,      4,
	    "Crawler"						},
	{   9,	    7,	    15,      8,      14,    11,      6,
	    "Tunneller" 					},
	{   15,     7,	    30,     28,      34,    34,     18,
	    "Parasite"						},
	{   4,	    2,	    12,      5,      14,     7,      3,
	    "Spider"						},
	{   12,     4,	    36,     10,      28,    20,     14,
	    "Metal Spider"					},
	{   1,	    1,	    5,	    2,	      5,     1,      1,
	    "Blue Slime"					},
	{   4,	    5,	   15,	   13,	     22,     8,      4,
	    "Grey Slime"					},
	{   50,     50,   120,	  120,	   1000,     0,      0,
	    "Dragon Slayer"					},
	{   13,      9,    20,	   12,	     60,    75,     50,
	    "Snake Grunger"					},
	{   18,     15,    30,	   30,	     75,    75,     40,
	    "Goblin"						},
	{   35,     20,    75,	   50,	    240,   180,    100,
	    "Grunger King"					}
	};

uint32 g_EnemyGFXIDList[] = {
	DATAID_WOODGRIP,
	DATAID_TREECLAW,
	DATAID_STONEFIST,
	DATAID_BLUBBO,
	DATAID_SUPERBLUBBO,
	DATAID_YELLOWJACKET,
	DATAID_HORNET,
	DATAID_STEELHORNET,
	DATAID_HUNTER,
	DATAID_FIGHTER,
	DATAID_EVILMONK,
	DATAID_DARKPREACHER,
	DATAID_SORCERER,
	DATAID_PEGASUS,
	DATAID_GREATPEGASUS,
	DATAID_GOLDPEGASUS,
	DATAID_CRAWLER,
	DATAID_TUNNELLER,
	DATAID_PARASITE,
	DATAID_SPIDER,
	DATAID_METALSPIDER,
	DATAID_BLUESLIME,
	DATAID_GREYSLIME,
	DATAID_DRAGONSLAYER,
	DATAID_SNAKEGRUNGER,
	DATAID_GOBLIN,
	DATAID_GRUNGERKING
	};


static struct {
	uint8 DoneIntroDialog;	    // TRUE if character already did the
				    // huge boring intro dialog to the
				    // character
	uint8 TreasureState[32];    // States of 256 treasure chests,
				    // 0 = Not opened, 1 = opened
	uint8 FirstKidSaved;	    // TRUE or FALSE
	uint8 SecondKidSaved;	    // TRUE or FALSE
	uint8 FirstBossKilled;	    // TRUE or FALSE
	uint8 SecondBossKilled;     // TRUE or FALSE
	uint8 GuyInDesert;	    // Amount of times talked to him
	uint8 GlobalFightProbability;	// 0 to 100, global probability of
					// meeting random-chance enemy
	} g_GeneralInfo;

static char g_TextArea[4096];
static char g_TextArea2[4096];

static struct {
	uint32	Left;
	uint32	Right;
	uint32	Top;
	uint32	Bottom;
	} g_DufusBoundary;	    // Walk boundaries for Dufus AI



static JUKEBOX_SONG g_Songs[] = {

//	Loading ID		Order	    Size	Start

      { DATAID_TITLEMUSIC,	0,	    100,	0	    },
      { DATAID_TOWNMUSIC,	0,	    100,	0	    },
      { DATAID_SADMUSIC,	0,	    100,	0	    },
      { DATAID_WORLDMUSIC,	0,	    2931552,	225407	    },
      { DATAID_CAVEMUSIC,	0,	    2024913,	119009	    },
      { DATAID_SADMUSIC,	50,	    100,	0	    },
      { DATAID_BATTLEMUSIC,	0,	    100,	0	    },
      { DATAID_CASTLEMUSIC,	0,	    1684897,	0	    },
      { DATAID_BOSSMUSIC,	0,	    100,	0	    },
      { DATAID_CAVEMUSIC,	17,	    100,	0	    },
      { 0,			0,	    0,		0	    }
	};

