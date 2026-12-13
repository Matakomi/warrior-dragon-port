/* Chooses which mods are on, in what order, and starts the game. */
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mods.h"
#include "options.h"
#include "settings.h"

#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' " \
    "version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#define MAX_MODS 128
#define MAX_ASSETS 128
#define LOOSE L"."                      /* files directly in mods\ */

enum { ID_LIST = 100, ID_UP, ID_DOWN, ID_FOLDER, ID_REFRESH, ID_LANG, ID_FULL, ID_WIDE,
       ID_PLAY, ID_VANILLA, ID_VIDEO, ID_CONTROLS };

typedef struct {
    WCHAR folder[MAX_PATH];             /* name inside mods\, or LOOSE */
    int on;
    unsigned char has[MAX_ASSETS];      /* which assets it replaces */
    int images, music, sounds, maps;
} Mod;

static Mod g_mods[MAX_MODS];
static int g_count, g_filling, g_portuguese;
static HWND g_window, g_list, g_notes, g_lang, g_full, g_wide;
static HFONT g_font;
static int g_dpi = 96;
static char g_saved_lang[32];

static const WCHAR *text(const WCHAR *pt, const WCHAR *en) { return g_portuguese ? pt : en; }
static int px(int value) { return MulDiv(value, g_dpi, 96); }

/* ---- looking at the mods folder ---- */

static int asset_of(const WCHAR *file, const WCHAR **extension) {
    char name[MAX_PATH];
    const WCHAR *dot = wcsrchr(file, L'.');
    unsigned i;
    if (!dot || dot - file >= 64) return -1;
    WideCharToMultiByte(CP_ACP, 0, file, (int)(dot - file), name, sizeof name, NULL, NULL);
    name[dot - file] = 0;
    *extension = dot + 1;
    for (i = 0; Mods_Name(i) && i < MAX_ASSETS; i++)
        if (!_stricmp(name, Mods_Name(i))) return (int)i;
    return -1;
}

static int one_of(const WCHAR *extension, const WCHAR *list) {
    WCHAR key[16];
    if (wcslen(extension) > 10) return 0;
    swprintf(key, 16, L"|%s|", extension);
    CharLowerW(key);
    return wcsstr(list, key) != NULL;
}

