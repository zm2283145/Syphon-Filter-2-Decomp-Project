#include "sf/recovered.h"

void SYSRelocInit(void)
{
    int32_t index;
    for (index = 0; index < 132; index++) {
        SfDispatchWord20View *entry =
            (SfDispatchWord20View *)(uintptr_t)gDispatchFunctions[index];
        if (entry->word_14 == 1)
            entry->word_14 = 0;
    }
}

int __relocDispatch(int event, unsigned *entry, int arg, int value)
{
    typedef int (*Handler)(int, int, int, int);
    typedef struct {
        char reserved[0x30];
        char *image;
        char unused[0x38];
        unsigned bnrOffset;
    } LevelHeader;
    extern LevelHeader *levelLoadHeader;
    extern char moduleFormat[7];
    extern void EGSHogGetBlockByName(char **, char *, unsigned *);
    register unsigned *module __asm__("$23") = entry;
    register int savedValue __asm__("$18") = value;
    char name[32];
    char *hog;
    Handler dispatch;

    __asm__("" : "=r"(module) : "0"(module));
    if (!(module[1] & 1)) {
        hog = levelLoadHeader->image + levelLoadHeader->bnrOffset;
        sprintf(name, moduleFormat, module + 2);
        EGSHogGetBlockByName(&hog, name, module);
        module[1] |= 1;
    }
    dispatch = (Handler)module[0];
    /* BNR code expects its module base in s7 as well as the call target in v0. */
    module = (unsigned *)dispatch;
    __asm__ volatile("" : "=r"(dispatch) : "0"(dispatch), "r"(module));
    return dispatch(event, 0, arg, savedValue);
}

/* iSysDisplayWindows: SYPHON.MAP name by position (between __relocDispatch and iSysCloseWindows; SF2 1156 bytes, SF3
 * keeps only the demo window). In demo mode opens the "DEMO" text window once (mDemoWin), then every 8th system tick
 * blinks the string: off (empty text), or back on with a random colour. The sf_sys_* names are guesses. */
void iSysDisplayWindows(void)
{
    extern uint8_t sf_sys_demo_flag_8011F684;
    extern char sf_sys_demo_text_8011EEB0[8];
    extern char sf_sys_empty_text_8011EEB8[8];
    extern int32_t sf_sys_demo_string_8011F52C;
    extern uint8_t sf_sys_demo_blink_8011F530;
    extern uint8_t sf_sys_demo_sprites_80127958[];
    extern int32_t TextAddString(int32_t window, const char *text, int32_t mode, uint8_t *sprites);
    extern int32_t TextReplaceString(int32_t string, const char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int rand(void);
    char *text;

    if (!sf_sys_demo_flag_8011F684)
        return;
    text = sf_sys_demo_text_8011EEB0;
    if (mDemoWin == -1) {
        mDemoWin = TextAddWindow(-20, -90, 50, 45);
        TextSpriteInitialize(sf_sys_demo_sprites_80127958, 5);
        sf_sys_demo_string_8011F52C = TextAddString(mDemoWin, text, -1, sf_sys_demo_sprites_80127958);
        TextSetStringIntensity(sf_sys_demo_string_8011F52C, 255, 96, 160);
    } else {
        int32_t r;
        int32_t g;

        if (gSystemTick[0] & 7)
            return;
        if (sf_sys_demo_blink_8011F530) {
            sf_sys_demo_blink_8011F530 = 0;
            sf_sys_demo_string_8011F52C = TextReplaceString(sf_sys_demo_string_8011F52C, sf_sys_empty_text_8011EEB8);
            return;
        }
        sf_sys_demo_string_8011F52C = TextReplaceString(sf_sys_demo_string_8011F52C, text);
        r = (uint8_t)(rand() % 255);
        g = (uint8_t)(rand() % 255);
        TextSetStringIntensity(sf_sys_demo_string_8011F52C, r, g, (uint8_t)(rand() % 255));
    }
    sf_sys_demo_blink_8011F530 = 1;
}

void iSysCloseWindows(void)
{
    if (mDemoWin != -1) {
        TextRemoveWindow(mDemoWin);
        mDemoWin = -1;
    }
}

void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing)
{
    SfRectangleView rectangle = sf2_change_clear_rectangle;
    char sound_name[32];
    uint8_t sound_result[32];
    char fog_name[80];
    SfAddress heap;

    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    if ((uint32_t)level >= 43)
        level = 0;
    gContinueLevel[0] = 0;
    sf2_level_index[0] = (int16_t)level;
    if (level >= 23)
        sf2_change_multiplayer[0] = 1;
    else
        sf2_change_multiplayer[0] = 0;
    sprintf(fog_name, sf2_change_fog_format,
            (const char *)(uintptr_t)sf2_level_names[sf2_level_index[0]]);
    EGSFileOpenFog(fog_name);
    SysLoadOverlay(sf2_change_overlay_name, sf2_change_overlay_destination, 0);
    EGSMemSetHeap(gLevelStartHeap[0]);
    sprintf(sound_name, sf2_change_sound_format,
            (const char *)(uintptr_t)sf2_level_names[sf2_level_index[0]]);
    sf2_change_init_sound(sound_name, 0, sound_result, 0);
    heap = EGSMemGetHeap();
    gLevelPostSoundHeap[0] = heap;
    sf2_change_clear_heap(heap);
    if (pushing)
        SysStatePush(12);
    else
        SysHalt(4);
    gContinueLevel[0] = !no_continue;
}

