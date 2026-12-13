/* OpenDyslexic, drawn sharp. Its shapes would be lost in 8-pixel letters, so
   the dialog text goes on a layer finer than the game's 320x200 and is laid
   over the picture when it is shown. Whatever is drawn later on the game's
   screen erases the lettering under it, as it would paint over bitmap text.
   Included by lowos_win32.c. */

#define HD_MAX 5                        /* finest layer: 5 per game pixel */
#define HD_CODES 0x600

typedef struct {
    int ready, advance, left, top, width, height;
    uint8 *alpha;                       /* 0..64 */
} HdGlyph;

/* One entry per fine pixel: colour index << 8 | coverage, 0 for nothing. */
static uint16 g_ink[2][MAX_W * HD_MAX * SCREEN_H * HD_MAX];
static int g_hd;                        /* the fineness in use, 0: off */
static HDC g_hd_dc;
static HFONT g_hd_font;
static int g_hd_font_scale;
static HdGlyph g_hd_glyphs[HD_CODES];

static void hd_clear(void) { memset(g_ink, 0, sizeof g_ink); }

/* Erases the lettering under `count` game pixels from (x, y). */
static void hd_erase(int x, int y, int count) {
    int i;
    for (i = 0; i < g_hd; i++)
        memset(g_ink[g_back] + (size_t)(y * g_hd + i) * g_width * g_hd + x * g_hd, 0,
               (size_t)count * g_hd * sizeof(uint16));
}

static int hd_font(void) {
    static int loaded;
    GLYPHMETRICS m;
    MAT2 identity = { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 } };
    WCHAR face[32];
    int i, em;
    static int made_for;
    const WCHAR *name = g_settings.readable_font == 3 ? L"Arial" : L"OpenDyslexic";
    if (g_hd_font_scale == g_hd && made_for == g_settings.readable_font) return g_hd_font != NULL;
    if (!loaded) loaded = AddFontResourceExA("fonts\\OpenDyslexic-Regular.otf", FR_PRIVATE, 0) ? 1 : -1;
    if (loaded < 0 && g_settings.readable_font == 2) return 0;
    if (!g_hd_dc) g_hd_dc = CreateCompatibleDC(NULL);
    if (g_hd_font) DeleteObject(g_hd_font);
    for (i = 0; i < HD_CODES; i++) {
        free(g_hd_glyphs[i].alpha);
        memset(&g_hd_glyphs[i], 0, sizeof g_hd_glyphs[i]);
    }
    /* Make a capital as tall as the game's, 7 pixels: measure one first. */
    g_hd_font = CreateFontW(-200, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY,
                            0, name);
    SelectObject(g_hd_dc, g_hd_font);
    if (!GetTextFaceW(g_hd_dc, 32, face) || wcscmp(face, name)
        || GetGlyphOutlineW(g_hd_dc, 'H', GGO_METRICS, &m, 0, NULL, &identity) == GDI_ERROR) {
        return 0;
    }
    em = (200 * 7 * g_hd + (int)m.gmBlackBoxY / 2) / (int)m.gmBlackBoxY;
    SelectObject(g_hd_dc, GetStockObject(SYSTEM_FONT));
    DeleteObject(g_hd_font);
    g_hd_font = CreateFontW(-em, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY,
                            0, name);
    SelectObject(g_hd_dc, g_hd_font);
    g_hd_font_scale = g_hd;
    made_for = g_settings.readable_font;
    return g_hd_font != NULL;
}

