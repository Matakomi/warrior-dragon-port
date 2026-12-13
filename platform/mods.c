/* Replacement files. Images are read with the Windows Imaging Component and
   audio with Media Foundation, so no extra libraries are needed. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <objbase.h>
#include <wincodec.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mods.h"

#define MAX_IDS 64

/* Same order as the entries of g_DataList. */
static const char *const NAMES[] = {
    "font", "palette", "dialog", "hero", "title", "lumfont", "circle", "worldbattlemap", "ending",
    "music_title", "music_town", "music_sad", "music_world", "music_cave", "music_battle",
    "music_castle", "music_boss",
    "sfx_enemyhit", "sfx_enemymiss", "sfx_heal", "sfx_hit", "sfx_letter1", "sfx_letter2",
    "sfx_miss", "sfx_receive", "sfx_select", "sfx_buy", "sfx_chest",
    "map_town1", "map_town2", "map_town3", "map_town4", "map_world", "map_cave1", "map_cave2",
    "map_cave3a", "map_cave3b", "map_castle",
    "tiles_town", "tiles_world", "tiles_cave", "tiles_castle",
    "npc_brownguy", "npc_redguy", "npc_bluewoman", "npc_greenkid", "npc_oldman",
    "npc_dragonslayer", "npc_sign", "npc_treasure", "npc_gate", "npc_torch",
    "bg_grass", "bg_cave", "bg_castle", "bg_desert",
    "enemy_woodgrip", "enemy_treeclaw", "enemy_stonefist", "enemy_blubbo", "enemy_superblubbo",
    "enemy_yellowjacket", "enemy_hornet", "enemy_steelhornet", "enemy_hunter", "enemy_fighter",
    "enemy_evilmonk", "enemy_darkpreacher", "enemy_sorcerer", "enemy_pegasus",
    "enemy_greatpegasus", "enemy_goldpegasus", "enemy_crawler", "enemy_tunneller",
    "enemy_parasite", "enemy_spider", "enemy_metalspider", "enemy_blueslime", "enemy_greyslime",
    "enemy_dragonslayer", "enemy_snakegrunger", "enemy_goblin", "enemy_grungerking",
};

const char *Mods_Name(unsigned entry) {
    return entry < sizeof NAMES / sizeof NAMES[0] ? NAMES[entry] : NULL;
}

void Mods_Log(const char *format, ...) {
    static int started;
    va_list args;
    FILE *f = fopen("mods.log", started ? "a" : "w");
    if (!f) return;
    started = 1;
    va_start(args, format);
    vfprintf(f, format, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}

/* ---- finding files ---- */

static int try_folder(const char *folder, const char *name, const char *extensions, char *path) {
    const char *e = extensions;
    while (*e) {
        int n = (int)strcspn(e, "|");
        _snprintf(path, MAX_PATH - 1, "%s\\%s.%.*s", folder, name, n, e);
        path[MAX_PATH - 1] = 0;
        if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) return 1;
        e += n + (e[n] == '|');
    }
    return 0;
}

/* ---- which mods are on ---- */

#define MAX_MODS 128

static char g_mods[MAX_MODS][MAX_PATH];     /* lowest priority first */
static int g_mod_count = -1;

static int by_name(const void *a, const void *b) { return _stricmp(a, b); }

static void add_mod(const char *folder) {
    if (g_mod_count == MAX_MODS) return;
    if (!strcmp(folder, ".")) strcpy(g_mods[g_mod_count++], "mods");
    else _snprintf(g_mods[g_mod_count++], MAX_PATH - 1, "mods\\%s", folder);
}

/* The launcher gives a list with --modlist=file. Without it, every subfolder
   of mods\ is on, in alphabetical order, and loose files in mods\ win. */
