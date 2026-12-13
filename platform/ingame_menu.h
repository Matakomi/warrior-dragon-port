/* The options menu inside the game: screen, filters, weather and language.
   Included by lowos_win32.c. Opened from the title and pause menus or with F1;
   the game stands still behind it, and every change shows and is saved at once. */

#include "../src/GFXUTILS/EXTERN.H"
#include "text.h"

void DrawDialogFrame(uint32 x, uint32 y, uint32 width, uint32 height);   /* GE2D */
void Port_GamePalette(void);                                              /* GE2D */

enum { PAGE_MAIN, PAGE_VIDEO, PAGE_FILTERS, PAGE_HD, PAGE_GAMEPLAY, PAGE_ACCESS,
       PAGE_CHEATS, PAGE_COUNT };
enum { ITEM_WEATHER, ITEM_BOX, ITEM_PAGE, ITEM_BACK, ITEM_LANGUAGE, ITEM_FONT, ITEM_FULL, ITEM_WIDE, ITEM_SQUARE,
       ITEM_AWAY, ITEM_SPEED, ITEM_GAMESPEED, ITEM_PRESET, ITEM_MASK, ITEM_HD2D, ITEM_PERCENT, ITEM_PHOSPHOR,
       ITEM_COLOR, ITEM_FLASH, ITEM_SHAKE, ITEM_RESOLUTION,
       ITEM_CHEAT };

typedef struct {
    int kind;
    const char *label;                  /* English: also the translation key */
    size_t offset;                      /* into Settings, for percentages */
    int page;                           /* for ITEM_PAGE */
} MenuItem;

#define PERCENT(label, member) { ITEM_PERCENT, label, offsetof(Settings, member), 0 }
#define BACK { ITEM_BACK, "Back", 0, 0 }

static const MenuItem MAIN_ITEMS[] = {
    { ITEM_PAGE, "Video", 0, PAGE_VIDEO },
    { ITEM_PAGE, "Gameplay", 0, PAGE_GAMEPLAY }, { ITEM_PAGE, "Accessibility", 0, PAGE_ACCESS },
    { ITEM_LANGUAGE, "Language" }, 
#ifndef WD_RELEASE
    { ITEM_PAGE, "Cheats", 0, PAGE_CHEATS },
#endif
    BACK };
static const MenuItem CHEAT_ITEMS[] = {      /* the offset is the cheat's number */
    { ITEM_CHEAT, "Infinite HP", CHEAT_HP }, { ITEM_CHEAT, "One hit kills", CHEAT_KILL },
    { ITEM_CHEAT, "Max gold", CHEAT_GOLD }, { ITEM_CHEAT, "Walk through walls", CHEAT_WALLS },
    { ITEM_CHEAT, "Light in caves", CHEAT_LIGHT }, { ITEM_CHEAT, "No random battles", CHEAT_NO_FIGHTS },
    { ITEM_CHEAT, "XP x5", CHEAT_XP }, BACK };
static const MenuItem ACCESS_ITEMS[] = {
    { ITEM_COLOR, "Colour blindness" }, PERCENT("Correction strength", color_strength),
    { ITEM_FLASH, "Reduce flashing" }, { ITEM_SHAKE, "Reduce shaking" }, { ITEM_FONT, "Font" },
    { ITEM_BOX, "Box colour" }, BACK };
static const MenuItem VIDEO_ITEMS[] = {
    { ITEM_FULL, "Screen mode" }, { ITEM_RESOLUTION, "Resolution" }, { ITEM_WIDE, "Widescreen" },
    { ITEM_SQUARE, "Aspect ratio" }, { ITEM_PAGE, "Filters", 0, PAGE_FILTERS },
    { ITEM_WEATHER, "Weather" }, BACK };
static const MenuItem GAMEPLAY_ITEMS[] = {
    { ITEM_GAMESPEED, "Game speed" }, { ITEM_SPEED, "Text speed" }, { ITEM_AWAY, "Pause in background" }, BACK };
static const MenuItem FILTER_ITEMS[] = {
    { ITEM_PRESET, "Preset" }, PERCENT("Scanlines", video.scanlines), { ITEM_MASK, "Mask" },
    PERCENT("Mask strength", video.mask_strength), { ITEM_PHOSPHOR, "Phosphor size" },
    PERCENT("Curvature", video.curvature), PERCENT("Dark edges", video.vignette),
    PERCENT("Softness", video.softness), PERCENT("Bloom", video.glow),
    PERCENT("LCD grid", video.grid), BACK };
