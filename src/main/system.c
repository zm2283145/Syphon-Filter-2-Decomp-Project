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
/* SysExecute (US 8002A7E0, prototype MAP): run one gameplay frame.
 * Dispatch a snapshot so callbacks can post messages for the next frame.
 * A callback can clear the snapshot to cancel the rest of this batch. */
void SysExecute(void)
{
    enum { SYSTEM = 0xffff, GAME_SYSTEM = 0xfffe, CAPACITY = 100 };
    typedef struct { char text[7]; } ErrorText;
    typedef struct {
        uint8_t *object;
        uint8_t unknown_04[0x55c - 4];
    } Player;
    typedef struct {
        uint8_t unknown_00[42];
        uint8_t dispatchClass;
        uint8_t unknown_2b[33];
    } ObjectInfo;
    extern uint8_t levelReady __asm__("D_80122378");
    extern int32_t executionTick __asm__("D_80122354");
    extern uint8_t multiplayer __asm__("D_80122374");
    extern uint8_t inEndOfLevel __asm__("D_801222FC");
    extern int32_t systemState __asm__("D_80121B88");
    extern int32_t errorTicks __asm__("D_80121BC4");
    extern ErrorText savedError __asm__("D_80121BC8");
    extern ErrorText cdErrorText[] __asm__("D_80117DA8");
    extern Player players[2] __asm__("D_8012D79C");
    extern uint8_t *firstCamera[] __asm__("D_8012D894");
    extern uint8_t *secondCamera[] __asm__("D_8012DE28");
    extern uint8_t pending[] __asm__("D_80129520");
    extern struct {
        int32_t messageCount;
        SfSystemMessageSlotView slots[CAPACITY];
    } batch __asm__("D_8012A020");
    /* This symbol starts at sysTable[0].dispatch, four bytes into the table. */
    extern struct {
        SfSystemMessageDispatch dispatch;
        uint8_t remaining[8];
    } systemDispatch[] __asm__("D_8010F340");
    extern SfSystemDispatchView *levelDispatch __asm__("D_8012E2C8");
    extern SfSystemMessageObjectDispatch objectDispatch[] __asm__("D_8010F0F0");
    extern ObjectInfo *objectInfo __asm__("D_80121BFC");
    extern SfAddress *objects __asm__("D_80121C00");
    extern void EGSDeviceControllerUpdateVibration(void);
    extern void iSysDisplayWindows(void);
    extern void SysExeTickCheckTimerQueue(void);
    extern void GameSysProcessMoveRequests(void);
    extern void GameSysClearMoveRequests(void);
    extern void CameraUpdate(void);
    extern void CameraPrepareForDisplay(void);
    extern void CameraRestoreAfterDisplay(void);
    extern void GameCameraUpdateLeadAndWatchOffsets(uint8_t *);
    extern void sf_func_8003E1E0(uint8_t *);
    extern void CASProcess(void);
    extern void SniperUpdate(uint8_t *);
    extern void JoystickProcess(uint8_t *);
    extern void InterfaceUpdate(void);
    extern void MovementUpdateBeforeDisplay(void);
    extern void MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera(void);
    extern void MovementUpdateAfterDisplay_RightAfterJoystickAndCamera(void);
    extern void NPCLosCheck(void);
    extern void ShadowProcess(void);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void GameCameraUpdateShakeBeforeDisplay(uint8_t *);

    int32_t i;
    int32_t messageCount;
    int32_t elapsed;
    SfSystemMessageSlotView *message;
    uint32_t recipient;
    uint8_t dispatchClass;
    SfSystemMessageObjectDispatch dispatch;
    SfAddress object;

    if (levelReady == 1) {
        levelReady = 2;
        SysPostMessage(1, 2, SYSTEM, SYSTEM, 0x1C0000, 0, 0, 0);
    }
    executionTick++;
    SF_SCRATCHPAD_CALL(CameraRestoreAfterDisplay());
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(1);
    MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera();
    EGSDeviceControllerUpdateVibration();
    SF_SCRATCHPAD_ENTER();
    JoystickProcess(players[0].object);
    if (multiplayer != 0)
        JoystickProcess(players[1].object);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_ENTER();
    GameCameraUpdateLeadAndWatchOffsets(firstCamera[0]);
    if (multiplayer != 0)
        GameCameraUpdateLeadAndWatchOffsets(secondCamera[0]);
    SF_SCRATCHPAD_LEAVE();
    CameraUpdate();
    MovementUpdateAfterDisplay_RightAfterJoystickAndCamera();
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    CASProcess();

    if (systemState == 0 || systemState == 5) {
        elapsed = errorTicks;
        if (elapsed != 0) {
            errorTicks = elapsed + 1;
            if (elapsed > 60)
                errorTicks = 0;
            else
                cdErrorText[0] = savedError;
        }
        SysExeTickCheckTimerQueue();
        SysCopyMsgQueue(pending, (uint8_t *)&batch);
        messageCount = batch.messageCount;
        for (i = 0; i < messageCount; i++) {
            message = &batch.slots[i];
            recipient = message->second;
            if (batch.messageCount == 0)
                break;
            if (recipient == SYSTEM) {
                systemDispatch[message->type].dispatch(message);
            } else if (recipient == GAME_SYSTEM) {
                levelDispatch[message->type].dispatch(message);
            } else {
                dispatchClass = objectInfo[recipient].dispatchClass;
                object = objects[recipient];
                dispatch = objectDispatch[dispatchClass];
                if (dispatch != 0)
                    dispatch(message, 0, object, dispatchClass);
            }
        }
    }

    iSysDisplayWindows();
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    SF_SCRATCHPAD_CALL(GameSysProcessMoveRequests());
    MovementUpdateBeforeDisplay();
    GameSysClearMoveRequests();
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    if (inEndOfLevel == 0)
        NPCLosCheck();
    SniperUpdate(players[0].object);
    if (multiplayer != 0)
        SniperUpdate(players[1].object);
    sf_func_8003E1E0(players[0].object);
    if (multiplayer != 0)
        sf_func_8003E1E0(players[1].object);
    if (systemState == 0) {
        ScriptEvent(0, 0);
    }
    SF_SCRATCHPAD_CALL(InterfaceUpdate());
    SF_SCRATCHPAD_ENTER();
    GameCameraUpdateShakeBeforeDisplay(firstCamera[0]);
    if (multiplayer != 0)
        GameCameraUpdateShakeBeforeDisplay(secondCamera[0]);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_CALL(CameraPrepareForDisplay());
    SF_SCRATCHPAD_CALL(ShadowProcess());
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

/* Ported from SF1's SysLoadData (counterpart_matches.c) with SF2's archive
 * lookup and file API. Positive sizes use the caller's buffer. Zero loads
 * the whole file; a negative size sets a minimum allocation and read length.
 * Success returns the requested length, not the CD driver's byte count. */
int32_t SysLoadData(char *name, void **buffer, int32_t size)
{
    enum { CD_ATTEMPTS = 6 };
    extern const char commonPath[16] __asm__("D_80109058");
    extern const char levelPath[12] __asm__("D_80109068");
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern SfHog *gLoadHogFile;
    extern int SysLoadFromLoadHog(char *, SfAddress *, unsigned char);
    char path[56];
    SfAddress file;
    uint32_t readSize;
    uint32_t bytesRead;
    int32_t readError;
    int32_t attempts = 0;

    if (gLoadHogFile != 0 && size == 0) {
        int32_t loaded = SysLoadFromLoadHog(name, (SfAddress *)buffer, 1);

        if (loaded != 0) {
            return loaded;
        }
    }
retry:
    if (attempts++ >= CD_ATTEMPTS) {
        return 0;
    }
    strcpy(path, name);
    if (EGSFileOpen(path, &file) != 0) {
        sprintf(path, commonPath, name);
        if (EGSFileOpen(path, &file) != 0) {
            sprintf(path, levelPath, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (EGSFileOpen(path, &file) != 0) {
                SysIsPaused();
                goto retry;
            }
        }
    }
    if (size < 0) {
        uint32_t minimum;
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &readSize);
        minimum = size < 0 ? -size : size;
        if (readSize < minimum)
            readSize = minimum;
        *buffer = (void *)EGSMemMalloc(readSize);
    } else if (size != 0) {
        readSize = size;
    } else {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &readSize);
        *buffer = (void *)EGSMemMalloc(readSize);
    }
    if (*buffer == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    readError = EGSFileRead((SfFileSlot *)(uintptr_t)file, *buffer, readSize, &bytesRead);
    EGSFileClose(&file);
    if (readError != 0) {
        *buffer = 0;
        goto retry;
    }
    return readSize;
}

/* Prototype MAP name, ported from SF3. On a cache hit the callback runs
 * immediately. Otherwise DataStreamCallback restores the first character
 * from the stream context so a pending load cannot look like a cache hit. */
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback)
{
    const uint32_t textureTag = 0xff000000u;
    extern char cachedName[] __asm__("tcOverlay");
    extern char _SN_OVL_tcache_org[];
    extern char _SN_OVL_tcache_size[];
    char path[56];

    DrawSync(0);
    sprintf(path, "\\BIN\\%s;1", name);
    if (!strcmp(name, cachedName)) {
        ((void (*)(int))callback)(0);
        return;
    }
    StreamOverlay(path, (SfAddress)_SN_OVL_tcache_org, (uint32_t)_SN_OVL_tcache_size,
                  (uint8_t)name[0] | textureTag, callback);
    strcpy(cachedName + 1, name + 1);
    cachedName[0] = '\0';
}

