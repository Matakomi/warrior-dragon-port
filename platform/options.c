/* The launcher's video and controls windows. Each runs its own message loop
   until closed, with the launcher disabled behind it. */
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <commctrl.h>
#include <xinput.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "options.h"
#include "video.h"

enum { ID_PRESET = 200, ID_MASK, ID_SLIDER, ID_SAVE = 230, ID_CANCEL, ID_ACTIONS, ID_ADD,
       ID_CLEAR, ID_DEFAULTS, ID_HD2D, ID_FONT, ID_COLOR, ID_FLASH, ID_SHAKE, ID_WEATHER };

#define SLIDERS 18          /* the last one sits with accessibility */
#define SCREEN_SLIDERS 8
#define PREVIEW_W 160
#define PREVIEW_H 100

static Settings g_settings;
static HWND g_window, g_preview, g_preset, g_mask, g_slider[SLIDERS], g_value[SLIDERS];
static HWND g_actions, g_hint, g_color, g_font_choice;
static HFONT g_font;
static int g_dpi, g_portuguese, g_done, g_recording = -1;
static unsigned g_frame[PREVIEW_W * PREVIEW_H];

static const WCHAR *text(const WCHAR *pt, const WCHAR *en) { return g_portuguese ? pt : en; }
static int px(int value) { return MulDiv(value, g_dpi, 96); }

static HWND control(const WCHAR *class_name, const WCHAR *label, DWORD style,
                    int x, int y, int w, int h, int id) {
    HWND handle = CreateWindowExW(wcscmp(class_name, WC_LISTVIEWW) ? 0 : WS_EX_CLIENTEDGE,
                                  class_name, label, WS_CHILD | WS_VISIBLE | style,
                                  px(x), px(y), px(w), px(h), g_window, (HMENU)(INT_PTR)id,
                                  GetModuleHandleW(NULL), NULL);
    SendMessageW(handle, WM_SETFONT, (WPARAM)g_font, TRUE);
    return handle;
}

/* ---- a piece of the first town, for the preview ---- */

static unsigned char *read_data(long offset, size_t size) {
    FILE *f = fopen("wdragon.dat", "rb");
    unsigned char *data = f ? malloc(size) : NULL;
    if (data && (fseek(f, offset, SEEK_SET) || fread(data, 1, size, f) != size)) {
        free(data);
        data = NULL;
    }
    if (f) fclose(f);
    return data;
}

/* Offsets from WD\DATALIST.H: palette, town tiles (PCX) and town map. */
static void load_preview(void) {
    unsigned char *palette = read_data(5221, 768), *pcx = read_data(2048301, 21701),
                  *map = read_data(1982074, 2368), *tiles = calloc(256, 256);
    int x, y, in = 128;

    if (palette && pcx && map && tiles) {
        int width = *(int *)map;
        for (y = 0; y < 256; y++) {
            for (x = 0; x < 256 && in < 21701; ) {
                int run = 1, value = pcx[in++];
                if ((value & 0xC0) == 0xC0 && in < 21701) { run = value & 0x3F; value = pcx[in++]; }
                for (; run && x < 256; run--) tiles[y * 256 + x++] = (unsigned char)value;
            }
        }
        for (y = 0; y < PREVIEW_H; y++) {
            for (x = 0; x < PREVIEW_W; x++) {
                int world_x = x + 24 * 16, world_y = y + 16 * 16 + 8;
                int tile = map[8 + (world_y / 16) * width + world_x / 16];
                int color = tiles[((tile >> 4) * 16 + world_y % 16) * 256 + (tile & 15) * 16 + world_x % 16];
                g_frame[y * PREVIEW_W + x] = palette[color * 3] << 16 | palette[color * 3 + 1] << 8
                                             | palette[color * 3 + 2];
            }
        }
    }
    free(palette);
    free(pcx);
    free(map);
    free(tiles);
}