static const MenuItem HD_ITEMS[] = {
    { ITEM_HD2D, "HD-2D" }, PERCENT("Camera height", hd_camera), PERCENT("Blur", hd_blur),
    PERCENT("Bloom", hd_bloom), PERCENT("Dark edges", hd_vignette), BACK };

#define LIST(items) items, (int)(sizeof items / sizeof items[0])
static const struct { const char *title; const MenuItem *items; int count; } PAGES[PAGE_COUNT] = {
    { "Options", LIST(MAIN_ITEMS) }, { "Video", LIST(VIDEO_ITEMS) },
    { "Filters", LIST(FILTER_ITEMS) }, { "HD-2D", LIST(HD_ITEMS) },
    { "Gameplay", LIST(GAMEPLAY_ITEMS) }, { "Accessibility", LIST(ACCESS_ITEMS) },
    { "Cheats", LIST(CHEAT_ITEMS) } };

#define MENU_X 44
#define MENU_Y 24
#define MENU_W 232
#define MENU_H 148                      /* small enough to see the effects behind */
#define MENU_ROWS 10

/* ---- languages: English and whatever is in lang\ ---- */

static char g_languages[32][16];
static int g_language_count;

static void find_languages(void) {
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA("lang\\*.txt", &found);
    strcpy(g_languages[0], "en");
    g_language_count = 1;
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        char *dot = strrchr(found.cFileName, '.');
        if (dot) *dot = 0;
        if (strlen(found.cFileName) < 16 && g_language_count < 32 && _stricmp(found.cFileName, "en"))
            strcpy(g_languages[g_language_count++], found.cFileName);
    } while (FindNextFileA(search, &found));
    FindClose(search);
}

static const char *language_name(const char *code) {
    static const char *const names[][2] = {
        { "en", "English" }, { "pt-BR", "Portugu\xC3\xAAs" }, { "fr", "Fran\xC3\xA7""ais" },
        { "it", "Italiano" }, { "de", "Deutsch" }, { "es-ES", "Espa\xC3\xB1ol" },
        { "es-419", "Espa\xC3\xB1ol LA" }, { "cs", "\xC4\x8C""e\xC5\xA1tina" }, { "hu", "Magyar" },
        { "pl", "Polski" }, { "tr", "T\xC3\xBCrk\xC3\xA7""e" } };
    int i;
    for (i = 0; i < (int)(sizeof names / sizeof names[0]); i++)
        if (!_stricmp(code, names[i][0])) return names[i][1];
    return code;
}

/* ---- values ---- */

static int current_preset(void) {
    int i;
    for (i = 0; i < PRESET_COUNT; i++) {
        VideoSettings preset;
        Settings_Preset(i, &preset);
        if (!memcmp(&preset, &g_settings.video, sizeof preset)) break;
    }
    return i;                           /* PRESET_COUNT: the player's own mix */
}

static const char *item_value(const MenuItem *item) {
    static const char *const presets[] = { "Sharp", "Bloom", "Scanlines", "CRT TV", "CRT monitor",
                                           "LCD", "Custom" };
    static const char *const masks[] = { "None", "Slots", "Stripes", "Dots" };
    static char text[24];
    int on, i_font;
    switch (item->kind) {
    case ITEM_LANGUAGE: return language_name(I18N_Language());
    case ITEM_FONT: {
        static const char *const fonts[] = { "Original", "Type 2", "OpenDyslexic", "Arial" };
        i_font = g_settings.readable_font % 4;
        return i_font >= 2 ? fonts[i_font] : T(fonts[i_font]);
    }
    case ITEM_FULL: {
        static const char *const modes[] = { "Window", "Borderless", "Full screen" };
        return T(modes[screen_mode()]);
    }
    case ITEM_RESOLUTION: return resolution_name();
    case ITEM_WIDE: on = !g_classic; break;
    case ITEM_SQUARE: return T(g_stretch ? "Fit to screen" : "Original");
    case ITEM_WEATHER: on = g_settings.weather; break;
    case ITEM_BOX: {
        static const char *const colours[] = { "Blue", "Black", "White" };
        return T(colours[g_settings.box_colour % 3]);
    }
    case ITEM_HD2D: on = g_settings.hd2d; break;
    case ITEM_FLASH: on = g_settings.reduce_flashes; break;
    case ITEM_CHEAT: on = g_cheats[item->offset]; break;
    case ITEM_SHAKE: on = g_settings.reduce_shake; break;
    case ITEM_COLOR: {
        static const char *const kinds[] = { "Off", "Protanopia", "Deuteranopia", "Tritanopia" };
        return T(kinds[g_settings.color_vision & 3]);
    }
    case ITEM_PRESET: return T(presets[current_preset()]);
    case ITEM_SPEED: {
        static const char *const speeds[] = { "Slow", "Medium", "Fast", "Instant" };
        return T(speeds[g_settings.text_speed & 3]);
    }
    case ITEM_AWAY: on = g_settings.pause_unfocused; break;
    case ITEM_GAMESPEED:
        sprintf(text, "+%d%%", game_speed());
        return text;
    case ITEM_MASK: return T(masks[g_settings.video.mask]);
    case ITEM_PHOSPHOR:
        if (!g_settings.video.mask_size) return "auto";
        sprintf(text, "%d px", g_settings.video.mask_size);
        return text;
    case ITEM_PERCENT:
        sprintf(text, "%d%%", *(int *)((char *)&g_settings + item->offset));
        return text;
    default: return "";
    }
    return T(on ? "On" : "Off");
}

