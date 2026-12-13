/* LOWOS on plain Win32: 320x200 8-bit video, keyboard, joystick, timer and
   streamed audio. Everything runs on the game thread, so audio mixing never
   races with the game's calls into the music player. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <xinput.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../src/CLE/EXTERN.H"
#include "../src/LOWOS/EXTERN.H"
#include "i18n.h"
#include "screen.h"
#include "video.h"
#include "scene.h"
#include "mods.h"

#define SCREEN_W 320
#define SCREEN_H 200
#define MAX_W 854           /* 32:9 */
#define FPS 70              /* VGA 320x200 refresh rate */
#define AUDIO_HZ 44100
#define AUDIO_FRAMES 1024
#define AUDIO_BUFFERS 5

void TOPLEVEL StartApplication(void);

typedef struct {
    uint8 *pixels;
    uint32 stride, lines;
    uint8 flags;
} Surface;

static HWND g_window;
static uint8 g_pages[2][MAX_W * SCREEN_H];
static uint8 g_overlay[2][MAX_W * SCREEN_H];    /* 1 where a menu or dialog drew */
static Scene g_scene[2];             /* the map on each page, for HD-2D */
static int g_world;                  /* drawing the map or a character */
static int g_width = SCREEN_W;      /* width of the frame being drawn */
static int g_clip_top, g_clip_bottom = SCREEN_H;    /* rows a blit may touch */
static int g_margin;                /* (g_width - SCREEN_W) / 2 */
static int g_classic;               /* 4:3 only, with black bars */
static int g_back;
static uint32 g_rgb[256];
static int g_gray;                  /* the hero has fallen: black and white */

static uint32 g_tcolor = 255;
static int g_fullscreen, g_stretch;
static int g_naming;                         /* a file name is being typed: files_menu.h */
static void name_char(unsigned code);
static int g_in_menu, g_menu_request;       /* the options menu: see ingame_menu.h */
static int g_focus_lost;                    /* another window is in front */
static uint64 g_paused_ticks;               /* time the game must not catch up on */
static WINDOWPLACEMENT g_placement = { sizeof g_placement };
static char *g_cmdline = "";

static uint8 g_keys[256];         /* the game's own codes */
static uint8 g_physical[256];
static Settings g_settings;

/* A picture shown in its own colors, which the game's 256 cannot hold: its
   place in the page is filled with ART_INDEX (the transparent color, which
   nothing else draws) and the colors are put in when the page is shown.
   Whatever is drawn over it replaces the index and so stays on top. */
#define ART_INDEX 255
#define ART_W 160
#define ART_H 100
#define DATATYPE_BGGFX 5            /* as in WD.H */
#define DATAID_GRASSBG 0
void *TOPLEVEL DATASERV_GetPointer(uint32 type, uint32 id);
static uint32 g_art_pixels[ART_W * ART_H];
static int g_storm_fight[2];             /* a fight in the storm is on the page */
static struct { int on, left, top; float flash; } g_art[2];     /* one per page */

static uint32 art_color(uint32 c, float flash) {
    int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255, vision = g_settings.color_vision & 3;
    if (flash > 0) {                                            /* lightning */
        r = (int)(r * (1 + 0.9f * flash) + 45 * flash);
        g = (int)(g * (1 + 0.9f * flash) + 55 * flash);
        b = (int)(b * (1 + 1.0f * flash) + 80 * flash);
        c = (uint32)(r > 255 ? 255 : r) << 16 | (uint32)(g > 255 ? 255 : g) << 8 | (b > 255 ? 255 : b);
    }
    if (vision) c = Color_Correct(c, vision, g_settings.color_strength);
    if (g_gray) c = (((c >> 16 & 255) * 77 + (c >> 8 & 255) * 150 + (c & 255) * 29) >> 8) * 0x010101u;
    return c;
}

/* Puts the picture's colors into `out`, made from page `page`. `alpha` is set
   on every pixel written; `only` limits it to pixels already marked there. */
static void put_art(uint32 *out, int page, uint32 alpha) {
    int x, y;
    if (!g_art[page].on) return;
    for (y = 0; y < ART_H; y++) {
        int sy = g_art[page].top + y;
        if (sy < 0 || sy >= SCREEN_H) continue;
        for (x = 0; x < ART_W; x++) {
            int sx = g_art[page].left + x, at = sy * g_width + sx;
            if (sx < 0 || sx >= g_width || g_pages[page][at] != ART_INDEX) continue;
            out[at] = alpha | art_color(g_art_pixels[y * ART_W + x], g_art[page].flash);
        }
    }
}

/* The palette as it goes to the screen. */
static const uint32 *shown_colors(void) {
    static uint32 colors[256], from[256];
    static int made_for = -1;
    int i, vision = g_settings.color_vision & 3,
        key = vision | g_gray << 2 | g_settings.color_strength << 3;
    if (!g_gray && !vision) return g_rgb;
    if (key == made_for && !memcmp(from, g_rgb, sizeof from)) return colors;
    for (i = 0; i < 256; i++) {
        uint32 c = vision ? Color_Correct(g_rgb[i], vision, g_settings.color_strength) : g_rgb[i];
        if (g_gray)
            c = (((c >> 16 & 255) * 77 + (c >> 8 & 255) * 150 + (c & 255) * 29) >> 8) * 0x010101u;
        colors[i] = c;
    }
    memcpy(from, g_rgb, sizeof from);
    made_for = key;
    return colors;
}

void Port_SetGray(int on) { g_gray = on; }
int Port_ReadableFont(void) { return g_settings.readable_font; }
static VideoSettings g_video;        /* what is on screen; F7 changes it */
static int g_preset;                 /* 0 = the saved settings, then each preset */
static uint8 g_queue[16];
static int g_queue_first, g_queue_count;
static uint32 g_joy_previous;
static int g_have_joy;

static HWAVEOUT g_wave;
static WAVEHDR g_headers[AUDIO_BUFFERS];
static short g_samples[AUDIO_BUFFERS][AUDIO_FRAMES * 2];
static LOWOS_CBSndStream *g_stream;

static LARGE_INTEGER g_frequency;

#ifdef WD_TESTHOOKS
static void test_audio(const void *data, size_t size);
#endif

#ifdef WD_TESTHOOKS
#include "testhooks.h"
#endif

int Data_IsTileset(const void *pixels, const char *name);
int Story_Storm(void);                  /* in WD.C: the end is near */
static int g_force_storm;               /* --storm, to see it right away */
static int g_force_shower;              /* --shower, the same for sun showers */
static float sun_shower(void);

/* ---- timer ---- */

uint64 TOPLEVEL LOWOS_GetTimerFrequency(void) { return g_frequency.QuadPart; }

uint64 TOPLEVEL LOWOS_GetTimerCount(void) {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return now.QuadPart - g_paused_ticks;
}

/* ---- audio ---- */

/* ---- the sound of the storm, made here from noise ---- */

static float g_rain_level, g_storm_level;      /* set by what is on screen */

static unsigned hash(unsigned n);
static float seconds(void);

static float noise_sample(void) {
    static unsigned state = 22222;
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return (int)state * (1.0f / 2147483648.0f);
}

static short clip(float v) { return (short)(v < -32767 ? -32767 : v > 32767 ? 32767 : v); }