static void show_preview(void) {
    RECT client;
    VideoSettings video = g_settings.video;
    GetClientRect(g_preview, &client);
    /* Phosphors as large as they will be with the game full screen. */
    if (!video.mask_size) {
        int scale = GetSystemMetrics(SM_CYSCREEN) / 200;
        video.mask_size = scale >= 10 ? scale / 5 : 1;
    }
    {
        static unsigned shown[PREVIEW_W * PREVIEW_H];
        int i;
        for (i = 0; i < PREVIEW_W * PREVIEW_H; i++)
            shown[i] = g_settings.color_vision
                       ? Color_Correct(g_frame[i], g_settings.color_vision & 3, g_settings.color_strength)
                       : g_frame[i];
        Video_Present(g_preview, shown, PREVIEW_W, PREVIEW_H, &client, &video);
    }
}

/* ---- video window ---- */

static int *slider_target(int i) {
    VideoSettings *v = &g_settings.video;
    int *targets[SLIDERS] = { &v->scanlines, &v->mask_strength, &v->mask_size, &v->curvature,
                              &v->vignette, &v->softness, &v->glow, &v->grid,
                              &g_settings.hd_camera, &g_settings.hd_blur, &g_settings.hd_bloom,
                              &g_settings.hd_vignette, &g_settings.clouds, &g_settings.rain,
                              &g_settings.lightning, &g_settings.storm_sound,
                              &g_settings.sun_shower, &g_settings.color_strength };
    return targets[i];
}

static void update_values(void) {
    int i;
    for (i = 0; i < SLIDERS; i++) {
        WCHAR label[16];
        int value = *slider_target(i);
        if (i == 2 && !value) wcscpy(label, L"auto");
        else swprintf(label, 16, i == 2 ? L"%d px" : L"%d%%", value);
        SetWindowTextW(g_value[i], label);
    }
}

static void show_video_values(void) {
    int i;
    for (i = 0; i < SLIDERS; i++) SendMessageW(g_slider[i], TBM_SETPOS, TRUE, *slider_target(i));
    SendMessageW(g_mask, CB_SETCURSEL, g_settings.video.mask, 0);
    update_values();
}

/* Which preset the values match, or "custom". */
static void show_preset_name(void) {
    int i;
    for (i = 0; i < PRESET_COUNT; i++) {
        VideoSettings preset;
        Settings_Preset(i, &preset);
        if (!memcmp(&preset, &g_settings.video, sizeof preset)) break;
    }
    SendMessageW(g_preset, CB_SETCURSEL, i, 0);
}

