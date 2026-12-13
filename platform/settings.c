#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "settings.h"

static const char *const ACTIONS[ACTION_COUNT] = { "up", "down", "left", "right", "confirm", "cancel" };
static const char *const PRESETS[PRESET_COUNT] = { "sharp", "glow", "scanlines", "crt", "monitor", "lcd" };

/* scanlines, mask, strength, size, curvature, vignette, softness, glow, grid */
static const VideoSettings VALUES[PRESET_COUNT] = {
    { 0, MASK_NONE, 50, 0, 0, 0, 0, 0, 0 },
    { 0, MASK_NONE, 50, 0, 0, 0, 0, 55, 0 },
    { 40, MASK_NONE, 50, 0, 0, 0, 0, 0, 0 },
    { 35, MASK_SLOT, 30, 0, 12, 15, 0, 50, 0 },
    { 30, MASK_GRILLE, 25, 0, 0, 10, 0, 40, 0 },
    { 0, MASK_NONE, 50, 0, 0, 0, 0, 0, 50 },
};

void Settings_Preset(int preset, VideoSettings *video) {
    *video = VALUES[preset >= 0 && preset < PRESET_COUNT ? preset : 0];
}

int Settings_PresetByName(const char *name) {
    int i;
    for (i = 0; i < PRESET_COUNT; i++)
        if (!strncmp(name, PRESETS[i], strlen(PRESETS[i]))) return i;
    return -1;
}

void Settings_DefaultControls(Controls *c) {
    static const unsigned char keys[ACTION_COUNT][MAX_KEYS] = {
        { 0xC8, 0x11, 0x48 },                       /* up arrow, W, keypad 8 */
        { 0xD0, 0x1F, 0x50 },                       /* down arrow, S, keypad 2 */
        { 0xCB, 0x1E, 0x4B },                       /* left arrow, A, keypad 4 */
        { 0xCD, 0x20, 0x4D },                       /* right arrow, D, keypad 6 */
        { 0x1D, 0x9D, 0x1C, 0x9C, 0x39, 0x2C, 0x12 },   /* Ctrl, Enter, Space, Z, E */
        { 0x2A, 0x36, 0x01, 0x2D, 0x0E },           /* Shift, Esc, X, Backspace */
    };
    int a;
    memset(c, 0, sizeof *c);
    for (a = 0; a < ACTION_COUNT; a++) {
        memcpy(c->keys[a], keys[a], MAX_KEYS);
        while (c->key_count[a] < MAX_KEYS && keys[a][c->key_count[a]]) c->key_count[a]++;
    }
    c->pad[ACTION_UP] = 0x0001;
    c->pad[ACTION_DOWN] = 0x0002;
    c->pad[ACTION_LEFT] = 0x0004;
    c->pad[ACTION_RIGHT] = 0x0008;
    c->pad[ACTION_CONFIRM] = 0x1000 | 0x4000 | 0x0010;      /* A, X, Start */
    c->pad[ACTION_CANCEL] = 0x2000 | 0x8000 | 0x0020;       /* B, Y, Back */
}

typedef struct { const char *name; size_t offset; int most; } Field;
#define FIELD(name, most) { #name, offsetof(VideoSettings, name), most }
#include <stddef.h>
static const Field FIELDS[] = {
    FIELD(scanlines, 100), FIELD(mask, MASK_COUNT - 1), FIELD(mask_strength, 100),
    FIELD(mask_size, 4), FIELD(curvature, 100), FIELD(vignette, 100), FIELD(softness, 100),
    FIELD(glow, 100), FIELD(grid, 100),
};
#define FIELD_COUNT (int)(sizeof FIELDS / sizeof FIELDS[0])

