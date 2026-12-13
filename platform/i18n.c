/* Language files are UTF-8, like all text the game draws. Entries look like this, with \n for a new line (\1 in the game) and \p
   for "wait for a key" (\2):

       < The %s attacks!
       > {O|A} %s ataca!

   A name's gender follows a bar: "> Aranha|f". */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "i18n.h"

#define MAX_ENTRIES 1024
#define LINE_SIZE 2048

typedef struct { char *key, *text; char gender; } Entry;

static Entry g_entries[MAX_ENTRIES];
static int g_count;
static char g_code[16] = "en";

static const Entry *find(const char *key) {
    int i;
    for (i = 0; i < g_count; i++)
        if (!strcmp(g_entries[i].key, key)) return &g_entries[i];
    return NULL;
}

/* Copies a UTF-8 line, applying the \n and \p escapes. */
static void decode(const char *in, char *out) {
    while (*in && *in != '\r' && *in != '\n') {
        char c = *in++;
        if (c == '\\' && (*in == 'n' || *in == 'p'))
            c = *in++ == 'n' ? 1 : 2;
        *out++ = c;
    }
    *out = 0;
}

/* A translation must keep the format specifiers, or sprintf would crash. */
static int same_formats(const char *a, const char *b) {
    for (;;) {
        a = strchr(a, '%');
        b = strchr(b, '%');
        if (!a || !b) return !a && !b;
        a++;
        b++;
        while (*a == 'l') a++;
        while (*b == 'l') b++;
        if (*a++ != *b++) return 0;
    }
}

static void load(const char *path) {
    FILE *f = fopen(path, "rb");
    char line[LINE_SIZE], decoded[LINE_SIZE], key[LINE_SIZE] = "";
    if (!f) return;
    while (g_count < MAX_ENTRIES && fgets(line, sizeof line, f)) {
        char *start = line;
        if (!strncmp(start, "\xEF\xBB\xBF", 3)) start += 3;
        if (start[0] == '<' && start[1] == ' ') {
            decode(start + 2, key);
        } else if (start[0] == '>' && start[1] == ' ' && key[0]) {
            Entry *e = &g_entries[g_count];
            char *bar;
            decode(start + 2, decoded);
            /* "|m", "|f" or "|n" at the very end marks a name's gender. */
            bar = strrchr(decoded, '|');
            e->gender = 'm';
            if (bar && bar[1] && strchr("mfn", bar[1]) && !bar[2]) {
                e->gender = bar[1];
                *bar = 0;
            }
            /* Only keys with a % are ever used as format strings. */
            if (!strchr(key, '%') || same_formats(key, decoded)) {
                e->key = _strdup(key);
                e->text = _strdup(decoded);
                g_count++;
            } else {
                fprintf(stderr, "i18n: format mismatch for \"%s\"\n", key);
            }
            key[0] = 0;
        }
    }
    fclose(f);
}

/* The language file that matches the Windows display language, if any. */
static const char *system_language(void) {
    LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
    case LANG_PORTUGUESE: return "pt-BR";
    case LANG_FRENCH: return "fr";
    case LANG_ITALIAN: return "it";
    case LANG_GERMAN: return "de";
    case LANG_SPANISH:
        return SUBLANGID(id) == SUBLANG_SPANISH || SUBLANGID(id) == SUBLANG_SPANISH_MODERN
            ? "es-ES" : "es-419";
    case LANG_CZECH: return "cs";
    case LANG_HUNGARIAN: return "hu";
    case LANG_POLISH: return "pl";
    case LANG_TURKISH: return "tr";
    case LANG_RUSSIAN: return "ru";
    case LANG_UKRAINIAN: return "uk";
    default: return "";
    }
}

const char *I18N_Language(void) { return g_code; }

/* Old strings are not freed: the game may still be showing one. */
void I18N_SetLanguage(const char *code) {
    char path[64];
    g_count = 0;
    strcpy(g_code, "en");               /* the text built into the game */
    if (!code[0] || !_stricmp(code, "en")) return;
    snprintf(path, sizeof path, "lang\\%.15s.txt", code);
    load(path);
    if (g_count) snprintf(g_code, sizeof g_code, "%.15s", code);
}