/* Left or right on an item; confirm counts as right. */
static void change_item(const MenuItem *item, int step) {
    int i, *value;
    switch (item->kind) {
    case ITEM_LANGUAGE:
        for (i = 0; i < g_language_count && _stricmp(g_languages[i], I18N_Language()); i++) {}
        i = (i + step + g_language_count) % g_language_count;
        I18N_SetLanguage(g_languages[i]);
        strcpy(g_settings.language, g_languages[i]);
        break;
    case ITEM_FONT:
        g_settings.readable_font = (g_settings.readable_font + step + 4) % 4;
        GameFont_Reload();
        break;
    case ITEM_AWAY: g_settings.pause_unfocused = !g_settings.pause_unfocused; break;
    case ITEM_FULL: set_screen_mode((screen_mode() + step + 3) % 3); break;
    case ITEM_RESOLUTION: step_resolution(step); break;
    case ITEM_WIDE: g_classic = !g_classic; g_settings.classic = g_classic; break;
    case ITEM_WEATHER: g_settings.weather = !g_settings.weather; Settings_ApplyWeather(&g_settings); break;
    case ITEM_BOX: g_settings.box_colour = (g_settings.box_colour + step + 3) % 3; break;
    case ITEM_SQUARE: g_stretch = !g_stretch; g_settings.stretch = g_stretch; break;
    case ITEM_HD2D: g_settings.hd2d = !g_settings.hd2d; break;
    case ITEM_FLASH: g_settings.reduce_flashes = !g_settings.reduce_flashes; break;
    case ITEM_CHEAT: g_cheats[item->offset] = !g_cheats[item->offset]; break;
    case ITEM_SHAKE: g_settings.reduce_shake = !g_settings.reduce_shake; break;
    case ITEM_COLOR: g_settings.color_vision = (g_settings.color_vision + step + 4) % 4; break;
    case ITEM_SPEED: g_settings.text_speed = (g_settings.text_speed + step + 4) % 4; break;
    case ITEM_GAMESPEED:                /* goes round: 0, 10 ... 50 */
        g_settings.game_speed = ((game_speed() / 10 + step + 6) % 6) * 10;
        break;
    case ITEM_PRESET:
        i = (current_preset() + step + PRESET_COUNT) % PRESET_COUNT;
        Settings_Preset(i, &g_settings.video);
        break;
    case ITEM_MASK:
        g_settings.video.mask = (g_settings.video.mask + step + MASK_COUNT) % MASK_COUNT;
        break;
    case ITEM_PHOSPHOR:
        g_settings.video.mask_size = (g_settings.video.mask_size + step + 5) % 5;
        break;
    case ITEM_PERCENT:
        value = (int *)((char *)&g_settings + item->offset);
        i = *value + step * 5;
        *value = i < 0 ? 0 : i > 100 ? 100 : i;
        break;
    default: return;
    }
    show_preset(0);                     /* the picture follows the settings */
    Settings_Save(&g_settings);
}

/* ---- drawing ---- */

static void menu_text(const char *s, int x, int y, int flags) {
    GFXUTILS_WriteTextToScreen(GameFont_Current(), x, y, 0, 0, 0, 0, (char *)s, (uint8)flags, 0);
}

