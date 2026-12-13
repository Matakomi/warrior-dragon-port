/* Automated testing, only in builds with WD_TESTHOOKS. test.txt next to the
   executable holds lines "<frame> down|up <hex key>", "<frame> shot <name>" (game frame),
   "<frame> grab <name>" (window, after filters), "<frame> filter <name>"
   and "<frame> quit". */
typedef struct { unsigned frame; char verb[8]; char arg[32]; } TestStep;

static TestStep g_steps[512];
static int g_step_count, g_step_next;
static unsigned g_frame;

static void test_load(void) {
    FILE *f = fopen("test.txt", "r");
    if (!f) return;
    while (g_step_count < 512) {
        TestStep *s = &g_steps[g_step_count];
        s->arg[0] = 0;
        if (fscanf(f, "%u %7s", &s->frame, s->verb) != 2) break;
        if (strcmp(s->verb, "quit")) fscanf(f, "%31s", s->arg);
        g_step_count++;
    }
    fclose(f);
}

static void test_shot(const char *name) {
    BITMAPFILEHEADER file = { 0x4D42 };
    BITMAPINFOHEADER info = { sizeof info, g_width, -SCREEN_H, 1, 32, BI_RGB };
    static uint32 frame[MAX_W * SCREEN_H];
    char path[64];
    FILE *f;
    int i;
    for (i = 0; i < g_width * SCREEN_H; i++) frame[i] = g_rgb[g_pages[g_back ^ 1][i]];
    snprintf(path, sizeof path, "%s.bmp", name);
    f = fopen(path, "wb");
    if (!f) return;
    file.bfOffBits = sizeof file + sizeof info;
    file.bfSize = file.bfOffBits + sizeof frame;
    fwrite(&file, sizeof file, 1, f);
    fwrite(&info, sizeof info, 1, f);
    fwrite(frame, sizeof frame, 1, f);
    fclose(f);
}

static void key_event(uint8 code, int down);
static void show_preset(int preset);
static float g_force_flash = -1;        /* tests hold the lightning on or off */
static int g_test_death, g_test_talk = -1, g_test_fight = -1;
int Port_TestFight(void) { int e = g_test_fight; g_test_fight = -1; return e; }
int Port_TestTalk(void) { int npc = g_test_talk; g_test_talk = -1; return npc; }
int Port_TestDeath(void) { int die = g_test_death; g_test_death = 0; return die; }

static void test_frame(void) {
    g_frame++;
    while (g_step_next < g_step_count && g_steps[g_step_next].frame <= g_frame) {
        TestStep *s = &g_steps[g_step_next++];
        if (!strcmp(s->verb, "quit")) ExitProcess(0);
        else if (!strcmp(s->verb, "shot")) test_shot(s->arg);
        else if (!strcmp(s->verb, "grab")) {
            char path[64];
            snprintf(path, sizeof path, "%s.bmp", s->arg);
            Video_Capture(path);
        } else if (!strcmp(s->verb, "flash")) g_force_flash = (float)atof(s->arg);
        else if (!strcmp(s->verb, "focus")) g_focus_lost = !atoi(s->arg);
        else if (!strcmp(s->verb, "die")) g_test_death = 1;
        else if (!strcmp(s->verb, "fight")) g_test_fight = atoi(s->arg);
        else if (!strcmp(s->verb, "talk")) g_test_talk = atoi(s->arg);
        else if (!strcmp(s->verb, "char")) name_char((unsigned)strtoul(s->arg, NULL, 16));
        else if (!strcmp(s->verb, "hd")) g_settings.hd2d = !strcmp(s->arg, "on");
        else if (!strcmp(s->verb, "filter")) show_preset(Settings_PresetByName(s->arg) + 1);
        else key_event((uint8)strtoul(s->arg, NULL, 16), !strcmp(s->verb, "down"));
    }
}

/* Writes a symbolised stack to crash.txt. */
#include <dbghelp.h>
static LONG WINAPI test_crash(EXCEPTION_POINTERS *info) {
    CONTEXT context = *info->ContextRecord;
    STACKFRAME64 frame = { 0 };
    HANDLE process = GetCurrentProcess();
    FILE *f = fopen("crash.txt", "w");
    int i;
    SymSetOptions(SYMOPT_LOAD_LINES);
    SymInitialize(process, NULL, TRUE);
    frame.AddrPC.Offset = context.Eip;
    frame.AddrFrame.Offset = context.Ebp;
    frame.AddrStack.Offset = context.Esp;
    frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
    fprintf(f, "frame %u code %08lx address %p\n", g_frame,
            info->ExceptionRecord->ExceptionCode, info->ExceptionRecord->ExceptionAddress);
    for (i = 0; i < 20 && StackWalk64(IMAGE_FILE_MACHINE_I386, process, GetCurrentThread(), &frame,
                                      &context, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL); i++) {
        char buffer[sizeof(SYMBOL_INFO) + 256] = { 0 };
        SYMBOL_INFO *symbol = (SYMBOL_INFO *)buffer;
        IMAGEHLP_LINE64 line = { sizeof line };
        DWORD64 offset64 = 0;
        DWORD offset = 0;
        symbol->SizeOfStruct = sizeof *symbol;
        symbol->MaxNameLen = 255;
        if (!SymFromAddr(process, frame.AddrPC.Offset, &offset64, symbol)) strcpy(symbol->Name, "?");
        if (!SymGetLineFromAddr64(process, frame.AddrPC.Offset, &offset, &line)) line.FileName = "", line.LineNumber = 0;
        fprintf(f, "  %s  %s:%lu\n", symbol->Name, line.FileName, line.LineNumber);
    }
    fclose(f);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* Raw 44100 Hz 16-bit stereo copy of everything sent to the sound card. */
static void test_audio(const void *data, size_t size) {
    static FILE *f;
    if (!f) f = fopen("audio.raw", "wb");
    if (f) fwrite(data, 1, size, f);
}