static void create_video(void) {
    const WCHAR *presets[] = { text(L"Nítido", L"Sharp"), L"Bloom",
                               text(L"Linhas de varredura", L"Scanlines"), text(L"TV de tubo", L"CRT TV"),
                               text(L"Monitor CRT", L"CRT monitor"), L"LCD", text(L"Personalizado", L"Custom") };
    const WCHAR *masks[] = { text(L"Nenhuma", L"None"), text(L"Fendas (TV)", L"Slot mask"),
                             text(L"Grade vertical", L"Aperture grille"), text(L"Pontos", L"Dot mask") };
    const WCHAR *names[SLIDERS] = { text(L"Linhas de varredura", L"Scanlines"),
                                    text(L"Força da máscara", L"Mask strength"),
                                    text(L"Tamanho do fósforo", L"Phosphor size"),
                                    text(L"Curvatura", L"Curvature"), text(L"Bordas escuras", L"Vignette"),
                                    text(L"Suavização", L"Softness"), text(L"Brilho (bloom)", L"Bloom"),
                                    text(L"Grade LCD", L"LCD grid"),
                                    text(L"HD-2D: altura da câmera", L"HD-2D: camera height"),
                                    text(L"HD-2D: desfoque", L"HD-2D: blur"),
                                    text(L"HD-2D: brilho", L"HD-2D: bloom"),
                                    text(L"HD-2D: bordas escuras", L"HD-2D: vignette"),
                                    text(L"Sombras de nuvens", L"Cloud shadows"),
                                    text(L"Chuva da história (0 = sem)", L"Story rain (0 = none)"),
                                    text(L"Relâmpagos na chuva", L"Lightning in the rain"),
                                    text(L"Som da chuva e trovões", L"Rain and thunder volume"),
                                    text(L"Chuva com sol (0 = sem)", L"Sun showers (0 = none)"),
                                    text(L"Força da correção de cores", L"Colour correction strength") };
    int i;

    g_preview = control(L"STATIC", L"", 0, 12, 12, 640, 400, 0);
    control(L"STATIC", text(L"Modelo:", L"Preset:"), 0, 664, 15, 70, 18, 0);
    g_preset = control(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 740, 12, 190, 220, ID_PRESET);
    for (i = 0; i < 7; i++) SendMessageW(g_preset, CB_ADDSTRING, 0, (LPARAM)presets[i]);
    control(L"STATIC", text(L"Máscara:", L"Mask:"), 0, 664, 47, 70, 18, 0);
    g_mask = control(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 740, 44, 190, 220, ID_MASK);
    for (i = 0; i < MASK_COUNT; i++) SendMessageW(g_mask, CB_ADDSTRING, 0, (LPARAM)masks[i]);
    for (i = 0; i < SLIDERS; i++) {
        int column = i < SCREEN_SLIDERS ? 664 : 960;
        int y = i < SCREEN_SLIDERS ? 78 + i * 42 : 78 + (i - SCREEN_SLIDERS) * 42;
        int hd = i >= SCREEN_SLIDERS && i < SCREEN_SLIDERS + 4;     /* set aside: hidden */
        if (i >= SCREEN_SLIDERS + 4) y -= 4 * 42;
        if (i == SLIDERS - 1) { column = 664; y = 478; }
        HWND g_name = control(L"STATIC", names[i], 0, column, y, 200, 16, 0);
        g_value[i] = control(L"STATIC", L"", SS_RIGHT, column + 202, y, 62, 16, 0);
        g_slider[i] = control(TRACKBAR_CLASSW, L"", TBS_HORZ | TBS_NOTICKS | WS_TABSTOP,
                              column - 6, y + 17, 276, 22, ID_SLIDER + i);
        SendMessageW(g_slider[i], TBM_SETRANGE, TRUE, MAKELPARAM(0, i == 2 ? 4 : 100));
        SendMessageW(g_slider[i], TBM_SETPAGESIZE, 0, i == 2 ? 1 : 10);
        if (hd || (i >= SCREEN_SLIDERS + 4 && i < SLIDERS - 1)) {     /* weather: one box */
            ShowWindow(GetDlgItem(g_window, ID_SLIDER + i), SW_HIDE);
            ShowWindow(g_value[i], SW_HIDE);
            ShowWindow(g_name, SW_HIDE);
        }
    }
    control(L"BUTTON", text(L"Clima (chuva, nuvens, relâmpagos)", L"Weather (rain, clouds, lightning)"),
            BS_AUTOCHECKBOX | WS_TABSTOP, 960, 78, 270, 20, ID_WEATHER);
    CheckDlgButton(g_window, ID_WEATHER, g_settings.weather ? BST_CHECKED : BST_UNCHECKED);
    control(L"STATIC", text(L"Fonte:", L"Font:"), 0, 664, 415, 70, 18, 0);
    g_font_choice = control(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 750, 412, 180, 100, ID_FONT);
    SendMessageW(g_font_choice, CB_ADDSTRING, 0, (LPARAM)L"Original");
    SendMessageW(g_font_choice, CB_ADDSTRING, 0, (LPARAM)text(L"Tipo 2", L"Type 2"));
    SendMessageW(g_font_choice, CB_ADDSTRING, 0, (LPARAM)L"OpenDyslexic");
    SendMessageW(g_font_choice, CB_ADDSTRING, 0, (LPARAM)L"Arial");
    SendMessageW(g_font_choice, CB_SETCURSEL, g_settings.readable_font % 4, 0);
    control(L"STATIC", text(L"Daltonismo:", L"Colour blind:"), 0, 664, 446, 80, 18, 0);
    g_color = control(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 750, 443, 180, 140, ID_COLOR);
    SendMessageW(g_color, CB_ADDSTRING, 0, (LPARAM)text(L"Não", L"Off"));
    SendMessageW(g_color, CB_ADDSTRING, 0, (LPARAM)text(L"Protanopia (vermelho)", L"Protanopia (red)"));
    SendMessageW(g_color, CB_ADDSTRING, 0, (LPARAM)text(L"Deuteranopia (verde)", L"Deuteranopia (green)"));
    SendMessageW(g_color, CB_ADDSTRING, 0, (LPARAM)text(L"Tritanopia (azul)", L"Tritanopia (blue)"));
    SendMessageW(g_color, CB_SETCURSEL, g_settings.color_vision & 3, 0);
    control(L"BUTTON", text(L"Reduzir flashes", L"Reduce flashing"),
            BS_AUTOCHECKBOX | WS_TABSTOP, 960, 446, 270, 20, ID_FLASH);
    CheckDlgButton(g_window, ID_FLASH, g_settings.reduce_flashes ? BST_CHECKED : BST_UNCHECKED);
    control(L"BUTTON", text(L"Reduzir tremores", L"Reduce shaking"),
            BS_AUTOCHECKBOX | WS_TABSTOP, 960, 478, 270, 20, ID_SHAKE);
    CheckDlgButton(g_window, ID_SHAKE, g_settings.reduce_shake ? BST_CHECKED : BST_UNCHECKED);
    control(L"STATIC", text(L"No jogo, F7 alterna entre estes ajustes e os modelos.",
            L"In the game, F7 switches between these settings and the presets."), 0, 12, 524, 600, 18, 0);
    control(L"BUTTON", text(L"Salvar", L"Save"), BS_DEFPUSHBUTTON | WS_TABSTOP, 712, 514, 105, 30, ID_SAVE);
    control(L"BUTTON", text(L"Cancelar", L"Cancel"), WS_TABSTOP, 825, 514, 105, 30, ID_CANCEL);
    load_preview();
    show_video_values();
    show_preset_name();
    SetTimer(g_window, 1, 50, NULL);
}

