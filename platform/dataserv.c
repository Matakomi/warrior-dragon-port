/* DATASERV: loads the original wdragon.dat by offset, with a simple cache. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/CLE/EXTERN.H"
#include "../src/MEMSERVE/EXTERN.H"
#include "../src/DATASERV/EXTERN.H"
/* from src/WD/WD.H */
#define DATATYPE_AUX         0
#define DATATYPE_MUSIC       1
#define DATATYPE_SFX         2
#define DATATYPE_MAP         4
#define DATATYPE_BGGFX       5
#define DATAID_PALETTE       2
#define DATAID_TITLE         4
#define DATAID_ENDBG         8
#include "mods.h"

#define SOURCE_MASK 3
#define SOURCE_MARK 128

static DATASERV_List *g_list;
static DATASERV_Decoder *g_decoders;
static MEMSERVE_LISTHANDLE g_mem;

void TOPLEVEL DATASERV_Initialize(void) { g_mem = MemServe_CreateList(); }

static void export_all(void);

uint8 TOPLEVEL DATASERV_InitList(DATASERV_List *list) {
    g_list = list;
    if (strstr(GetCommandLineA(), "--export")) {
        export_all();
        exit(0);
    }
    return TRUE;
}

void TOPLEVEL DATASERV_InitDecoders(DATASERV_Decoder *decoders) { g_decoders = decoders; }

static DATASERV_List *find(uint32 type, uint32 id) {
    DATASERV_List *e;
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++)
        if (e->Type == type && e->ID == id) return e;
    fprintf(stderr, "dataserv: no entry for type %lu id %lu\n", type, id);
    return NULL;
}

/* 8-bit single-plane PCX to a tightly packed bitmap. The extra 768 bytes keep
   the same allocation size as the original decoder. */
static uint8 *decode_pcx(const uint8 *raw, uint32 size, uint32 *out_width, uint32 *out_height) {
    uint32 width, height, line, x, y, in = 128;
    uint8 *out;
    if (size < 128) return NULL;
    width = (raw[8] | raw[9] << 8) - (raw[4] | raw[5] << 8) + 1;
    height = (raw[10] | raw[11] << 8) - (raw[6] | raw[7] << 8) + 1;
    line = raw[66] | raw[67] << 8;
    *out_width = width;
    *out_height = height;
    out = MemServe_Allocate(g_mem, width * height + 768, 4, 0);
    if (!out) return NULL;
    memset(out, 0, width * height + 768);
    for (y = 0; y < height; y++) {
        for (x = 0; x < line && in < size; ) {
            uint32 run = 1;
            uint8 value = raw[in++];
            if ((value & 0xC0) == 0xC0 && in < size) {
                run = value & 0x3F;
                value = raw[in++];
            }
            for (; run && x < line; run--, x++)
                if (x < width) out[y * width + x] = value;
        }
    }
    return out;
}

#define IMAGES "png|bmp|jpg|jpeg|gif|tif"
#define AUDIO "wav|mp3|flac|ogg|m4a|wma"

/* The bytes of one entry in wdragon.dat. */
static uint8 *read_raw(const DATASERV_List *e) {
    FILE *f = fopen(e->Name, "rb");
    uint8 *raw;
    if (!f) {
        fprintf(stderr, "dataserv: cannot open %s\n", e->Name);
        return NULL;
    }
    raw = MemServe_Allocate(g_mem, e->Size, 4, 0);
    if (raw && (fseek(f, e->FirstByte, SEEK_SET) || fread(raw, 1, e->Size, f) != e->Size)) {
        MemServe_Free(g_mem, raw);
        raw = NULL;
    }
    fclose(f);
    return raw;
}

/* A whole replacement file. */
static uint8 *read_file(const char *path, uint32 *size) {
    FILE *f = fopen(path, "rb");
    uint8 *data = NULL;
    long length;
    if (!f) return NULL;
    if (!fseek(f, 0, SEEK_END) && (length = ftell(f)) > 0 && !fseek(f, 0, SEEK_SET)) {
        data = MemServe_Allocate(g_mem, length, 4, 0);
        if (data && fread(data, 1, length, f) == (size_t)length) {
            *size = (uint32)length;
        } else if (data) {
            MemServe_Free(g_mem, data);
            data = NULL;
        }
    }
    fclose(f);
    return data;
}