static void find_mods(void) {
    const char *command = GetCommandLineA(), *option;
    WIN32_FIND_DATAA found;
    HANDLE search;
    char line[MAX_PATH];

    if (g_mod_count >= 0) return;
    g_mod_count = 0;
    if (strstr(command, "--nomods")) return;
    option = strstr(command, "--modlist=");
    if (option) {
        FILE *f;
        char file[MAX_PATH] = "";
        sscanf(option + 10, "%255[A-Za-z0-9_.-]", file);
        if ((f = fopen(file, "r")) == NULL) return;
        while (fgets(line, sizeof line, f)) {
            line[strcspn(line, "\r\n")] = 0;
            if (line[0] && !strstr(line, "..")) add_mod(line);
        }
        fclose(f);
        return;
    }
    search = FindFirstFileA("mods\\*", &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && found.cFileName[0] != '.')
                add_mod(found.cFileName);
        } while (FindNextFileA(search, &found));
        FindClose(search);
        qsort(g_mods, g_mod_count, MAX_PATH, by_name);
    }
    add_mod(".");
}

int Mods_Find(const char *name, const char *extensions, char *path) {
    int i;
    find_mods();
    if (!name) return 0;
    for (i = g_mod_count - 1; i >= 0; i--)
        if (try_folder(g_mods[i], name, extensions, path)) return 1;
    return 0;
}

/* Saved games keep a copy of the map, so mods that change maps get their own
   saves. Everything else shares the original ones. */
static const char *base_save_folder(void) {
    static char folder[MAX_PATH];
    static int ready;
    static char names[MAX_MODS][MAX_PATH];
    char joined[MAX_PATH] = "", path[MAX_PATH];
    int i, count = 0, too_long = 0;
    unsigned entry, hash = 2166136261u;

    if (ready) return folder;
    ready = 1;
    find_mods();
    for (i = 0; i < g_mod_count; i++) {
        for (entry = 0; entry < sizeof NAMES / sizeof NAMES[0]; entry++) {
            if (strncmp(NAMES[entry], "map_", 4)) continue;
            if (!try_folder(g_mods[i], NAMES[entry], "tmx", path)) continue;
            strcpy(names[count++], strchr(g_mods[i], '\\') ? strchr(g_mods[i], '\\') + 1 : "soltos");
            break;
        }
    }
    if (!count) return folder;
    qsort(names, count, MAX_PATH, by_name);
    for (i = 0; i < count; i++) {
        const char *c;
        for (c = names[i]; *c; c++) hash = (hash ^ (unsigned char)tolower((unsigned char)*c)) * 16777619u;
        hash = (hash ^ '+') * 16777619u;
        if (strlen(joined) + strlen(names[i]) + 2 > 60) too_long = 1;
        else { if (i) strcat(joined, "+"); strcat(joined, names[i]); }
    }
    if (too_long) sprintf(joined, "mods-%08x", hash);
    CreateDirectoryA("saves", NULL);
    _snprintf(folder, sizeof folder - 1, "saves\\%s\\", joined);
    CreateDirectoryA(folder, NULL);
    Mods_Log("saved games in %s (a mod changes maps)", folder);
    return folder;
}

/* File 1 keeps the place the logs always had; 2 and 3 get a folder in it. */
static int g_file = 1;

void Mods_SetFile(int number) { g_file = number < 1 || number > 3 ? 1 : number; }

int Mods_File(void) { return g_file; }

const char *Mods_SaveFolder(void) {
    static char folder[MAX_PATH];
    if (g_file == 1) return base_save_folder();
    _snprintf(folder, sizeof folder - 1, "%sfile%d\\", base_save_folder(), g_file);
    CreateDirectoryA(folder, NULL);
    return folder;
}

/* ---- Windows codecs ---- */

static void start_com(void) {
    static int started;
    if (started) return;
    started = 1;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    MFStartup(MF_VERSION, MFSTARTUP_LITE);
}

static void wide(const char *path, WCHAR *out) {
    MultiByteToWideChar(CP_ACP, 0, path, -1, out, MAX_PATH);
}

static IWICImagingFactory *imaging(void) {
    static IWICImagingFactory *factory;
    start_com();
    if (!factory)
        CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER,
                         &IID_IWICImagingFactory, (void **)&factory);
    return factory;
}

/* The nearest palette entry; 255 is reserved for transparency. */
static unsigned char nearest(const unsigned char *palette, int r, int g, int b) {
    int i, best = 0, distance = 0x7FFFFFFF;
    for (i = 0; i < 255; i++) {
        int dr = r - palette[i * 3], dg = g - palette[i * 3 + 1], db = b - palette[i * 3 + 2];
        int d = 2 * dr * dr + 4 * dg * dg + 3 * db * db;
        if (d < distance) { distance = d; best = i; }
    }
    return (unsigned char)best;
}