/* ---- controls window ---- */

static const struct { unsigned short bit; const WCHAR *name; } PAD[] = {
    { 0x1000, L"A" }, { 0x2000, L"B" }, { 0x4000, L"X" }, { 0x8000, L"Y" }, { 0x0010, L"Start" },
    { 0x0020, L"Back" }, { 0x0100, L"LB" }, { 0x0200, L"RB" }, { 0x0040, L"L3" }, { 0x0080, L"R3" },
    { 0x0001, L"\x2191" }, { 0x0002, L"\x2193" }, { 0x0004, L"\x2190" }, { 0x0008, L"\x2192" },
};
#define PAD_COUNT (int)(sizeof PAD / sizeof PAD[0])

static void key_name(unsigned char code, WCHAR *name, int size) {
    LONG lparam = (LONG)(code & 0x7F) << 16 | (LONG)(code >> 7) << 24;
    if (!GetKeyNameTextW(lparam, name, size)) swprintf(name, size, L"0x%02X", code);
}

static void fill_actions(void) {
    int a, k, selected = ListView_GetNextItem(g_actions, -1, LVNI_SELECTED);
    for (a = 0; a < ACTION_COUNT; a++) {
        const Controls *c = &g_settings.controls;
        WCHAR keys[512] = L"", buttons[256] = L"", name[64];
        for (k = 0; k < c->key_count[a]; k++) {
            key_name(c->keys[a][k], name, 64);
            if (k) wcscat(keys, L", ");
            wcscat(keys, name);
        }
        for (k = 0; k < PAD_COUNT; k++) {
            if (!(c->pad[a] & PAD[k].bit)) continue;
            if (buttons[0]) wcscat(buttons, L", ");
            wcscat(buttons, PAD[k].name);
        }
        ListView_SetItemText(g_actions, a, 1, keys);
        ListView_SetItemText(g_actions, a, 2, buttons);
    }
    if (selected < 0) ListView_SetItemState(g_actions, 0, LVIS_SELECTED, LVIS_SELECTED);
}

