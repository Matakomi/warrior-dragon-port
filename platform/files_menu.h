/* The three save files: their names, typed by the player, and the clearing of
   a file for a new game. Included by lowos_win32.c, after ingame_menu.h. */

#include <sys/stat.h>
#include <time.h>

#define NAME_MAX_CHARS 12

static char g_name[NAME_MAX_CHARS * 3 + 1];     /* UTF-8, being typed */
static int g_name_chars, g_name_done;           /* done: 1 keep, -1 give up */

static void name_char(unsigned code) {
    size_t n = strlen(g_name);
    if (!g_naming || g_name_done) return;
    if (code == 13) g_name_done = 1;
    else if (code == 27) g_name_done = -1;
    else if (code == 8) {
        while (n && (g_name[--n] & 0xC0) == 0x80) {}
        if (g_name_chars) { g_name[n] = 0; g_name_chars--; }
    } else if (code >= 32 && code < 0x800 && g_name_chars < NAME_MAX_CHARS && GameFont_Has(code)
               && !(code == ' ' && !n)) {
        if (code < 0x80) g_name[n++] = (char)code;
        else {
            g_name[n++] = (char)(0xC0 | code >> 6);
            g_name[n++] = (char)(0x80 | (code & 0x3F));
        }
        g_name[n] = 0;
        g_name_chars++;
    }
}

static void name_path(int number, char *path, size_t size) {
    int in_use = Mods_File();
    Mods_SetFile(number);
    snprintf(path, size, "%sname.txt", Mods_SaveFolder());
    Mods_SetFile(in_use);
}

static void read_name(int number, char *name, size_t size) {
    char path[MAX_PATH];
    FILE *f;
    name_path(number, path, sizeof path);
    name[0] = 0;
    if (!(f = fopen(path, "rb"))) return;
    if (!fgets(name, (int)size, f)) name[0] = 0;
    fclose(f);
    name[strcspn(name, "\r\n\1\2")] = 0;
}

/* When an adventure log of the file in use was written, as its date and time
   ("" without one). */
const char *Port_SaveDate(int log) {
    static char text[32];
    char path[MAX_PATH];
    struct _stat info;
    struct tm *when;
    snprintf(path, sizeof path, "%sADVLOG%d.SAV", Mods_SaveFolder(), log);
    text[0] = 0;
    if (_stat(path, &info) || !(when = localtime(&info.st_mtime))) return text;
    strftime(text, sizeof text, _stricmp(I18N_Language(), "en") ? "%d/%m/%y %H:%M" : "%m/%d/%y %H:%M", when);
    return text;
}

/* What the title screen calls a file. */
const char *Port_FileLabel(int number) {
    static char labels[3][sizeof g_name + 8];
    char name[sizeof g_name];
    char *label = labels[(number - 1) % 3];
    read_name(number, name, sizeof name);
    if (name[0]) snprintf(label, sizeof labels[0], "%d. %s", number, name);
    else snprintf(label, sizeof labels[0], "File %d", number);
    return label;
}

/* Typing the name of a file. Esc goes back and returns 0, leaving the name as
   it was; Enter on an empty line takes the name away. */
int Port_AskName(int number) {
    const char *s;
    char path[MAX_PATH], shown[sizeof g_name + 2];
    uint32 frames = 0;
    FILE *f;
    read_name(number, g_name, sizeof g_name);
    for (g_name_chars = 0, s = g_name; *s; s++) g_name_chars += (*s & 0xC0) != 0x80;
    freeze();
    LOWOS_ClearKeyboard();
    LOWOS_ClearJoystick(0);
    g_name_done = 0;
    g_naming = 1;
    while (!g_name_done) {
        uint8 pad;
        LOWOS_Poll();
        pad = LOWOS_GetJoyEvent(0);
        if (pad & 16) g_name_done = 1;
        else if (pad & 32) g_name_done = -1;
        LOWOS_ClearKeyboard();
        lay_under(g_under_back ^ 1, g_under_width);
        DrawDialogFrame(56, 64, 208, 72);
        menu_text(T("Name this file:"), 160, 74, GFXFF_CENTERED);
        snprintf(shown, sizeof shown, "%s%s", g_name, frames++ / 20 % 2 ? " " : "_");
        menu_text(shown, 120, 90, 0);
        menu_text(T("Enter: confirm"), 160, 106, GFXFF_CENTERED);
        menu_text(T("Esc: back"), 160, 118, GFXFF_CENTERED);
        LOWOS_EndFrame();
    }
    g_naming = 0;
    g_menu_request = 0;
    thaw();
    if (g_name_done < 0) return 0;
    while (g_name[0] && g_name[strlen(g_name) - 1] == ' ') g_name[strlen(g_name) - 1] = 0;
    name_path(number, path, sizeof path);
    if (!g_name[0]) DeleteFileA(path);
    else if ((f = fopen(path, "wb")) != NULL) {
        fputs(g_name, f);
        fclose(f);
    }
    return 1;
}

/* Whether the player gave the file a name. */
int Port_FileNamed(int number) {
    char name[sizeof g_name];
    read_name(number, name, sizeof name);
    return name[0] != 0;
}

/* Deletes a file: its adventure logs and its name. */
void Port_DeleteFile(int number) {
    char path[MAX_PATH];
    void Port_EraseSaves(int number);
    Port_EraseSaves(number);
    name_path(number, path, sizeof path);
    DeleteFileA(path);
}

/* A new game on a used file: its adventure logs go (the player was warned). */
void Port_EraseSaves(int number) {
    char path[MAX_PATH];
    int log;
    Mods_SetFile(number);
    for (log = 1; log <= 5; log++) {
        snprintf(path, sizeof path, "%sADVLOG%d.SAV", Mods_SaveFolder(), log);
        DeleteFileA(path);
    }
}