static float gust(float time);

static int g_final_land;                    /* the world view is in the storm's land */
static int g_map_drawn;                     /* since the song last changed */

/* No music out in the last boss's land, only the storm: the world's song east
   of the river. The castle and the battles keep theirs. It fades, so crossing
   over is not a cut. Called by the jukebox with its own samples. */
void Port_HushMusic(void *samples, int bytes, int song) {
    static int level = 256, step, last_song = -1;
    int hush, i, n = bytes / 2;
    short *s = samples;
    /* A map's song starts before the map is drawn: until it is known where the
       hero stands, start silent, so not even the first notes slip out. */
    if (song != last_song) {
        last_song = song;
        g_map_drawn = 0;
        level = g_settings.weather && Story_Storm() && (song == 3 || (song == 6 && g_final_land)) ? 0 : 256;
    }
    /* Out there the fights have no music either (6); defeat (9) still plays. */
    hush = g_settings.weather && Story_Storm() && ((song == 3 && (!g_map_drawn || g_final_land))
                             || (song == 6 && g_final_land));
    if (!hush && level == 256) return;
    for (i = 0; i < n; i++) {
        if (++step >= 300) {
            step = 0;
            if (hush && level > 0) level--;
            else if (!hush && level < 256) level++;
        }
        s[i] = (short)(s[i] * level / 256);
    }
}
static void mix_storm(short *samples, int frames) {
    static float rain, low[2], lower[2], drop[2], rumble, deep, swell = 1, power;
    static float wind, howl[2], howl2[2];
    float blow = g_storm_level > 0 ? 0.25f + 0.75f * gust(seconds()) : 0;
    static int age = -1;
    static unsigned last_turn = 0xFFFFFFFF;
    float time = seconds(), volume = g_settings.storm_sound / 100.0f;
    unsigned turn = (unsigned)(time / 6.5f);
    int i, side;

    /* Thunder follows each flash after a moment, as in a real storm. */
    if (g_storm_level > 0 && turn != last_turn) {
        float after = turn * 6.5f + (hash(turn + 77) % 400) / 100.0f + 0.35f + (hash(turn + 9) % 150) / 100.0f;
        if (time >= after) {
            if (time < after + 0.5f) {
                age = 0;
                power = 0.35f + 0.65f * g_storm_level * (0.7f + (hash(turn + 5) % 36) / 120.0f);
            }
            last_turn = turn;
        }
    }
    for (i = 0; i < frames; i++) {
        float thunder = 0;
        rain += (g_rain_level - rain) * 0.00005f;          /* fades in and out */
        if (age >= 0) {
            float t = age / (float)AUDIO_HZ;
            float envelope = t < 0.02f ? t / 0.02f : (float)exp(-(t - 0.02f) * 0.95f);
            float crack = t < 0.35f ? (1 - t / 0.35f) : 0;
            float n = noise_sample();
            rumble += (n - rumble) * 0.020f;
            deep += (rumble - deep) * 0.030f;
            if (!(age & 2047)) swell = 0.55f + 0.9f * (hash(age + turn) % 100) / 100.0f;
            thunder = (deep * 105000 * swell + rumble * crack * 38000 + n * crack * crack * 4500)
                      * envelope * power;
            if (++age > AUDIO_HZ * 4) age = -1;
        }
        for (side = 0; side < 2; side++) {
            float n = noise_sample(), hiss, add;
            low[side] += (n - low[side]) * 0.42f;
            lower[side] += (low[side] - lower[side]) * 0.07f;
            hiss = low[side] - lower[side];
            if (noise_sample() > 0.9985f) drop[side] = 0.5f + 0.5f * noise_sample();
            drop[side] *= 0.985f;
            wind += (blow - wind) * 0.00004f;
            howl[side] += (n - howl[side]) * (0.012f + 0.05f * wind);
            howl2[side] += (howl[side] - howl2[side]) * 0.03f;
            add = (hiss * 8500 + drop[side] * n * 4500) * rain + thunder
                  + (howl[side] - howl2[side]) * 30000 * wind * wind;
            samples[i * 2 + side] = clip(samples[i * 2 + side] + add * volume);
        }
    }
}

static void pause_audio(int pause) {
    static int paused;
    if (!g_wave || pause == paused) return;
    paused = pause;
    if (pause) waveOutPause(g_wave);
    else waveOutRestart(g_wave);
}

static void pump_audio(void) {
    int i;
    if (!g_wave) return;
    for (i = 0; i < AUDIO_BUFFERS; i++) {
        if (!(g_headers[i].dwFlags & WHDR_DONE)) continue;
        g_stream(g_samples[i], sizeof g_samples[i], AUDIO_HZ,
                 LOWOS_SND16BIT | LOWOS_SNDSTEREO | LOWOS_SNDSIGNED | LOWOS_SNDLITTLEENDIAN);
        mix_storm(g_samples[i], AUDIO_FRAMES);
        if (g_focus_lost && g_settings.pause_unfocused)  /* the music goes on, unheard */
            memset(g_samples[i], 0, sizeof g_samples[i]);
#ifdef WD_TESTHOOKS
        test_audio(g_samples[i], sizeof g_samples[i]);
#endif
        g_headers[i].dwFlags &= ~WHDR_DONE;
        waveOutWrite(g_wave, &g_headers[i], sizeof g_headers[i]);
    }
}