static void stop_recording(void) {
    g_recording = -1;
    KillTimer(g_window, 2);
    SetWindowTextW(g_hint, text(
        L"Escolha uma ação e clique em Adicionar. Fixas: Alt+Enter tela cheia, F5 formato do pixel, "
        L"F6 widescreen, F7 filtro, Alt+F4 sair.",
        L"Pick an action and click Add. Fixed: Alt+Enter full screen, F5 pixel shape, "
        L"F6 widescreen, F7 filter, Alt+F4 quit."));
}

/* A key or button belongs to one action only. */
static void bind_key(unsigned char code) {
    Controls *c = &g_settings.controls;
    int a, k;
    for (a = 0; a < ACTION_COUNT; a++)
        for (k = c->key_count[a] - 1; k >= 0; k--)
            if (c->keys[a][k] == code) {
                memmove(&c->keys[a][k], &c->keys[a][k + 1], c->key_count[a] - k - 1);
                c->key_count[a]--;
            }
    a = g_recording;
    if (c->key_count[a] < MAX_KEYS) c->keys[a][c->key_count[a]++] = code;
    stop_recording();
    fill_actions();
}

typedef DWORD WINAPI GetPadState(DWORD user, XINPUT_STATE *state);

static WORD pad_buttons(void) {
    static GetPadState *get;
    static int loaded;
    XINPUT_STATE pad;
    WORD buttons = 0;
    DWORD i;
    if (!loaded) {
        HMODULE library = LoadLibraryW(L"xinput1_4.dll");
        if (!library) library = LoadLibraryW(L"xinput9_1_0.dll");
        if (library) get = (GetPadState *)GetProcAddress(library, "XInputGetState");
        loaded = 1;
    }
    for (i = 0; get && i < 4; i++)
        if (get(i, &pad) == ERROR_SUCCESS) buttons |= pad.Gamepad.wButtons;
    return buttons;
}

static void record_pad(void) {
    static WORD before;
    WORD now = pad_buttons(), pressed = now & ~before;
    int a, k;
    before = now;
    if (g_recording < 0) return;
    for (k = 0; k < PAD_COUNT; k++) {
        if (!(pressed & PAD[k].bit)) continue;
        for (a = 0; a < ACTION_COUNT; a++) g_settings.controls.pad[a] &= ~PAD[k].bit;
        g_settings.controls.pad[g_recording] |= PAD[k].bit;
        stop_recording();
        fill_actions();
        return;
    }
}