/* BGRA pixels of a whole image, or NULL. */
static unsigned char *read_bgra(const char *path, unsigned *width, unsigned *height) {
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *converter = NULL;
    unsigned char *pixels = NULL;
    WCHAR name[MAX_PATH];
    UINT w, h;

    if (!imaging()) return NULL;
    wide(path, name);
    if (SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(imaging(), name, NULL, GENERIC_READ,
                  WICDecodeMetadataCacheOnDemand, &decoder))
        && SUCCEEDED(IWICBitmapDecoder_GetFrame(decoder, 0, &frame))
        && SUCCEEDED(IWICImagingFactory_CreateFormatConverter(imaging(), &converter))
        && SUCCEEDED(IWICFormatConverter_Initialize(converter, (IWICBitmapSource *)frame,
                     &GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, NULL, 0.0,
                     WICBitmapPaletteTypeCustom))
        && SUCCEEDED(IWICFormatConverter_GetSize(converter, &w, &h))
        && w && h && w <= 4096 && h <= 4096
        && (pixels = malloc((size_t)w * h * 4)) != NULL) {
        if (SUCCEEDED(IWICFormatConverter_CopyPixels(converter, NULL, w * 4, w * h * 4, pixels))) {
            *width = w;
            *height = h;
        } else {
            free(pixels);
            pixels = NULL;
        }
    }
    if (converter) IWICFormatConverter_Release(converter);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    return pixels;
}

int Mods_LoadImage(const char *path, unsigned char *pixels, unsigned width, unsigned height,
                   const unsigned char *palette) {
    unsigned w, h, i;
    unsigned char *bgra = read_bgra(path, &w, &h);
    if (!bgra) {
        Mods_Log("%s: could not be read as an image", path);
        return 0;
    }
    if (w != width || h != height) {
        Mods_Log("%s: ignored, it is %ux%u and must be %ux%u", path, w, h, width, height);
        free(bgra);
        return 0;
    }
    for (i = 0; i < w * h; i++) {
        const unsigned char *p = bgra + i * 4;
        pixels[i] = p[3] < 128 ? 255 : nearest(palette, p[2], p[1], p[0]);
    }
    free(bgra);
    Mods_Log("%s: loaded", path);
    return 1;
}

unsigned char *Mods_ReadImage(const char *path, unsigned *width, unsigned *height,
                              const unsigned char *palette) {
    unsigned i;
    unsigned char *pixels, *bgra = read_bgra(path, width, height);
    if (!bgra) return NULL;
    pixels = malloc((size_t)*width * *height);
    if (pixels)
        for (i = 0; i < *width * *height; i++) {
            const unsigned char *p = bgra + i * 4;
            pixels[i] = p[3] < 128 ? 255 : nearest(palette, p[2], p[1], p[0]);
        }
    free(bgra);
    return pixels;
}

int Mods_LoadTrueColor(const char *path, unsigned *pixels, unsigned width, unsigned height) {
    unsigned w, h, i;
    unsigned char *bgra = read_bgra(path, &w, &h);
    if (!bgra) {
        Mods_Log("%s: could not be read as an image", path);
        return 0;
    }
    if (w != width || h != height) {
        Mods_Log("%s: ignored, it is %ux%u and must be %ux%u", path, w, h, width, height);
        free(bgra);
        return 0;
    }
    for (i = 0; i < w * h; i++)
        pixels[i] = (unsigned)bgra[i * 4 + 2] << 16 | (unsigned)bgra[i * 4 + 1] << 8 | bgra[i * 4];
    free(bgra);
    return 1;
}

int Mods_LoadPalette(const char *path, unsigned char *colors) {
    unsigned w, h, i;
    unsigned char *bgra = read_bgra(path, &w, &h);
    if (!bgra || w != 16 || h != 16) {
        Mods_Log("%s: ignored, a palette must be a 16x16 image", path);
        free(bgra);
        return 0;
    }
    for (i = 0; i < 256; i++) {
        colors[i * 3] = bgra[i * 4 + 2];
        colors[i * 3 + 1] = bgra[i * 4 + 1];
        colors[i * 3 + 2] = bgra[i * 4];
    }
    free(bgra);
    Mods_Log("%s: loaded", path);
    return 1;
}