void SysScriptEvent(const SfSystemMessageView *message)
{
    uint32_t event = message->event;
    ScriptEvent(event >> 16, event & 0xffffu);
}

/* SysInit: system (re)initialisation by mode: clears the system tick and hog-file pointer, debug/heap init; mode 3 stops the animation timers of flagged gobjs; mode 1 brings up graphics, display and CD, points gLoadHogFile at its hog entry, loads the movie overlay, the clock and controller and finds the current disc by opening the CD key files; other modes reinitialise the display and pause/unpause the terrain stream; then loads the change overlay and runs the SYS*Init chain, clears gPlayerInfo (0xAB8 bytes) unless mode 3, empties the message queue, hooks the game tables, runs the INIT overlay entry and pushes the system state or reactivates the terrain; mDemoWin = -1. Adapted from the SF3 matcher's reconstruction (claude/sf3-match-main) to SF2's body */
void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitGobj { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitGobj;
    extern SfSysInitQueue sfSysInitQueue __asm__("sysMsgQueue");
    extern int32_t sfSysInitTick[] __asm__("gSystemTick");
    extern int32_t sfSysInitObjCount __asm__("gLevelGameObjCount");
    extern SfSysInitGobj **sfSysInitGobjs __asm__("gGobjArray");
    extern int32_t sfSysInitEOLLock __asm__("mSaveEOLLock");
    extern uint8_t sfSysInitDisc __asm__("gCurrentDisc");
    extern uint8_t sfSysInitLevelReady __asm__("gLevelReady");
    extern uint8_t sfSysInitPlayerInfo[] __asm__("gPlayerInfo");
    extern uint32_t *sfSysInitHogFile __asm__("gLoadHogFile");
    extern uint32_t sfSysInitHogEntry __asm__("D_8011F538");
    extern uint8_t sfSysInitHogBase[] __asm__("D_801B92A8");
    extern int32_t sfSysInitStateDepth __asm__("mSystemStateDepth");
    extern int32_t sfSysInitDemoWin __asm__("mDemoWin");
    extern char *sfSysInitKeyFiles[] __asm__("gCdKeyFile");
    extern char sfSysInitMovieName[] __asm__("sf_sys_movie_overlay_name_8010904c");
    extern char sfSysInitOverlayName[] __asm__("sf2_change_overlay_name");
    extern uint8_t sfSysInitOverlayDest[] __asm__("sf2_change_overlay_destination");
    extern void sfSysInitBreakDraw(void) __asm__("func_800F86B0");
    extern void sfSysInitEntry(uint8_t mode) __asm__("func_8015D0CC");
    int32_t file[2];
    int32_t i;
    int32_t n;
    int32_t offset;

    sfSysInitTick[0] = 0;
    sfSysInitHogFile = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (n = 0; n < sfSysInitObjCount; n++) {
            SfSysInitGobj *gobj = sfSysInitGobjs[n];
            SfSysInitAnim *anim = 0;

            if (gobj != 0) {
                if (gobj->model != 0) {
                    anim = gobj->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    EGSHMDSetAnimationFinishedCallback(0);
    if (mode == 1) {
        sfSysInitEOLLock = 0;
        EGSDeviceGraphicsInit(384, 240, 0);
        EGSDisplayInit();
        EGSDeviceCdInit();
        sfSysInitHogFile = &sfSysInitHogEntry;
        sfSysInitHogEntry = (uint32_t)sfSysInitHogBase;
        if (sfSysInitStateDepth != mode) {
            sfSysInitStateDepth = mode;
        }
        SysLoadTextureCacheOverlay(sfSysInitMovieName, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceControllerInit();
        for (i = 0; i < 2; i++) {
            if (EGSFileOpen(sfSysInitKeyFiles[i], file) == 0) {
                sfSysInitDisc = i;
                EGSFileClose(file);
                break;
            }
        }
    } else {
        EGSDisplayInit();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        sfSysInitBreakDraw();
    }
    SysLoadOverlay(sfSysInitOverlayName, sfSysInitOverlayDest, 0);
    SYSRelocInit();
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    InitFunction_0F6EC();
    SysJoystickInit();
    if (mode != 3) {
        memset(sfSysInitPlayerInfo, 0, 0xAB8);
    }
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)sfSysInitQueue.entries + offset) = 0;
    }
    sfSysInitQueue.count = 0;
    GameSysTableHook();
    sfSysInitLevelReady = 0;
    sfSysInitEntry(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    sfSysInitDemoWin = -1;
}

#include "sf/psx_inline.h"
void sf_func_8002A7E0(void)
{
typedef struct { char s[7]; } Name7;
typedef struct { uint16_t id; uint16_t pad2; int32_t f4; int32_t owner; uint8_t padC[0x10]; } Task;
typedef struct { int32_t n; Task t[1]; } TaskList;
typedef struct { void (*fn)(Task *); uint8_t pad4[8]; } TaskDef;
typedef struct { uint8_t pad0[4]; void (*fn)(Task *); uint8_t pad8[4]; } TaskDef2;
typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x21]; } XEnt;
typedef void (*KindFn)(Task *, int32_t, int32_t, int32_t);

extern uint8_t D_80122378;
extern int32_t D_80122354;
extern int32_t D_80121F84;
extern int32_t D_80121B88;
extern int32_t D_80121BC4;
extern Name7 D_80121BC8;
extern Name7 D_80117DA8[];
extern uint8_t D_80122374;
extern uint8_t D_801222FC;
typedef struct { int32_t h; uint8_t pad4[0xF4]; int32_t k; uint8_t padFC[0x55C - 0xFC]; } Plr;
extern Plr D_8012D79C[2];
extern int32_t D_8012D894[];
extern int32_t D_8012DE28[];
extern uint8_t D_80129520[];
extern TaskList D_8012A020;
extern TaskDef D_8010F340[];
extern TaskDef2 *D_8012E2C8;
extern KindFn D_8010F0F0[];
extern XEnt *D_80121BFC;
extern int32_t *D_80121C00;

void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_80031B18(void);
void func_800BC8C4(int32_t a);
void func_800A8138(void);
void func_8006B964(void);
void func_80022A98(void);
void func_80050D48(int32_t p);
void func_80033700(int32_t p);
void func_800319F0(void);
void func_8006B9E0(void);
void func_800BC960(void);
void func_80044C54(void);
void func_8002D17C(void);
void func_8002B924(void *a, TaskList *b);
void func_8002AAD8(void);
void func_8002D828(void);
void func_8006B7C0(void);
void func_8002D9E0(void);
void func_80086DFC(void);
void func_8004B438(int32_t p);
void func_8003F190(int32_t p);
void func_800B5AF8(void);
void func_800B6AE0(int32_t a, int32_t b);
void func_8005DC60(void);
void GameCameraUpdateShakeBeforeDisplay(uint8_t *camera);
void func_80031A48(void);
void func_800B1F94(void);


    int32_t i;
    int32_t n;
    int32_t t;
    Task *task;
    int32_t owner;
    uint8_t kind;
    KindFn fn;
    int32_t obj;
    TaskList *l;

    if (D_80122378 == 1) {
        D_80122378 = 2;
        func_8002B608(1, 2, 0xFFFF, 0xFFFF, 0x1C0000, 0, 0, 0);
    }
    D_80122354++;
    SF_SCRATCHPAD_CALL(func_80031B18());
    func_800BC8C4(1);
    func_8006B964();
    func_80022A98();
    SF_SCRATCHPAD_ENTER();
    func_80050D48(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_80050D48(D_8012D79C[1].h);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_ENTER();
    func_80033700(D_8012D894[0]);
    if (D_80122374 != 0)
        func_80033700(D_8012DE28[0]);
    SF_SCRATCHPAD_LEAVE();
    func_800319F0();
    func_8006B9E0();
    func_800BC960();
    func_80044C54();
    if (D_80121B88 == 0 || D_80121B88 == 5) {
        t = D_80121BC4;
        if (t != 0) {
            D_80121BC4 = t + 1;
            if (t > 60)
                D_80121BC4 = 0;
            else
                D_80117DA8[0] = D_80121BC8;
        }
        func_8002D17C();
        func_8002B924(D_80129520, &D_8012A020);
        n = D_8012A020.n;
        for (i = 0; i < n; i++) {
            task = &D_8012A020.t[i];
            owner = task->owner;
            if (D_8012A020.n == 0)
                break;
            if (owner == 0xFFFF) {
                D_8010F340[task->id].fn(task);
            } else if (owner == 0xFFFE) {
                D_8012E2C8[task->id].fn(task);
            } else {
                kind = D_80121BFC[owner].kind;
                obj = D_80121C00[owner];
                fn = D_8010F0F0[kind];
                if (fn != 0)
                    fn(task, 0, obj, kind);
            }
        }
    }
    func_8002AAD8();
    func_800BC8C4(0);
    SF_SCRATCHPAD_CALL(func_8002D828());
    func_8006B7C0();
    func_8002D9E0();
    func_800BC960();
    if (D_801222FC == 0)
        func_80086DFC();
    func_8004B438(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8004B438(D_8012D79C[1].h);
    func_8003F190(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8003F190(D_8012D79C[1].h);
    if (D_80121B88 == 0) {
        func_800B6AE0(0, 0);
    }
    SF_SCRATCHPAD_CALL(func_8005DC60());
    SF_SCRATCHPAD_ENTER();
    GameCameraUpdateShakeBeforeDisplay((uint8_t *)D_8012D894[0]);
    if (D_80122374 != 0)
        GameCameraUpdateShakeBeforeDisplay((uint8_t *)D_8012DE28[0]);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_CALL(func_80031A48());
    SF_SCRATCHPAD_CALL(func_800B1F94());
    SF_LOAD_DELAY();
}

/* US 8002AC88. The sender selects preparation; the recipient selects
 * dispatch. Even immediate messages require a free slot for preparation.
 * Only queued object messages are deduplicated, after preparation. */
void SysPostMessage(uint8_t type, uint8_t priority, uint32_t sender,
                    uint32_t recipient, uint32_t argument0, uint32_t argument1,
                    uint32_t argument2, uint32_t argument3)
{
    enum { SYSTEM = 0xffff, GAME_SYSTEM = 0xfffe, IMMEDIATE = 5, CAPACITY = 100 };
    typedef struct {
        uint8_t unknown_00[42];
        uint8_t dispatchClass;
        uint8_t unknown_2b[33];
    } ObjectDispatchInfo;
    extern struct {
        int32_t count;
        SfSystemMessageSlotView slots[CAPACITY];
    } queue __asm__("sysMsgQueue");
    SfSystemMessageSlotView *message;
    int32_t count, index;

    if (!type || queue.count >= CAPACITY)
        return;
    count = queue.count;
    message = &queue.slots[count];
    message->argument0 = argument0;
    message->argument1 = argument1;
    message->argument2 = argument2;
    message->argument3 = argument3;
    if (sender == SYSTEM) {
        if (sysTable[type].prepare)
            sysTable[type].prepare(message, argument0, argument1,
                                   argument2, argument3);
    } else if (sender == GAME_SYSTEM) {
        SfSystemDispatchView *entry =
            (SfSystemDispatchView *)(uintptr_t)(type * sizeof(SfSystemDispatchView) +
                ((SfSystemTablePointerView *)sf2_level_index)->table);
        if (entry->prepare)
            entry->prepare(message, argument0, argument1, argument2, argument3);
    }
    if (priority == IMMEDIATE) {
        if (recipient == SYSTEM) {
            message->argument0 = argument0;
            sysTable[type].dispatch(message);
        } else if (recipient == GAME_SYSTEM) {
            ((SfSystemDispatchView *)(uintptr_t)
                ((SfSystemTablePointerView *)sf2_level_index)->table)
                [type].dispatch(message);
        } else {
            uint32_t kind = ((ObjectDispatchInfo *)gameObjectsInfo)[recipient].dispatchClass;
            SfAddress object = gGobjArray[recipient];
            SfSystemMessageObjectDispatch dispatch = gDispatchFunctions[kind];
            SfSystemMessageSlotView local;
            local.type = type;
            local.priority = priority;
            local.first = sender;
            local.second = recipient;
            local.argument0 = argument0;
            local.argument1 = argument1;
            local.argument2 = argument2;
            local.argument3 = argument3;
            if (dispatch)
                dispatch(&local, 0, object, kind);
        }
    } else {
        for (index = 0; index < queue.count; index++) {
            if (sf2_sys_messages[index].type == type &&
                sf2_sys_messages[index].first == sender &&
                sf2_sys_messages[index].second == recipient &&
                recipient != GAME_SYSTEM && recipient != SYSTEM)
                return;
        }
        message->type = type;
        message->priority = priority;
        message->first = sender;
        message->second = recipient;
        message->argument0 = argument0;
        queue.count = (int32_t)((uint32_t)queue.count + 1u);
    }
}

/* Drain queued priorities in order, preserving insertion order within
 * each priority. Priority 5 has already run in SysPostMessage. */
void SysCopyMsgQueue(uint8_t *input, uint8_t *output)
{
    enum { HEADER = sizeof(SfSystemMessageQueueView), SLOT = sizeof(SfSystemMessageSlotView) };
    uint32_t copied = 0;
    int32_t priority = 0;
    int32_t count = ((SfSystemMessageQueueView *)input)->count;
    int32_t index;

    for (; priority < 5; priority++) {
        if (!count)
            break;
        for (index = 0; index < count; index++) {
            SfSystemMessageCursorView *message =
                (SfSystemMessageCursorView *)(input + (uint32_t)index * SLOT);
            uint16_t type;
            if (message->priority != priority)
                continue;
            type = message->type;
            if (!type)
                continue;
            if (gInEOLState && (type == 9 || type == 15))
                continue;
            EGSMiscMemcpy(output + HEADER + copied++ * SLOT,
                          input + HEADER + (uint32_t)index * SLOT, SLOT / sizeof(uint32_t));
            message->type = 0;
        }
    }
    ((SfSystemMessageQueueView *)input)->count = 0;
    ((SfSystemMessageQueueView *)output)->count = (int32_t)copied;
}

/* Claude MAIN matcher round 6. */

/* SysLoadData: loads a data file: when a load hog is open and no size is given it first tries SysLoadFromLoadHog; otherwise up to six tries copy the name, open it as given, from the common-path format or the current level directory, allocate a buffer of the file size when none is supplied (a negative size is a minimum), read the file and close it. Returns the size read, or 0 after six failures. Ported from the SF1 decomp (SysLoadData, counterpart_matches.c) with SF2's load-hog shortcut and file API */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char D_80109058[16];
    extern const char D_80109068[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern SfAddress gLoadHogFile;
    extern int32_t SysLoadFromLoadHog(const char *name, void **buf, int32_t flag);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
    char path[56];
    SfAddress file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
    if (gLoadHogFile != 0 && size == 0) {
        int32_t loaded = SysLoadFromLoadHog(name, buf, 1);

        if (loaded != 0) {
            return loaded;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (EGSFileOpen(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, D_80109058, name);
        if (EGSFileOpen(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, D_80109068, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (EGSFileOpen(path, &file) != 0) {
                SysIsPaused();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = (void *)EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        *buf = (void *)EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileSlot *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}

/* SysStreamTextureCacheOverlay: SYPHON.MAP name. Streams \BIN\<name>;1 into the texture-cache overlay area
 * (_SN_OVL_tcache_org, _SN_OVL_tcache_size bytes: the MAP's overlay linker symbols) unless that overlay is already
 * loaded (tcOverlay), in which case the callback runs at once. The cached name is cleared until the stream completes
 * (first character zeroed, the rest copied). Ported from the SF3 match. */
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback)
{
    extern char tcOverlay_l[] __asm__("tcOverlay");
    extern char _SN_OVL_tcache_org[];
    extern char _SN_OVL_tcache_size[];
    char path[56];

    DrawSync(0);
    sprintf(path, "\\BIN\\%s;1", name);
    if (!strcmp(name, tcOverlay_l)) {
        ((void (*)(int))callback)(0);
        return;
    }
    StreamOverlay(path, (SfAddress)_SN_OVL_tcache_org, (uint32_t)_SN_OVL_tcache_size, (uint8_t)name[0] | 0xFF000000,
                  callback);
    strcpy(tcOverlay_l + 1, name + 1);
    tcOverlay_l[0] = 0;
}

void SysLoadTextureCacheOverlay(char *name, uint32_t flags)
{
    if (!name) {
        sf2_texture_overlay_name[0] = 0;
    } else if (strcmp(name, sf2_texture_overlay_name)) {
        SysLoadOverlay(name, sf2_texture_cache_base, (uint8_t)flags);
        strcpy(sf2_texture_overlay_name, name);
    }
}

int SysLoadFromLoadHog(char *path, SfAddress *dest, unsigned char alloc)
{
    extern SfHog *gLoadHogFile;
    SfHog *hog = gLoadHogFile;
    char *p;
    char *name = path;
    int id;
    uint32_t size;
    SfAddress block;
    p = strrchr(name, '\\');
    if (p)
        name = p + 1;
    p = strrchr(name, ';');
    if (p)
        *p = 0;
    id = EGSHogGetIdByName(hog, name);
    if (id >= 0) {
        EGSHogGetBlockSize(hog, id, &size);
        EGSHogGetBlock(hog, id, &block);
        if (alloc)
            *dest = EGSMemMalloc(size);
        EGSMiscMemcpy(alloc ? (void *)*dest : (void *)dest, (void *)block, (int)size >> 2);
        return size;
    }
    return 0;
}

/* sf_func_8002B4C4: overlay/file loader. Tries the load hog first, then retries the CD file up to
 * six times, reading into the destination or the texture-cache staging area by load kind. */
int32_t sf_func_8002B4C4(char *path, SfAddress *dest, uint8_t kind) {
    extern SfHog *gLoadHogFile;
    extern int SysLoadFromLoadHog(char *, SfAddress *, unsigned char);
    extern uint8_t _SN_OVL_title_org[];
    extern char D_80109094[];
    extern uint8_t tcOv[] __asm__("tcOverlay");
    char name[56];
    SfAddress file;
    int32_t size;
    uint32_t nread;
    int32_t tries;
    int32_t got;
    int32_t limit;
    int32_t t;

    DrawSync(0);
    tries = 0;
    if (gLoadHogFile != 0) {
        got = SysLoadFromLoadHog(path, dest, 0);
        if (got != 0) {
            if (kind == 4) {
                EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
            }
            return got;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    sprintf(name, D_80109094, path);
    if (EGSFileOpen(name, &file) != 0) {
        goto retry;
    }
    EGSFileGetBufferSize((const uint8_t *)file, (uint32_t *)&size);
    if (EGSFileRead((SfFileSlot *)file, (kind == 0 || kind == 4) ? (void *)dest : (void *)sf2_texture_cache_base, size, &nread) != 0) {
        EGSFileClose(&file);
        goto retry;
    }
    if (kind == 4) {
        EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
    } else if (kind == 1) {
        size = (size + 3) & ~3;
        t = size;
        limit = sf2_change_overlay_destination - _SN_OVL_title_org;
        if (limit < t) {
            t = limit;
        }
        size = t;
        EGSMiscMemcpy(dest, sf2_texture_cache_base, (uint32_t)t >> 2);
        EGSMemRegisterVariableOverlayEnd((SfAddress)(_SN_OVL_title_org + size));
        tcOv[0] = 0;
    }
    EGSFileClose(&file);
    return size;
}

void iSysFinallyPause(void)
{
    InterfaceForceOff(0, 0);
    if (sf2_pause_camera.flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        sf2_pause_camera.flags |= 0x100;
    }
    if (gMultiPlayerFlag) {
        SfCameraFlagsView *camera = (SfCameraFlagsView *)(uintptr_t)*
            (SfAddress *)(uintptr_t)sf2_pause_title_display;
        camera->flags &= 0xfffe;
    } else {
        uint16_t flags = sf2_pause_second_camera.flags;
        if (flags & 1)
            sf2_pause_second_camera.flags = (flags | 0x400) & 0xfffe;
    }
    if (!gMultiPlayerFlag)
        sf2_pause_object_mode(sf2_joystick_actor_0, 0);
    SysStatePop();
}

void StallOverlayCallback(void)
{
    gStallLoaded = 1;
}

void StallFadeCallback(void)
{
    extern uint16_t MenuGlobal_80120906;
    volatile uint16_t *flags = &MenuGlobal_80120906;

    *(volatile uint8_t *)&gStallFaded = 1;
    if (*flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        *flags |= 0x100;
    }
}

void SysStall(const char *name, uint32_t unused, SfAddress callback)
{
    char buffer[24];

    if (sf2_system_state != 9) {
        SysStatePush(9);
        gStallLoaded = 0;
        InterfaceSetMode(0, 11);
        if (sf2_system_state - 11u < 2u) {
            gStallFaded = 1;
        } else {
            InterfaceSetDoneCallback(0, (SfAddress)(uintptr_t)StallFadeCallback);
            gStallFaded = 0;
        }
        gStallCallback = callback;
        gStallTicks = 0;
        SysPauseXA(1);
        if (name) {
            sprintf(buffer, &sf2_stall_name_format, name);
            strcpy(gStallName, buffer);
            SysStreamTextureCacheOverlay(buffer,
                                        (SfAddress)(uintptr_t)StallOverlayCallback);
        } else {
            gStallLoaded = 1;
        }
    }
}

void SysStallCheck(void)
{
    gStallTicks = (int16_t)((uint16_t)gStallTicks + 1u);
    if (!gStallFaded && gStallTicks > 30) {
        gStallFaded = 1;
    } else if (gStallTicks > 75) {
        SysLoadOverlay(gStallName, sf2_texture_cache_base, 0);
        gStallLoaded = 1;
    }
    if (gStallLoaded && gStallFaded) {
        ((void (*)(void))(uintptr_t)gStallCallback)();
    }
}