static void create_controls(void) {
    const WCHAR *actions[ACTION_COUNT] = { text(L"Cima", L"Up"), text(L"Baixo", L"Down"),
        text(L"Esquerda", L"Left"), text(L"Direita", L"Right"), text(L"Confirmar / menu", L"Confirm / menu"),
        text(L"Cancelar", L"Cancel") };
    LVCOLUMNW column = { LVCF_TEXT | LVCF_WIDTH };
    int i;

    g_actions = control(WC_LISTVIEWW, L"", LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | WS_TABSTOP,
                        12, 12, 696, 190, ID_ACTIONS);
    ListView_SetExtendedListViewStyle(g_actions, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    column.pszText = (WCHAR *)text(L"Ação", L"Action");
    column.cx = px(130);
    ListView_InsertColumn(g_actions, 0, &column);
    column.pszText = (WCHAR *)text(L"Teclado", L"Keyboard");
    column.cx = px(400);
    ListView_InsertColumn(g_actions, 1, &column);
    column.pszText = (WCHAR *)text(L"Controle", L"Controller");
    column.cx = px(160);
    ListView_InsertColumn(g_actions, 2, &column);
    for (i = 0; i < ACTION_COUNT; i++) {
        LVITEMW item = { 0 };
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.pszText = (WCHAR *)actions[i];
        ListView_InsertItem(g_actions, &item);
    }
    g_hint = control(L"STATIC", L"", 0, 12, 212, 696, 36, 0);
    control(L"BUTTON", text(L"Adicionar", L"Add"), WS_TABSTOP, 12, 256, 110, 30, ID_ADD);
    control(L"BUTTON", text(L"Limpar", L"Clear"), WS_TABSTOP, 130, 256, 110, 30, ID_CLEAR);
    control(L"BUTTON", text(L"Restaurar padrão", L"Defaults"), WS_TABSTOP, 248, 256, 140, 30, ID_DEFAULTS);
    control(L"BUTTON", text(L"Salvar", L"Save"), BS_DEFPUSHBUTTON | WS_TABSTOP, 490, 256, 105, 30, ID_SAVE);
    control(L"BUTTON", text(L"Cancelar", L"Cancel"), WS_TABSTOP, 603, 256, 105, 30, ID_CANCEL);
    stop_recording();
    fill_actions();
}

/* ---- shared window code ---- */

static void save(void) {
    if (!Settings_Save(&g_settings))
        MessageBoxW(g_window, text(L"Não foi possível gravar settings.ini nesta pasta.",
                    L"settings.ini could not be written in this folder."), L"Warrior Dragon", MB_ICONERROR);
    g_done = 1;
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_SAVE: case IDOK: save(); return 0;
        case ID_CANCEL: case IDCANCEL: g_done = 1; return 0;
        case ID_PRESET:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                int i = (int)SendMessageW(g_preset, CB_GETCURSEL, 0, 0);
                if (i < PRESET_COUNT) Settings_Preset(i, &g_settings.video);
                show_video_values();
            }
            return 0;
        case ID_MASK:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                g_settings.video.mask = (int)SendMessageW(g_mask, CB_GETCURSEL, 0, 0);
                show_preset_name();
            }
            return 0;
        case ID_COLOR:
            if (HIWORD(wp) == CBN_SELCHANGE)
                g_settings.color_vision = (int)SendMessageW(g_color, CB_GETCURSEL, 0, 0);
            return 0;
        case ID_FLASH:
            g_settings.reduce_flashes = IsDlgButtonChecked(window, ID_FLASH) == BST_CHECKED;
            return 0;
        case ID_SHAKE:
            g_settings.reduce_shake = IsDlgButtonChecked(window, ID_SHAKE) == BST_CHECKED;
            return 0;
        case ID_WEATHER:
            g_settings.weather = IsDlgButtonChecked(window, ID_WEATHER) == BST_CHECKED;
            Settings_ApplyWeather(&g_settings);
            return 0;
        case ID_FONT:
            if (HIWORD(wp) == CBN_SELCHANGE)
                g_settings.readable_font = (int)SendMessageW(g_font_choice, CB_GETCURSEL, 0, 0);
            return 0;
        case ID_HD2D:
            return 0;
        case ID_ADD:
            g_recording = ListView_GetNextItem(g_actions, -1, LVNI_SELECTED);
            if (g_recording >= 0) {
                SetWindowTextW(g_hint, text(L"Pressione a tecla ou o botão do controle...",
                                            L"Press the key or controller button..."));
                SetFocus(g_window);
                pad_buttons();
                record_pad();
                SetTimer(g_window, 2, 30, NULL);
            }
            return 0;
        case ID_CLEAR: {
            int a = ListView_GetNextItem(g_actions, -1, LVNI_SELECTED);
            if (a >= 0) {
                g_settings.controls.key_count[a] = 0;
                g_settings.controls.pad[a] = 0;
                fill_actions();
                SetWindowTextW(g_hint, text(L"Uma ação sem tecla volta às teclas padrão.",
                                            L"An action left without a key gets the default keys back."));
            }
            return 0;
        }
        case ID_DEFAULTS:
            Settings_DefaultControls(&g_settings.controls);
            stop_recording();
            fill_actions();
            return 0;
        }
        break;
    case WM_HSCROLL: {
        int i = GetDlgCtrlID((HWND)lp) - ID_SLIDER;
        if (i >= 0 && i < SLIDERS) {
            *slider_target(i) = (int)SendMessageW((HWND)lp, TBM_GETPOS, 0, 0);
            update_values();
            show_preset_name();
        }
        return 0;
    }
    case WM_TIMER:
        if (wp == 1) show_preview();
        else record_pad();
        return 0;
    case WM_CTLCOLORSTATIC:
        if ((HWND)lp == g_preview) break;
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_CLOSE:
        g_done = 1;
        return 0;
    }
    return DefWindowProcW(window, message, wp, lp);
}