/* The 768 colors everything is drawn with, possibly replaced by a 16x16 image. */
static const uint8 *game_palette(void) {
    static uint8 colors[768];
    static int ready;
    char path[260];
    DATASERV_List *e;
    uint8 *raw;
    if (ready) return colors;
    ready = 1;
    e = find(DATATYPE_AUX, DATAID_PALETTE);
    if (!e || !(raw = read_raw(e))) return colors;
    memcpy(colors, raw, 768);
    MemServe_Free(g_mem, raw);
    if (Mods_Find("palette", IMAGES, path)) {
        static uint8 own[768];
        if (Mods_LoadPalette(path, own)) memcpy(colors, own, 768);
    }
    return colors;
}

/* A music or sound file that replaces this entry. */
static void replace_audio(DATASERV_List *e, const char *name) {
    char path[260];
    unsigned frames;
    short *samples;
    if (!Mods_Find(name, AUDIO, path)) return;
    if (e->Type == DATATYPE_MUSIC) {
        samples = Mods_LoadAudio(path, 44100, &frames);
        if (samples) Mods_SetSong(e->ID, samples, frames);
    } else {
        /* The game's effects are 8-bit stereo at 22050 Hz, left half first. */
        uint8 *planar;
        unsigned i;
        samples = Mods_LoadAudio(path, 22050, &frames);
        if (!samples) return;
        planar = MemServe_Allocate(g_mem, frames * 2 + 768, 4, 0);
        if (planar) {
            memset(planar, 0, frames * 2 + 768);
            for (i = 0; i < frames; i++) {
                planar[i] = (uint8)(samples[i * 2] >> 8);
                planar[frames + i] = (uint8)(samples[i * 2 + 1] >> 8);
            }
            if (e->Location) MemServe_Free(g_mem, e->Location);
            e->Location = planar;
            Mods_SetSoundSize(e->ID, frames * 2);
        }
        free(samples);
    }
}

/* Empties every pattern of an S3M, so the module stays valid but plays
   nothing under a replacement track. */
static void silence_module(uint8 *m, uint32 size) {
    uint32 orders, instruments, patterns, i;
    if (size < 0x60 || memcmp(m + 0x2C, "SCRM", 4)) return;
    orders = m[0x20] | m[0x21] << 8;
    instruments = m[0x22] | m[0x23] << 8;
    patterns = m[0x24] | m[0x25] << 8;
    for (i = 0; i < patterns; i++) {
        uint32 at = 0x60 + orders + instruments * 2 + i * 2, start, length;
        if (at + 2 > size) return;
        start = (m[at] | m[at + 1] << 8) * 16;
        if (!start || start + 2 > size) continue;
        length = m[start] | m[start + 1] << 8;
        if (length > 2 && start + length <= size) memset(m + start + 2, 0, length - 2);
    }
}

/* A map is: width, height, a stale pointer, then the tiles, which the game
   reads from offset 12. Returns 0 if the entry is not that large. */
#define MAP_TILES 12
static int map_size(uint8 *raw, uint32 size, uint32 *width, uint32 *height) {
    if (size < 20) return 0;
    *width = *(uint32 *)raw;
    *height = *(uint32 *)(raw + 4);
    if (*width < 8 || !*height || *width > 4096 || *height > 4096
        || *width * *height + MAP_TILES > size) return 0;
    return 1;
}

/* The tile set each map is drawn with. */
static const char *tileset_of(const char *map) {
    if (strstr(map, "town")) return "tiles_town";
    if (strstr(map, "world")) return "tiles_world";
    if (strstr(map, "cave")) return "tiles_cave";
    return "tiles_castle";
}

/* The port's new drawings, part of the game: the town's flower and the two
   Grungers. Only the drawings are shipped (in art\); they are put over the
   original pictures as these are loaded, and a mod may still replace both. */