int Mods_SavePng(const char *path, const unsigned char *pixels, unsigned width, unsigned height,
                 const unsigned char *palette, int transparent) {
    IWICStream *stream = NULL;
    IWICBitmapEncoder *encoder = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    unsigned char *bgra;
    WCHAR name[MAX_PATH];
    unsigned i;
    int ok = 0;

    if (!imaging()) return 0;
    bgra = malloc((size_t)width * height * 4);
    if (!bgra) return 0;
    for (i = 0; i < width * height; i++) {
        const unsigned char *c = palette + pixels[i] * 3;
        bgra[i * 4] = c[2];
        bgra[i * 4 + 1] = c[1];
        bgra[i * 4 + 2] = c[0];
        bgra[i * 4 + 3] = pixels[i] == transparent ? 0 : 255;
    }
    wide(path, name);
    if (SUCCEEDED(IWICImagingFactory_CreateStream(imaging(), &stream))
        && SUCCEEDED(IWICStream_InitializeFromFilename(stream, name, GENERIC_WRITE))
        && SUCCEEDED(IWICImagingFactory_CreateEncoder(imaging(), &GUID_ContainerFormatPng, NULL, &encoder))
        && SUCCEEDED(IWICBitmapEncoder_Initialize(encoder, (IStream *)stream, WICBitmapEncoderNoCache))
        && SUCCEEDED(IWICBitmapEncoder_CreateNewFrame(encoder, &frame, NULL))
        && SUCCEEDED(IWICBitmapFrameEncode_Initialize(frame, NULL))
        && SUCCEEDED(IWICBitmapFrameEncode_SetSize(frame, width, height))
        && SUCCEEDED(IWICBitmapFrameEncode_SetPixelFormat(frame, &format))
        && SUCCEEDED(IWICBitmapFrameEncode_WritePixels(frame, height, width * 4, width * height * 4, bgra))
        && SUCCEEDED(IWICBitmapFrameEncode_Commit(frame))
        && SUCCEEDED(IWICBitmapEncoder_Commit(encoder)))
        ok = 1;
    if (frame) IWICBitmapFrameEncode_Release(frame);
    if (encoder) IWICBitmapEncoder_Release(encoder);
    if (stream) IWICStream_Release(stream);
    free(bgra);
    return ok;
}

/* OGG Vorbis, which Windows may lack, with third_party/stb_vorbis.c. */
int stb_vorbis_decode_filename(const char *filename, int *channels, int *sample_rate,
                               short **output);

static short *load_ogg(const char *path, unsigned rate, unsigned *frames) {
    int channels, source_rate, length;
    short *source = NULL, *out;
    unsigned i, total;

    length = stb_vorbis_decode_filename(path, &channels, &source_rate, &source);
    if (length <= 0 || channels < 1 || source_rate < 1) {
        Mods_Log("%s: not an OGG Vorbis file", path);
        free(source);
        return NULL;
    }
    total = (unsigned)((unsigned __int64)length * rate / source_rate);
    out = total && total < 128u * 1024 * 1024 ? malloc((size_t)total * 4) : NULL;
    if (out) {
        for (i = 0; i < total; i++) {
            double at = (double)i * source_rate / rate;
            int a = (int)at, b = a + 1 < length ? a + 1 : a, side;
            double part = at - a;
            for (side = 0; side < 2; side++) {
                int c = side < channels ? side : 0;     /* mono plays on both */
                int first = source[a * channels + c], second = source[b * channels + c];
                out[i * 2 + side] = (short)(first + (second - first) * part);
            }
        }
        *frames = total;
        Mods_Log("%s: loaded, %u.%u s", path, total / rate, total * 10 / rate % 10);
    }
    free(source);
    return out;
}