static const struct { const char *name; size_t offset; int usual; } EXTRA[] = {
    { "weather", offsetof(Settings, weather), 0 },
    { "box_colour", offsetof(Settings, box_colour), 0 },
    { "readable_font", offsetof(Settings, readable_font), 0 },
    { "hd2d", offsetof(Settings, hd2d), 0 },
    { "hd_camera", offsetof(Settings, hd_camera), 30 },
    { "hd_blur", offsetof(Settings, hd_blur), 30 },
    { "hd_bloom", offsetof(Settings, hd_bloom), 40 },
    { "hd_vignette", offsetof(Settings, hd_vignette), 30 },
    { "clouds", offsetof(Settings, clouds), 55 },
    { "storm_rain", offsetof(Settings, rain), 100 },
    { "lightning", offsetof(Settings, lightning), 70 },
    { "storm_sound", offsetof(Settings, storm_sound), 70 },
    { "sun_shower", offsetof(Settings, sun_shower), 0 },
    { "windowed", offsetof(Settings, windowed), 0 },
    { "borderless", offsetof(Settings, borderless), 0 },
    { "resolution", offsetof(Settings, resolution), 1 },
    { "classic_4x3", offsetof(Settings, classic), 0 },
    { "stretch", offsetof(Settings, stretch), 0 },
    { "pause_in_background", offsetof(Settings, pause_unfocused), 1 },
    { "text_speed", offsetof(Settings, text_speed), 2 },
    { "game_speed", offsetof(Settings, game_speed), 0 },
    { "color_vision", offsetof(Settings, color_vision), 0 },
    { "color_strength", offsetof(Settings, color_strength), 100 },
    { "reduce_flashes", offsetof(Settings, reduce_flashes), 0 },
    { "reduce_shake", offsetof(Settings, reduce_shake), 0 },
};
#define EXTRA_COUNT (int)(sizeof EXTRA / sizeof EXTRA[0])
#define EXTRA_VALUE(settings, i) (*(int *)((char *)(settings) + EXTRA[i].offset))

/* The weather comes as one piece: its parts are not adjusted one by one. */
void Settings_ApplyWeather(Settings *s) {
    s->clouds = s->weather ? 55 : 0;
    s->rain = s->weather ? 100 : 0;
    s->lightning = s->weather ? 70 : 0;
    s->storm_sound = s->weather ? 70 : 0;
    s->sun_shower = s->weather ? 60 : 0;
}

void Settings_Default(Settings *settings) {
    int i;
    Settings_Preset(PRESET_SHARP, &settings->video);
    Settings_DefaultControls(&settings->controls);
    for (i = 0; i < EXTRA_COUNT; i++) EXTRA_VALUE(settings, i) = EXTRA[i].usual;
    Settings_ApplyWeather(settings);
    settings->language[0] = 0;
    settings->saved_screen = 0;
}

void Settings_Load(Settings *settings) {
    FILE *f;
    char line[256], *value;
    int i, a;

    Settings_Default(settings);
    if ((f = fopen("settings.ini", "r")) == NULL) return;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if ((value = strchr(line, '=')) == NULL) continue;
        *value++ = 0;
        if (!strcmp(line, "windowed")) settings->saved_screen = 1;
        if (!strcmp(line, "language")) snprintf(settings->language, sizeof settings->language, "%.15s", value);
        for (i = 0; i < EXTRA_COUNT; i++) {
            if (strcmp(line, EXTRA[i].name)) continue;
            a = atoi(value);
            EXTRA_VALUE(settings, i) = a < 0 ? 0 : a > 100 ? 100 : a;
        }
        for (i = 0; i < FIELD_COUNT; i++) {
            if (strcmp(line, FIELDS[i].name)) continue;
            a = atoi(value);
            *(int *)((char *)&settings->video + FIELDS[i].offset) =
                a < 0 ? 0 : a > FIELDS[i].most ? FIELDS[i].most : a;
        }
        for (a = 0; a < ACTION_COUNT; a++) {
            Controls *c = &settings->controls;
            if (!strncmp(line, "key_", 4) && !strcmp(line + 4, ACTIONS[a])) {
                const char *p = value;
                c->key_count[a] = 0;
                while (*p && c->key_count[a] < MAX_KEYS) {
                    char *end;
                    unsigned long code = strtoul(p, &end, 16);
                    if (end == p) break;
                    if (code && code < 256) c->keys[a][c->key_count[a]++] = (unsigned char)code;
                    p = *end == ',' ? end + 1 : end;
                }
            } else if (!strncmp(line, "pad_", 4) && !strcmp(line + 4, ACTIONS[a])) {
                c->pad[a] = (unsigned short)strtoul(value, NULL, 16);
            }
        }
    }
    fclose(f);
    settings->hd2d = 0;     /* HD-2D is set aside for now: no menu or key turns it on */
    /* Never leave an action without any key: the game would be stuck. */
    {
        Controls defaults;
        Settings_DefaultControls(&defaults);
        for (a = 0; a < ACTION_COUNT; a++)
            if (!settings->controls.key_count[a]) {
                memcpy(settings->controls.keys[a], defaults.keys[a], MAX_KEYS);
                settings->controls.key_count[a] = defaults.key_count[a];
            }
    }
    Settings_ApplyWeather(settings);
}

