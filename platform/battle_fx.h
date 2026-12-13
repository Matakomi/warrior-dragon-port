/* Colour effects drawn into the 8-bit frame: hurt enemies, slashes, the red
   defeat screen and the green "full health" number. Colours are looked up in
   whatever palette the game has loaded. Included by lowos_win32.c. */

static uint8 nearest_color(int r, int g, int b);

/* ---- the colour of the boxes ---- */

static int g_box_white = -1;                /* the fill of a white box */

static int near_white_box(int x, int y) {
    x += g_margin;
    return x >= 0 && x < g_width && y >= 0 && y < SCREEN_H && g_pages[g_back][y * g_width + x] == g_box_white;
}

/* White letters everywhere but on a white box. */
unsigned char Port_InkAt(int x, int y) {
    if (g_settings.box_colour != 2 || g_box_white < 0) return TEXT_INK;
    if (!near_white_box(x - 1, y + 3) && !near_white_box(x + 3, y - 3) && !near_white_box(x, y + 8))
        return TEXT_INK;
    return nearest_color(0, 0, 0);
}

/* The dialog box picture in the chosen colours: its blue becomes black or
   white, its lighter edge the opposite. */
void *Port_BoxSkin(void *box) {
    static uint8 pixels[128 * 128];
    static Surface skin;
    const Surface *s = box;
    int i, size, fill, light, white = g_settings.box_colour == 2;
    if (!g_settings.box_colour || !s || s->stride * s->lines > sizeof pixels) return box;
    size = (int)(s->stride * s->lines);
    fill = ((const uint8 *)s->pixels)[16 * s->stride + 16];
    light = (int)((g_rgb[fill] >> 16 & 255) * 3 + (g_rgb[fill] >> 8 & 255) * 6 + (g_rgb[fill] & 255)) / 10;
    for (i = 0; i < size; i++) {
        int c = ((const uint8 *)s->pixels)[i], v;
        if ((s->flags & LOWOS_TRANSPARENT) && c == (int)g_tcolor) { pixels[i] = (uint8)c; continue; }
        v = (int)((g_rgb[c] >> 16 & 255) * 3 + (g_rgb[c] >> 8 & 255) * 6 + (g_rgb[c] & 255)) / 10;
        v = v <= light ? 0 : (v - light) * 255 / (255 - light);
        if (white) v = 255 - v;
        pixels[i] = nearest_color(v, v, v);
    }
    g_box_white = white ? nearest_color(255, 255, 255) : -1;
    skin = *s;
    skin.pixels = pixels;
    return &skin;
}

static uint8 nearest_color(int r, int g, int b) {
    int i, best = 0;
    long best_d = 0x7FFFFFFF;
    for (i = 0; i < 256; i++) {
        int dr = (int)(g_rgb[i] >> 16 & 255) - r, dg = (int)(g_rgb[i] >> 8 & 255) - g,
            db = (int)(g_rgb[i] & 255) - b;
        long d = 3L * dr * dr + 4L * dg * dg + 2L * db * db;
        if ((uint32)i != g_tcolor && d < best_d) { best_d = d; best = i; }
    }
    return (uint8)best;
}

static void plot(int x, int y, uint8 color) {      /* x already includes the margin */
    if (x < 0 || x >= g_width || y < 0 || y >= SCREEN_H) return;
    g_pages[g_back][y * g_width + x] = color;
    g_overlay[g_back][y * g_width + x] = (uint8)!g_world;
}

/* Recolours the light pixels (the lettering) inside a box. */
void Port_Recolor(int left, int top, int w, int h, int r, int g, int b) {
    uint8 color = nearest_color(r, g, b);
    int x, y;
    for (y = top; y < top + h; y++)
        for (x = left + g_margin; x < left + g_margin + w; x++) {
            uint32 c;
            if (x < 0 || x >= g_width || y < 0 || y >= SCREEN_H) continue;
            c = g_rgb[g_pages[g_back][y * g_width + x]];
            if ((c >> 16 & 255) > 150 && (c >> 8 & 255) > 150 && (c & 255) > 150)
                g_pages[g_back][y * g_width + x] = color;
        }
    if (!g_hd) return;                  /* the fine lettering too */
    for (y = top * g_hd; y < (top + h) * g_hd; y++)
        for (x = (left + g_margin) * g_hd; x < (left + g_margin + w) * g_hd; x++) {
            uint16 *ink;
            if (x < 0 || x >= g_width * g_hd || y < 0 || y >= SCREEN_H * g_hd) continue;
            ink = &g_ink[g_back][(size_t)y * g_width * g_hd + x];
            if (*ink) *ink = (uint16)(color << 8 | (*ink & 255));
        }
}

/* The little arrow of a list that goes on above or below. */
void Port_MoreArrow(int x, int y, int up) {
    uint8 color = Port_InkAt(x, y);
    int row, i;
    for (row = 0; row < 3; row++)
        for (i = -row; i <= row; i++)
            plot(x + g_margin + i, y + (up ? row : 2 - row), color);
}

/* A small diamond, for what must not depend on colour alone. */
void Port_Mark(int left, int top) {
    uint8 color = nearest_color(255, 255, 255);
    int x, y;
    for (y = 0; y < 5; y++)
        for (x = 0; x < 5; x++) {
            int px = left + g_margin + x, py = top + y;
            if (abs(x - 2) + abs(y - 2) > 2 || px < 0 || px >= g_width || py < 0 || py >= SCREEN_H) continue;
            g_pages[g_back][py * g_width + px] = color;
        }
}

