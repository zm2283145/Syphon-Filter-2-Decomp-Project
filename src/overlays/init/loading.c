#include "sf/recovered.h"

/* AllocateGOBJ: GOBJ allocation: allocates the GOBJ pool and gGobjArray for every level game object, initialises each GOBJ and links it to its gameObjectsInfo entry, or clears the entry for invisible-class objects. */
void AllocateGOBJ(void)
{
    struct GOI { int32_t def; char pad04[0x20]; uint8_t f24; uint8_t f25; uint8_t pad26[4]; uint8_t f2a; uint8_t pad2b[9]; void *f34; char f38[0x14]; };
    struct GMI { uint16_t f0; char pad[18]; };
    struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; int32_t f8; int32_t fc; int32_t f10; int32_t f14; void *f18; int32_t f1c; int32_t f20; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int32_t gLevelGameObjCount;
    extern uint8_t LevelGameObjectIsInvisibleClass(int16_t id);
    int32_t n;
    int32_t i;
    struct Gobj *g;
    struct GOI *info;

    n = gLevelGameObjCount;
    g = (struct Gobj *)EGSMemMalloc(n * 40);
    gGobjArray = (SfAddress *)EGSMemMalloc(n * 4);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gGobjArray[i] = 0;
        info = &gGOI[i];
        g->f18 = info->f38;
        g->f10 = 0;
        g->f14 = 0;
        g->f8 = 0;
        g->fc = 0;
        g->f20 = 0;
        info->f2a = gGMI[info->def].f0;
        if (!LevelGameObjectIsInvisibleClass(i)) {
            g->f2 = i;
            g->f0 = 0;
            g->f1 = 0;
            g->f27 = 0;
            g->f4 = 0;
            g->f24 = 6;
            g->f25 = 0;
            g->f26 = 0;
            g->f1c = 0;
            gGOI[i].f34 = g;
            gGobjArray[i] = (SfAddress)g;
            g++;
        } else {
            struct GOI *o = &gGOI[(int16_t)i];
            o->f25 = 0;
            o->f24 = 0;
            o->f34 = 0;
        }
    }
}

/* Bulk sweep round 8: INIT.OVL routines. Each is compiled with plain gcc-2.7.2-psx and checked against its retail file
 * offset and SHA-256. Calls between routines in this file go through their numeric aliases, as in the retail link. */

/* SetupTextures: January SYPHON.MAP name. Picks the interface hog (gINTRFACEHog when name[8] is 0x49), creates and
 * loads every texture block, then runs the interface sprite setup or the two-step hog setup by level name. */
void SetupTextures(char *name) {
    extern uint8_t gINTRFACEHog[];
    extern uint8_t D_80190418[];
    extern char D_80158B28[];
    extern char D_80158B3C[];
    extern uint8_t D_80114678[];
    extern void EGSTextureCreate(void *);
    extern void EGSTextureLoad(void *);
    extern void SpriteSetupInterface(SfHog *);
    extern void func_80165FA8(SfHog *, int32_t, void *);
    extern void func_80166100(SfHog *);
    uint8_t pad[0x20];
    uint32_t tex[12];
    SfHog hog;

    int32_t n, i;
    SfHog *hp;
    if ((uint8_t)name[8] == 0x49) {
        (hog).header = (SfAddress)gINTRFACEHog;
    } else {
        (hog).header = (SfAddress)D_80190418;
    }
    hp = &hog;
    n = EGSHogGetBlockCount(hp);
    for (i = 0; i < n; i++) {
        EGSHogGetBlock(hp, i, (SfAddress *)&tex);
        EGSTextureCreate(&tex);
        EGSTextureLoad(&tex);
    }
    if (strcmp(name, D_80158B28) == 0) {
        SpriteSetupInterface(hp);
    } else if (strcmp(name, D_80158B3C) == 0) {
        func_80165FA8(hp, 3, D_80114678);
        func_80166100(hp);
    }
}

/* Bulk sweep round 9: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* LevelLoadCallback: January SYPHON.MAP name. Per-frame loading callback: guarded by a re-entry flag, it updates text, animates the interface, draws and advances the loading bar. */
void LevelLoadCallback(void) {
    extern int32_t D_8016893C;
    extern uint32_t D_8016888C;
    extern int32_t D_8011F668;
    extern uint8_t *gInterface;
    extern int16_t gSysInfo;
    extern int32_t D_80168890[];
    extern uint8_t D_80169BC0[];
    extern void TextUpdate(void);
    extern void InterfaceAnimate(int32_t);
    extern void func_800C26D4(void *);
    extern void func_8015CA60(int32_t);
    extern void func_8001413C(int32_t, int32_t);
    int32_t frames;
    if (D_8016893C == 0) {
        D_8016893C = 1;
        D_8016888C++;
        D_8011F668++;
        TextUpdate();
        if (*(int32_t *)(gInterface + 0x64) == 0xD) {
            SF_SCRATCHPAD_CALL(InterfaceAnimate(0));
        }
        func_800C26D4(D_80169BC0);
        frames = D_80168890[gSysInfo];
        if (D_8016888C <= (uint32_t)(frames + 1)) {
            frames = (int32_t)(D_8016888C * 100) / frames;
            if (frames < 0x65) {
                func_8015CA60(frames);
            }
        }
        SF_SCRATCHPAD_CALL(func_8001413C(1, 0x7FFFFFFF));
        D_8016893C = 0;
    }
}