void I18N_Init(const char *command_line, const char *saved) {
    char code[16] = "";
    const char *option = command_line ? strstr(command_line, "--lang=") : NULL;
    if (option) sscanf(option + 7, "%15[A-Za-z0-9_-]", code);
    else if (saved[0]) snprintf(code, sizeof code, "%s", saved);
    else strcpy(code, system_language());
    I18N_SetLanguage(code);
}

#ifdef WD_TESTHOOKS
static void report_missing(const char *key) {
    static char seen[256][96];
    static int count;
    FILE *f;
    int i;
    if (!g_count || !strpbrk(key, "abcdefghijklmnopqrstuvwxyz")) return;
    for (i = 0; i < count; i++)
        if (!strncmp(seen[i], key, 95)) return;
    if (count < 256) strncpy(seen[count++], key, 95);
    f = fopen("missing.txt", "a");
    if (f) { fprintf(f, "%s\n", key); fclose(f); }
}
#endif

static int is_control(char c) { return c == 1 || c == 2; }

char *T(const char *english) {
    static char ring[8][4096];
    static int next;
    char core[LINE_SIZE];
    const Entry *e;
    const char *begin = english, *end;
    char *out;
    if (!english || !g_count) return (char *)english;
    while (is_control(*begin)) begin++;
    end = begin + strlen(begin);
    while (end > begin && is_control(end[-1])) end--;
    if (end == begin || end - begin >= LINE_SIZE) return (char *)english;
    memcpy(core, begin, end - begin);
    core[end - begin] = 0;
    e = find(core);
    if (!e) {
#ifdef WD_TESTHOOKS
        report_missing(core);
#endif
        return (char *)english;
    }
    if (begin == english && !*end) return e->text;
    out = ring[next++ & 7];
    snprintf(out, sizeof ring[0], "%.*s%s%s", (int)(begin - english), english, e->text, end);
    return out;
}

/* 0 masculine, 1 feminine, 2 neuter: the position inside {m|f|n}. */
static int gender_of(const char *name) {
    const Entry *e = name ? find(name) : NULL;
    return !e || e->gender == 'm' ? 0 : e->gender == 'f' ? 1 : 2;
}

char *TF(const char *english_format, const char *name1, const char *name2) {
    static char buffers[4][2048];
    static int next;
    const char *in = T(english_format);
    char *out = buffers[next++ & 3], *write = out, *limit = out + sizeof buffers[0] - 1;
    while (*in && write < limit) {
        const char *close;
        if (*in == '{' && (close = strchr(in, '}')) && memchr(in, '|', close - in)) {
            const char *from = in + 1, *name = name1, *bar;
            int skip;
            if (from[0] == '2' && from[1] == ':') { from += 2; name = name2; }
            /* A missing neuter form falls back to the first one. */
            for (skip = gender_of(name); skip; skip--) {
                bar = memchr(from, '|', close - from);
                if (!bar) { from = in + (name == name2 && in[1] == '2' ? 3 : 1); break; }
                from = bar + 1;
            }
            while (from < close && *from != '|' && write < limit) *write++ = *from++;
            in = close + 1;
        } else {
            *write++ = *in++;
        }
    }
    *write = 0;
    return out;
}

void I18N_Menu(const char *options, char *out, unsigned size) {
    char token[256];
    unsigned length = 0, used = 0;
    for (;; options++) {
        if (*options == 0 || is_control(*options)) {
            const char *text;
            token[length] = 0;
            text = length ? T(token) : token;
            while (*text && used + 2 < size) out[used++] = *text++;
            length = 0;
            if (!*options) break;
            if (used + 1 < size) out[used++] = *options;
        } else if (length + 1 < sizeof token) {
            token[length++] = *options;
        }
    }
    out[used] = 0;
}
