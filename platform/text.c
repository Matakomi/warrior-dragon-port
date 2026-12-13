/* Bitmap fonts with UTF-8 text, replacing the original GFXUTILS text routines.
   A font is cut from the same kind of strip the original used (glyphs divided
   by separator columns) into glyphs indexed by code point. The dialog font
   also gets the Latin letters and punctuation that the original lacked. */
#include <stdlib.h>
#include <string.h>
#include "../src/CLE/EXTERN.H"
#include "../src/LOWOS/EXTERN.H"
#include "../src/GFXUTILS/EXTERN.H"
#include "glyphs.h"
#include "font_clear.h"

unsigned char Port_InkAt(int x, int y);
int Port_ReadableFont(void);            /* the player's choice */
/* OpenDyslexic, in hdtext.h */
int Port_HdScale(void);
int Port_HdAdvance(unsigned code);
void Port_HdGlyph(unsigned code, int x, int y, unsigned char ink);

#define MAX_ROWS 12
#define MAX_WIDTH 16
/* Latin, Greek and Cyrillic, followed by the U+2000 punctuation block. */
#define MAX_CODE 0x600
#define SLOTS (MAX_CODE + 0x70)
#define CLEAR 255
#define INK 239

typedef struct {
    int width;
    uint8 pixels[MAX_ROWS][MAX_WIDTH];
} Glyph;

typedef struct {
    int height, lift, space, tracking, transparent;
    Glyph *glyphs[SLOTS];
} Font;

void TOPLEVEL GFXUTILS_Initialize(void) {}

/* ---- UTF-8 ---- */

static unsigned next_code(const char **text) {
    const unsigned char *s = (const unsigned char *)*text;
    unsigned code = *s++;
    int more = code >= 0xF0 ? 3 : code >= 0xE0 ? 2 : code >= 0xC0 ? 1 : 0;
    if (more) code &= 0x3F >> more;
    for (; more && (*s & 0xC0) == 0x80; more--) code = code << 6 | (*s++ & 0x3F);
    *text = (const char *)s;
    return code;
}

/* Position of a code point in the glyph table, or -1. */
static int slot(unsigned code) {
    if (code < MAX_CODE) return (int)code;
    if (code >= 0x2000 && code < 0x2070) return (int)(MAX_CODE + code - 0x2000);
    return -1;
}

/* ---- building ---- */

static Glyph *new_glyph(Font *font, unsigned code) {
    Glyph *g;
    int at = slot(code);
    if (at < 0) return NULL;
    g = font->glyphs[at];
    if (!g) g = font->glyphs[at] = malloc(sizeof *g);
    if (!g) return NULL;
    g->width = 0;
    memset(g->pixels, CLEAR, sizeof g->pixels);
    return g;
}

static Glyph *copy_glyph(Font *font, unsigned code, unsigned from) {
    Glyph *g;
    int at = slot(from);
    if (at < 0 || !font->glyphs[at]) return NULL;
    g = new_glyph(font, code);
    if (g) *g = *font->glyphs[at];
    return g;
}

/* Rows of '+' and '.' drawn into a glyph, starting at row `top`. */
static void stamp(Glyph *g, const char *const *art, int rows, int top) {
    int x, y;
    for (y = 0; y < rows && top + y < MAX_ROWS && art[y]; y++)
        for (x = 0; x < MAX_WIDTH && art[y][x]; x++)
            if (art[y][x] == '+') {
                g->pixels[top + y][x] = INK;
                if (g->width <= x) g->width = x + 1;
            }
}