static HdGlyph *hd_glyph(unsigned code) {
    MAT2 identity = { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 } };
    GLYPHMETRICS m;
    HdGlyph *g;
    WCHAR c = (WCHAR)code;
    WORD index = 0xFFFF;
    DWORD size;
    int x, y, stride;
    uint8 *raw;
    if (code < 32 || code >= HD_CODES || !g_hd || !hd_font()) return NULL;
    g = &g_hd_glyphs[code];
    if (g->ready) return g->ready > 0 ? g : NULL;
    g->ready = -1;
    if (GetGlyphIndicesW(g_hd_dc, &c, 1, &index, GGI_MARK_NONEXISTING_GLYPHS) != 1 || index == 0xFFFF)
        return NULL;
    size = GetGlyphOutlineW(g_hd_dc, code, GGO_GRAY8_BITMAP, &m, 0, NULL, &identity);
    if (size == GDI_ERROR) return NULL;
    g->advance = m.gmCellIncX;
    if (size && (raw = malloc(size)) != NULL) {
        stride = (m.gmBlackBoxX + 3) & ~3;
        g->width = m.gmBlackBoxX;
        g->height = (int)(size / stride);
        g->left = m.gmptGlyphOrigin.x;
        g->top = m.gmptGlyphOrigin.y;
        g->alpha = malloc((size_t)g->width * g->height);
        if (g->alpha && GetGlyphOutlineW(g_hd_dc, code, GGO_GRAY8_BITMAP, &m, size, raw, &identity) != GDI_ERROR)
            for (y = 0; y < g->height; y++)
                for (x = 0; x < g->width; x++) g->alpha[y * g->width + x] = raw[y * stride + x];
        else g->width = g->height = 0;
        free(raw);
    }
    g->ready = 1;
    return g;
}

/* For text.c: the fineness, a letter's advance in fine pixels (-1 if the font
   lacks it) and the letter itself, at fine column `x` of game row `y`. */
int Port_HdScale(void) { return g_hd; }

int Port_HdAdvance(unsigned code) {
    HdGlyph *g = hd_glyph(code);
    return g ? g->advance : -1;
}

void Port_HdGlyph(unsigned code, int x, int y, unsigned char ink) {
    HdGlyph *g = hd_glyph(code);
    int row, column, base, left, width = g_width * g_hd;
    if (!g) return;
    base = (y + 7) * g_hd;              /* where the bitmap letters stand */
    left = x + g_margin * g_hd + g->left;
    for (row = 0; row < g->height; row++) {
        int py = base - g->top + row;
        if (py < g_clip_top * g_hd || py >= g_clip_bottom * g_hd) continue;
        for (column = 0; column < g->width; column++) {
            int px = left + column, a = g->alpha[row * g->width + column];
            if (!a || px < 0 || px >= width) continue;
            g_ink[g_back][(size_t)py * width + px] = (uint16)(ink << 8 | a);
            g_overlay[g_back][py / g_hd * g_width + px / g_hd] = 1;
        }
    }
}

/* Turns the finished 320x200 picture into a fine one with the lettering on it.
   With `see_through` set (HD-2D interface), clear pixels have no alpha. */
static void hd_compose(unsigned *out, const unsigned *frame, int page, const uint32 *colors) {
    int x, y, i, width = g_width * g_hd;
    for (y = 0; y < SCREEN_H * g_hd; y++) {
        unsigned *row = out + (size_t)y * width;
        const uint16 *ink = g_ink[page] + (size_t)y * width;
        if (y % g_hd) memcpy(row, row - width, width * sizeof *row);
        else
            for (x = 0; x < g_width; x++)
                for (i = 0; i < g_hd; i++) row[x * g_hd + i] = frame[y / g_hd * g_width + x];
        if (y % g_hd) {                 /* undo the lettering copied from above */
            const uint16 *above = ink - width;
            for (x = 0; x < width; x++)
                if (above[x] & 255) row[x] = frame[y / g_hd * g_width + x / g_hd];
        }
        for (x = 0; x < width; x++) {
            unsigned a = ink[x] & 255, c, under;
            if (!a) continue;
            c = colors[ink[x] >> 8];
            under = row[x];
            row[x] = (under & 0xFF000000u)
                     | (((under >> 16 & 255) * (64 - a) + (c >> 16 & 255) * a) >> 6) << 16
                     | (((under >> 8 & 255) * (64 - a) + (c >> 8 & 255) * a) >> 6) << 8
                     | (((under & 255) * (64 - a) + (c & 255) * a) >> 6);
        }
    }
}

/* The fineness for the next frame: close under the window's, so the picture is
   only ever stretched a little and stays crisp. */
static void hd_fit(void) {
    RECT client;
    int scale = 0;
    if (g_settings.readable_font >= 2) {
        GetClientRect(g_window, &client);
        scale = client.bottom / SCREEN_H;
        scale = scale < 3 ? 3 : scale > HD_MAX ? HD_MAX : scale;
    }
    if (scale == g_hd) return;
    g_hd = scale;
    hd_clear();
}
