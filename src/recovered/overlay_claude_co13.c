#include "sf/recovered.h"

/* Claude overlay matcher round co13: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iCardCheckError: Memory-card result check: on success (unless more blocks are pending) clears the failure callback and runs the success callback once; on an error records the card state (and forgets the settings file for errors 1, 2 and 4), runs the failure callback if one is set, otherwise flushes and requeues on error 3 or shows the error's query (with retry, format or restart handlers). */
int32_t iCardCheckError(int32_t err)
{
    extern uint8_t *mData;
    extern uint8_t mSettingsExist;
    extern uint8_t D_80157370;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern char **mQueryData;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    extern void iTitleRestart(void);
    extern void iCardWriteFile(void);
    extern void iCardFormat(void);
    extern void D_8014EFEC(void);
    void (*cb)(void);

    if (err == 0) {
        if (*(int16_t *)(mData + 0x9A50) >= *(int16_t *)(mData + 0x9A52)) {
        mCardFailedCallback = 0;
        if (mCardSuccessCallback) {
            cb = mCardSuccessCallback;
            mCardSuccessCallback = 0;
            cb();
        }
        }
        return 1;
    }
    switch (err) {
    case 3:
        *(int32_t *)(mData + 0x9A7C) = 6;
        break;
    case 1:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 1;
        break;
    case 2:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    case 7:
        *(int32_t *)(mData + 0x9A7C) = 5;
        break;
    case 4:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 4;
        break;
    case 5:
    case 6:
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    if (mCardFailedCallback) {
        cb = mCardFailedCallback;
        mCardFailedCallback = 0;
        cb();
        return 0;
    }
    switch (err) {
    case 3:
        iOperationFlush();
        iOperationPush(1);
        break;
    case 6:
        iQuery(mQueryData[err], 2, 0, iCardWriteFile);
        break;
    case 1:
    case 2:
    case 7:
        iTitleRestart();
        iQuery(mQueryData[err], 1, 0, 0);
        break;
    case 5:
        iQuery(mQueryData[err], 2, 0, D_8014EFEC);
        break;
    case 4:
        iQuery(mQueryData[err], 2, 0, iCardFormat);
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    return 0;
}

/* iModifyMpPlayer: Multiplayer player setup change: steps the selected field of a player left or right - the character model (wrapping 0..27 and skipping models not loaded, then copying the model name), the handicap (in steps of 5 within 1..200) or the two on/off flags - then rebuilds the player and redraws the changed item. */
void iModifyMpPlayer(int32_t player, int32_t dir)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    struct MpPlayer { char name[8]; uint32_t model : 8; uint32_t b8 : 1; uint32_t b9 : 1; uint32_t b10 : 1; uint32_t b11 : 5; uint32_t handicap : 8; uint32_t b24 : 8; uint8_t pad0c[0x38]; };
    extern struct MpPlayer gMpGameInfo[];
    extern int32_t D_80156BE4[];
    extern uint32_t D_801565E0[];
    extern char *D_8015655C[];
    extern void iInitializeMpPlayer(int32_t player);
    extern void iChangeMpPlayer(int32_t player, int32_t item);
    struct MpPlayer *p;
    int32_t step, v;

    p = &gMpGameInfo[player];
    step = -1;
    if (dir == 1)
        step = 1;
    switch (D_80156BE4[player]) {
    case 0:
        do {
            if ((int32_t)(p->model + step) < 0) {
                p->model = step + 28;
            } else {
                p->model += step;
                if (p->model >= 28)
                    p->model = 0;
            }
        } while (!BitArrayTest(D_801565E0, p->model));
        strcpy(p->name, D_8015655C[p->model]);
        break;
    case 1:
        step *= 5;
        v = p->handicap + step;
        if (v >= 1 && v <= 200)
            p->handicap += step;
        break;
    case 2:
        if (dir == 1)
            p->b9 = 1;
        else
            p->b9 = 0;
        break;
    case 3:
        if (dir == 1)
            p->b10 = 1;
        else
            p->b10 = 0;
        break;
    }
    iInitializeMpPlayer(player);
    iChangeMpPlayer(player, D_80156BE4[player]);
}

/* title_06D34: Multiplayer title preview update: services stream requests, then (outside the multiplayer sub-mode) shows the selected arena preview if it is loaded - dimmed in title mode 8 unless the arena is unlocked - and shows both selected player previews when their models are loaded (title_06BB0). */
void title_06D34(void)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    extern uint8_t *mData;
    extern int32_t mTitleMpMode;
    extern int32_t mTitleMode;
    extern uint32_t mMpArenasUnlocked[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint8_t D_8012A504;
    extern void CheckStreamRequests(int32_t a);
    extern void func_80152500(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    uint32_t ok;
    int32_t arena;
    int32_t player;

    CheckStreamRequests(0);
    if (mTitleMpMode == 0) {
        /* Register hint (emits no instruction): keeps the mode in v1 and the constant 8 in v0 as in retail. */
        register int32_t mode __asm__("$3") = mTitleMode;
        arena = sf_elevator_door_info_npc;
        if (mode == 8)
            ok = BitArrayTest(mMpArenasUnlocked, arena);
        else
            ok = 1;
        if (BitArrayTest(mMpArenasLoaded, arena))
            func_80152500(mData + 0x1E4C4, 20, arena, ok);
    }
    player = gGameOptionFlagsB;
    if (BitArrayTest(mMpPlayersLoaded, player))
        func_80152500(mData + 0x1E834, 28, player, 1);
    player = D_8012A504;
    if (BitArrayTest(mMpPlayersLoaded, player))
        func_80152500(mData + 0x1ED04, 28, player, 1);
}

/* ScriptInit: Script system init: resets the script/XA/subtitle state, builds the opcode dictionaries once, loads the level's script file and relocates every script's six section pointers (registering each in ssScriptArray), then resets the scripts or, for a level reload, finds the level script by name. */
void ScriptInit(int32_t level)
{
    struct Script { uint8_t pad00[8]; uint8_t *p8; uint8_t *pc; uint8_t *p10; uint8_t *p14; uint8_t *p18; uint8_t *p1c; };
    extern int16_t ssThisXA;
    extern int32_t ssScriptList;
    extern int32_t ssCurrentScript;
    extern int32_t gModelLoadedGobj;
    extern int32_t ssThisXATime;
    extern int32_t ssExecuteTime;
    extern int32_t ssSubtitleString;
    extern int32_t ssSubtitlePacket;
    extern int16_t D_8011F330[];
    extern uint8_t D_80168940;
    extern int16_t gSysInfo;
    extern char *D_8010C874[];
    extern char D_80158C50[];
    extern char D_80158C5C[];
    extern int32_t *D_8011F9D4;
    extern int16_t ssScriptCount;
    extern struct Script *ssScriptArray[];
    extern struct Script *ssLevelScript;
    extern void BuildOpcodeDictionaries(void);
    extern int32_t SysLoadData(char *name, int32_t **out, int32_t a);
    extern void ScriptReset(void);
    extern struct Script *FindScriptByName(char *name);
    char buf[40];
    int32_t i;
    int32_t *p;

    ssThisXA = -1;
    ssScriptList = 0;
    ssCurrentScript = 0;
    gModelLoadedGobj = 0;
    ssThisXATime = 0;
    ssExecuteTime = 0;
    ssSubtitleString = -1;
    ssSubtitlePacket = 0;
    { int32_t k; for (k = 0; k < 2; k++) D_8011F330[k] = -1; }
    if (D_80168940 == 0) {
        BuildOpcodeDictionaries();
        D_80168940 = 1;
    }
    sprintf(buf, D_80158C50, D_8010C874[gSysInfo], D_8010C874[gSysInfo]);
    if (SysLoadData(buf, &D_8011F9D4, 0) != 0) {
        ssScriptCount = D_8011F9D4[0];
        p = D_8011F9D4 + 1;
        for (i = 0; i < ssScriptCount; i++, p++) {
            struct Script *s = (struct Script *)((uint8_t *)D_8011F9D4 + *p);
            s->p8 = (uint8_t *)s + (int32_t)s->p8;
            s->pc = (uint8_t *)s + (int32_t)s->pc;
            s->p10 = (uint8_t *)s + (int32_t)s->p10;
            s->p14 = (uint8_t *)s + (int32_t)s->p14;
            s->p18 = (uint8_t *)s + (int32_t)s->p18;
            s->p1c = (uint8_t *)s + (int32_t)s->p1c;
            ssScriptArray[i] = s;
        }
        if (level == 0)
            ScriptReset();
        else
            ssLevelScript = FindScriptByName(D_80158C5C);
    }
}

/* LevelLoadWorldBin: Loads the level world binary (from the already loaded level image or from disc by name), publishes its header counts and section pointers (model info, objects, activation lists, generators, hotbox flags, sector info) and relocates every section's internal offsets, initialising each terrain generator. */
void LevelLoadWorldBin(uint8_t inMemory)
{
    struct WorldHdr { int32_t f0; int32_t numSectors; int32_t objCount; int32_t modelCount; int32_t genCount; int32_t allocLen; int32_t f18; int32_t modelOff; int32_t goiOff; int32_t actOff; int32_t genOff; int32_t sectorOff; int32_t f30; };
    struct Loaded { uint8_t pad00[0xc]; int32_t fc; uint8_t pad10[0x20]; int32_t f30; };
    struct GMI { int32_t f0; int32_t f4; int32_t f8; int32_t fc; int32_t f10; };
    struct GOI { uint8_t pad00[0x2c]; int32_t f2c; uint8_t pad30[0x1c]; };
    struct Gen { int32_t f0; uint8_t f4; uint8_t pad05[3]; int32_t *f8; int32_t fc; };
    struct Act { int32_t count; int32_t *list; };
    struct SectorInfo { int32_t f0; int32_t f4; };
    extern struct Loaded *D_8011F598;
    extern struct WorldHdr *D_8011F5A4;
    extern int16_t gSysInfo;
    extern char *D_8010C874[];
    extern char D_80158AC0[];
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern int32_t gNumSectors;
    extern int32_t gLevelGameObjCount;
    extern int32_t D_8011F560;
    extern int32_t gNPCGeneratorCount;
    extern int32_t initAllocLength_8011F24C;
    extern int32_t D_8011F568;
    extern struct Act *objActivationList;
    extern struct Gen *generatorInfo;
    extern int32_t *gbfHotboxOn;
    extern struct SectorInfo *D_8011F58C;
    extern int32_t SysLoadData(char *name, struct WorldHdr **out, int32_t a);
    extern void NPCInitTerrainGenerator(int32_t index);
    char buf[32];
    int32_t base;
    int32_t i, j;
    struct WorldHdr *hdr;
    struct Gen *g;

    if (inMemory) {
        D_8011F5A4 = (struct WorldHdr *)(D_8011F598->f30 + D_8011F598->fc);
        base = (int32_t)D_8011F5A4;
    } else {
        sprintf(buf, D_80158AC0, D_8010C874[gSysInfo], D_8010C874[gSysInfo]);
        SysLoadData(buf, &D_8011F5A4, 0);
        base = (int32_t)D_8011F5A4;
    }
    hdr = D_8011F5A4;
    gNumSectors = hdr->numSectors;
    gLevelGameObjCount = hdr->objCount;
    D_8011F560 = hdr->modelCount;
    gNPCGeneratorCount = hdr->genCount;
    initAllocLength_8011F24C = hdr->allocLen;
    D_8011F568 = hdr->f18;
    gGMI = (struct GMI *)(base + hdr->modelOff);
    gGOI = (struct GOI *)(base + hdr->goiOff);
    objActivationList = (struct Act *)(base + hdr->actOff);
    if (gNPCGeneratorCount > 0)
        generatorInfo = (struct Gen *)(base + hdr->genOff);
    else
        generatorInfo = 0;
    gbfHotboxOn = &D_8011F5A4->f30;
    D_8011F58C = (struct SectorInfo *)(base + D_8011F5A4->sectorOff);
    for (i = 0; i < D_8011F560; i++) {
        gGMI[i].f4 = base + gGMI[i].f4;
        gGMI[i].fc = base + gGMI[i].fc;
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (gGOI[i].f2c != 0)
            gGOI[i].f2c = base + gGOI[i].f2c;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        g = &generatorInfo[i];
        NPCInitTerrainGenerator(i);
        g->f8 = (int32_t *)(base + (int32_t)g->f8);
        g->fc = base + g->fc;
        { int32_t k; for (k = 0; k < g->f4; k++) g->f8[k] = base + g->f8[k]; }
    }
    for (i = 0; i < gNumSectors; i++) {
        objActivationList[i].list = (int32_t *)(base + (int32_t)objActivationList[i].list);
        D_8011F58C[i].f4 = base + D_8011F58C[i].f4;
        for (j = 0; j < objActivationList[i].count; j++)
            objActivationList[i].list[j] = (int32_t)&gGOI[objActivationList[i].list[j]];
    }
}

/* iMenuPopMenu: Pops the menu stack: if not empty, restores the previous menu and its current item and, outside menu mode, calls the menu's change handler with that item. */
void iMenuPopMenu(void)
{
    struct MenuStack { uint8_t menu; uint8_t item; };
    extern uint8_t D_8014AEF8;
    extern struct MenuStack D_8014B388[];
    extern int32_t mCurItem;
    extern int32_t mMenuMode;
    extern void (*D_8014AF14)(int32_t item);
    extern void func_801425A8(void);
    extern void iMenuSetMenu(int32_t menu);

    func_801425A8();
    if (D_8014AEF8 != 0) {
        D_8014AEF8--;
        iMenuSetMenu(D_8014B388[D_8014AEF8].menu);
        mCurItem = D_8014B388[D_8014AEF8].item;
        if (mMenuMode == 0)
            D_8014AF14(mCurItem);
    }
}

/* iMenuVolumeSfx: Sound-effect volume preview: pauses the sound system, and at most once per weapon fire-rate interval plays effect 0x17 at the player's position; stops any playing XA stream. */
void iMenuVolumeSfx(void)
{
    struct Pos { int32_t vx, vy, vz, pad; };
    extern uint8_t *MenuGlobal_80114920;

    extern uint8_t *gPlayerInfo;
    extern uint32_t gTick __asm__("gSystemTick");
    extern void SysPauseSound(int32_t pause);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern int32_t WeaponGetPlayerFireRate(int32_t player);
    extern void SysStopXA(void);
    uint32_t *next;
    struct Pos pos;

    next = (uint32_t *)(MenuGlobal_80114920 + 0x1D534);
    SysPauseSound(0);
    if (*next <= gTick) {
        pos = **(struct Pos **)(gPlayerInfo + 0xC);
        SysPlaySong(1, 0x17, 0, (int32_t *)&pos);
        *next = gTick + WeaponGetPlayerFireRate(1);
    }
    if ((uint8_t)SysSoundIsXAPlaying())
        SysStopXA();
}

/* iMenuSetOption: Sound options item handler: deselects the current volume slider (restoring the music excite level) or redraws the stereo on/off item, runs the generic item change, shows the matching instruction line, then selects the new slider and plays its preview (sfx, music or XA) or redraws the stereo item. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80114920;
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void MenuFunction_00458(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void iMenuVolumeSfx(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuFunction_03AB4(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80114920 + 0x5f9c;
    }
    struct MenuItem *item = &mOptionMenuEntries[mCurItem];

    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 0);
        if (snd_GetGlobalExcite() < 10)
            SysSetMusicExciteLevel(10);
        MenuFunction_00458();
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 0);
        break;
    }
    iChangeGeneric(button);
    if (button == 127)
        return;
    if (mCurItem < 4 || mCurItem >= 8)
        iDrawInstructions(0, 4);
    else
        iDrawInstructions(4, 10);
    item = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 1);
        switch (mCurItem) {
        case 4:
            iMenuVolumeSfx();
            break;
        case 5:
            MenuFunction_03A6C();
            break;
        case 6:
            MenuFunction_03AB4();
            break;
        }
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

/* title_048A0: Startup movie advance: once the interrupt time has passed and the movie has ended (or the item is past the third entry), stops the movie, resumes terrain streaming, steps to the next startup movie that exists (0xFF = missing) and plays it with a new 40-tick interrupt time, or pushes title mode 0 after the last one. */
void title_048A0(void)
{
    extern uint32_t mMovieInterruptTime;
    extern uint32_t D_80156BE4[];
    extern uint8_t movieOpenFlag;
    extern uint8_t *mStartupMovies[];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(uint8_t *movie);
    extern void iTitlePushMode(int32_t mode);

    if (gSystemTick[0] >= mMovieInterruptTime) {
        if ((int32_t)D_80156BE4[0] >= 3 || !movieOpenFlag) {
            SysStopMovie();
            UnpauseTerrainStream();
            while (*mStartupMovies[++D_80156BE4[0]] == 0xFF && D_80156BE4[0] < 4)
                ;
            if (D_80156BE4[0] < 4) {
                SysPlayMovie(mStartupMovies[D_80156BE4[0]]);
                mMovieInterruptTime = gSystemTick[0] + 40;
            } else {
                iTitlePushMode(0);
            }
        }
    }
}

/* SysInitSound: Sound system init: picks the reverb type by level (2 for levels 4, 11, 15, 18, 19 and 23-42, else 3), opens the sound hog, loads the four sound banks to sound RAM, registers the MIDI data (hog block and the bank's own), resolves the bank cross references, resets the sound state words, the eight voice slots and the five music-excite records (with the fixed excite table), and restores the master volumes, stereo mode and excite level. */
void SysInitSound(const char *name, uint32_t parameter)
{
    struct SndT1 { int32_t f0; int32_t f4; int32_t f8; uint8_t pad0c[0xc]; int32_t f18; };
    struct SndT2 { int8_t b0; int8_t b1; int8_t b2; uint8_t pad3; int32_t f4; int32_t f8; };
    extern int16_t gSysInfo;
    extern int32_t *D_8011F904[];
    extern int32_t mSndHogFile;
    extern SfAddress mSndMMD;
    extern int32_t *mMMD;
    extern char D_80158D94[];
    extern char D_80158D9C[];
    extern char D_80158DA0[];
    extern char D_80158DA4[];
    extern char D_80158DA8[];
    extern uint8_t mSoundSystemInitFlag;
    extern uint8_t mExciteShootFlag;
    extern int32_t mExciteConstant;
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t mPeriodicTick;
    extern int32_t mPeriodicDelay;
    extern uint8_t sf_camera_fade_flag_8011f650;
    extern uint8_t gLevelFlag_8011F6D8;
    extern struct SndT1 D_80134D4C[];
    extern struct SndT2 D_80134E2C[];
    extern int8_t mMstrVol;
    extern int8_t D_8011F1A5;
    extern int8_t D_8011F1A6;
    extern uint8_t mStereoModeFlag;
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t a, int32_t b);
    extern int32_t EGSHogGetBlockByName(int32_t hog, char *name, SfAddress *out);
    extern void snd_RegisterMIDI(SfAddress mmd);
    extern void snd_ResolveBankXREFS(void);
    extern void snd_SetMasterVolume(int32_t which, int32_t vol);
    extern void snd_SetPlaybackMode(int32_t mode);
    extern void SysSoundClearCBINFO(void);
    /* Block-name buffer of the original routine. The SF1 prototype SysInitSound (SCUS_942.40, 0x8006A100) uses a
     * char[32] at sp+0x10 to turn each X.VB hog block name into X.VH (strcpy, strlen, buf[len-1] = 'H'), with the hog
     * handle right after it at sp+0x30. SF2 (and SF3 retail INIT 0x8016E60C) moved that per-bank loop into
     * iSndLoadToSoundRam, but SysInitSound keeps the same frame: 32 untouched bytes at sp+0x10, hog at sp+0x30. */
    char vhName[32];
    SfAddress hog;
    int32_t *data;
    int32_t i;
    int32_t count;

    if (name != 0) {
        if (gSysInfo == 18 || gSysInfo == 19 || gSysInfo == 15 || gSysInfo == 4 || gSysInfo == 11
            || (gSysInfo >= 23 && gSysInfo <= 42))
            snd_SetReverbType(2);
        else
            snd_SetReverbType(3);
        snd_SetReverbDepth(0, 0);
        EGSHogOpen(name, parameter, &hog);
        data = *(int32_t **)hog;
        D_8011F904[0] = data + *data;
        iSndLoadToSoundRam(3, D_80158D94, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(0, D_80158D9C, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(1, D_80158DA0, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(2, D_80158DA4, mSndHogFile, (SfHog *)hog);
        EGSMemFree((SfAddress)D_8011F904[0]);
        mSndMMD = 0;
        if (EGSHogGetBlockByName(mSndHogFile, D_80158DA8, &mSndMMD) == 0)
            snd_RegisterMIDI(mSndMMD);
        count = *D_8011F904[0];
        mMMD = 0;
        if (count != 0) {
            mMMD = D_8011F904[0] + count;
            snd_RegisterMIDI((SfAddress)mMMD);
        }
        snd_ResolveBankXREFS();
        mSoundSystemInitFlag = 1;
        mExciteShootFlag = 0;
        mExciteConstant = 0;
        mLoopSongUpdateCounter = 0;
        mPeriodicTick = 0;
        mPeriodicDelay = -1;
        sf_camera_fade_flag_8011f650 = 0;
        gLevelFlag_8011F6D8 = 0;
        for (i = 0; i < 8; i++) {
            D_80134D4C[i].f0 = -1;
            D_80134D4C[i].f4 = -1;
            D_80134D4C[i].f8 = 0;
            D_80134D4C[i].f18 = 0;
        }
        for (i = 0; i < 5; i++) {
            D_80134E2C[i].b0 = -1;
            D_80134E2C[i].b1 = -1;
            D_80134E2C[i].b2 = -1;
            D_80134E2C[i].f4 = 0;
            D_80134E2C[i].f8 = 0;
        }
        D_80134E2C[0].b0 = 1;
        D_80134E2C[0].b1 = 23;
        D_80134E2C[0].b2 = 27;
        D_80134E2C[0].f8 = 10;
        D_80134E2C[1].b0 = 2;
        D_80134E2C[1].b1 = 0;
        D_80134E2C[1].b2 = 7;
        D_80134E2C[1].f8 = 5;
        D_80134E2C[2].b0 = 2;
        D_80134E2C[2].b1 = 12;
        D_80134E2C[2].b2 = 15;
        D_80134E2C[2].f8 = 5;
        D_80134E2C[3].b0 = 2;
        D_80134E2C[3].b1 = 37;
        D_80134E2C[3].b2 = 41;
        D_80134E2C[3].f8 = 5;
        snd_SetMasterVolume(0, mMstrVol);
        snd_SetMasterVolume(1, D_8011F1A5);
        snd_SetMasterVolume(2, D_8011F1A6);
        snd_SetPlaybackMode(mStereoModeFlag);
        SysSetMusicExciteLevel(1);
        SysSoundClearCBINFO();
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