/* Unlike the streaming path, retail records the requested name even
 * when SysLoadOverlay returns zero. A null name invalidates the cache. */
void SysLoadTextureCacheOverlay(char *name, uint32_t flags)
{
    if (!name) {
        sf2_texture_overlay_name[0] = 0;
    } else if (strcmp(name, sf2_texture_overlay_name)) {
        SysLoadOverlay(name, sf2_texture_cache_base, (uint8_t)flags);
        strcpy(sf2_texture_overlay_name, name);
    }
}

/* Search by basename. Stripping the CD version suffix changes the caller's
 * path even on a miss. Without allocation, destination is the buffer itself. */
int SysLoadFromLoadHog(char *path, SfAddress *destination, unsigned char allocate)
{
    extern SfHog *gLoadHogFile;
    SfHog *hog = gLoadHogFile;
    char *separator;
    char *basename = path;
    int blockId;
    uint32_t size;
    SfAddress block;

    separator = strrchr(basename, '\\');
    if (separator)
        basename = separator + 1;
    separator = strrchr(basename, ';');
    if (separator)
        *separator = '\0';
    blockId = EGSHogGetIdByName(hog, basename);
    if (blockId >= 0) {
        EGSHogGetBlockSize(hog, blockId, &size);
        EGSHogGetBlock(hog, blockId, &block);
        if (allocate)
            *destination = EGSMemMalloc(size);
        EGSMiscMemcpy(allocate ? (void *)*destination : (void *)destination,
                      (void *)block, (int)size >> 2);
        return size;
    }
    return 0;
}