static void new_art(const char *name, uint8 *pixels, uint32 width, uint32 height) {
    const char *drawing = !strcmp(name, "tiles_town") ? "art\\flor.png"
                          : !strcmp(name, "enemy_snakegrunger") ? "art\\snake_grunger.png"
                          : !strcmp(name, "enemy_grungerking") ? "art\\rei_grunger.png" : NULL;
    unsigned w, h, x, y;
    uint8 *art;
    if (!drawing || !(art = Mods_ReadImage(drawing, &w, &h, game_palette()))) return;
    if (!strcmp(name, "tiles_town")) {
        /* the flower is tile 181; the grass around it is tile 13's */
        if (w == 16 && h == 16 && width >= 256 && height >= 192)
            for (y = 0; y < 16; y++)
                for (x = 0; x < 16; x++) {
                    uint8 c = art[y * 16 + x];
                    pixels[(176 + y) * width + 80 + x] = c != 255 ? c : pixels[(y & 7) * width + 208 + x];  /* its clean half */
                }
    } else if (w <= width && h <= height) {
        /* the new monster stands where the old one stood */
        uint32 left = width, right = 0, bottom = 0, i, j;
        for (j = 0; j < height; j++)
            for (i = 0; i < width; i++)
                if (pixels[j * width + i] != 255) {
                    if (i < left) left = i;
                    if (i + 1 > right) right = i + 1;
                    bottom = j + 1;
                }
        {
            int at_x = ((int)(left + right) - (int)w) / 2, at_y = (int)bottom - (int)h;
            if (at_x > (int)(width - w)) at_x = (int)(width - w);
            if (at_x < 0) at_x = 0;
            if (at_y < 0) at_y = 0;
            memset(pixels, 255, width * height);
            for (y = 0; y < h; y++) memcpy(pixels + (at_y + y) * width + at_x, art + y * w, w);
        }
    }
    free(art);
}

/* Returns TRUE on failure, like the original. */
static uint8 load(DATASERV_List *e) {
    const char *name = Mods_Name((unsigned)(e - g_list));
    char path[260];
    uint8 *raw;
    uint32 size = e->Size, width, height;
    if (e->Location) return FALSE;
    if (e->Type == DATATYPE_SFX) {
        replace_audio(e, name);
        if (e->Location) return FALSE;
    }
    raw = NULL;
    if (e->Type == DATATYPE_MUSIC && Mods_Find(name, "s3m", path)) raw = read_file(path, &size);
    if (!raw) { raw = read_raw(e); size = e->Size; }
    if (!raw) return TRUE;
    if (e->Type == DATATYPE_AUX && e->ID == DATAID_PALETTE) memcpy(raw, game_palette(), 768);
    if (e->Type == DATATYPE_MUSIC && Mods_Find(name, AUDIO, path)) {
        replace_audio(e, name);
        silence_module(raw, size);
    }
    if (e->Type == DATATYPE_MAP && map_size(raw, size, &width, &height)
        && Mods_Find(name, "tmx", path))
        Mods_LoadMap(path, raw + MAP_TILES, width, height);
    if (e->Decoder == DATASERV_RAWDCD) {
        e->Location = raw;
        return FALSE;
    }
    if (e->Decoder >= DATASERV_CUSTOMDCD) {
        e->Location = g_decoders[e->Decoder - DATASERV_CUSTOMDCD].CBDecoder(raw, size, e->Decoder, g_mem);
    } else {
        e->Location = decode_pcx(raw, size, &width, &height);
        if (e->Location && name) new_art(name, e->Location, width, height);
        if (e->Location && Mods_Find(name, IMAGES, path))
            Mods_LoadImage(path, e->Location, width, height, game_palette());
    }
    MemServe_Free(g_mem, raw);
    return e->Location == NULL;
}

