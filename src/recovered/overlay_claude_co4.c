#include "sf/recovered.h"

/* Claude overlay matcher round co4: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_071D8: Title menu string builder: picks the string-slot cursor and font buffer for the window (title mode, or one of the three multiplayer windows in mode 8), then for each entry builds one to three strings by entry type (plain, on/off or slider pairs via Title_iCreateMultiString, padded labels via sprintf, fixed labels, an eight-string block), adds them to the window, records their tickets, makes them noisy and advances the font cursor; stops when the window is full. */
void title_071D8(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_80158670[4];
    extern char D_8014C070[];
    extern char *D_8015873C;
    extern char *D_80158758;
    extern char *D_80158780;
    extern char *D_801587AC[2];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[3];
    int32_t *cursor = (int32_t *)-1;
    struct SF2Font16 *font = (struct SF2Font16 *)-1;
    int32_t i;
    int32_t n;

    if (mTitleMode != 8) {
        cursor = (int32_t *)(mData + 0x8020);
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[0]) {
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[1]) {
        font = (struct SF2Font16 *)(mData + 0x89F8);
    } else if (window == ((int32_t *)(mData + 0x8004))[2]) {
        font = (struct SF2Font16 *)(mData + 0x9218);
    }
    for (i = 0; i < count; i++, entry++) {
        if (mTitleMode == 8)
            cursor = entry->strings;
        strs[0] = *entry->text;
        n = 0;
        switch (entry->type) {
        case 0:
        case 7:
        default:
            if (entry->text != 0)
                n = 1;
            break;
        case 1:
            if (entry->text != 0) {
                n = 3;
                Title_iCreateMultiString(2, buffer, &strs[1], D_80158670[1], D_80158670[0]);
            } else {
                n = 2;
                Title_iCreateMultiString(2, buffer, &strs[0], D_80158670[1], D_80158670[0]);
            }
            break;
        case 2:
            if (entry->text != 0) {
                n = 3;
                Title_iCreateMultiString(2, buffer, &strs[1], D_80158670[3], D_80158670[2]);
            } else {
                n = 2;
                Title_iCreateMultiString(2, buffer, &strs[0], D_80158670[3], D_80158670[2]);
            }
            break;
        case 8:
            sprintf(buffer, D_8014C070, D_8015873C);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_8014C070, D_80158758);
            n = 2;
            strs[1] = buffer;
            break;
        case 6:
            n = 2;
            strs[1] = D_80158780;
            break;
        case 4:
            n = 3;
            strs[1] = D_801587AC[0];
            strs[2] = D_801587AC[1];
            break;
        }
        if (n != 0) {
            if (mTitleMode != 8) {
                entry->strings = cursor;
                cursor += n;
            }
            if (n == 1)
                *entry->strings = TextAddString(window, strs[0], -1, font);
            else if (n >= 4)
                TextAddStringMulti(window, n, entry->text, -1, font, entry->strings);
            else
                TextAddStringMulti(window, n, strs, -1, font, entry->strings);
            if (*entry->strings == -1)
                return;
            TextStringMakeNoise(*entry->strings, 1);
            font += TextStringLength(*entry->strings, 1);
        } else if (mTitleMode != 8) {
            entry->strings = 0;
        }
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
    int32_t i;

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

/* iProgramMpController: Multiplayer controller programming: on the button rows assigns each pressed button to the current action (clearing its old label and any other button with that action) and relabels it; on the accept row either restores the default map, checks that all eight buttons are assigned and copies them to gJoyMap (or jumps to the first unassigned one), and advances the player's menu; left/right cycle the default/custom/reset state with row highlighting; finally redraws the option. */
void iProgramMpController(int32_t player, uint32_t pressed)
{
    struct MpEntry { int32_t type; char **text; int32_t *strings; };
    struct MpMode { int32_t count; struct MpEntry *entries; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern struct MpMode mMpModes[];
    extern uint32_t D_80157100[];
    extern uint8_t D_80157108[];
    extern uint8_t controllerAssignments[][8];
    extern int32_t gJoyMap[][9];
    extern uint32_t mNewMenu;
    extern char D_8014C0E8[];
    extern char *D_8011412C[];
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iInitializeMpControl(int32_t player);
    extern void iChangeMpControl(int32_t player, int32_t option);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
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
        bitarray[word] |= mask;
    }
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
    int32_t item = TitleCurItem[player];
    struct MpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t done;

    if (item < 8) {
        D_80157100[player] = 0;
        for (i = 0; i < 8; i++) {
            if (BitArrayTest((uint32_t *)&pressed, i)) {
                int32_t j;
                uint8_t old = controllerAssignments[player][i];
                if (old != item && old != 0xFF)
                    entries[old].strings[1] = TextReplaceString(entries[old].strings[1], D_8014C0E8);
                for (j = 0; j < 8; j++)
                    if (controllerAssignments[player][j] == item)
                        controllerAssignments[player][j] = 0xFF;
                controllerAssignments[player][i] = item;
                entries[item].strings[1] = TextReplaceString(entries[item].strings[1], D_8011412C[i]);
                SysPlaySong(5, 2, 0, 0);
            }
        }
        return;
    }
    entries += 8;
    if (BitArrayTest((uint32_t *)&pressed, 6)) {
        done = 0;
        switch (D_80157100[player]) {
        case 2:
            for (i = 0; i < 9; i++)
                gJoyMap[player][i] = D_80157108[i];
            iInitializeMpControl(player);
            break;
        case 1: {
            uint32_t bits = 0;
            for (i = 0; i < 8; i++)
                if (controllerAssignments[player][i] != 0xFF)
                    BitArraySet(&bits, controllerAssignments[player][i]);
            for (i = 0; i < 8; i++)
                if (!BitArrayTest(&bits, i))
                    break;
            if (i == 8) {
                for (i = 0; i < 8; i++)
                    gJoyMap[player][i] = controllerAssignments[player][i];
                done = 1;
            } else {
                iChangeMpControl(player, i);
            }
            break;
        }
        case 0:
            iInitializeMpControl(player);
            done = 1;
            break;
        }
        if (done) {
            mTitleMpMode[player + 1] = player + 2;
            TitleCurItem[player] = 4;
            mNewMenu |= 1 << (player + 1);
        }
        return;
    }
    if (BitArrayTest((uint32_t *)&pressed, 13)) {
        switch (D_80157100[player]) {
        case 0:
            D_80157100[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 1:
            D_80157100[player] = 2;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            TextSetStringIntensity(entries->strings[2], 0xF0, 0x8C, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    } else if (BitArrayTest((uint32_t *)&pressed, 15)) {
        switch (D_80157100[player]) {
        case 1:
            D_80157100[player] = 0;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 2:
            D_80157100[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            TextSetStringIntensity(entries->strings[2], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    }
    iChangeMpGeneric(player, 8, D_80157100[player]);
}