static void menu_pointer(int x, int y) {
    static uint8 arrow[7][4] = {        /* the game's white ink, 255 is clear */
        { 239, 255, 255, 255 }, { 239, 239, 255, 255 }, { 239, 239, 239, 255 }, { 239, 239, 239, 239 },
        { 239, 239, 239, 255 }, { 239, 239, 255, 255 }, { 239, 255, 255, 255 } };
    LOWOS_Blit(4, 7, x, y, 0, 0, 4, arrow, LOWOS_TRANSPARENT, 0);
}

static void draw_menu(int page, int row, int first) {
    int i;
    /* wider where the words are long */
    int w = page == PAGE_GAMEPLAY || page == PAGE_ACCESS ? 308 : MENU_W, x = (320 - w) / 2;
    DrawDialogFrame(x, MENU_Y, w, MENU_H);
    menu_text(T(PAGES[page].title), 160, MENU_Y + 8, GFXFF_CENTERED);
    for (i = first; i < PAGES[page].count && i < first + MENU_ROWS; i++) {
        const MenuItem *item = &PAGES[page].items[i];
        int y = MENU_Y + 24 + (i - first) * 12;
        if (i == row)
            menu_pointer(x + 8, y);
        menu_text(T(item->label), x + 16, y, 0);
        menu_text(item_value(item), x + w - 12, y, GFXFF_RIGHT);
    }
}

/* ---- the loop ---- */

/* A copy of the screen that was showing, so the menu is drawn over it. */
static uint8 g_under_pages[2][MAX_W * SCREEN_H], g_under_overlay[2][MAX_W * SCREEN_H];
static Scene g_under_scene[2];
static uint16 g_under_ink[2][MAX_W * HD_MAX * SCREEN_H * HD_MAX];
static int g_under_hd;

static void lay_under(int front, int width) {
    int y, shift = (g_width - width) / 2;       /* widescreen may change meanwhile */
    int from = shift < 0 ? -shift : 0, to = shift > 0 ? shift : 0;
    int count = width < g_width ? width : g_width;
    memset(g_pages[g_back], 0, g_width * SCREEN_H);
    memset(g_overlay[g_back], 0, g_width * SCREEN_H);
    for (y = 0; y < SCREEN_H; y++) {
        memcpy(g_pages[g_back] + y * g_width + to, g_under_pages[front] + y * width + from, count);
        memcpy(g_overlay[g_back] + y * g_width + to, g_under_overlay[front] + y * width + from, count);
    }
    memset(g_ink[g_back], 0, sizeof g_ink[0]);
    if (g_hd && g_hd == g_under_hd)
        for (y = 0; y < SCREEN_H * g_hd; y++)
            memcpy(g_ink[g_back] + (size_t)y * g_width * g_hd + to * g_hd,
                   g_under_ink[front] + (size_t)y * width * g_hd + from * g_hd,
                   (size_t)count * g_hd * sizeof(uint16));
    g_scene[g_back] = g_under_scene[front];
}

/* The frozen screen behind the menu and the pause box. */
static int g_under_back, g_under_width;
static uint64 g_under_since;

static void freeze(void) {
    g_in_menu = 1;
    g_under_back = g_back;
    g_under_width = g_width;
    g_under_since = LOWOS_GetTimerCount();
    memcpy(g_under_pages, g_pages, sizeof g_pages);
    memcpy(g_under_overlay, g_overlay, sizeof g_overlay);
    memcpy(g_under_scene, g_scene, sizeof g_scene);
    memcpy(g_under_ink, g_ink, sizeof g_ink);
    g_under_hd = g_hd;
}

/* Put the pages back as the game left them, and forget the time spent. */
static void thaw(void) {
    if (g_under_width == g_width) {
        memcpy(g_pages, g_under_pages, sizeof g_pages);
        memcpy(g_overlay, g_under_overlay, sizeof g_overlay);
        memcpy(g_scene, g_under_scene, sizeof g_scene);
        if (g_hd == g_under_hd) memcpy(g_ink, g_under_ink, sizeof g_ink);
        else hd_clear();
    }
    g_back = g_under_back;
    g_paused_ticks += LOWOS_GetTimerCount() - g_under_since;
    g_in_menu = 0;
    LOWOS_ClearKeyboard();
    LOWOS_ClearJoystick(0);
}

/* Shown while another window is in front. */
static void Port_PauseScreen(void) {
    freeze();
    while (g_focus_lost && g_settings.pause_unfocused) {
        lay_under(g_under_back ^ 1, g_under_width);
        DrawDialogFrame(112, 84, 96, 32);
        menu_text(T("Paused"), 160, 96, GFXFF_CENTERED);
        LOWOS_EndFrame();
        Sleep(20);
    }
    pause_audio(0);
    thaw();
}