uint8 TOPLEVEL LOWOS_StartStreamedOutput(LOWOS_CBSndStream *callback, uint8 flags) {
    WAVEFORMATEX format = { WAVE_FORMAT_PCM, 2, AUDIO_HZ, AUDIO_HZ * 4, 4, 16, 0 };
    int i;
    (void)flags;
    if (waveOutOpen(&g_wave, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        g_wave = NULL;      /* no sound device: play silently */
        return FALSE;
    }
    g_stream = callback;
    for (i = 0; i < AUDIO_BUFFERS; i++) {
        g_headers[i].lpData = (char *)g_samples[i];
        g_headers[i].dwBufferLength = sizeof g_samples[i];
        waveOutPrepareHeader(g_wave, &g_headers[i], sizeof g_headers[i]);
        g_headers[i].dwFlags |= WHDR_DONE;
    }
    pump_audio();
    return TRUE;
}

void TOPLEVEL LOWOS_StopStreamedOutput(void) {
    int i;
    if (!g_wave) return;
    waveOutReset(g_wave);
    for (i = 0; i < AUDIO_BUFFERS; i++)
        waveOutUnprepareHeader(g_wave, &g_headers[i], sizeof g_headers[i]);
    waveOutClose(g_wave);
    g_wave = NULL;
}

/* ---- video ---- */

#include "hdtext.h"
#include "cheats.h"
static int g_cheats[CHEAT_COUNT];
#ifdef WD_RELEASE
int Port_Cheat(int which) { (void)which; return 0; }     /* no cheats in a release */
#else
int Port_Cheat(int which) { return g_cheats[which]; }
#endif

int Screen_Margin(void) { return g_margin; }

void Screen_FillSides(unsigned char color) {
    int y;
    if (!g_margin) return;
    for (y = 0; y < SCREEN_H; y++) {
        uint8 *row = g_pages[g_back] + y * g_width;
        memset(g_overlay[g_back] + y * g_width, !g_world, g_width);
        memset(row, color, g_margin);
        memset(row + g_margin + SCREEN_W, color, g_width - g_margin - SCREEN_W);
        if (g_hd) { hd_erase(0, y, g_margin); hd_erase(g_margin + SCREEN_W, y, g_width - g_margin - SCREEN_W); }
    }
}

/* Picks the frame width that fills the window. */
static void fit_width(void) {
    RECT client;
    int width = SCREEN_W;
    GetClientRect(g_window, &client);
    if (!g_classic && client.right > 0 && client.bottom > 0) {
        /* 320x200 shown as 4:3 has pixels 5/6 as wide as they are tall. */
        double pixel = 5.0 / 6.0;
        width = (int)(SCREEN_H * (double)client.right / client.bottom / pixel + 0.5) & ~1;
        if (width < SCREEN_W) width = SCREEN_W;
        if (width > MAX_W) width = MAX_W;
    }
    if (width == g_width) return;
    g_width = width;
    g_margin = (width - SCREEN_W) / 2;
    memset(g_pages, 0, sizeof g_pages);
    hd_clear();
    g_scene[0].valid = g_scene[1].valid = 0;
    g_scene[0].outdoor = g_scene[1].outdoor = 0;
}

/* ---- what the map screen is made of ---- */

void Scene_World(int drawing) { g_world = drawing; }

void Scene_Map(const unsigned char *tiles, int width, int height, void *handle,
               int scroll_x, int scroll_y) {
    Scene *scene = &g_scene[g_back];
    const Surface *s = handle;
    int town = s && Data_IsTileset(s->pixels, "tiles_town");
    int world = !town && s && Data_IsTileset(s->pixels, "tiles_world");
    scene->sprite_count = 0;
    scene->outdoor = town || world;
    scene->fresh = 1;
    scene->scroll_x = scroll_x;
    scene->scroll_y = scroll_y;
    scene->width = g_width;
    scene->storm = 0;
    scene->shower = scene->outdoor ? sun_shower() : 0;
    /* The story's storm hangs over the Dragon Slayer's land, east of the great
       river (tiles 126 to 133 of the world), and nowhere else. */
    if (world && Story_Storm()) {
        float east = ((160 - scroll_x) / 16.0f - 131) / 4;
        scene->storm = east < 0 ? 0 : east > 1 ? 1 : east;
    }
    g_final_land = world && scene->storm > 0.5f;
    g_map_drawn = 1;
    if (scene->outdoor && g_force_storm) scene->storm = 1;
    scene->valid = town && width > 0 && height > 0     /* HD-2D may be turned on */
                   && width * height <= (int)sizeof scene->tiles;
    if (!scene->valid) return;
    memcpy(scene->tiles, tiles, (size_t)width * height);
    memcpy(scene->tileset, s->pixels, sizeof scene->tileset);
    scene->map_width = width;
    scene->map_height = height;
}

void Scene_Sprite(void *handle, int source_x, int source_y, int x, int y) {
    Scene *scene = &g_scene[g_back];
    const Surface *s = handle;
    SceneSprite *sprite;
    int row;
    if (!scene->valid || !s || scene->sprite_count >= HD2D_SPRITES) return;
    sprite = &scene->sprites[scene->sprite_count++];
    sprite->x = x;
    sprite->y = y;
    for (row = 0; row < 16; row++)
        memcpy(sprite->pixels + row * 16, s->pixels + (source_y + row) * s->stride + source_x, 16);
    scene->transparent = (unsigned char)g_tcolor;
}

/* ---- weather ---- */

static float seconds(void) { return (float)(GetTickCount() % 3600000) / 1000.0f; }

static unsigned hash(unsigned n);

/* Lightning at uneven moments: a sharp flash, a gap, a longer one. `strength`
   is how bad the storm is, 0..1. */
static float lightning(float strength, float time) {
    unsigned turn = (unsigned)(time / 6.5f);
    float t = (float)fmod(time, 6.5) - (hash(turn + 77) % 400) / 100.0f, power;
    if (strength <= 0) return 0;
#ifdef WD_TESTHOOKS
    if (g_force_flash >= 0) return g_force_flash;
#endif
    power = (0.65f + (hash(turn + 5) % 36) / 100.0f) * (0.5f + 0.5f * strength)
            * g_settings.lightning / 100.0f;
    if (t < 0) return 0;
    if (g_settings.reduce_flashes)      /* one slow, faint glow instead */
        return t < 0.9f ? power * 0.2f * (float)sin(t / 0.9f * 3.14159f) : 0;
    if (t < 0.07f) return power;
    if (t < 0.14f) return power * 0.12f;
    if (t < 0.20f) return power * 0.55f;
    if (t < 0.28f) return power * 0.10f;
    if (t < 0.75f) return power * 0.9f * (1 - (t - 0.28f) / 0.47f);
    return 0;
}

static unsigned hash(unsigned n) {
    n ^= n >> 15;
    n *= 2246822519u;
    n ^= n >> 13;
    n *= 3266489917u;
    return n ^ n >> 16;
}

/* Smooth noise that repeats every 256, made once, for the cloud shadows. */
static const uint8 *cloud_map(void) {
    static uint8 map[256 * 256];
    static int made;
    int x, y, octave;
    if (made) return map;
    for (y = 0; y < 256; y++) {
        for (x = 0; x < 256; x++) {
            float sum = 0;
            for (octave = 0; octave < 2; octave++) {
                int size = octave ? 32 : 64, cells = 256 / size;
                int cx = x / size, cy = y / size;
                float fx = (x % size) / (float)size, fy = (y % size) / (float)size, v[4];
                int k;
                for (k = 0; k < 4; k++)
                    v[k] = (hash((cx + (k & 1)) % cells + (cy + (k >> 1)) % cells * 64 + octave * 4096) & 255) / 255.0f;
                fx = fx * fx * (3 - 2 * fx);
                fy = fy * fy * (3 - 2 * fy);
                sum += (octave ? 0.35f : 0.65f) * (v[0] + (v[1] - v[0]) * fx
                       + (v[2] - v[0]) * fy + (v[0] - v[1] - v[2] + v[3]) * fx * fy);
            }
            sum = (sum - 0.46f) / 0.2f;
            map[y * 256 + x] = (uint8)(sum <= 0 ? 0 : sum >= 1 ? 255 : sum * 255);
        }
    }
    made = 1;
    return map;
}

/* Now and then, for under a minute, it rains with the sun out: one shower in
   every four minutes of play, at an uneven moment, fading in and out. */
static float sun_shower(void) {
    float time = seconds(), start, length, t;
    unsigned turn = (unsigned)(time / 240);
    if (g_force_shower) return 1;
    start = 30.0f + hash(turn + 101) % 140;
    length = 40.0f + hash(turn + 202) % 30;
    t = (float)fmod(time, 240) - start;
    if (t <= 0 || t >= length) return 0;
    if (t < 6) return t / 6;
    return length - t < 6 ? (length - t) / 6 : 1;
}

/* The sun shower as drawn: none while the story's storm is on. */
static float shower_on(const Scene *scene) {
    int amount = g_settings.sun_shower;
    if (g_force_shower && !amount) amount = 60;
    if (scene->storm > 0 && (g_settings.rain || g_force_storm)) return 0;
    return scene->shower * amount / 100.0f;
}

/* The sun is out in a sun shower, so its clouds cast much paler shadows. */
static float cloud_strength(const Scene *scene) {
    float sunny = shower_on(scene) > 0 ? scene->shower : 0;     /* follows the fade */
    return g_settings.clouds * (1 - 0.7f * sunny);
}

/* Gusts of wind, 0..1: a few seconds apart, never quite alike. */
static float gust(float time) {
    float g = (float)(sin(time * 0.83) + 0.7 * sin(time * 2.11 + 1.7) + 0.5 * sin(time * 0.29 + 4.0));
    g = (g - 0.1f) / 1.4f;
    return g < 0 ? 0 : g > 1 ? 1 : g;
}

/* How hard it rains on this map; the player may turn it down or off. */
static float rain_on(const Scene *scene) {
    int amount = g_settings.rain;
    if (g_force_storm && !amount) amount = 70;
    return scene->storm * amount / 100.0f;
}

/* Puts a rain pixel over the map, `mix` of 256. */
static unsigned g_drop_colour = 0xC3D7FF;      /* cold in a storm, golden in the sun */

static void drop_pixel(uint32 *frame, const uint8 *mask, int x, int y, int mix) {
    int p = y * g_width + x;
    uint32 c;
    if (x < 0 || x >= g_width || y < 0 || y >= SCREEN_H || mask[p]) return;
    c = frame[p];
    frame[p] = (((c >> 16 & 255) * (256 - mix) + (g_drop_colour >> 16 & 255) * mix) >> 8) << 16
               | (((c >> 8 & 255) * (256 - mix) + (g_drop_colour >> 8 & 255) * mix) >> 8) << 8
               | (((c & 255) * (256 - mix) + (g_drop_colour & 255) * mix) >> 8);
}

/* Seen from above: each drop falls to its own spot on the map, so it stays put
   as the view scrolls, and splashes there. */
static void flat_rain(uint32 *frame, const uint8 *mask, const Scene *scene, float rain, float time) {
    int area_w = g_width + 64, area_h = SCREEN_H + 80;
    int left = -scene->scroll_x - g_margin - 32, top = -scene->scroll_y - 16;
    int i, k, count = (int)(area_w * area_h / 110 * rain);
    int storm = scene->storm > 0 && rain > 0 && g_drop_colour == 0xC3D7FF;
    float wind = storm ? gust(time) : 0;
    float lean = storm ? 0.45f + 0.75f * wind : 0.2f;    /* sideways per pixel fallen */

    for (i = 0; i < count; i++) {
        unsigned base = hash(i + 1);
        float period = 0.50f + (base & 255) / 640.0f;
        float turn = time / period + (base >> 8 & 1023) / 1024.0f;
        int cycle = (int)turn;
        float phase = turn - cycle;
        unsigned spot = hash(base + cycle * 7919u);
        int wx = (int)((spot & 0xFFFF) % (unsigned)area_w), wy = (int)((spot >> 16) % (unsigned)area_h);
        int x, y;
        /* the same spot repeats every area_w x area_h pixels of the map */
        x = ((wx - left) % area_w + area_w) % area_w + left + scene->scroll_x + g_margin;
        y = ((wy - top) % area_h + area_h) % area_h + top + scene->scroll_y;
        if (phase < 0.74f) {
            int up = (int)((1 - phase / 0.74f) * 85), length = 5 + (base >> 20 & 3) + (int)(wind * 4);
            for (k = 0; k < length; k++)
                drop_pixel(frame, mask, x + (int)((up + k) * lean), y - up - k,
                           160 - k * 150 / length);
        } else {
            float age = (phase - 0.74f) / 0.26f;
            int rx = 1 + (int)(age * 4), ry = (rx + 1) / 2, mix = (int)(190 * (1 - age));
            if (age < 0.4f) {                   /* the splash */
                drop_pixel(frame, mask, x, y, 200);
                drop_pixel(frame, mask, x - 2, y - 2, 170);
                drop_pixel(frame, mask, x + 2, y - 2, 170);
                drop_pixel(frame, mask, x, y - 3, 120);
            } else {                            /* the ripple */
                drop_pixel(frame, mask, x - rx, y, mix);
                drop_pixel(frame, mask, x + rx, y, mix);
                drop_pixel(frame, mask, x - rx / 2, y - ry, mix);
                drop_pixel(frame, mask, x + rx / 2, y - ry, mix);
                drop_pixel(frame, mask, x - rx / 2, y + ry, mix);
                drop_pixel(frame, mask, x + rx / 2, y + ry, mix);
            }
        }
    }
}

/* Cloud shadows and rain painted on the flat map, never on menus. */
static void flat_weather(uint32 *frame, const uint8 *mask, const Scene *scene) {
    const uint8 *clouds = cloud_map();
    float time = seconds(), rain = rain_on(scene), shower = shower_on(scene);
    float shade = cloud_strength(scene) / 100.0f * 1.05f * (1 - 0.5f * rain);
    float flash = rain > 0 ? lightning(scene->storm, time) : 0;
    int ox = -scene->scroll_x - g_margin + (int)(time * (rain > 0 ? 55 : 18));
    int oy = -scene->scroll_y + (int)(time * (rain > 0 ? 16 : 7));
    int x, y;

    for (y = 0; y < SCREEN_H; y++) {
        for (x = 0; x < g_width; x++) {
            int p = y * g_width + x;
            float dark, r, g, b;
            if (mask[p]) continue;
            dark = shade * clouds[(((oy + y) / 2) & 255) * 256 + (((ox + x) / 2) & 255)] / 255.0f;
            r = (float)(frame[p] >> 16 & 255) * (1 - dark);
            g = (float)(frame[p] >> 8 & 255) * (1 - dark * 0.92f);
            b = (float)(frame[p] & 255) * (1 - dark * 0.75f);
            if (rain > 0) {
                float grey = r * 0.3f + g * 0.6f + b * 0.1f, mix = 0.45f * rain, dull = 1 - 0.25f * rain;
                r = (r + (grey * 0.80f - r) * mix) * dull;
                g = (g + (grey * 0.88f - g) * mix) * dull;
                b = (b + (grey * 1.08f - b) * mix) * dull;
            }
            if (shower > 0) {                   /* the sun stays: a touch warmer */
                r *= 1 + 0.07f * shower;
                g *= 1 + 0.04f * shower;
            }
            r = r * (1 + 0.9f * flash) + flash * 35;
            g = g * (1 + 0.9f * flash) + flash * 45;
            b = b * (1 + 1.0f * flash) + flash * 75;
            frame[p] = (uint32)(r > 255 ? 255 : r) << 16 | (uint32)(g > 255 ? 255 : g) << 8
                       | (uint32)(b > 255 ? 255 : b);
        }
    }
    g_drop_colour = rain > 0 ? 0xC3D7FF : 0xFFF2C8;
    if (rain > 0 || shower > 0)
        flat_rain(frame, mask, scene, rain > 0 ? rain : shower * 0.45f, time);
}

static int mostly_covered(const uint8 *mask) {
    int i, covered = 0, pixels = g_width * SCREEN_H;
    for (i = 0; i < pixels; i++) covered += mask[i];
    return covered > pixels * 11 / 20;
}

/* The 3D view, unless something covers most of the map (battle, title...). */
static int present_scene(const uint8 *front, const RECT *area) {
    const uint32 *colors;
    static unsigned ui[MAX_W * SCREEN_H], fine[MAX_W * HD_MAX * SCREEN_H * HD_MAX];
    const Scene *scene = &g_scene[g_back ^ 1];
    const uint8 *mask = g_overlay[g_back ^ 1];
    SceneLook look;
    int i;
    if (!g_settings.hd2d || !scene->valid || scene->width != g_width || mostly_covered(mask)) return 0;
    colors = shown_colors();
    for (i = 0; i < g_width * SCREEN_H; i++) ui[i] = mask[i] ? 0xFF000000u | colors[front[i]] : 0;
    put_art(ui, g_back ^ 1, 0xFF000000u);
    look.camera = g_settings.hd_camera;
    look.blur = g_settings.hd_blur;
    look.bloom = g_settings.hd_bloom;
    look.vignette = g_settings.hd_vignette;
    look.clouds = (int)cloud_strength(scene);
    look.rain = rain_on(scene);
    look.flash = look.rain > 0 ? lightning(scene->storm, seconds()) : 0;
    look.shower = shower_on(scene);
    look.ui_scale = g_hd ? g_hd : 1;
    if (g_hd) hd_compose(fine, ui, g_back ^ 1, colors);
    return Video_PresentScene(g_window, scene, &look, (const unsigned *)shown_colors(), g_hd ? fine : ui,
                              area, &g_video);
}

static void present(HDC dc) {
    const uint32 *colors;
    static uint32 frame[MAX_W * SCREEN_H];
    BITMAPINFO info = { { sizeof(BITMAPINFOHEADER), g_width, -SCREEN_H, 1, 32, BI_RGB } };
    const uint8 *front = g_pages[g_back ^ 1];
    RECT client;
    int cw, ch, w, h, x, y, i;
    /* 4:3 like the original on a CRT. */
    int aw = g_width * 5, ah = SCREEN_H * 6;

    colors = shown_colors();
    for (i = 0; i < g_width * SCREEN_H; i++) frame[i] = colors[front[i]];
    put_art(frame, g_back ^ 1, 0);
    {
        const Scene *scene = &g_scene[g_back ^ 1];
        const uint8 *mask = g_overlay[g_back ^ 1];
        /* While the map is being drawn the weather stays, however much of it
           menus cover: they are left alone pixel by pixel. */
        int open_sky = scene->outdoor && scene->width == g_width && scene->fresh;
        /* Heard outdoors only: caves, the castle and battles are quiet. */
        if (g_storm_fight[g_back ^ 1]) open_sky = 1;  /* it thunders on */
        g_rain_level = open_sky ? rain_on(scene) + 0.4f * shower_on(scene) : 0;
        g_storm_level = open_sky && rain_on(scene) > 0 ? scene->storm : 0;      /* thunder */
        if (open_sky && (g_settings.clouds || g_rain_level > 0))
            flat_weather(frame, mask, scene);
    }
    GetClientRect(g_window, &client);
    cw = client.right;
    ch = client.bottom;
    if (cw <= 0 || ch <= 0) return;
    w = cw;
    h = cw * ah / aw;
    if (h > ch) { h = ch; w = ch * aw / ah; }
    if (g_stretch) { w = cw; h = ch; }      /* over the whole window */
    x = (cw - w) / 2;
    y = (ch - h) / 2;
    {
        RECT area;
        SetRect(&area, x, y, x + w, y + h);
        if (present_scene(front, &area)) return;
        Video_SetCells(g_width, SCREEN_H);
        if (g_hd) {
            static uint32 fine[MAX_W * HD_MAX * SCREEN_H * HD_MAX];
            hd_compose(fine, frame, g_back ^ 1, colors);
            if (Video_Present(g_window, (const unsigned *)fine, g_width * g_hd, SCREEN_H * g_hd,
                              &area, &g_video)) return;
        }
        if (Video_Present(g_window, (const unsigned *)frame, g_width, SCREEN_H, &area, &g_video)) return;
    }
    if (x > 0) { PatBlt(dc, 0, 0, x, ch, BLACKNESS); PatBlt(dc, x + w, 0, cw - x - w, ch, BLACKNESS); }
    if (y > 0) { PatBlt(dc, 0, 0, cw, y, BLACKNESS); PatBlt(dc, 0, y + h, cw, ch - y - h, BLACKNESS); }
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, x, y, w, h, 0, 0, g_width, SCREEN_H, frame, &info, DIB_RGB_COLORS, SRCCOPY);
}