/* iProgressSetValue: Loading-bar update: when the interface is in mode 8, rewrites the five progress line primitives so the bar ends at value - 126. */
void iProgressSetValue(int32_t value)
{
    typedef struct {
        int32_t xy0;
        int32_t xy1;
        uint8_t unknown_08[16];
    } InitProgressLine;
    extern uint8_t *gInterface;
    extern InitProgressLine D_80169728[];
    int32_t i;
    uint16_t x;

    if (*(int32_t *)(gInterface + 100) == 8) {
        x = value - 126;
        for (i = 0; i < 5; i++) {
            D_80169728[i].xy0 = ((uint16_t)(i + 79) << 16) | 0xFF82;
            D_80169728[i].xy1 = x | ((uint16_t)(i + 79) << 16);
        }
    }
}

#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x4198 (1,212 bytes): InitFunction_04198. Placeholder offset name; no SF3 or SF2
 * name is attested. Mission briefing screen setup: its opening (briefing window, title lines and up to two
 * objective strings drawn into the init heap's text sprites) follows SF1's authored LevelShowBriefing
 * (SF1 INIT 0x8014D5A0), and SF3 adds the plasma backdrop, its POLY_FT4, the title border/grid packets and
 * five shaded border lines. Fresh C from the SF3 disassembly; assembled with --expand-div for the
 * divide-trap checks of the line shading. */
void InitFunction_04250(void)
{
typedef struct {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfInitPlasma;

typedef struct {
    char *lines[3];
    int32_t count;
    char *objectives[2];
} SfInitBriefing;


    extern int32_t InitGlobal_80117478[];
    extern SfInitBriefing *menuValues_80122318;
    extern uint8_t *gInitHeap;
    extern uint8_t *menuDisplay;
    extern char D_8015EBA8[];
    extern uint8_t D_8015EA5C[];
    extern uint8_t D_8016EB64[];
    extern uint8_t D_8016EE08[21][48];
    extern uint8_t D_8016F1F8[42][24];
    extern uint8_t D_8016F5E8[44][24];
    extern uint8_t D_8016FA08[48];
    extern uint8_t D_8016FA38[5][24];
    extern SfInitPlasma D_8016FEE0;
    extern void MenuCallee_80062D10(int32_t a, int32_t b);
    extern int32_t TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextAddString(int32_t window, char *text, int32_t a, void *sprites);
    extern int strlen(const char *s);
    extern int32_t TextStringLength(int32_t string, int32_t a);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfInitPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfInitPlasma *plasma, uint8_t *sprite, int32_t a, int32_t b);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1);
    extern void TitleCallee_80064664(int32_t kind, void *style, void *frame, void *line, void *packets);
    extern void TitleCallee_80064858(void *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    char text[80];
    int32_t i;
    int32_t count;
    int32_t len;
    uint8_t *sprites;
    int32_t k;
    int32_t r;
    int32_t g;
    int32_t b;
    int32_t d;
    uint8_t *line;

    MenuCallee_80062D10(0, 8);
    InitGlobal_80117478[0] = TextAddWindow(-155, -90, 310, 170);
    TextSetWindowColor(InitGlobal_80117478[0], 110, 130, 200);
    sprintf(text, D_8015EBA8, menuValues_80122318->lines[0], menuValues_80122318->lines[1],
            menuValues_80122318->lines[2]);
    TextAddString(InitGlobal_80117478[0], text, -1, 0);
    if (gInitHeap != 0) {
        count = menuValues_80122318->count;
        len = 0;
        if (count >= 3)
            count = 2;
        for (i = 0; i < count; i++)
            len += strlen(menuValues_80122318->objectives[i]);
        sprites = gInitHeap;
        TextSpriteInitialize(sprites, len);
        for (i = 0; i < count; i++)
            sprites += TextStringLength(TextAddString(InitGlobal_80117478[0], menuValues_80122318->objectives[i], -1, sprites), 0) * 16;
        gInitHeap = sprites;
    }
    PlasmaInitPalette(4, D_8016EB64);
    PlasmaInit(&D_8016FEE0, 10, 32, 26);
    D_8016FEE0.b4 = 8;
    D_8016FEE0.b6 = 4;
    D_8016FEE0.b5 = 16;
    D_8016FEE0.b7 = 16;
    D_8016FEE0.mode |= 2;
    D_8016FEE0.mode |= 1;
    D_8016FEE0.speed = 0xF33;
    MenuPlasmaCallee_800C5168(&D_8016FEE0, D_8016FA08, 1, 2);
    *(uint32_t *)(D_8016FA08 + 16) = 0x004DFF7F;
    *(uint32_t *)(D_8016FA08 + 24) = 0x0056FF7F;
    *(uint32_t *)(D_8016FA08 + 32) = 0x004DFFEA;
    *(uint32_t *)(D_8016FA08 + 40) = 0x0056FFEA;
    *(uint32_t *)(D_8016FA08 + 12) = 0x2C404040;
    D_8016FA08[15] |= 2;
    EGSDisplayAddPoly(menuDisplay, D_8016FA08);
    TitleCallee_80064664(21, D_8015EA5C, D_8016EE08, D_8016F1F8, &D_8016FEE0);
    TitleCallee_80064858(D_8016F5E8, 27, 17, -167, 167, -93, 75, 11, 3);
    for (i = 0; i < sizeof(D_8016EE08) / sizeof(D_8016EE08[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016EE08[i]);
    for (i = 0; i < sizeof(D_8016F1F8) / sizeof(D_8016F1F8[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F1F8[i]);
    for (i = 0; i < 44; i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F5E8[i]);
    line = D_8016FA38[0];
    b = 100 << 16;
    for (k = 0; k < 10; line += 24, k += 2) {
        if (k == 0) {
            r = 20;
            g = 60;
        } else {
            d = 8 - k;
            r = d * 30 / (9 - k) + 20;
            g = d * 60 / (9 - k) + 60;
        }
        EGSDisplayBuildLineF(line, b + (g << 8) + r, 0x04000400, 0x04000400);
        *(uint16_t *)(line + 6) = 1;
        line[15] |= 2;
        EGSDisplayAddPoly(menuDisplay, line);
    }
}

/* ClearHeapBelow: Clears the memory below a top pointer, downwards, one word at a time: the free heap (in words, less two) minus the INIT overlay's size in words minus 120000 words. */
void ClearHeapBelow(uint8_t *top)
{
    /* D_00011B90: absolute link-time constant 0x11B90, the size of INIT.OVL (72,592 bytes), reached with lui/addiu. */
    extern char D_00011B90[];
    uint32_t *p;
    int32_t n;
    int32_t i;

    p = (uint32_t *)top - 1;
    n = ((int32_t)EGSMemAvail() >> 2) - 2;
    n -= (uint32_t)D_00011B90 >> 2;
    n -= 120000;
    for (i = 0; i < n; i++)
        *p-- = 0;
}

void SetupMultiplayer(void)
{
    typedef struct {
        SfAddress gobj;
        uint8_t unknown_004[212];
        SfAddress interface;
        uint8_t unknown_0dc[4];
        SfAddress camera;
        uint8_t unknown_0e4[1144];
    } SfPlayerInfo1372;
    extern SfPlayerInfo1372 gPlayerInfo[2];
    extern void EGSDisplaySplitScreen(SfAddress first, SfAddress second);
    extern void InterfaceSetClientRegion(SfAddress interface, SfAddress region);
    SfPlayerInfo1372 *first = &gPlayerInfo[0];
    SfPlayerInfo1372 *second = &gPlayerInfo[1];
    if (second->gobj != 0) {
        gMultiPlayerFlag = 1;
    } else {
        gMultiPlayerFlag = 0;
    }
    if (gMultiPlayerFlag) {
        EGSDisplaySplitScreen(*(SfAddress *)(uintptr_t)(gPlayerInfo[0].gobj + 8),
                              *(SfAddress *)(uintptr_t)(gPlayerInfo[1].gobj + 8));
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
        InterfaceSetClientRegion(second->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)second->camera + 12));
    } else {
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
    }
}

/* InitFunction_04854: Level initialisation: sets up lens flare, text, sprites and cameras; for the menu level loads its hogs and sound banks, for a restart restores the restart heap, otherwise loads the level overlay, streams the VRAM file into texture pages, opens the level hog (header copy, menu/permanent/level hogs), then sets fog, inits targets, damage, objects, collision, lights, messages and (multiplayer) the two player hogs and textures, and finally sets up the interface, title text and display for the level. */
void InitFunction_04854(int32_t mode)
{
    struct InitRect { int16_t x, y, w, h; };
    struct InitTex { uint8_t unk0[0x10]; int16_t x; int16_t y; uint8_t unk14[8]; int16_t cx; int16_t cy; uint8_t unk20[0x10]; };
    struct InitMpInfo { char name[8]; uint32_t flags; uint8_t unk0C[0x38]; };
    struct InitLevData { uint8_t unk0; uint8_t fogColour; int16_t fogDistance; uint8_t unk4[7]; uint8_t unkB; uint8_t unkC[0x80]; int32_t unk8C; };
    extern int16_t gSysInfo[];
    extern SfAddress InitPostSoundHeap __asm__("gLevelPostSoundHeap");
    extern void EGSDisplayReinitCameras();
    extern void EGSLensFlareInitSystem();
    extern int32_t InitFunction_0F1BC();
    extern int32_t D_8011F05C;
    extern int32_t D_8011F060;
    extern void InitFunction_0C930();
    extern void func_80165578();
    extern void SpriteInitTemporary();
    extern uint8_t D_80120AE0[];
    extern void EGSDisplayCameraMalloc();
    extern int32_t gSysMovieDoneCallback;
    extern uint8_t mScriptedCamInUse;
    extern int32_t gGameCamScriptEndCallback;
    extern void func_8015BA54();
    extern uint8_t D_80158B28[];
    extern uint8_t D_80158B3C[];
    extern void func_8015C7E8();
    extern void ShadowCreateAndLoadTexture();
    extern struct InitHog { void *header; } D_8011F5B0[];
    extern uint8_t D_800C33F0[];
    extern struct InitHog *gHanHogFile;
    extern void InitFunction_0A9B0();
    extern void SysSoundStartSystem();
    extern void func_801623B0();
    extern void func_8015B96C();
    extern void SysPlaySong();
    extern SfAddress gLevelRestartHeap;
    extern char D_80158AE0[];
    extern char *D_80168770[];
    extern uint8_t _SN_OVL_title_org[];
    extern void iSndRegisterXA();
    extern void func_80167638();
    extern void func_8015CAC8();
    extern void D_8015C8FC();
    extern void func_80162528();
    extern char D_80158B58[];
    extern char D_80158B78[];
    extern char *D_8010C874[];
    extern uint32_t gInitHeap;
    extern struct InitRect D_80158B68;
    extern struct InitRect D_80158B70;
    extern int32_t LoadImage();
    extern uint8_t D_80136B4C[];
    extern int32_t *D_8011F598;
    extern void InitFunction_030A8();
    extern struct InitHog D_8011F550[];
    extern struct InitHog D_8011F584[];
    extern struct InitHog *gHanLvlHogFile;
    extern void D_80038C50();
    extern struct InitLevData *gLevData;
    extern int16_t D_80168AA8;
    extern void func_80158E3C();
    extern uint32_t D_8011F5A4;
    extern void func_80164790();
    extern void func_8016450C();
    extern void TargetInit();
    extern void func_801627C0();
    extern void func_80164ACC();
    extern int16_t D_80120AA0;
    extern void CobjInit();
    extern void SysExeTickQueueInit();
    extern struct InitMpInfo gMpGameInfo[];
    extern char D_80158B88[];
    extern char D_80158B8C[];
    extern char D_80158B98[];
    extern uint32_t D_8011F6BC[];
    extern void LoadHogFile();
    extern void EGSHogGetBlockByName();
    extern void EGSTextureCreate();
    extern void EGSTextureLoad();
    extern void func_80163A10();
    extern void func_8015C648();
    extern void func_8015E0D0();
    extern void func_8015C028();
    extern void LevelSetupLights();
    extern void CollisionInit();
    extern uint8_t D_8011F578;
    extern void AnimateInit();
    extern void StringInitMessages();
    extern uint8_t gLevelAlerted;
    extern uint8_t gMissionFailed;
    extern int32_t D_8011F690;
    extern void func_80164FDC();
    extern void func_80162E44();
    extern void func_8015CA60();
    extern void EGSDeviceCounterUnsetPeriodicCallback();
    extern uint8_t sf_sys_demo_flag_8011F684;
    extern uint8_t D_801279AB;
    extern char *D_80138558[];
    extern int32_t TextAddPersistentString();
    extern int32_t D_80168888;
    extern void TextSetStringJustification();
    extern int32_t TextStringLength();
    extern void TextSetStringIntensity();
    extern void EGSDisplayMalloc();
    char name[64];
    char path[80];
    SfAddress counter;
    SfAddress file;
    uint32_t size;
    uint32_t got;
    int32_t c;
    int32_t flag;

    counter = 0;
    if (mode != 1)
        EGSDisplayReinitCameras();
    c = rcos(0x19D);
    EGSLensFlareInitSystem(c * 192 / rsin(0x19D), 0x180);
    D_8011F05C = InitFunction_0F1BC();
    TextInitialize(1);
    InitFunction_0C930();
    func_80165578(0);
    SpriteInitTemporary();
    EGSDisplayCameraMalloc(D_80120AE0, 400);
    SysStatePush(1);
    gSysMovieDoneCallback = 0;
    mScriptedCamInUse = 0;
    gGobjArray = 0;
    gGameCamScriptEndCallback = 0;
    if (mode == 1) {
        func_8015BA54();
        func_8015C7E8(D_80158B28);
        func_8015C7E8(D_80158B3C);
        ShadowCreateAndLoadTexture();
        D_8011F5B0[0].header = D_800C33F0;
        gHanHogFile = D_8011F5B0;
        InitFunction_0A9B0(1);
        SysSoundStartSystem();
        SysInitMenuSoundBank();
        func_801623B0();
        gLevelStartHeap[0] = EGSMemGetHeap();
    } else if (mode == 3) {
        func_8015B96C(1);
        SysPlaySong(3, 0, 0, 0);
        EGSMemSetHeap(gLevelRestartHeap);
        InitStreamRequests();
        gLevelReady = 1;
    } else {
        uint32_t chunk;
        uint32_t mask;
        uint8_t *data;
        int32_t j;
        uint32_t step;
        int32_t *header;

        func_8015B96C(1);
        sprintf(path, D_80158AE0, D_80168770[gSysInfo[0]]);
        SysLoadOverlay(path, _SN_OVL_title_org, 1);
        iSndRegisterXA();
        EGSMemSetHeap(InitPostSoundHeap);
        sf2_change_clear_heap(InitPostSoundHeap);
        SysPlaySong(3, 0, 0, 0);
        if (gMultiPlayerFlag) {
            D_8011F060 = InitFunction_0F1BC();
        } else {
            if (gSysInfo[0] != 14)
                func_80167638();
            D_8011F060 = 0;
        }
        func_8015CAC8();
        EGSDeviceCounterSetPeriodicCallback((SfAddress)D_8015C8FC, 3, &counter);
        func_80162528();
        sprintf(name, D_80158B58, D_8010C874[gSysInfo[0]]);
        EGSFileOpen(name, &file);
        EGSFileGetBufferSize((uint8_t *)file, &size);
        if (gInitHeap >= gStaticChunkCurrent - size)
            chunk = 0x20000;
        else
            chunk = size;
        EGSFileRead((SfFileSlot *)file, (void *)gInitHeap, chunk, &got);
        {
        struct InitRect rect;
        struct InitRect last;
        SfAddress hog[1];
        size -= chunk;
        mask = *(uint32_t *)gInitHeap;
        data = (uint8_t *)gInitHeap;
        j = 0;
        step = 0x8000;
        for (; j < 32; j++, mask >>= 1) {
            rect = D_80158B68;
            if (mask & 1) {
                int32_t slot = j;
                if ((j & 15) < 6)
                    slot = j + 6;
                rect.x = (slot & 15) << 6;
                if (slot >= 16)
                    rect.y = 256;
                else
                    rect.y = 0;
                LoadImage(&rect, data);
                DrawSync(0);
                chunk -= step;
                data += step;
                if (chunk == 0 && size != 0) {
                    EGSFileRead((SfFileSlot *)file, (void *)gInitHeap, size, &got);
                    data = (uint8_t *)gInitHeap;
                    size = 0;
                }
                D_80136B4C[j] = 1;
            }
        }
        last = D_80158B70;
        LoadImage(&last, data);
        DrawSync(0);
        EGSFileClose(&file);
        sprintf(name, D_80158B78, D_8010C874[gSysInfo[0]]);
        EGSHogOpen(name, 0, hog);
        header = *(int32_t **)hog[0];
        D_8011F598 = (int32_t *)((uint8_t *)header + header[11]);
        EGSMiscMemcpy(D_8011F598, header, 0x2E);
        D_8011F598[12] = (int32_t)header;
        sf_level_menu_hog_header_word = (uint32_t)((uint8_t *)header + D_8011F598[26]);
        InitFunction_030A8();
        D_8011F550[0].header = (uint8_t *)header + header[0];
        sf_level_permanent_hog_word = (SfAddress)D_8011F550;
        if (header[1] != header[2]) {
            D_8011F584[0].header = (uint8_t *)header + header[1];
            gHanLvlHogFile = D_8011F584;
            InitFunction_0A9B0(0);
        }
        gLevelRestartHeap = D_8011F598[12] + D_8011F598[0];
        EGSMemFree(gLevelRestartHeap);
        if (gContinueLevel[0] == 0)
            gGameCamScriptEndCallback = (int32_t)D_80038C50;
        }
    }
    {
        int32_t fog = 0x7FF;
        if (gLevData->fogDistance != 0)
            fog = gLevData->fogDistance;
        EGSDisplaySetTerrainFog(fog, gLevData->fogColour);
    }
    D_80168AA8 = 0;
    if (mode != 1) {
        if (mode == 3)
            sf2_change_clear_heap(gLevelRestartHeap);
        flag = mode != 3;
        func_80158E3C(flag);
        EGSMemFree(D_8011F5A4);
        sf2_change_clear_heap(D_8011F5A4);
        func_80164790();
        func_8016450C();
        TargetInit();
        func_801627C0(gLevData->unkB, flag);
        func_80164ACC(D_8011F05C);
        func_80164ACC(D_8011F060);
        DamageInit();
        if (mode == 3)
            FixupTerrain();
        D_80120AA0 = gLevData->unk8C;
        CobjInit(0);
        SysExeTickQueueInit();
        if (gMultiPlayerFlag) {
            int32_t k;
            for (k = 0; k < 2; k++) {
                char mpName[16];
                struct InitTex tex;
                struct InitMpInfo *info = &gMpGameInfo[k];
                sprintf(mpName, D_80158B88, info);
                LoadHogFile(D_80158B8C, mpName, &D_8011F6BC[k], 0);
                EGSHogGetBlockByName(D_8011F6BC[k], D_80158B98, &tex);
                EGSTextureCreate(&tex);
                tex.x = k ? 0x3C0 : 0x380;
                tex.y = 0;
                tex.cx = 0x300;
                if (k == 0)
                    tex.cy = 0x1EA;
                else
                    tex.cy = 0x1FE;
                EGSTextureLoad(&tex);
                {
                    uint8_t t = *(uint8_t *)&info->flags;
                    if (t == 1 || t == 3 || t == 7 || t == 13 || t == 24 || t == 25 || t == 26)
                        info->flags |= 0x1000;
                    else
                        info->flags &= ~0x1000;
                }
            }
        }
        func_80163A10();
        func_8015C648();
        func_8015E0D0(8);
        func_8015C028();
        SetupMultiplayer();
        LevelSetupLights();
        CollisionInit();
        D_8011F578 = 0;
        gInEOLState = 0;
        AnimateInit();
        StringInitMessages();
        gLevelAlerted = 0;
        gMissionFailed = 0;
        D_8011F690 = -1;
        func_80164FDC(gContinueLevel[0]);
        func_80162E44();
        func_8015E0D0(mode);
        SysPostMessage(1, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    }
    if (counter != 0) {
        func_8015CA60(100);
        EGSDeviceCounterUnsetPeriodicCallback(counter);
        counter = 0;
    }
    SysStatePop();
    if (mode != 1) {
        iLevelTextureAnimationInit();
        if (mode != 3 && !sf_sys_demo_flag_8011F684) {
            D_801279AB = 0;
            EGSDisplayQueueInterrupt((SfAddress)SysStartLevel, 2, 0);
        } else {
            if (sf_sys_demo_flag_8011F684)
                gLevelReady = 1;
            InterfaceForceOff(0, 1);
            InterfaceSetMode(0, 1);
        }
    }
    if (mode != 1 && mode != 3) {
        uint32_t heap = gInitHeap;
        TextSpriteInitialize((uint8_t *)heap, strlen(D_80138558[0]));
        D_80168888 = TextAddPersistentString(D_80138558[0], heap, 0xAA, 0x55);
        TextSetStringJustification(D_80168888, 1);
        heap += TextStringLength(D_80168888, 1) << 4;
        gInitHeap = heap;
        TextSetStringIntensity(D_80168888, 0, 0, 0);
        SysStatePush(8);
    } else {
        EGSDisplayMalloc(EGSMemAvail(), mode == 1);
        D_80168888 = -1;
    }
    if (mode == 3)
        InterfaceSetMode(0, 1);
    else
        InterfaceSetMode(0, 0);
    EGSDisplayRegisterLevel(gSysInfo[0]);
}

void iLevelTextureAnimationInit(void)
{
    typedef struct {
        uint8_t unknown_00[4];
        int32_t count;
        uint8_t frames[64];
        uint8_t unknown_48[16];
        uint8_t field_58;
        uint8_t field_59;
        uint8_t unknown_5a[2];
    } SfLevelTextureAnimation;
    extern SfLevelTextureAnimation gTextureAnimations[8];
    extern uint8_t *EGSDisplayInitTextureAnimation(SfLevelTextureAnimation *animation, uint8_t *frames,
                                                   int32_t count, uint8_t *extra, int32_t flags);
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t *animation;
        if (gTextureAnimations[i].count <= 0) {
            break;
        }
        animation = EGSDisplayInitTextureAnimation(&gTextureAnimations[i], gTextureAnimations[i].frames,
                                                   gTextureAnimations[i].count,
                                                   gTextureAnimations[i].unknown_48, 0);
        animation[6] = gTextureAnimations[i].field_59;
        animation[5] = gTextureAnimations[i].field_58;
    }
}

void iLevelSoundStartAmbients(void)
{
    typedef struct {
        int32_t count;
        int16_t song[8];
        uint8_t channel[8];
        uint8_t periodic[8];
    } SfLevelInitSounds;
    extern SfLevelInitSounds mLevelInitSounds;
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t a, int32_t b);
    extern void SysSoundPlayPeriodicSong(int32_t channel, int32_t song, int32_t a, int32_t b);
    int32_t count = mLevelInitSounds.count;
    int32_t i;
    for (i = 0; i < count; i++) {
        if (mLevelInitSounds.periodic[i] == 0) {
            SysPlaySong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        }
    }
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/* ===== RestoreSubobjectives (INIT.OVL 0x5470) =====
 * Named by the January 17 SYPHON.MAP init.text order (between iLevelSoundStartAmbients and
 * FinishSettingUpGameObjects, same 0x28C-byte span). For each interact sub-objective it collects
 * up to four matching game objects (by category and type), counts the ones already satisfied
 * (destroyed or flagged), then rebuilds each "objects remaining" message through
 * StringObjectiveObjectsRemaining. */
void RestoreSubobjectives(void)
{
    typedef struct {
        int32_t numObjectives;
        uint8_t pad04[0x20];
        int32_t numInteract;
        uint8_t pad28[0x28];
        int16_t type[10];
        int16_t gobjType[10];
        uint8_t destroyed[10];
        uint8_t pad82[0x76];
        int32_t interactObj[2];
        int32_t total[2];
        int32_t count[2];
        int16_t gobj[2][4];
        uint8_t checkpoint[2];
        uint8_t noFail[2];
        char *msg[2];
    } SfLvl;
    typedef struct {
        uint8_t pad00[0x100];
        int32_t a100[2];
        int32_t a108[2];
        uint8_t pad110[0x14];
        int32_t a124[2];
        int32_t a12C[2];
        int32_t a134[2];
        int32_t a13C[2];
        int32_t a144[2];
        char buf[2][256];
    } SfObj;
    typedef struct { uint8_t pad[0x2A]; uint8_t cat; uint8_t pad2b[0x1F]; int16_t type; } SfGoi;
    extern SfLvl mLevelObjectives;
    extern SfObj *gObjectives;
    extern int32_t gLevelGameObjCount;
    extern void StringObjectiveObjectsRemaining();
#define L mLevelObjectives
    int32_t g, i, n, obj, cat, type;
    uint8_t *gobj;

    if (L.numInteract <= 0)
        return;
    n = L.numInteract;
    for (g = 0; g < gLevelGameObjCount; g++) {
        gobj = (uint8_t *)gGobjArray[g];
        if (gobj == 0)
            continue;
        cat = ((SfGoi *)gameObjectsInfo)[g].cat;
        type = ((SfGoi *)gameObjectsInfo)[g].type;
        for (i = 0; i < n; i++) {
            obj = L.interactObj[i];
            if (L.type[obj] == cat && (L.gobjType[obj] == type || L.gobjType[obj] == -1)) {
                if (L.total[i] >= 4)
                    break;
                L.gobj[i][L.total[i]] = g;
                L.total[i]++;
                if (!L.destroyed[obj]) {
                    if (!(gobj[0] & 0x20))
                        continue;
                } else if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
                    continue;
                L.count[i]++;
            }
        }
    }
    for (i = 0; i < L.numInteract; i++) {
        obj = L.interactObj[i];
        if (L.type[obj] != -1 && (L.msg[i][0] != '.' || L.msg[i][1] != 0))
            StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a124[i], gObjectives->a12C[i],
                gObjectives->a134[i], gObjectives->a108[i], gObjectives->a100[i]);
    }
#undef L
}

/* Claude overlay matcher round co9: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* FinishSettingUpGameObjects: Finishes every created GOBJ: runs the level-specific finish callback and iFinishGobjInit (0x801621D4) with the object type, then flags (+0x27 |= 0x40) objects whose type and subtype appear in the object-string table. */
void FinishSettingUpGameObjects(void)
{
    struct StrTable { int32_t count; int16_t ids[4]; int16_t ids2[4]; char *str[4]; };
    struct Rt { char pad[0x27]; uint8_t f27; };
    struct GOI { char pad[0x2a]; uint8_t f2a; char pad2[0x4a - 0x2b]; int16_t f4a; };
    extern struct StrTable gObjectStringTable;
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Rt **gRtArray __asm__("gGobjArray");
    extern int32_t gLevelGameObjCount;
    extern void (*gLevelSpecificFinishGobjInitCallback)(struct Rt *rt, int32_t type);
    int32_t n;
    int32_t i;
    int32_t j;
    struct Rt *rt;
    int32_t type;
    int32_t sub;

    n = gObjectStringTable.count;
    for (i = 0; i < gLevelGameObjCount; i++) {
        rt = gRtArray[i];
        if (rt) {
            type = gGOI[i].f2a;
            sub = gGOI[i].f4a;
            if (gLevelSpecificFinishGobjInitCallback)
                gLevelSpecificFinishGobjInitCallback(rt, type);
            func_801621D4(rt, type);
            for (j = 0; j < n; j++) {
                if (gObjectStringTable.ids[j] == type && (gObjectStringTable.ids2[j] == sub || gObjectStringTable.ids2[j] == -1))
                    rt->f27 |= 0x40;
            }
        }
    }
}

/* LevelSpecificInit: Level-specific init for a load phase: phase 8 resets the level callbacks and flags and starts the level countdown when the level data asks for one; other phases set the level alert, start the ambient sounds (now or after the start-of-level movie), call the per-level init hook from the table at 0x80158954, then finish the game objects. */
void LevelSpecificInit(int32_t phase)
{
    struct LevData2 { char pad[0x29]; uint8_t f29; uint16_t f2a; uint8_t f2c; };
    extern struct LevData2 *gLevData2;
    extern int16_t gSysInfo;
    extern uint8_t D_8011F65C;
    extern uint8_t gAddingObjectiveViaQuip;
    extern int32_t D_8011F610;
    extern void *gLevelSpecificFinishGobjInitCallback;
    extern void *D_8011F55C;
    extern uint8_t gUsingSndBigFire;
    extern int16_t gNightVisionGobjID;
    extern int16_t gSneakFailObjID;
    extern int16_t D_8011F6B0;
    extern uint8_t AirbasexLeafActive;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mGameOverFadeFlag;
    extern uint8_t sf_sys_demo_flag_8011F684;
    extern void *gSysMovieDoneCallback;
    extern void (*D_80158954[])(int32_t phase);
    extern void LevelTimerEndCallback();
    extern void SoundStartAmbientsAfterSOLM();
    if (phase == 8) {
        DamageSetDamagedCallback(0);
        DamageSetDestroyedCallback(0);
        D_8011F65C = 1;
        gAddingObjectiveViaQuip = 0;
        D_8011F610 = 0;
        gLevelSpecificFinishGobjInitCallback = 0;
        D_8011F55C = 0;
        gUsingSndBigFire = 0;
        gNightVisionGobjID = -1;
        gSneakFailObjID = -1;
        D_8011F6B0 = -1;
        AirbasexLeafActive = 0;
        mMissionFailedMsgFlag = 0;
        mGameOverMsgFlag = 0;
        mGameOverFadeFlag = 0;
        if (gLevData2->f29 && gLevData2->f2a) {
            D_8011F55C = LevelTimerEndCallback;
            InterfaceStartCountdown(0, (int16_t)gLevData2->f2a, 0, LevelTimerEndCallback);
        }
        return;
    }
    if (gLevData2->f2c)
        npcSetLevelAlert();
    iLevelSoundStartAmbients();
    if (phase == 3 || sf_sys_demo_flag_8011F684)
        SoundStartAmbientsAfterSOLM();
    else
        gSysMovieDoneCallback = SoundStartAmbientsAfterSOLM;
    if (D_80158954[gSysInfo])
        D_80158954[gSysInfo](phase);
    func_8015DF74();
    func_8015E850();
}

int32_t AnimateLoadingScreen(uint8_t flag, void *screen)
{
    extern uint8_t InitGlobal_80168AE8;
    extern uint8_t InitGlobal_80168ED8;
    extern uint8_t InitGlobal_801692C8;
    extern int32_t InitGlobal_80114710[];
    extern uint32_t InitGlobal_801696E8[];
    extern uint8_t InitGlobal_80169718[];
    extern SfAddress InitGlobal_8011F9C4;
    extern void InitCallee_800624CC(void *screen, int32_t kind, void *a, void *b);
    extern void InitCallee_800626AC(void *screen, int32_t kind, int32_t value, void *b);
    extern void InitCallee_800A5DCC(int32_t value);
    extern void InitCallee_800128D8(SfAddress global, void *item);
    uint8_t *item;
    int32_t index;
    InitCallee_800624CC(screen, 0x15, &InitGlobal_80168AE8, &InitGlobal_80168ED8);
    InitCallee_800626AC(screen, 0x1B, 0x11, &InitGlobal_801692C8);
    if (flag != 0) return 1;
    {
        int32_t *status = InitGlobal_80114710;
        if (*status != -1) {
            InitCallee_800A5DCC(*status);
            *status = -1;
        }
    }
    {
        uint32_t *slot = InitGlobal_801696E8;
        if (*slot != 0) InitCallee_800128D8(InitGlobal_8011F9C4, slot);
    }
    item = InitGlobal_80169718;
    index = 0;
    do {
        if (*(uint32_t *)item != 0) {
            InitCallee_800128D8(InitGlobal_8011F9C4, item);
        }
        index++;
        item += 0x18;
    } while (index < 5);
    return 1;
}