int Settings_Save(const Settings *settings) {
    FILE *f = fopen("settings.ini", "w");
    int i, a, k;
    if (!f) return 0;
    for (i = 0; i < EXTRA_COUNT; i++)
        fprintf(f, "%s=%d\n", EXTRA[i].name, EXTRA_VALUE(settings, i));
    fprintf(f, "language=%s\n", settings->language);
    for (i = 0; i < FIELD_COUNT; i++)
        fprintf(f, "%s=%d\n", FIELDS[i].name,
                *(const int *)((const char *)&settings->video + FIELDS[i].offset));
    for (a = 0; a < ACTION_COUNT; a++) {
        fprintf(f, "key_%s=", ACTIONS[a]);
        for (k = 0; k < settings->controls.key_count[a]; k++)
            fprintf(f, "%s%02X", k ? "," : "", settings->controls.keys[a][k]);
        fprintf(f, "\npad_%s=%04X\n", ACTIONS[a], settings->controls.pad[a]);
    }
    return !fclose(f);
}

/* "Daltonisation": work out what the eye loses (Machado et al. 2009, full
   severity) and hand that difference to the colours it still tells apart. */
unsigned Color_Correct(unsigned rgb, int vision, int strength) {
    static const float seen[3][3][3] = {
        { { 0.152286f, 1.052583f, -0.204868f }, { 0.114503f, 0.786281f, 0.099216f },
          { -0.003882f, -0.048116f, 1.051998f } },
        { { 0.367322f, 0.860646f, -0.227968f }, { 0.280085f, 0.672501f, 0.047413f },
          { -0.011820f, 0.042940f, 0.968881f } },
        { { 1.255528f, -0.076749f, -0.178779f }, { -0.078411f, 0.930809f, 0.147602f },
          { 0.004733f, 0.691367f, 0.303900f } } };
    static const float moved[3][3][3] = {
        { { 0, 0, 0 }, { 0.7f, 1, 0 }, { 0.7f, 0, 1 } },
        { { 0, 0, 0 }, { 0.7f, 1, 0 }, { 0.7f, 0, 1 } },
        { { 1, 0, 0.7f }, { 0, 1, 0.7f }, { 0, 0, 0 } } };
    float c[3], lost[3], v;
    unsigned out = 0;
    int i, k;
    if (vision < 1 || vision > 3) return rgb;
    for (i = 0; i < 3; i++) c[i] = (float)pow((rgb >> (16 - 8 * i) & 255) / 255.0, 2.2);
    for (i = 0; i < 3; i++) {
        lost[i] = c[i];
        for (k = 0; k < 3; k++) lost[i] -= seen[vision - 1][i][k] * c[k];
    }
    for (i = 0; i < 3; i++) {
        v = c[i];
        for (k = 0; k < 3; k++) v += moved[vision - 1][i][k] * lost[k] * strength / 100.0f;
        v = v < 0 ? 0 : v > 1 ? 1 : v;
        out |= (unsigned)(pow(v, 1 / 2.2) * 255 + 0.5) << (16 - 8 * i);
    }
    return out;
}