static void present_now(void) {
    HDC dc = GetDC(g_window);
    present(dc);
    ReleaseDC(g_window, dc);
}

/* ---- the window ---- */

static const int SIZES[][2] = {
    { 640, 480 }, { 960, 720 }, { 1280, 720 }, { 1280, 960 }, { 1600, 900 }, { 1920, 1080 },
    { 2560, 1440 }, { 3840, 2160 } };
#define SIZE_COUNT (int)(sizeof SIZES / sizeof SIZES[0])

static MONITORINFO this_monitor(void) {
    MONITORINFO monitor = { sizeof monitor };
    GetMonitorInfo(MonitorFromWindow(g_window, MONITOR_DEFAULTTONEAREST), &monitor);
    return monitor;
}

/* The chosen size, or the largest one the monitor holds. */
static int window_size(void) {
    MONITORINFO monitor = this_monitor();
    int i = g_settings.resolution < SIZE_COUNT ? g_settings.resolution : SIZE_COUNT - 1;
    while (i > 0 && (SIZES[i][0] > monitor.rcMonitor.right - monitor.rcMonitor.left
                     || SIZES[i][1] > monitor.rcMonitor.bottom - monitor.rcMonitor.top)) i--;
    return i;
}

/* A window of the chosen size, with or without a frame, in the middle. */
static void place_window(void) {
    MONITORINFO monitor = this_monitor();
    int i = window_size();
    DWORD style = g_settings.borderless ? WS_POPUP : WS_OVERLAPPEDWINDOW;
    RECT area = g_settings.borderless ? monitor.rcMonitor : monitor.rcWork;
    RECT rect = { 0, 0, 0, 0 };
    int width, height;
    rect.right = SIZES[i][0];
    rect.bottom = SIZES[i][1];
    AdjustWindowRect(&rect, style, FALSE);
    width = rect.right - rect.left;
    height = rect.bottom - rect.top;
    if (width > area.right - area.left) width = area.right - area.left;
    if (height > area.bottom - area.top) height = area.bottom - area.top;
    ShowWindow(g_window, SW_RESTORE);
    SetWindowLong(g_window, GWL_STYLE, style | WS_VISIBLE);
    SetWindowPos(g_window, HWND_NOTOPMOST, area.left + (area.right - area.left - width) / 2,
                 area.top + (area.bottom - area.top - height) / 2, width, height, SWP_FRAMECHANGED);
}