static void disc(float cx, float cy, float radius, uint8 color) {
    int x, y, r = (int)radius + 1;
    for (y = -r; y <= r; y++)
        for (x = -r; x <= r; x++) {
            float dx = (int)cx + x - cx, dy = (int)cy + y - cy;
            if (dx * dx + dy * dy <= radius * radius
                    && (int)cx + x >= 80 && (int)cx + x < 240       /* inside the battle picture */
                    && (int)cy + y >= 21 && (int)cy + y < 121)
                plot((int)cx + x + g_margin, (int)cy + y, color);
        }
}

/* One tapered stroke from p0 to p2, bent towards p1, between two points of its length. */
static void stroke(float cx, float cy, const float *p, float scale, float width,
                   float from, float to, uint8 edge, uint8 core) {
    int pass, i;
    for (pass = 0; pass < 2; pass++)
        for (i = 0; i <= 120; i++) {
            float t = from + (to - from) * i / 120.0f, u = 1.0f - t;
            float x = cx + scale * (u * u * p[0] + 2 * u * t * p[2] + t * t * p[4]);
            float y = cy + scale * (u * u * p[1] + 2 * u * t * p[3] + t * t * p[5]);
            float w = width * 4.0f * t * u;
            if (pass == 0) disc(x, y, w + 0.9f, edge);
            else if (w > 0.3f) disc(x, y, w, core);
        }
}

/* type 0/1 crescents, 2 cross cut, 3 claw marks (bare hands). age in logic frames. */
/* A fight out in the storm: the backdrop goes dark as the sky over the map,
   with the rain in it and the lightning now and then. */
int Port_StormBattle(void) { return g_settings.weather && g_final_land && Story_Storm(); }

/* The night picture of the grass field: mods\bg_grass_storm.png, or the one
   that comes with the game in art\. 160x100. */
static int storm_art(const Surface *s) {
    static int state;                       /* 0 not tried, 1 loaded, -1 none */
    char path[MAX_PATH];
    if (s->pixels != DATASERV_GetPointer(DATATYPE_BGGFX, DATAID_GRASSBG)) return 0;
    if (!state) {
        if (!Mods_Find("bg_grass_storm", "png|bmp|jpg|gif|tif", path))
            strcpy(path, "art\\bg_grass_storm.png");
        state = Mods_LoadTrueColor(path, (unsigned *)g_art_pixels, ART_W, ART_H) ? 1 : -1;
    }
    return state == 1;
}

void Port_BlitStorm(int w, int h, int dx, int dy, LOWOS_SURFACE handle) {
    Surface *s = handle;
    uint8 dark[256], drop;
    float time = seconds(), flash = lightning(1.0f, time);
    int i, k, x, y, left = dx + g_margin;
    int art;
    if (!s) return;
    art = w == ART_W && h == ART_H && storm_art(s);
    if (art) {
        g_art[g_back].on = 1;
        g_art[g_back].left = left;
        g_art[g_back].top = dy;
        g_art[g_back].flash = flash;
    }
    for (i = 0; i < 256; i++) {
        int r = g_rgb[i] >> 16 & 255, g = g_rgb[i] >> 8 & 255, b = g_rgb[i] & 255;
        int grey = (r * 3 + g * 6 + b) / 10;
        float lr = (r + grey) * 0.17f, lg = (g + grey) * 0.20f, lb = (b + grey) * 0.28f;
        lr = lr * (1 + 1.4f * flash) + flash * 40;
        lg = lg * (1 + 1.4f * flash) + flash * 50;
        lb = lb * (1 + 1.5f * flash) + flash * 75;
        dark[i] = nearest_color(lr > 255 ? 255 : (int)lr, lg > 255 ? 255 : (int)lg, lb > 255 ? 255 : (int)lb);
    }
    for (y = 0; y < h; y++) {
        if (dy + y < 0 || dy + y >= SCREEN_H) continue;
        for (x = 0; x < w; x++) {
            if (left + x < 0 || left + x >= g_width) continue;
            g_pages[g_back][(dy + y) * g_width + left + x] =
                    art ? ART_INDEX : dark[((uint8 *)s->pixels)[y * s->stride + x]];
            g_overlay[g_back][(dy + y) * g_width + left + x] = 1;
        }
    }
}

/* The rain of a storm fight, drawn after the enemy so it falls in front. */
void Port_StormRain(int w, int h, int dx, int dy) {
    uint8 drop;
    float time = seconds();
    int i, k, x, y, left = dx + g_margin;
    g_storm_fight[g_back] = 1;
    if (!g_settings.rain) return;
    drop = nearest_color(120, 140, 190);
    for (i = 0; i < 55 * g_settings.rain / 100; i++) {
        unsigned base = hash(i + 7);
        float turn = time / (0.35f + (base & 255) / 900.0f) + (base >> 8 & 1023) / 1024.0f;
        unsigned spot = hash(base + (int)turn * 7919u);
        int fall = (int)((turn - (int)turn) * (h + 20)) - 10;
        int from = (int)(spot % (unsigned)(w + 60));
        float lean = 0.45f + 0.75f * gust(time);
        for (k = 0; k < 7; k++) {
            x = from - (int)((fall - k) * lean);
            y = fall - k;
            if (x < 0 || x >= w || y < 0 || y >= h || left + x < 0 || left + x >= g_width) continue;
            g_pages[g_back][(dy + y) * g_width + left + x] = drop;
        }
    }
}