static void scan(Mod *mod) {
    WCHAR pattern[MAX_PATH];
    WIN32_FIND_DATAW found;
    HANDLE search;
    memset(mod->has, 0, sizeof mod->has);
    mod->images = mod->music = mod->sounds = mod->maps = 0;
    if (!wcscmp(mod->folder, LOOSE)) wcscpy(pattern, L"mods\\*");
    else swprintf(pattern, MAX_PATH, L"mods\\%s\\*", mod->folder);
    search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        const WCHAR *extension;
        const char *name;
        int asset, *kind = NULL;
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        asset = asset_of(found.cFileName, &extension);
        if (asset < 0) continue;
        name = Mods_Name(asset);
        if (!strncmp(name, "map_", 4)) {
            if (one_of(extension, L"|tmx|")) kind = &mod->maps;
        } else if (!strncmp(name, "music_", 6)) {
            if (one_of(extension, L"|wav|mp3|flac|ogg|m4a|wma|s3m|")) kind = &mod->music;
        } else if (!strncmp(name, "sfx_", 4)) {
            if (one_of(extension, L"|wav|mp3|flac|ogg|m4a|wma|")) kind = &mod->sounds;
        } else if (one_of(extension, L"|png|bmp|jpg|jpeg|gif|tif|")) {
            kind = &mod->images;
        }
        if (kind && !mod->has[asset]) {
            mod->has[asset] = 1;
            ++*kind;
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

static int find_mod(const WCHAR *folder) {
    int i;
    for (i = 0; i < g_count; i++)
        if (!_wcsicmp(g_mods[i].folder, folder)) return i;
    return -1;
}

static void add_mod(const WCHAR *folder, int on) {
    if (g_count == MAX_MODS || find_mod(folder) >= 0) return;
    memset(&g_mods[g_count], 0, sizeof(Mod));
    wcsncpy(g_mods[g_count].folder, folder, MAX_PATH - 1);
    g_mods[g_count].on = on;
    scan(&g_mods[g_count++]);
}

static int folder_exists(const WCHAR *folder) {
    WCHAR path[MAX_PATH];
    DWORD attributes;
    swprintf(path, MAX_PATH, L"mods\\%s", folder);
    attributes = GetFileAttributesW(path);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

static int by_folder(const void *a, const void *b) { return _wcsicmp(a, b); }

/* Saved order first, then new folders (on), then loose files. */
static void load_mods(void) {
    static WCHAR found_names[MAX_MODS][MAX_PATH];
    WIN32_FIND_DATAW found;
    HANDLE search;
    FILE *ini;
    char line[MAX_PATH * 2];
    int i, count = 0;

    g_count = 0;
    CreateDirectoryW(L"mods", NULL);
    if ((ini = fopen("launcher.ini", "r")) != NULL) {
        while (fgets(line, sizeof line, ini)) {
            WCHAR name[MAX_PATH];
            line[strcspn(line, "\r\n")] = 0;
            if (strncmp(line, "mod=", 4) || !line[4] || !line[5]) continue;
            MultiByteToWideChar(CP_ACP, 0, line + 5, -1, name, MAX_PATH);
            if (!wcscmp(name, LOOSE) || folder_exists(name)) add_mod(name, line[4] == '+');
        }
        fclose(ini);
    }
    search = FindFirstFileW(L"mods\\*", &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && found.cFileName[0] != L'.'
                && count < MAX_MODS)
                wcscpy(found_names[count++], found.cFileName);
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    qsort(found_names, count, sizeof found_names[0], by_folder);
    for (i = 0; i < count; i++) add_mod(found_names[i], 1);
    add_mod(LOOSE, 1);
    /* The loose files entry only makes sense if there are any. */
    i = find_mod(LOOSE);
    if (i >= 0 && !(g_mods[i].images + g_mods[i].music + g_mods[i].sounds + g_mods[i].maps)) {
        memmove(&g_mods[i], &g_mods[i + 1], (g_count - i - 1) * sizeof(Mod));
        g_count--;
    }
}

/* ---- showing ---- */

static void describe(const Mod *mod, WCHAR *out, size_t size) {
    const struct { int count; const WCHAR *one, *many; } kinds[] = {
        { mod->images, text(L"imagem", L"image"), text(L"imagens", L"images") },
        { mod->music, text(L"música", L"song"), text(L"músicas", L"songs") },
        { mod->sounds, text(L"efeito", L"sound"), text(L"efeitos", L"sounds") },
        { mod->maps, text(L"mapa", L"map"), text(L"mapas", L"maps") },
    };
    int i;
    out[0] = 0;
    for (i = 0; i < 4; i++) {
        size_t used = wcslen(out);
        if (!kinds[i].count) continue;
        swprintf(out + used, size - used, L"%s%d %s", used ? L", " : L"", kinds[i].count,
                 kinds[i].count == 1 ? kinds[i].one : kinds[i].many);
    }
    if (!out[0]) wcsncpy(out, text(L"nada reconhecido", L"nothing recognized"), size - 1);
}

static const WCHAR *display_name(const Mod *mod) {
    return wcscmp(mod->folder, LOOSE) ? mod->folder
        : text(L"(arquivos soltos em mods)", L"(loose files in mods)");
}

/* Conflicts between enabled mods, and whether saves will be separate. */
static void update_notes(void) {
    WCHAR notes[2048] = L"";
    size_t used;
    int asset, i, listed = 0, maps = 0;

    for (asset = 0; asset < MAX_ASSETS && Mods_Name(asset); asset++) {
        int providers = 0, last = -1;
        for (i = 0; i < g_count; i++)
            if (g_mods[i].on && g_mods[i].has[asset]) { providers++; last = i; }
        if (providers < 2) continue;
        if (++listed > 4) continue;
        used = wcslen(notes);
        swprintf(notes + used, 2048 - used, text(L"%hs está em %d mods; vale o de \"%s\".\r\n",
                 L"%hs is in %d mods; \"%s\" wins.\r\n"), Mods_Name(asset), providers,
                 display_name(&g_mods[last]));
    }
    if (listed > 4) {
        used = wcslen(notes);
        swprintf(notes + used, 2048 - used, text(L"E mais %d arquivos repetidos.\r\n",
                 L"And %d more repeated files.\r\n"), listed - 4);
    }
    for (i = 0; i < g_count; i++) maps |= g_mods[i].on && g_mods[i].maps;
    if (maps) {
        used = wcslen(notes);
        wcsncpy(notes + used, text(L"Há mods que mudam mapas: os jogos salvos ficam separados dos do original.",
                L"Some mods change maps: saved games are kept apart from the original ones."), 2047 - used);
    }
    if (!g_count)
        wcscpy(notes, text(L"Nenhum mod instalado. Use \"Abrir pasta\" e coloque cada mod em uma subpasta.",
                           L"No mods installed. Use \"Open folder\" and put each mod in a subfolder."));
    SetWindowTextW(g_notes, notes);
}

static void fill_list(int selected) {
    int i;
    g_filling = 1;
    ListView_DeleteAllItems(g_list);
    for (i = 0; i < g_count; i++) {
        LVITEMW item = { 0 };
        WCHAR contents[160];
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.pszText = (WCHAR *)display_name(&g_mods[i]);
        ListView_InsertItem(g_list, &item);
        describe(&g_mods[i], contents, 160);
        ListView_SetItemText(g_list, i, 1, contents);
        ListView_SetCheckState(g_list, i, g_mods[i].on);
    }
    if (selected >= 0 && selected < g_count) {
        ListView_SetItemState(g_list, selected, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(g_list, selected, FALSE);
    }
    g_filling = 0;
    update_notes();
}

static void move_selected(int step) {
    int i = ListView_GetNextItem(g_list, -1, LVNI_SELECTED), j = i + step;
    Mod swap;
    if (i < 0 || j < 0 || j >= g_count) return;
    swap = g_mods[i];
    g_mods[i] = g_mods[j];
    g_mods[j] = swap;
    fill_list(j);
}

/* ---- settings and start ---- */

static void selected_language(char *out) {
    WCHAR value[64];
    out[0] = 0;
    if (SendMessageW(g_lang, CB_GETCURSEL, 0, 0) <= 0) return;      /* automatic */
    GetWindowTextW(g_lang, value, 64);
    WideCharToMultiByte(CP_ACP, 0, value, -1, out, 32, NULL, NULL);
}

static void save_settings(void) {
    FILE *ini = fopen("launcher.ini", "w");
    char name[MAX_PATH], language[32];
    int i;
    if (!ini) return;
    selected_language(language);
    {
        Settings settings;
        Settings_Load(&settings);
        settings.windowed = IsDlgButtonChecked(g_window, ID_FULL) != BST_CHECKED;
        settings.classic = IsDlgButtonChecked(g_window, ID_WIDE) != BST_CHECKED;
        strcpy(settings.language, language);
        Settings_Save(&settings);
    }
    fprintf(ini, "lang=%s\nfullscreen=%d\nwide=%d\n", language,
            IsDlgButtonChecked(g_window, ID_FULL) == BST_CHECKED,
            IsDlgButtonChecked(g_window, ID_WIDE) == BST_CHECKED);
    for (i = 0; i < g_count; i++) {
        WideCharToMultiByte(CP_ACP, 0, g_mods[i].folder, -1, name, sizeof name, NULL, NULL);
        fprintf(ini, "mod=%c%s\n", g_mods[i].on ? '+' : '-', name);
    }
    fclose(ini);
}

static void play(int with_mods) {
    WCHAR exe[MAX_PATH], command[1024];
    char language[32], name[MAX_PATH];
    STARTUPINFOW startup = { sizeof startup };
    PROCESS_INFORMATION process;
    int i;

    save_settings();
    GetModuleFileNameW(NULL, exe, MAX_PATH);
    wcscpy(wcsrchr(exe, L'\\') + 1, L"wdragon.exe");
    selected_language(language);
    if (with_mods) {
        FILE *list = fopen("launcher.mods", "w");
        if (!list) {
            MessageBoxW(g_window, text(L"Não foi possível gravar a lista de mods nesta pasta.",
                        L"The mod list could not be written in this folder."), L"Warrior Dragon", MB_ICONERROR);
            return;
        }
        for (i = 0; i < g_count; i++) {
            if (!g_mods[i].on) continue;
            WideCharToMultiByte(CP_ACP, 0, g_mods[i].folder, -1, name, sizeof name, NULL, NULL);
            fprintf(list, "%s\n", name);
        }
        fclose(list);
    }
    swprintf(command, 1024, L"\"%s\" %s%s%s%s%hs", exe,
             with_mods ? L"--modlist=launcher.mods" : L"--nomods",
             IsDlgButtonChecked(g_window, ID_FULL) == BST_CHECKED ? L"" : L" -w",
             IsDlgButtonChecked(g_window, ID_WIDE) == BST_CHECKED ? L"" : L" --4x3",
             language[0] ? L" --lang=" : L"", language);
    if (!CreateProcessW(exe, command, NULL, NULL, FALSE, 0, NULL, NULL, &startup, &process)) {
        MessageBoxW(g_window, text(L"Não encontrei o wdragon.exe ao lado do launcher.",
                    L"wdragon.exe was not found next to the launcher."), L"Warrior Dragon", MB_ICONERROR);
        return;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    DestroyWindow(g_window);
}

/* ---- window ---- */

static HWND control(const WCHAR *class_name, const WCHAR *label, DWORD style,
                    int x, int y, int w, int h, int id) {
    HWND handle = CreateWindowExW(wcscmp(class_name, WC_LISTVIEWW) ? 0 : WS_EX_CLIENTEDGE,
                                  class_name, label, WS_CHILD | WS_VISIBLE | style,
                                  px(x), px(y), px(w), px(h), g_window, (HMENU)(INT_PTR)id,
                                  GetModuleHandleW(NULL), NULL);
    SendMessageW(handle, WM_SETFONT, (WPARAM)g_font, TRUE);
    return handle;
}

static void add_language(const WCHAR *code) {
    char narrow[32];
    int index = (int)SendMessageW(g_lang, CB_ADDSTRING, 0, (LPARAM)code);
    WideCharToMultiByte(CP_ACP, 0, code, -1, narrow, sizeof narrow, NULL, NULL);
    if (!_stricmp(narrow, g_saved_lang)) SendMessageW(g_lang, CB_SETCURSEL, index, 0);
}

static void create_controls(void) {
    LVCOLUMNW column = { LVCF_TEXT | LVCF_WIDTH };
    WIN32_FIND_DATAW found;
    HANDLE search;
    FILE *ini;
    char line[MAX_PATH * 2];
    int full = 1, wide = 1;

    if ((ini = fopen("launcher.ini", "r")) != NULL) {
        while (fgets(line, sizeof line, ini)) {
            line[strcspn(line, "\r\n")] = 0;
            if (!strncmp(line, "lang=", 5)) strncpy(g_saved_lang, line + 5, sizeof g_saved_lang - 1);
            if (!strncmp(line, "fullscreen=", 11)) full = line[11] == '1';
            if (!strncmp(line, "wide=", 5)) wide = line[5] == '1';
        }
        fclose(ini);
    }
    {   /* The game's own menu changes these too, so settings.ini wins. */
        Settings settings;
        Settings_Load(&settings);
        if (settings.saved_screen) {
            full = !settings.windowed;
            wide = !settings.classic;
            strcpy(g_saved_lang, settings.language);
        }
    }

    control(L"STATIC", text(L"Mods instalados. Quando dois mudam o mesmo arquivo, vale o de baixo.",
            L"Installed mods. When two change the same file, the lower one wins."), 0, 12, 10, 520, 18, 0);
    g_list = control(WC_LISTVIEWW, L"", LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | WS_TABSTOP,
                     12, 32, 400, 200, ID_LIST);
    ListView_SetExtendedListViewStyle(g_list, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);
    column.pszText = L"Mod";
    column.cx = px(190);
    ListView_InsertColumn(g_list, 0, &column);
    column.pszText = (WCHAR *)text(L"Contém", L"Contains");
    column.cx = px(188);
    ListView_InsertColumn(g_list, 1, &column);

    control(L"BUTTON", text(L"Subir", L"Move up"), WS_TABSTOP, 422, 32, 110, 28, ID_UP);
    control(L"BUTTON", text(L"Descer", L"Move down"), WS_TABSTOP, 422, 66, 110, 28, ID_DOWN);
    control(L"BUTTON", text(L"Abrir pasta", L"Open folder"), WS_TABSTOP, 422, 112, 110, 28, ID_FOLDER);
    control(L"BUTTON", text(L"Atualizar", L"Refresh"), WS_TABSTOP, 422, 146, 110, 28, ID_REFRESH);

    g_notes = control(L"STATIC", L"", 0, 12, 240, 520, 80, 0);

    control(L"STATIC", text(L"Idioma:", L"Language:"), 0, 12, 332, 60, 18, 0);
    g_lang = control(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL, 74, 328, 120, 200, ID_LANG);
    SendMessageW(g_lang, CB_ADDSTRING, 0, (LPARAM)text(L"Automático", L"Automatic"));
    SendMessageW(g_lang, CB_SETCURSEL, 0, 0);
    add_language(L"en");
    search = FindFirstFileW(L"lang\\*.txt", &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            WCHAR *dot = wcsrchr(found.cFileName, L'.');
            if (dot) *dot = 0;
            if (wcslen(found.cFileName) < 16) add_language(found.cFileName);
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    g_full = control(L"BUTTON", text(L"Tela cheia", L"Full screen"), BS_AUTOCHECKBOX | WS_TABSTOP,
                     216, 330, 110, 22, ID_FULL);
    g_wide = control(L"BUTTON", L"Widescreen", BS_AUTOCHECKBOX | WS_TABSTOP, 332, 330, 110, 22, ID_WIDE);
    CheckDlgButton(g_window, ID_FULL, full ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(g_window, ID_WIDE, wide ? BST_CHECKED : BST_UNCHECKED);

    control(L"BUTTON", text(L"Vídeo...", L"Video..."), WS_TABSTOP, 12, 364, 120, 30, ID_VIDEO);
    control(L"BUTTON", text(L"Controles...", L"Controls..."), WS_TABSTOP, 140, 364, 120, 30, ID_CONTROLS);

    control(L"BUTTON", text(L"Jogar original", L"Play original"), WS_TABSTOP, 254, 404, 130, 34, ID_VANILLA);
    control(L"BUTTON", text(L"Jogar com mods", L"Play with mods"), BS_DEFPUSHBUTTON | WS_TABSTOP,
            392, 404, 140, 34, ID_PLAY);

    load_mods();
    fill_list(g_count ? 0 : -1);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_VIDEO: Options_Video(window); return 0;
        case ID_CONTROLS: Options_Controls(window); return 0;
        case ID_UP: move_selected(-1); return 0;
        case ID_DOWN: move_selected(1); return 0;
        case ID_FOLDER: ShellExecuteW(window, L"open", L"mods", NULL, NULL, SW_SHOWNORMAL); return 0;
        case ID_REFRESH: save_settings(); load_mods(); fill_list(g_count ? 0 : -1); return 0;
        case ID_PLAY: case IDOK: play(1); return 0;
        case ID_VANILLA: play(0); return 0;
        case IDCANCEL: DestroyWindow(window); return 0;
        }
        break;
    case WM_NOTIFY: {
        NMLISTVIEW *change = (NMLISTVIEW *)lp;
        if (change->hdr.idFrom == ID_LIST && change->hdr.code == LVN_ITEMCHANGED && !g_filling
            && (change->uChanged & LVIF_STATE) && ((change->uNewState ^ change->uOldState) & LVIS_STATEIMAGEMASK)
            && change->iItem >= 0 && change->iItem < g_count) {
            g_mods[change->iItem].on = ListView_GetCheckState(g_list, change->iItem) != 0;
            update_notes();
        }
        break;
    }
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_CLOSE:
        save_settings();
        DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR command, int show) {
    INITCOMMONCONTROLSEX controls = { sizeof controls, ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES };
    NONCLIENTMETRICSW metrics = { sizeof metrics };
    WNDCLASSW wc = { 0 };
    RECT rect;
    WCHAR path[MAX_PATH], *slash;
    HDC screen;
    MSG message;
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;

    (void)previous; (void)command;
    if (GetModuleFileNameW(NULL, path, MAX_PATH) && (slash = wcsrchr(path, L'\\')) != NULL) {
        *slash = 0;
        SetCurrentDirectoryW(path);
    }
    g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    SetProcessDPIAware();
    screen = GetDC(NULL);
    g_dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(NULL, screen);
    InitCommonControlsEx(&controls);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    g_font = CreateFontIndirectW(&metrics.lfMessageFont);

    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    wc.lpszClassName = L"WarriorDragonLauncher";
    wc.hIcon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(1));      /* app.rc */
    RegisterClassW(&wc);
    rect.left = rect.top = 0;
    rect.right = px(544);
    rect.bottom = px(450);
    AdjustWindowRect(&rect, style, FALSE);
    g_window = CreateWindowW(wc.lpszClassName, L"Warrior Dragon", style, CW_USEDEFAULT, CW_USEDEFAULT,
                             rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, instance, NULL);
    if (!g_window) return 1;
    create_controls();
    ShowWindow(g_window, show);
    while (GetMessageW(&message, NULL, 0, 0) > 0) {
        if (IsDialogMessageW(g_window, &message)) continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}