static void extend_font(Font *font) {
    int i, y;
    const int lift = font->lift;

    for (i = 0; i < (int)(sizeof DRAWN / sizeof DRAWN[0]); i++) {
        Glyph *g = new_glyph(font, DRAWN[i].code);
        if (g) stamp(g, DRAWN[i].rows, 8, lift);
    }
    /* Inverted marks are the originals upside down. */
    for (i = 0; i < 2; i++) {
        Glyph *source = font->glyphs[i ? '?' : '!'];
        Glyph *g = copy_glyph(font, i ? 0xBF : 0xA1, i ? '?' : '!');
        if (g && source)
            for (y = 0; y < 7; y++) memcpy(g->pixels[lift + y], source->pixels[lift + 6 - y], MAX_WIDTH);
    }
    for (i = 0; i < (int)(sizeof ACCENTED / sizeof ACCENTED[0]); i++) {
        const Accented *a = &ACCENTED[i];
        Glyph *g = copy_glyph(font, a->code, a->base);
        if (!g) continue;
        if (a->mark >= CEDILLA) {
            stamp(g, MARKS[a->mark], 2, g->width ? lift + 7 - (a->mark == STROKE ? 5 : 0) : 0);
        } else {
            /* Lower case without an ascender leaves a gap under the mark. */
            int tall = a->base < 'a' || (a->base < 128 && strchr("bdfhklt", a->base))
                       || (a->base >= 0x410 && a->base < 0x430);
            if (a->base == 'i')     /* drop the dot */
                for (y = 0; y < lift + 2; y++) memset(g->pixels[y], CLEAR, MAX_WIDTH);
            stamp(g, MARKS[a->mark], 2, tall ? 0 : 1);
        }
    }
    for (i = 0; i < (int)(sizeof ALIASES / sizeof ALIASES[0]); i++)
        copy_glyph(font, ALIASES[i].code, ALIASES[i].like);
}

/* `source` is `stride` x `rows` pixels; `table` lists the glyphs in order. */
static Font *create_font(const uint8 *source, int stride, int rows, const char *table,
                         int separator, int space, int tracking, int lift) {
    Font *font = calloc(1, sizeof *font);
    Glyph *g;
    int x, y;
    if (!font) return NULL;
    font->height = rows + lift;
    font->lift = lift;
    font->space = space;
    font->tracking = tracking;
    g = *table ? new_glyph(font, (unsigned char)*table++) : NULL;
    for (x = 0; x < stride && g; x++) {
        for (y = 0; y < rows && source[y * stride + x] == separator; y++) {}
        if (y == rows) {
            g = *table ? new_glyph(font, (unsigned char)*table++) : NULL;
        } else if (g->width < MAX_WIDTH) {
            for (y = 0; y < rows; y++) g->pixels[y + lift][g->width] = source[y * stride + x];
            g->width++;
        }
    }
    return font;
}

GFXUTILS_FONTHANDLE TOPLEVEL GFXUTILS_CreateFont(void *source, uint32 stride, uint32 rows,
                                                 char *table, uint32 separator, uint16 space,
                                                 uint16 tracking, uint8 flags) {
    Font *font = create_font(source, stride, rows, table, separator, space, tracking, 0);
    if (font) font->transparent = (flags & GFXFF_TRANSPARENT) != 0;
    return font;
}

/* The dialog font: 2 extra rows on top for accents, drawn 2 pixels higher so
   baselines stay where they were. */
static Font *g_game_font;               /* the dialog font and where it came from */
static void *g_game_source;

static Font *build_game_font(void *source) {
    Font *font = create_font(source, 642, 8,
                             "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"
                             ".,!?\":()[]_1234567890'-=\1\2\3\4\5",
                             254, 8, 1, 2);
    if (!font) return NULL;
    font->transparent = 1;
    if (Port_ReadableFont() == 1) {
        /* Narrower letters with one more pixel between them, so lines stay
           about as long. Accented letters below are built from these. */
        int i;
        for (i = 0; i < (int)(sizeof CLEAR_FONT / sizeof CLEAR_FONT[0]); i++) {
            Glyph *g = new_glyph(font, (unsigned char)CLEAR_FONT[i].code);
            if (g) stamp(g, CLEAR_FONT[i].rows, 8, font->lift);
        }
        font->tracking = 2;
    }
    extend_font(font);
    return font;
}

GFXUTILS_FONTHANDLE TOPLEVEL GameFont_Create(void *source) {
    g_game_source = source;
    return g_game_font = build_game_font(source);
}