/* SysLoadOverlay (US 8002B4C4, prototype MAP). A load-hog hit bypasses
 * CD staging. A staged TITLE copy must stop at the next overlay boundary.
 * Return the loaded size, or zero after six failed CD attempts. */
uint32_t SysLoadOverlay(char *path, uint8_t *destination, uint32_t flags)
{
    enum { DIRECT = 0, STAGE_TITLE = 1, VARIABLE_END = 4, CD_ATTEMPTS = 6 };
    extern SfHog *gLoadHogFile;
    extern int SysLoadFromLoadHog(char *, SfAddress *, unsigned char);
    extern uint8_t _SN_OVL_title_org[];
    extern char D_80109094[];
    extern uint8_t textureOverlay[] __asm__("tcOverlay");
    char discPath[56];
    SfAddress file;
    int32_t size;
    uint32_t bytesRead;
    int32_t attempts;
    int32_t hogSize;
    int32_t capacity;
    int32_t copySize;
    uint8_t kind = (uint8_t)flags;

    DrawSync(0);
    attempts = 0;
    if (gLoadHogFile != 0) {
        hogSize = SysLoadFromLoadHog(path, (SfAddress *)destination, 0);
        if (hogSize != 0) {
            if (kind == VARIABLE_END) {
                EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
            }
            return hogSize;
        }
    }
retry:
    if (attempts++ >= CD_ATTEMPTS) {
        return 0;
    }
    sprintf(discPath, D_80109094, path);
    if (EGSFileOpen(discPath, &file) != 0) {
        goto retry;
    }
    EGSFileGetBufferSize((const uint8_t *)file, (uint32_t *)&size);
    if (EGSFileRead((SfFileSlot *)file,
                    (kind == DIRECT || kind == VARIABLE_END) ? destination : sf2_texture_cache_base,
                    size, &bytesRead) != 0) {
        EGSFileClose(&file);
        goto retry;
    }
    if (kind == VARIABLE_END) {
        EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
    } else if (kind == STAGE_TITLE) {
        size = (size + 3) & ~3;
        copySize = size;
        capacity = sf2_change_overlay_destination - _SN_OVL_title_org;
        if (capacity < copySize) {
            copySize = capacity;
        }
        size = copySize;
        EGSMiscMemcpy(destination, sf2_texture_cache_base, (uint32_t)copySize >> 2);
        EGSMemRegisterVariableOverlayEnd((SfAddress)(_SN_OVL_title_org + size));
        textureOverlay[0] = 0;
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