static void run(HWND owner, const WCHAR *title, int width, int height, void (*create)(void)) {
    WNDCLASSW wc = { 0 };
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    RECT rect = { 0 }, around;
    MSG message;
    HDC screen = GetDC(NULL);
    NONCLIENTMETRICSW metrics = { sizeof metrics };
    INITCOMMONCONTROLSEX controls = { sizeof controls, ICC_BAR_CLASSES };

    g_dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(NULL, screen);
    g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    InitCommonControlsEx(&controls);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    if (!g_font) g_font = CreateFontIndirectW(&metrics.lfMessageFont);
    Settings_Load(&g_settings);

    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    wc.lpszClassName = L"WarriorDragonOptions";
    wc.hIcon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(1));      /* app.rc */
    RegisterClassW(&wc);
    rect.right = px(width);
    rect.bottom = px(height);
    AdjustWindowRect(&rect, style, FALSE);
    GetWindowRect(owner, &around);
    g_window = CreateWindowW(wc.lpszClassName, title, style, around.left + px(20), around.top + px(20),
                             rect.right - rect.left, rect.bottom - rect.top, owner, NULL,
                             wc.hInstance, NULL);
    if (!g_window) return;
    g_done = 0;
    g_preview = NULL;
    create();
    EnableWindow(owner, FALSE);
    ShowWindow(g_window, SW_SHOW);
    while (!g_done && GetMessageW(&message, NULL, 0, 0) > 0) {
        if (g_recording >= 0 && (message.message == WM_KEYDOWN || message.message == WM_SYSKEYDOWN)) {
            WPARAM key = message.wParam;
            /* F keys and Alt are taken by the game itself. */
            if (key != VK_MENU && !(key >= VK_F1 && key <= VK_F12))
                bind_key((unsigned char)(((message.lParam >> 16) & 0x7F)
                                         | ((message.lParam >> 24 & 1) << 7)));
            continue;
        }
        if (IsDialogMessageW(g_window, &message)) continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    KillTimer(g_window, 1);
    KillTimer(g_window, 2);
    g_recording = -1;
    Video_Shutdown();
    EnableWindow(owner, TRUE);
    DestroyWindow(g_window);
    SetForegroundWindow(owner);
}

void Options_Video(HWND owner) {
    g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    run(owner, text(L"Vídeo", L"Video"), 1238, 556, create_video);
}

void Options_Controls(HWND owner) {
    g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    run(owner, text(L"Controles", L"Controls"), 720, 298, create_controls);
}