void *GameFont_Current(void) { return g_game_font; }

/* Rebuilds in place, so the game's handle stays good. */
void GameFont_Reload(void) {
    Font *fresh;
    int i;
    if (!g_game_font || !(fresh = build_game_font(g_game_source))) return;
    for (i = 0; i < SLOTS; i++) free(g_game_font->glyphs[i]);
    *g_game_font = *fresh;
    free(fresh);
}

void TOPLEVEL GFXUTILS_DestroyFont(GFXUTILS_FONTHANDLE handle) {
    Font *font = handle;
    int i;
    if (!font) return;
    for (i = 0; i < SLOTS; i++) free(font->glyphs[i]);
    free(font);
}

/* ---- drawing ---- */

/* Whether the dialog font can show a letter the player types. */
int GameFont_Has(unsigned code) {
    int at = slot(code);
    return code == ' ' || (g_game_font && at >= 0 && g_game_font->glyphs[at]);
}

static const Glyph *glyph_for(const Font *font, unsigned code) {
    int at = slot(code);
    const Glyph *g = at >= 0 ? font->glyphs[at] : NULL;
    if (!g && code != ' ' && code != 0xA0) g = font->glyphs['?'];
    return g && g->width ? g : NULL;
}

/* With OpenDyslexic on, the dialog font measures and draws in fine pixels;
   letters it lacks (the game's own symbols) stay bitmaps. */
static int fineness(const Font *font) { return font == g_game_font ? Port_HdScale() : 0; }

uint32 TOPLEVEL GFXUTILS_GetTextWidth(GFXUTILS_FONTHANDLE handle, char *text) {
    const Font *font = handle;
    const char *s = text;
    int fine = fineness(font), scale = fine ? fine : 1;
    uint32 width = 0;
    while (*s) {
        unsigned code = next_code(&s);
        int advance = fine ? Port_HdAdvance(code) : -1;
        const Glyph *g;
        if (advance >= 0) { width += advance; continue; }
        g = glyph_for(font, code);
        width += ((g ? g->width : font->space) + font->tracking) * scale;
    }
    return (width + scale - 1) / scale;
}

void TOPLEVEL GFXUTILS_WriteTextToScreen(GFXUTILS_FONTHANDLE handle, sint32 x, sint32 y,
                                         uint16 bx, uint16 by, uint16 bw, uint16 bh,
                                         char *text, uint8 flags, uint8 opacity) {
    const Font *font = handle;
    const char *s = text;
    int fine = fineness(font), scale = fine ? fine : 1, pen;
    (void)bx; (void)by; (void)bw; (void)bh;     /* the game never clips text */
    if (flags & GFXFF_CENTERED) x -= GFXUTILS_GetTextWidth(handle, text) >> 1;
    else if (flags & GFXFF_RIGHT) x -= GFXUTILS_GetTextWidth(handle, text);
    pen = x * scale;
    while (*s) {
        unsigned code = next_code(&s);
        int advance = fine ? Port_HdAdvance(code) : -1;
        const Glyph *g;
        if (advance >= 0) {
            Port_HdGlyph(code, pen, y, font == g_game_font ? Port_InkAt(pen / scale, y) : INK);
            pen += advance;
            continue;
        }
        g = glyph_for(font, code);
        if (g) {
            const void *pixels = g->pixels;
            uint8 inked[sizeof g->pixels], ink = font == g_game_font ? Port_InkAt(pen / scale, y) : INK;
            if (ink != INK) {               /* a white box: dark letters */
                size_t i;
                for (i = 0; i < sizeof inked; i++) {
                    uint8 c = ((const uint8 *)g->pixels)[i];
                    inked[i] = c == CLEAR ? CLEAR : ink;
                }
                pixels = inked;
            }
            LOWOS_Blit(g->width, font->height, pen / scale, y - font->lift, 0, 0, MAX_WIDTH,
                       (void *)pixels, font->transparent ? LOWOS_TRANSPARENT : 0, opacity);
        }
        pen += ((g ? g->width : font->space) + font->tracking) * scale;
    }
}