static int g_first_page;                    /* PAGE_MAIN, but for the intro */

void Port_OptionsMenu(void) {
    int page = g_first_page, row = 0, first = 0;
    if (g_in_menu) return;
    freeze();
    g_menu_request = 0;
    find_languages();
    LOWOS_ClearKeyboard();
    LOWOS_ClearJoystick(0);
    for (;;) {
        const MenuItem *item;
        uint8 key = LOWOS_GetKey(), pad = LOWOS_GetJoyEvent(0);
        int count = PAGES[page].count, leave = 0;
        item = &PAGES[page].items[row];
        if (key == 0xC8 || pad & 1) row = (row + count - 1) % count;
        else if (key == 0xD0 || pad & 2) row = (row + 1) % count;
        else if (key == 0xCB || pad & 4) change_item(item, -1);
        else if (key == 0xCD || pad & 8) change_item(item, 1);
        else if (key == 0x1D || pad & 16) {
            if (item->kind == ITEM_PAGE) { page = item->page; row = first = 0; }
            else if (item->kind == ITEM_BACK) leave = 1;
            else change_item(item, 1);
        } else if (key == 0x2A || pad & 32) leave = 1;
        if (leave) {
            if (page == PAGE_MAIN || page == g_first_page) break;
            {                           /* to the page that leads here */
                int up, at, from = page;
                for (up = 0; up < PAGE_COUNT; up++) {
                    for (at = 0; at < PAGES[up].count; at++)
                        if (PAGES[up].items[at].kind == ITEM_PAGE && PAGES[up].items[at].page == from) break;
                    if (at < PAGES[up].count) break;
                }
                page = up < PAGE_COUNT ? up : PAGE_MAIN;
                row = up < PAGE_COUNT ? at : 0;
            }
            first = 0;
        }
        if (g_menu_request) break;      /* F1 again closes it */
        if (row < first) first = row;
        if (row >= first + MENU_ROWS) first = row - MENU_ROWS + 1;
        lay_under(g_under_back ^ 1, g_under_width);
        draw_menu(page, row, first);
        LOWOS_EndFrame();
    }
    g_menu_request = 0;
    thaw();
}

/* From the pause menu: wait until it is gone from the screen. */
void Port_RequestOptions(void) { g_menu_request = 3; }

/* Whether a file has any log, without changing the one in use. */
int Port_FileUsed(int number) {
    char path[MAX_PATH];
    int log, found = 0;
    Mods_SetFile(number);
    for (log = 1; log <= 5 && !found; log++) {
        snprintf(path, sizeof path, "%sADVLOG%d.SAV", Mods_SaveFolder(), log);
        found = GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
    }
    return found;
}

/* The adventure log written last, or 0 if there is none: offered after death. */
int Port_LastSave(void) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    FILETIME newest = { 0, 0 };
    char path[MAX_PATH];
    int log, best = 0;
    for (log = 1; log <= 5; log++) {
        snprintf(path, sizeof path, "%sADVLOG%d.SAV", Mods_SaveFolder(), log);
        if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data)) continue;
        if (best && CompareFileTime(&data.ftLastWriteTime, &newest) <= 0) continue;
        newest = data.ftLastWriteTime;
        best = log;
    }
    return best;
}

/* ---- before the title: the language, by its flag ---- */

static void flag(const unsigned char *art, int w, int left, int top, int chosen) {
    int x, y;
    left += g_margin;
    if (chosen)                             /* a white frame around it */
        for (y = -4; y < FLAG_H + 4; y++)
            for (x = -4; x < w + 4; x++)
                if (x < -2 || x >= w + 2 || y < -2 || y >= FLAG_H + 2)
                    g_pages[g_back][(top + y) * g_width + left + x] = TEXT_INK;
    for (y = 0; y < FLAG_H; y++)
        memcpy(g_pages[g_back] + (top + y) * g_width + left, art + y * w, w);
}

