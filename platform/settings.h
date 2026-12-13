/* Screen effects and controls, kept in settings.ini next to the game and
   shared by the game and the launcher. */

enum { MASK_NONE, MASK_SLOT, MASK_GRILLE, MASK_DOTS, MASK_COUNT };

typedef struct {            /* strengths go from 0 to 100 */
    int scanlines;
    int mask;               /* MASK_* */
    int mask_strength;
    int mask_size;          /* screen pixels per phosphor; 0 picks one */
    int curvature, vignette, softness, glow, grid;
} VideoSettings;

enum { ACTION_UP, ACTION_DOWN, ACTION_LEFT, ACTION_RIGHT, ACTION_CONFIRM, ACTION_CANCEL,
       ACTION_COUNT };
#define MAX_KEYS 12

typedef struct {
    unsigned char keys[ACTION_COUNT][MAX_KEYS];     /* scan code, +0x80 if extended */
    int key_count[ACTION_COUNT];
    unsigned short pad[ACTION_COUNT];               /* XInput button bits */
} Controls;

typedef struct {
    VideoSettings video;
    Controls controls;
    int weather;            /* clouds, sun showers and the storm: on or off */
    int box_colour;         /* 0 blue, 1 black, 2 white */
    int readable_font;      /* clearer letters in dialogs and menus */
    int hd2d;               /* 3D view of the towns */
    int hd_camera;          /* 0 low .. 100 high */
    int hd_blur, hd_bloom, hd_vignette;
    int clouds;             /* shadows outdoors, 0 = none */
    int rain;               /* the storm before the end, 0 = none (usual) */
    int lightning;          /* how bright it flashes in the storm */
    int storm_sound;        /* volume of rain and thunder */
    int sun_shower;         /* light rain now and then, 0 = none (usual) */
    int windowed, classic, stretch;                 /* screen: -w, 4:3, fill the window */
    int borderless;         /* the window without a frame */
    int resolution;         /* its size: index into the list of lowos_win32.c */
    char language[16];      /* "" follows Windows */
    int pause_unfocused;    /* stop, and go quiet, while another window is in front */
    int text_speed;         /* dialogs: 0 slow, 1 medium, 2 fast (original), 3 instant */
    int game_speed;         /* 0..50: per cent faster than the original */
    int color_vision;       /* correction for 0 none, 1 protan, 2 deutan, 3 tritan */
    int color_strength;     /* 0..100 */
    int reduce_flashes, reduce_shake;
    int saved_screen;       /* settings.ini had the screen choices */
} Settings;

enum { PRESET_SHARP, PRESET_GLOW, PRESET_SCANLINES, PRESET_CRT, PRESET_MONITOR, PRESET_LCD,
       PRESET_COUNT };

void Settings_Default(Settings *settings);
void Settings_ApplyWeather(Settings *settings);     /* after `weather` changes */
void Settings_Load(Settings *settings);             /* defaults for what is missing */
int Settings_Save(const Settings *settings);
void Settings_DefaultControls(Controls *controls);
void Settings_Preset(int preset, VideoSettings *video);
int Settings_PresetByName(const char *name);        /* -1 if unknown */
/* Moves the colours a colour-blind eye confuses apart (0xRRGGBB in and out). */
unsigned Color_Correct(unsigned rgb, int vision, int strength);