short *Mods_LoadAudio(const char *path, unsigned rate, unsigned *frames) {
    IMFSourceReader *reader = NULL;
    IMFMediaType *type = NULL;
    unsigned char *data = NULL;
    size_t used = 0, room = 0;
    WCHAR name[MAX_PATH];
    HRESULT hr;
    const char *extension = strrchr(path, '.');

    if (extension && !_stricmp(extension, ".ogg")) return load_ogg(path, rate, frames);
    start_com();
    wide(path, name);
    hr = MFCreateSourceReaderFromURL(name, NULL, &reader);
    if (SUCCEEDED(hr)) hr = MFCreateMediaType(&type);
    if (SUCCEEDED(hr)) {
        IMFMediaType_SetGUID(type, &MF_MT_MAJOR_TYPE, &MFMediaType_Audio);
        IMFMediaType_SetGUID(type, &MF_MT_SUBTYPE, &MFAudioFormat_PCM);
        IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
        IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_NUM_CHANNELS, 2);
        IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_SAMPLES_PER_SECOND, rate);
        IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_BLOCK_ALIGNMENT, 4);
        IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, rate * 4);
        hr = IMFSourceReader_SetCurrentMediaType(reader,
                (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, NULL, type);
    }
    while (SUCCEEDED(hr)) {
        IMFSample *sample = NULL;
        IMFMediaBuffer *buffer = NULL;
        DWORD flags = 0, length = 0;
        BYTE *bytes;
        hr = IMFSourceReader_ReadSample(reader, (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM,
                                        0, NULL, &flags, NULL, &sample);
        if (SUCCEEDED(hr) && sample) {
            hr = IMFSample_ConvertToContiguousBuffer(sample, &buffer);
            if (SUCCEEDED(hr)) hr = IMFMediaBuffer_Lock(buffer, &bytes, NULL, &length);
            if (SUCCEEDED(hr)) {
                if (used + length > room) {
                    unsigned char *bigger;
                    room = (used + length) * 2;
                    bigger = room < 512u * 1024 * 1024 ? realloc(data, room) : NULL;
                    if (bigger) data = bigger; else hr = E_OUTOFMEMORY;
                }
                if (SUCCEEDED(hr)) { memcpy(data + used, bytes, length); used += length; }
                IMFMediaBuffer_Unlock(buffer);
            }
        }
        if (buffer) IMFMediaBuffer_Release(buffer);
        if (sample) IMFSample_Release(sample);
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) break;
    }
    if (type) IMFMediaType_Release(type);
    if (reader) IMFSourceReader_Release(reader);
    if (FAILED(hr) || used < 4) {
        Mods_Log("%s: Windows could not decode this audio (error %08lX)", path, hr);
        free(data);
        return NULL;
    }
    *frames = (unsigned)(used / 4);
    Mods_Log("%s: loaded, %u.%u s", path, *frames / rate, *frames * 10 / rate % 10);
    return (short *)data;
}

/* ---- maps ---- */

static unsigned attribute(const char *tag, const char *name) {
    const char *end = strchr(tag, '>'), *at = strstr(tag, name);
    return at && end && at < end ? (unsigned)strtoul(at + strlen(name), NULL, 10) : 0;
}

/* Fills `tiles` from the first layer; leaves it alone on any problem. */
int Mods_LoadMap(const char *path, unsigned char *tiles, unsigned width, unsigned height) {
    FILE *f = fopen(path, "rb");
    char *text = NULL;
    const char *map, *data, *p, *problem = NULL;
    unsigned char *out = NULL;
    unsigned i = 0, count = width * height;
    long length = 0;

    if (f && !fseek(f, 0, SEEK_END) && (length = ftell(f)) > 0 && length < 16 * 1024 * 1024
        && !fseek(f, 0, SEEK_SET) && (text = malloc((size_t)length + 1)) != NULL)
        text[fread(text, 1, (size_t)length, f)] = 0;
    if (f) fclose(f);
    if (!text) { Mods_Log("%s: could not be read", path); return 0; }

    map = strstr(text, "<map ");
    data = map ? strstr(map, "<data") : NULL;
    if (!data) problem = "it is not a Tiled map";
    else if (attribute(map, " width=\"") != width || attribute(map, " height=\"") != height)
        problem = "the map size must not change";
    else if (!(p = strstr(data, "encoding=\"csv\"")) || p > strchr(data, '>'))
        problem = "save it with Tile Layer Format = CSV";
    else if (strstr(data, "<chunk"))
        problem = "turn off the Infinite map option";
    else if ((out = malloc(count)) != NULL) {
        p = strchr(data, '>') + 1;
        while (i < count && *p && *p != '<') {
            if (*p >= '0' && *p <= '9') {
                char *end;
                /* the top bits are Tiled's flip flags; tiles count from 1 */
                unsigned long gid = strtoul(p, &end, 10) & 0x1FFFFFFF;
                if (gid < 1 || gid > 256) { problem = "it has empty cells or a second tile set"; break; }
                out[i++] = (unsigned char)(gid - 1);
                p = end;
            } else {
                p++;
            }
        }
        if (!problem && i < count) problem = "the layer is incomplete";
    }
    if (!problem && out) memcpy(tiles, out, count);
    if (problem) Mods_Log("%s: ignored, %s", path, problem);
    else Mods_Log("%s: loaded", path);
    free(out);
    free(text);
    return !problem;
}