static void toggle_fullscreen(void) {
    g_fullscreen = !g_fullscreen;
    if (g_fullscreen) {
        MONITORINFO monitor = this_monitor();
        GetWindowPlacement(g_window, &g_placement);
        SetWindowLong(g_window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(g_window, HWND_TOP, monitor.rcMonitor.left, monitor.rcMonitor.top,
                     monitor.rcMonitor.right - monitor.rcMonitor.left,
                     monitor.rcMonitor.bottom - monitor.rcMonitor.top, SWP_FRAMECHANGED);
    } else if (g_settings.borderless) {
        place_window();
    } else {                            /* back to where the player had it */
        SetWindowLong(g_window, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(g_window, &g_placement);
        SetWindowPos(g_window, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
}

/* The options menu: window, borderless window or full screen. */
static int screen_mode(void) { return g_fullscreen ? 2 : g_settings.borderless ? 1 : 0; }

static void set_screen_mode(int mode) {
    g_settings.borderless = mode == 1;
    g_settings.windowed = mode != 2;
    if (mode == 2) {
        if (!g_fullscreen) toggle_fullscreen();
    } else {
        g_fullscreen = 0;
        place_window();
    }
}

static void step_resolution(int step) {
    int i = window_size(), most;
    g_settings.resolution = SIZE_COUNT - 1;
    most = window_size();               /* the largest that fits */
    g_settings.resolution = (i + step + most + 1) % (most + 1);
    if (!g_fullscreen) place_window();
}

static const char *resolution_name(void) {
    static char text[24];
    if (g_fullscreen) {
        MONITORINFO monitor = this_monitor();
        sprintf(text, "%ld x %ld", monitor.rcMonitor.right - monitor.rcMonitor.left,
                monitor.rcMonitor.bottom - monitor.rcMonitor.top);
    } else sprintf(text, "%d x %d", SIZES[window_size()][0], SIZES[window_size()][1]);
    return text;
}

/* ---- input ---- */

static void push_key(uint8 code) {
    if (g_queue_count == 16) return;
    g_queue[(g_queue_first + g_queue_count++) & 15] = code;
}

/* Key codes are DirectInput ones: scan code, plus 0x80 for extended keys. The
   game only knows arrows, Ctrl (confirm) and Shift (cancel); the keys chosen
   in settings.ini are translated into those. */
static uint8 game_key(uint8 code) {
    static const uint8 codes[ACTION_COUNT] = { 0xC8, 0xD0, 0xCB, 0xCD, 0x1D, 0x2A };
    int a, k;
    for (a = 0; a < ACTION_COUNT; a++)
        for (k = 0; k < g_settings.controls.key_count[a]; k++)
            if (g_settings.controls.keys[a][k] == code) return codes[a];
    return 0;
}

/* A game key stays down while any of the keys that map to it is. */
static void key_event(uint8 code, int down) {
    uint8 key = game_key(code);
    int i, held = 0;
    g_physical[code] = (uint8)down;
    if (code == 0x3B) {                 /* F1: the options menu */
        if (down) g_menu_request = 1;
        return;
    }
    if (!key) return;
    for (i = 0; i < 256; i++) held |= g_physical[i] && game_key((uint8)i) == key;
    if (held && !g_keys[key]) push_key(key);
    g_keys[key] = (uint8)held;
}

static void show_preset(int preset) {
    g_preset = preset;
    if (preset) Settings_Preset(preset - 1, &g_video);
    else g_video = g_settings.video;
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    uint8 code = (uint8)(((lp >> 16) & 0x7F) | ((lp >> 24 & 1) << 7));
    switch (message) {
    case WM_SYSKEYDOWN:
        if (wp == VK_RETURN) {
            if (!(lp & 0x40000000)) toggle_fullscreen();
            return 0;
        }
        if (wp == VK_F4) break;
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_F7) {
            if (!(lp & 0x40000000)) show_preset((g_preset + 1) % (PRESET_COUNT + 1));
            return 0;
        }
        if (wp == VK_F6) {
            if (!(lp & 0x40000000)) g_classic = !g_classic;
            return 0;
        }
        if (wp == VK_F5) {
            if (!(lp & 0x40000000)) g_stretch = !g_stretch;
            return 0;
        }
        key_event(code, 1);
        return 0;
    case WM_CHAR:
        if (g_naming && !(wp == 13 && lp & 0x40000000)) {
            char byte = (char)wp;
            wchar_t wide = 0;
            if (MultiByteToWideChar(CP_ACP, 0, &byte, 1, &wide, 1) == 1) name_char(wide);
        }
        return 0;
    case WM_KEYUP:
    case WM_SYSKEYUP:
        key_event(code, 0);
        return 0;
    case WM_SETFOCUS:
#ifndef WD_TESTHOOKS                    /* tests say so themselves */
        g_focus_lost = 0;
#endif
        return 0;
    case WM_KILLFOCUS:
#ifndef WD_TESTHOOKS
        g_focus_lost = 1;
#endif
        memset(g_keys, 0, sizeof g_keys);
        memset(g_physical, 0, sizeof g_physical);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        present(dc);
        EndPaint(window, &paint);
        return 0;
    }
    case WM_CLOSE:
        /* The original quits immediately; nothing is auto-saved. */
        LOWOS_StopStreamedOutput();
        ExitProcess(0);
    case WM_SETCURSOR:
        if (g_fullscreen && LOWORD(lp) == HTCLIENT) { SetCursor(NULL); return TRUE; }
        break;
    }
    return DefWindowProc(window, message, wp, lp);
}

void TOPLEVEL LOWOS_Poll(void) {
    MSG message;
    while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessage(&message);
    }
    pump_audio();
}

uint8 TOPLEVEL LOWOS_CreateScreen(uint8 mode, LOWOS_CBREFRESH *refresh, LOWOS_CBPAUSE *pause,
                                  LOWOS_CBDESTROY *destroy, char *name, uint8 scope, uint8 flags) {
    WNDCLASSA wc = { 0 };
    RECT rect = { 0, 0, 960, 720 };
    const char *size;
    int width, height;
    (void)mode; (void)refresh; (void)pause; (void)destroy; (void)flags;
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "WarriorDragon";
    wc.hIcon = LoadIconA(wc.hInstance, MAKEINTRESOURCEA(1));      /* app.rc */
    RegisterClassA(&wc);
    size = strstr(g_cmdline, "--size=");
    if (size && sscanf(size + 7, "%dx%d", &width, &height) == 2) {
        rect.right = width;
        rect.bottom = height;
    }
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    g_window = CreateWindowA(wc.lpszClassName, name, WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                             CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left,
                             rect.bottom - rect.top, NULL, NULL, wc.hInstance, NULL);
    if (!g_window) return 0;
    if (!size) place_window();           /* --size= says otherwise */
    /* The original always started full screen; -w keeps it in a window. */
    if (scope == LOWOS_FULLSCREEN && !strstr(g_cmdline, "-w") && !g_settings.windowed)
        toggle_fullscreen();
    fit_width();
    return 1;
}

void TOPLEVEL LOWOS_DestroyScreen(void) {
    if (g_window) DestroyWindow(g_window);
    g_window = NULL;
}

void Port_OptionsMenu(void);
static void Port_PauseScreen(void);

/* How much faster than the original the game runs, in per cent. */
static int game_speed(void) {
    int s = g_settings.game_speed / 10 * 10;
    return s < 0 ? 0 : s > 50 ? 50 : s;
}

void TOPLEVEL LOWOS_EndFrame(void) {
    static uint64 next;
    uint64 step = g_frequency.QuadPart * 100 / (FPS * (100 + game_speed())), now;

    g_back ^= 1;            /* page flip: draws now go to the other buffer */
    g_art[g_back].on = 0;
    g_storm_fight[g_back] = 0;
    g_scene[g_back].fresh = 0;
    LOWOS_Poll();
#ifdef WD_TESTHOOKS
    test_frame();
#endif
    now = LOWOS_GetTimerCount();
    if (next < now || next > now + step * 2) next = now;
    while (now < next) {
        Sleep(1);
        pump_audio();
        now = LOWOS_GetTimerCount();
    }
    next += step;
    present_now();
    fit_width();           /* takes effect from the next frame */
    hd_fit();
    {
        int away = g_focus_lost && g_settings.pause_unfocused;
        pause_audio(away);
        if (away && !g_in_menu) Port_PauseScreen();
        else if (g_menu_request && !g_in_menu && !--g_menu_request) Port_OptionsMenu();
    }
}

#include "flags.h"
#define TEXT_INK 239                        /* the game's white */
#include "ingame_menu.h"
#include "files_menu.h"

uint8 TOPLEVEL LOWOS_GetDesiredMode(LOWOS_BITMASK *mask, uint16 *horizontal, uint16 *vertical) {
    (void)mask;
    if (horizontal) *horizontal = SCREEN_W;
    if (vertical) *vertical = SCREEN_H;
    return 1;               /* bytes per pixel */
}

void TOPLEVEL LOWOS_SetPalette(LOWOS_PALETTE *entries, uint32 amount, uint32 first) {
    uint32 i;
    for (i = 0; i < amount && first + i < 256; i++)
        g_rgb[first + i] = (uint32)entries[i].red << 16 | (uint32)entries[i].green << 8 | entries[i].blue;
}

void TOPLEVEL LOWOS_SetTColor(uint32 color) { g_tcolor = color; }

/* The scrolling dialog box keeps its text inside the frame. */
void Port_SetClip(int top, int bottom) { g_clip_top = top; g_clip_bottom = bottom; }
int Port_TextSpeed(void) { return g_settings.text_speed; }
int Port_ColorAid(void) { return g_settings.color_vision; }
int Port_ReduceFlashes(void) { return g_settings.reduce_flashes; }
int Port_ReduceShake(void) { return g_settings.reduce_shake; }

#include "battle_fx.h"

/* The dark of a cave with a torch: the game's circle of light `times` as wide.
   The circle is not magnified, which would magnify its dots too.  What is
   measured is how much of each ring it lets through, and the wider circle is
   dithered again pixel by pixel. */
#define RINGS 200
void Port_Darkness(const unsigned char *circle, int times) {
    static const uint8 bayer[8][8] = {
        { 0, 32, 8, 40, 2, 34, 10, 42}, {48, 16, 56, 24, 50, 18, 58, 26},
        {12, 44, 4, 36, 14, 46, 6, 38}, {60, 28, 52, 20, 62, 30, 54, 22},
        { 3, 35, 11, 43, 1, 33, 9, 41}, {51, 19, 59, 27, 49, 17, 57, 25},
        {15, 47, 7, 39, 13, 45, 5, 37}, {63, 31, 55, 23, 61, 29, 53, 21}};
    static float ring[RINGS], cx, cy, squash;
    int x, y;
    if (!squash) {
        long sx = 0, sy = 0, n = 0, all[RINGS] = {0}, lit[RINGS] = {0};
        int x0 = SCREEN_W, x1 = 0, y0 = SCREEN_H, y1 = 0;
        for (y = 0; y < SCREEN_H; y++)
            for (x = 0; x < SCREEN_W; x++)
                if (circle[y * SCREEN_W + x] == (uint8)g_tcolor) {
                    sx += x; sy += y; n++;
                    if (x < x0) x0 = x;
                    if (x > x1) x1 = x;
                    if (y < y0) y0 = y;
                    if (y > y1) y1 = y;
                }
        if (!n) return;
        cx = sx / (float)n;
        cy = sy / (float)n;
        squash = (x1 - x0 + 1) / (float)(y1 - y0 + 1);
        for (y = 0; y < SCREEN_H; y++)
            for (x = 0; x < SCREEN_W; x++) {
                float dx = x - cx, dy = (y - cy) * squash;
                int r = (int)sqrtf(dx * dx + dy * dy);
                if (r >= RINGS) continue;
                all[r]++;
                lit[r] += circle[y * SCREEN_W + x] == (uint8)g_tcolor;
            }
        for (x = 0; x < RINGS; x++) ring[x] = all[x] ? lit[x] / (float)all[x] : 0;
    }
    for (y = 0; y < SCREEN_H; y++) {
        float dy = (y - cy) * squash;
        for (x = 0; x < g_width; x++) {
            float dx = x - g_margin - cx;
            float r = sqrtf(dx * dx + dy * dy) / times;
            int i = (int)r;
            float seen = i + 1 < RINGS ? ring[i] + (ring[i + 1] - ring[i]) * (r - i) : 0;
            if (seen * 64 <= bayer[y & 7][x & 7] + .5f)
                g_pages[g_back][y * g_width + x] = circle[0];
        }
    }
}

void TOPLEVEL LOWOS_Blit(uint32 size_x, uint32 size_y, sint32 dest_x, sint32 dest_y,
                         uint32 source_x, uint32 source_y, uint32 stride, void *image,
                         uint8 flags, uint8 opacity) {
    const uint8 *source;
    uint8 *dest;
    sint32 w = (sint32)size_x, h = (sint32)size_y, x, y;
    (void)opacity;          /* alpha is not available in 8-bit mode */
    if (!image) return;
    dest_x += g_margin;
    if (dest_x < 0) { source_x -= dest_x; w += dest_x; dest_x = 0; }
    if (dest_y < g_clip_top) {
        source_y += g_clip_top - dest_y;
        h -= g_clip_top - dest_y;
        dest_y = g_clip_top;
    }
    if (w > g_width - dest_x) w = g_width - dest_x;
    if (h > g_clip_bottom - dest_y) h = g_clip_bottom - dest_y;
    if (w <= 0 || h <= 0) return;
    source = (const uint8 *)image + source_y * stride + source_x;
    dest = g_pages[g_back] + dest_y * g_width + dest_x;
    for (y = 0; y < h; y++, source += stride, dest += g_width) {
        uint8 *over = g_overlay[g_back] + (dest - g_pages[g_back]);
        if (!(flags & LOWOS_TRANSPARENT)) {
            memcpy(dest, source, w);
            memset(over, !g_world, w);
            if (g_hd) hd_erase(dest_x, dest_y + y, w);
            continue;
        }
        for (x = 0; x < w; x++)
            if (source[x] != g_tcolor) {
                dest[x] = source[x];
                over[x] = (uint8)!g_world;
                if (g_hd) hd_erase(dest_x + x, dest_y + y, 1);
            }
    }
}

LOWOS_SURFACE TOPLEVEL LOWOS_RegisterSurface(void *pixels, uint32 stride, uint32 lines, uint8 flags) {
    Surface *surface = malloc(sizeof *surface);
    if (surface) {
        surface->pixels = pixels;
        surface->stride = stride;
        surface->lines = lines;
        surface->flags = flags;
    }
    return surface;
}

void TOPLEVEL LOWOS_UnregisterSurface(LOWOS_SURFACE surface) { free(surface); }

void TOPLEVEL LOWOS_BlitRegistered(uint32 size_x, uint32 size_y, sint32 dest_x, sint32 dest_y,
                                   uint32 source_x, uint32 source_y, LOWOS_SURFACE handle) {
    Surface *s = handle;
    if (!s) return;
    LOWOS_Blit(size_x, size_y, dest_x, dest_y, source_x, source_y, s->stride, s->pixels,
               s->flags, 255);
}

/* ---- keyboard ---- */

uint8 TOPLEVEL LOWOS_InitKeyboard(void) { return TRUE; }
void TOPLEVEL LOWOS_FreeKeyboard(void) {}
void TOPLEVEL LOWOS_ClearKeyboard(void) { g_queue_count = 0; }

uint8 TOPLEVEL LOWOS_GetKey(void) {
    uint8 code;
    LOWOS_Poll();
    if (!g_queue_count) return 0;
    code = g_queue[g_queue_first];
    g_queue_first = (g_queue_first + 1) & 15;
    g_queue_count--;
    return code;
}

uint8 TOPLEVEL LOWOS_GetKeyState(uint8 code) {
    LOWOS_Poll();
    return g_keys[code];
}

/* ---- controllers: bits 1 up, 2 down, 4 left, 8 right, 16 confirm, 32 cancel ---- */

typedef DWORD WINAPI GetPadState(DWORD user, XINPUT_STATE *state);
static GetPadState *g_pad_state;            /* XInput: Xbox-style controllers */
static int g_pads;                          /* bit mask of connected ones */

uint8 TOPLEVEL LOWOS_InitJoystick(uint8 id) {
    static const char *const libraries[] = { "xinput1_4.dll", "xinput9_1_0.dll" };
    JOYINFOEX info = { sizeof info, JOY_RETURNALL };
    HMODULE library = NULL;
    int i;
    for (i = 0; i < 2 && !library; i++) library = LoadLibraryA(libraries[i]);
    if (library) g_pad_state = (GetPadState *)GetProcAddress(library, "XInputGetState");
    g_have_joy = joyGetPosEx(id, &info) == JOYERR_NOERROR;
    return TRUE;                            /* a controller may be plugged in later */
}

void TOPLEVEL LOWOS_FreeJoystick(uint8 id) { (void)id; g_have_joy = 0; }

static uint32 xinput_bits(void) {
    static DWORD scanned;
    XINPUT_STATE pad;
    uint32 state = 0;
    DWORD i, now = GetTickCount();
    int rescan = !scanned || now - scanned > 2000;

    if (!g_pad_state) return 0;
    if (rescan) scanned = now;
    for (i = 0; i < 4; i++) {
        WORD b;
        int a;
        /* Asking about empty slots is slow, so do it only now and then. */
        if (!rescan && !(g_pads & 1 << i)) continue;
        if (g_pad_state(i, &pad) != ERROR_SUCCESS) { g_pads &= ~(1 << i); continue; }
        g_pads |= 1 << i;
        b = pad.Gamepad.wButtons;
        /* The left stick always moves; buttons follow settings.ini. */
        if (pad.Gamepad.sThumbLY > 16000) state |= 1;
        if (pad.Gamepad.sThumbLY < -16000) state |= 2;
        if (pad.Gamepad.sThumbLX < -16000) state |= 4;
        if (pad.Gamepad.sThumbLX > 16000) state |= 8;
        for (a = 0; a < ACTION_COUNT; a++)
            if (b & g_settings.controls.pad[a]) state |= 1 << a;
    }
    return state;
}

/* Other controllers, through the old Windows joystick interface. */
static uint32 joystick_bits(uint8 id) {
    JOYINFOEX info = { sizeof info, JOY_RETURNALL };
    uint32 state = 0;
    if (!g_have_joy || joyGetPosEx(id, &info) != JOYERR_NOERROR) return 0;
    if (info.dwYpos < 0x4000) state |= 1;
    if (info.dwYpos > 0xC000) state |= 2;
    if (info.dwXpos < 0x4000) state |= 4;
    if (info.dwXpos > 0xC000) state |= 8;
    if (info.dwPOV != JOY_POVCENTERED) {
        if (info.dwPOV >= 31500 || info.dwPOV <= 4500) state |= 1;
        else if (info.dwPOV >= 13500 && info.dwPOV <= 22500) state |= 2;
        else if (info.dwPOV > 22500) state |= 4;
        else state |= 8;
    }
    if (info.dwButtons & 1) state |= 16;
    if (info.dwButtons & 2) state |= 32;
    return state;
}

uint32 TOPLEVEL LOWOS_GetJoyState(uint8 id) {
    uint32 state;
    if (GetForegroundWindow() != g_window) return 0;
    state = xinput_bits();
    return g_pads ? state : joystick_bits(id);
}

/* Newly pressed bits since the previous call. */
uint8 TOPLEVEL LOWOS_GetJoyEvent(uint8 id) {
    uint32 state = LOWOS_GetJoyState(id);
    uint32 pressed = state & ~g_joy_previous;
    g_joy_previous = state;
    return (uint8)pressed;
}

void TOPLEVEL LOWOS_ClearJoystick(uint8 id) { g_joy_previous = LOWOS_GetJoyState(id); }

/* ---- start-up ---- */

char *TOPLEVEL LOWOS_GetCommandLine(void) { return g_cmdline; }

void TOPLEVEL LOWOS_Initialize(void) { QueryPerformanceFrequency(&g_frequency); }

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR cmdline, int show) {
    char path[MAX_PATH], *slash;
    (void)instance; (void)previous; (void)show;
    g_cmdline = cmdline;
    /* Data and adventure logs live next to the executable. */
    if (GetModuleFileNameA(NULL, path, sizeof path) && (slash = strrchr(path, '\\'))) {
        *slash = 0;
        SetCurrentDirectoryA(path);
    }
    if (GetFileAttributesA("wdragon.dat") == INVALID_FILE_ATTRIBUTES) {
        MessageBoxA(NULL, "wdragon.dat was not found next to the game.", "Warrior Dragon", MB_OK);
        return 1;
    }
    SetProcessDPIAware();
    timeBeginPeriod(1);
    LOWOS_Initialize();
#ifdef WD_TESTHOOKS
    test_load();
    SetUnhandledExceptionFilter(test_crash);
#endif
    Settings_Load(&g_settings);
    I18N_Init(g_cmdline, g_settings.language);
    g_classic = g_settings.classic || strstr(g_cmdline, "--4x3") != NULL;
    g_stretch = g_settings.stretch;
    g_video = g_settings.video;
    if (strstr(g_cmdline, "--hd2d")) g_settings.hd2d = 1;
    if (strstr(g_cmdline, "--storm")) g_force_storm = 1;
    if (strstr(g_cmdline, "--shower")) g_force_shower = 1;
    if (strstr(g_cmdline, "--filter="))
        show_preset(Settings_PresetByName(strstr(g_cmdline, "--filter=") + 9) + 1);
    StartApplication();
    timeEndPeriod(1);
    return 0;
}