static void choose_language(void) {
    static const char *const codes[2] = { "pt-BR", "en" };
    uint32 kept[256];
    int i, choice = _stricmp(I18N_Language(), "en") ? 0 : 1, box = g_settings.box_colour;
    int br_w = FLAG_BR_W, us_w = FLAG_US_W;
    const unsigned char *br = FLAG_BR, *us = FLAG_US;
    int left_br = (320 - br_w - us_w - 24) / 2, left_us = left_br + br_w + 24;
    memcpy(kept, g_rgb, sizeof kept);
    for (i = 0; i < 216; i++)               /* the flags' colours */
        g_rgb[16 + i] = (uint32)(i / 36 * 51) << 16 | (uint32)(i / 6 % 6 * 51) << 8 | (uint32)(i % 6 * 51);
    g_rgb[0] = 0;
    g_rgb[TEXT_INK] = 0xFFFFFF;
    g_settings.box_colour = 0;              /* no box here: plain white letters */
    LOWOS_ClearKeyboard();
    LOWOS_ClearJoystick(0);
    for (;;) {
        uint8 key = LOWOS_GetKey(), pad = LOWOS_GetJoyEvent(0);
        if (key == 0xCB || pad & 4) choice = 0;
        else if (key == 0xCD || pad & 8) choice = 1;
        else if (key == 0x1D || pad & 16) break;
        memset(g_pages[g_back], 0, sizeof g_pages[g_back]);
        memset(g_overlay[g_back], 1, sizeof g_overlay[g_back]);
        hd_clear();
        flag(br, br_w, left_br, 64, choice == 0);
        flag(us, us_w, left_us, 64, choice == 1);
        menu_text("Portugu\xC3\xAAs", left_br + br_w / 2, 136, GFXFF_CENTERED);
        menu_text("English", left_us + us_w / 2, 136, GFXFF_CENTERED);
        LOWOS_EndFrame();
    }
    I18N_SetLanguage(codes[choice]);
    snprintf(g_settings.language, sizeof g_settings.language, "%s", codes[choice]);
    g_settings.box_colour = box;
    memcpy(g_rgb, kept, sizeof kept);
    memset(g_pages, 0, sizeof g_pages);
    hd_clear();
    LOWOS_ClearKeyboard();
}

/* A black screen with white letters, for what comes before the title. */
static void intro_page(const char *const *lines, int count, int top) {
    int i;
    memset(g_pages[g_back], 0, sizeof g_pages[g_back]);
    memset(g_overlay[g_back], 1, sizeof g_overlay[g_back]);
    hd_clear();
    for (i = 0; i < count; i++)
        if (*lines[i]) menu_text(T(lines[i]), 160, top + i * 14, GFXFF_CENTERED);
}

/* The game is free: said for five seconds, and no key hurries it. */
static void free_notice(void) {
    static const char *const lines[] = { "This game is completely free", "with its source available.", "",
                                         "If you paid for it,", "you have been scammed." };
    DWORD start = GetTickCount();
    while (GetTickCount() - start < 5000) {
        LOWOS_GetKey();
        LOWOS_GetJoyEvent(0);
        intro_page(lines, 5, 68);
        LOWOS_EndFrame();
    }
}

/* Whether to see the accessibility options before anything else. */
static void offer_access(void) {
    static const char *const lines[] = { "This game has accessibility options.", "",
                                         "Would you like to see them?" };
    int yes = 0;
    LOWOS_ClearKeyboard();
    LOWOS_ClearJoystick(0);
    for (;;) {
        uint8 key = LOWOS_GetKey(), pad = LOWOS_GetJoyEvent(0);
        if (key == 0xC8 || key == 0xD0 || pad & 3) yes = !yes;
        else if (key == 0x2A || pad & 32) return;
        else if (key == 0x1D || pad & 16) break;
        intro_page(lines, 3, 60);
        menu_text(T("Yes"), 150, 124, 0);
        menu_text(T("No"), 150, 138, 0);
        menu_pointer(138, yes ? 124 : 138);
        LOWOS_EndFrame();
    }
    if (!yes) return;
    memset(g_pages, 0, sizeof g_pages);
    hd_clear();
    Port_GamePalette();                     /* for the menu's box */
    find_languages();
    g_first_page = PAGE_ACCESS;
    Port_OptionsMenu();
    g_first_page = PAGE_MAIN;
}

/* Before the title, each time the game is opened. */
void Port_Intro(void) {
    static int shown;
    uint32 kept[256];
    if (shown) return;
    shown = 1;
    choose_language();
    memcpy(kept, g_rgb, sizeof kept);
    g_rgb[0] = 0;
    g_rgb[TEXT_INK] = 0xFFFFFF;
    {
        int box = g_settings.box_colour;
        g_settings.box_colour = 0;          /* plain white on black */
        free_notice();
        g_settings.box_colour = box;
    }
    offer_access();                         /* its menu wants the game's colours */
    memcpy(g_rgb, kept, sizeof kept);
    memset(g_pages, 0, sizeof g_pages);
    hd_clear();
    LOWOS_ClearKeyboard();
}