int Mods_SaveMap(const char *path, const unsigned char *tiles, unsigned width, unsigned height,
                 const char *tileset) {
    unsigned x, y, i;
    FILE *f = fopen(path, "w");
    if (!f) return 0;
    fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
               "<map version=\"1.8\" orientation=\"orthogonal\" renderorder=\"right-down\" "
               "width=\"%u\" height=\"%u\" tilewidth=\"16\" tileheight=\"16\" infinite=\"0\" "
               "nextlayerid=\"2\" nextobjectid=\"1\">\n"
               " <tileset firstgid=\"1\" name=\"%s\" tilewidth=\"16\" tileheight=\"16\" "
               "tilecount=\"256\" columns=\"16\">\n"
               "  <image source=\"%s.png\" width=\"256\" height=\"256\"/>\n",
            width, height, tileset, tileset);
    for (i = 128; i < 256; i++)
        fprintf(f, "  <tile id=\"%u\"><properties><property name=\"solid\" type=\"bool\" "
                   "value=\"true\"/></properties></tile>\n", i);
    fprintf(f, " </tileset>\n <layer id=\"1\" name=\"map\" width=\"%u\" height=\"%u\">\n"
               "  <data encoding=\"csv\">\n", width, height);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++)
            fprintf(f, "%u%s", tiles[y * width + x] + 1, x + 1 < width || y + 1 < height ? "," : "");
        fputc('\n', f);
    }
    fprintf(f, "</data>\n </layer>\n</map>\n");
    return !fclose(f);
}

/* ---- replacement songs ---- */

static struct { short *samples; unsigned frames, position; } g_songs[MAX_IDS];
static unsigned g_song;
static unsigned g_sizes[MAX_IDS];

void Mods_SetSong(unsigned id, short *samples, unsigned frames) {
    if (id >= MAX_IDS) return;
    free(g_songs[id].samples);
    g_songs[id].samples = samples;
    g_songs[id].frames = frames;
    g_songs[id].position = 0;
}

void Mods_StartSong(unsigned id, int resume) {
    g_song = id < MAX_IDS ? id : 0;
    if (!resume) g_songs[g_song].position = 0;
}

void Mods_MixSong(void *buffer, unsigned bytes, unsigned volume, unsigned full) {
    short *out = buffer;
    unsigned i, channel;
    if (!buffer || !full || !g_songs[g_song].samples) return;
    for (i = 0; i < bytes / 4; i++) {
        const short *in = g_songs[g_song].samples + g_songs[g_song].position * 2;
        for (channel = 0; channel < 2; channel++, out++) {
            int mixed = *out + (int)((__int64)in[channel] * volume / full);
            *out = (short)(mixed > 32767 ? 32767 : mixed < -32768 ? -32768 : mixed);
        }
        if (++g_songs[g_song].position >= g_songs[g_song].frames) g_songs[g_song].position = 0;
    }
}

void Mods_SetSoundSize(unsigned id, unsigned bytes) {
    if (id < MAX_IDS) g_sizes[id] = bytes;
}

unsigned Mods_SoundSize(unsigned id, unsigned original) {
    return id < MAX_IDS && g_sizes[id] ? g_sizes[id] : original;
}