/* --export: writes the original files, named as a mod must name them. */
static void export_all(void) {
    DATASERV_List *e;
    const uint8 *palette = game_palette();
    char path[260];
    CreateDirectoryA("export", NULL);
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++) {
        const char *name = Mods_Name((unsigned)(e - g_list));
        uint8 *raw = read_raw(e);
        if (!raw || !name) continue;
        if (e->Decoder == DATASERV_PCXDCD) {
            uint32 width, height;
            uint8 *pixels = decode_pcx(raw, e->Size, &width, &height);
            /* Opaque pictures use color 255 as a color. */
            int opaque = (e->Type == DATATYPE_AUX && (e->ID == DATAID_TITLE || e->ID == DATAID_ENDBG))
                         || e->Type == DATATYPE_BGGFX;
            sprintf(path, "export\\%s.png", name);
            if (pixels) {
                Mods_SavePng(path, pixels, width, height, palette, opaque ? -1 : 255);
                MemServe_Free(g_mem, pixels);
            }
        } else if (e->Type == DATATYPE_MAP) {
            uint32 width, height;
            sprintf(path, "export\\%s.tmx", name);
            if (map_size(raw, e->Size, &width, &height))
                Mods_SaveMap(path, raw + MAP_TILES, width, height, tileset_of(name));
        } else if (e->Type == DATATYPE_MUSIC) {
            FILE *f;
            sprintf(path, "export\\%s.s3m", name);
            if ((f = fopen(path, "wb")) != NULL) { fwrite(raw, 1, e->Size, f); fclose(f); }
        } else if (e->Type == DATATYPE_SFX) {
            uint32 half = e->Size / 2, i, header[11] = {
                0x46464952, 0, 0x45564157, 0x20746D66, 16, 0x00020001, 22050, 44100,
                0x00080002, 0x61746164, 0 };
            FILE *f;
            header[1] = 36 + half * 2;
            header[10] = half * 2;
            sprintf(path, "export\\%s.wav", name);
            if ((f = fopen(path, "wb")) != NULL) {
                fwrite(header, 1, sizeof header, f);
                for (i = 0; i < half; i++) {        /* WAV 8-bit is unsigned */
                    fputc((raw[i] + 128) & 255, f);
                    fputc((raw[half + i] + 128) & 255, f);
                }
                fclose(f);
            }
        } else if (e->Type == DATATYPE_AUX && e->ID == DATAID_PALETTE) {
            uint8 grid[256];
            int i;
            for (i = 0; i < 256; i++) grid[i] = (uint8)i;
            Mods_SavePng("export\\palette.png", grid, 16, 16, palette, -1);
        }
        MemServe_Free(g_mem, raw);
    }
}

static void unload(DATASERV_List *e) {
    if (!e->Location) return;
    if (e->Decoder >= DATASERV_CUSTOMDCD)
        g_decoders[e->Decoder - DATASERV_CUSTOMDCD].CBRelease(e->Location, e->Decoder, g_mem);
    else
        MemServe_Free(g_mem, e->Location);
    e->Location = NULL;
}

/* Keeps exactly the listed entries of one type loaded. */
uint8 TOPLEVEL DATASERV_ChangeData(uint32 type, uint8 amount, ...) {
    va_list args;
    DATASERV_List *e;
    uint32 i;
    uint8 failed = FALSE;
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++)
        if (e->Type == type) e->Source |= SOURCE_MARK;
    va_start(args, amount);
    for (i = 0; i < amount; i++) {
        e = find(type, va_arg(args, uint32));
        if (e) e->Source &= ~SOURCE_MARK;
    }
    va_end(args);
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++)
        if (e->Type == type && (e->Source & SOURCE_MARK)) unload(e);
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++) {
        if (e->Type != type) continue;
        if (e->Source & SOURCE_MARK) e->Source &= ~SOURCE_MARK;
        else failed |= load(e);
    }
    return failed;
}

uint8 TOPLEVEL DATASERV_LoadData(uint32 type, uint8 amount, ...) {
    va_list args;
    uint32 i;
    uint8 failed = FALSE;
    va_start(args, amount);
    for (i = 0; i < amount && !failed; i++) {
        DATASERV_List *e = find(type, va_arg(args, uint32));
        if (e) failed = load(e);
    }
    va_end(args);
    return failed;
}

void TOPLEVEL DATASERV_FreeData(uint32 type, uint8 amount, ...) {
    va_list args;
    uint32 i;
    va_start(args, amount);
    for (i = 0; i < amount; i++) {
        DATASERV_List *e = find(type, va_arg(args, uint32));
        if (e) unload(e);
    }
    va_end(args);
}

int Data_IsTileset(const void *pixels, const char *name) {
    DATASERV_List *e;
    for (e = g_list; e && (e->Source & SOURCE_MASK) != DATASERV_EOL; e++)
        if (e->Location == pixels)
            return !strcmp(Mods_Name((unsigned)(e - g_list)), name);
    return 0;
}

void *TOPLEVEL DATASERV_GetPointer(uint32 type, uint32 id) {
    DATASERV_List *e = find(type, id);
    return e ? e->Location : NULL;
}

void TOPLEVEL DATASERV_Flush(void) {
    DATASERV_List *e;
    for (e = g_list; (e->Source & SOURCE_MASK) != DATASERV_EOL; e++) unload(e);
}

void TOPLEVEL DATASERV_UnInit(void) {
    MemServe_Flush(g_mem);
    MemServe_DestroyList(g_mem);
    g_mem = NULL;
}
