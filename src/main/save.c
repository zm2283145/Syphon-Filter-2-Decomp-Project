#include "sf/recovered.h"

void SaveReturnToSOL(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mPlayerData, mSolData + gSysInfo * 0x98, 0x26);
}

void SaveSOLState(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mSolData + gSysInfo * 0x98, mPlayerData, 0x26);
}

/* SaveEOL (SYPHON.MAP; port of SF3 main-b; gLevelIsGabe, gLevelIsCarryover, gSysInfo, mLevelData, mSolData, mPlayerData,
 * SavePlayerPreserve, EGSMiscMemcpy). End of level: preserves the player, advances the current level and the highest
 * level reached, then copies the player data into the start-of-level slot of every following level with the same
 * Gabe/other-character flag until the first level that does not carry the player over. SF2: 20 levels, 43 slots of
 * 152 bytes, 38-word player data; mSaveEOLLock (0x8011F63C, SF3 project's guessed name) is authored. Bit helpers iSaveBitArrayTest/Get (sf/recovered.h) are authored. */
void SaveEOL(void)
{
    extern uint32_t gLevelIsGabe[];
    extern uint32_t gLevelIsCarryover[];
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern uint8_t mSolData[];
    extern uint8_t mPlayerData[];
    extern int32_t mSaveEOLLock;
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t same;
    uint32_t carry;
    int16_t level;
    int32_t i;

    gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    SavePlayerPreserve();
    level = gSysInfo[0];
    mLevelData[0] = level + 1;
    if (level < 20 && mSaveEOLLock == 0) {
        if (mLevelData[1] <= level) {
            mLevelData[1] = level + 1;
        }
        i = level + 1;
        same = iSaveBitArrayTest(gLevelIsGabe, i);
        carry = iSaveBitArrayGet(gLevelIsCarryover, i);
        while (i < 43) {
            if (gabe == same) {
                if (!carry) {
                    return;
                }
                EGSMiscMemcpy(mSolData + i * 152, mPlayerData, 38);
            }
            i++;
            same = iSaveBitArrayTest(gLevelIsGabe, i);
            carry = iSaveBitArrayGet(gLevelIsCarryover, i);
        }
    }
}

/* SavePlayerPreserve: SYPHON.MAP name; counterpart of SavePlayerRestore (SF2: 34 items, weapon at +0xCC); ported from SF3 main-b. gcc-2.7.2-psx. */
int32_t SavePlayerPreserve(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern uint8_t SaveIsPlayerVirginal(void);
    extern void SaveSOLState(void);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    state = (SfPlayerState *)(info + 0x3C);
    if (*(int16_t *)(*(uint8_t **)(player + 0x18) + 8) < 10)
        *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) = 10;
    save->health = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8);
    mPlayerData.armor = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6);
    mPlayerData.weapon = *(int32_t *)(info + 0xCC);
    mPlayerData.a = *(int32_t *)(info + 0x3C);
    mPlayerData.b = *(int32_t *)(info + 0x40);
    for (i = 0; i < 34; i++)
        save->items[i] = state->items[i];
    mLevelData[0] = gSysInfo[0];
    if (SaveIsPlayerVirginal())
        SaveSOLState();
    return 1;
}

int32_t SavePlayerRestore(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern uint8_t gWeaponInfo[];
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void PlayerCASInit(uint8_t *, int32_t);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8) = save->health;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6) = mPlayerData.armor;
    state = (SfPlayerState *)(info + 0x3C);
    *(int32_t *)(info + 0x3C) = mPlayerData.a;
    *(int32_t *)(info + 0x40) = mPlayerData.b;
    for (i = 0; i < 34; i++)
        state->items[i] = save->items[i];
    WeaponSelect(player, save->weapon, 0);
    WeaponReplace(player);
    PlayerCASInit(player, (*(uint32_t *)(gWeaponInfo + *(int32_t *)((uint8_t *)state + 0x90) * 0x24 + 0xC) >> 27) & 7);
    mLevelData[0] = gSysInfo[0];
    return 1;
}

uint32_t SaveCreateContinue(void)
{
    void iSaveCreateContinue(void);
    EGSDisplayQueueInterrupt((SfAddress)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}

#include <stdint.h>

/* Continue snapshot callback registered by SaveCreateContinue. The SF2 prototype
 * SYPHON.MAP names its corresponding callback iSaveCreateContinue. The inverse
 * SaveRestoreContinue establishes the shared field roles; all accesses and the
 * seven objective fields below follow SF3 retail. Local names and byte views
 * describe minimum observed accesses, not complete original record layouts.
 *
 * SF1's committed objective/timer helpers provide save-lifecycle context. SF3
 * captures gExeTick directly and retains its own countdown and record layout.
 */
void iSaveCreateContinue(void)
{
extern uint8_t mLevelData[];
extern uint8_t *gPlayerInfo[];
extern uint8_t gMissionFailed;
extern uint8_t **gPlayerCameraF8;
extern uint8_t *gObjectives;
extern uint8_t *gFlakJacketMarker;
extern int32_t gLevelGameObjCount;
extern int32_t gNPCGeneratorCount;
extern uint16_t *generatorInfo;
extern uint8_t *gbfHotboxOn;
extern int32_t gbfHotboxLength;
extern int32_t sf2_save_word_8011F9CC[1];
extern uint8_t *gLevData2;
extern uint8_t D_8013A6E0[];
extern int32_t gTerrainFog;
extern int32_t gSaveContinueFlag;

extern uint32_t SaveCreateContinue(void);
extern void SavePlayerPreserve(void);
extern void ScriptSave(int32_t *data, int32_t size);
extern int32_t FriendlyGobjGetReferenceY(uint8_t *player, int32_t mode);
extern int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *first, int32_t *second);
extern void WeaponGetSaveInfo(int16_t *data);

auto inline void iBitArraySet(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 31);
    bits[word] |= mask;
}

auto inline void iBitArrayClear(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 31);
    bits[word] &= ~mask;
}


    typedef struct { int32_t word[4]; } SaveVector;
    uint8_t *player = gPlayerInfo[0];
    uint8_t *data;
    uint8_t *gobj;
    uint8_t *position;
    int16_t *rec;
    int16_t *npc;
    int32_t objectCount, npcCount;
    int32_t i, j, countdownSecond, generatorCount;

    data = mLevelData;
    if ((*(uint32_t *)(*(uint8_t **)(player + 0xC) + 0x104) & 0x400) == 0) {
        SaveCreateContinue();
        return;
    }
    if (gMissionFailed || *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) <= 0)
        return;
    rec = (int16_t *)(data + 0x1E0);
    SavePlayerPreserve();
    ScriptSave((int32_t *)(data + 0x1044), 0x848);
    mLevelData[2] = *(uint16_t *)(*gPlayerCameraF8 + 0x1A0);
    position = *(uint8_t **)(*(uint8_t **)(player + 8) + 0xC);
    *(int32_t *)(mLevelData + 0x34) = *(int16_t *)(position + 4);
    *(int32_t *)(mLevelData + 0x38) = *(int16_t *)(position + 0xA);
    *(int32_t *)(mLevelData + 0x3C) = *(int16_t *)(position + 0x10);
    *(int32_t *)(mLevelData + 0x38) = -*(int32_t *)(mLevelData + 0x38);
    *(SaveVector *)(mLevelData + 0x44) = **(SaveVector **)(player + 0xC);
    *(int32_t *)(mLevelData + 0x48) = FriendlyGobjGetReferenceY(player, 1) + 105;
    *(int32_t *)(mLevelData + 0xC) = *(int32_t *)(gObjectives + 4);
    *(int32_t *)(mLevelData + 0x10) = *(int32_t *)(gObjectives + 8);
    *(int32_t *)(mLevelData + 0x14) = *(int32_t *)(gObjectives + 0xC);
    *(int32_t *)(mLevelData + 0x18) = *(int32_t *)(gObjectives + 0x10);
    *(int32_t *)(mLevelData + 0x1C) = *(int32_t *)(gObjectives + 0x14);
    *(int32_t *)(mLevelData + 0x20) = *(int32_t *)(gObjectives + 0x1C);
    *(int32_t *)(mLevelData + 0x24) = *(int32_t *)(gObjectives + 0x20);
    InterfaceCountdownGet(gFlakJacketMarker, (int32_t *)(data + 0x28), &countdownSecond);
    *(int32_t *)(mLevelData + 0x30) = gExeTick;
    npc = (int16_t *)(data + 0x5F0);
    objectCount = 0;
    npcCount = 0;
    for (i = 0; i < gLevelGameObjCount; i++) {
        gobj = gGobjArray[i];
        if (gobj != 0) {
            if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
                iBitArraySet((uint32_t *)(data + 0x140), i);
            else
                iBitArrayClear((uint32_t *)(data + 0x140), i);
            if (gobj[0x27] & 2)
                iBitArrayClear((uint32_t *)(data + 0x190), i);
            else
                iBitArraySet((uint32_t *)(data + 0x190), i);
        }
        if (gobj[0x26] == 2) {
            if (npcCount < 100) {
                for (j = 4; j >= 0; j--)
                    ((int32_t *)(npc + 2))[j] = 0;
                SysPostMessage(0x27, 5, 0xFFFE, i, npc + 2, 0, 0, 0);
                for (j = 0; j < 5; j++)
                    if (((int32_t *)(npc + 2))[j] != 0)
                        break;
                if (j != 5) {
                    *npc = i;
                    npc += 12;
                    npcCount++;
                }
            }
        } else if (objectCount < 130) {
            rec[1] = 0;
            *(int32_t *)(rec + 2) = 0;
            SysPostMessage(0x27, 5, 0xFFFE, i, rec + 2, rec + 1, 0, 0);
            if (rec[1] != 0 || *(int32_t *)(rec + 2) != 0) {
                *rec = i;
                rec += 4;
                objectCount++;
            }
        }
    }
    i = 0;
    generatorCount = gNPCGeneratorCount;
    *rec = -1;
    *npc = -1;
    while (i < generatorCount) {
        ((uint16_t *)(data + 0x54))[i] = generatorInfo[i * 8];
        i++;
    }
    EGSMiscBitCopy(data + 0x11C, gbfHotboxOn, gbfHotboxLength);
    WeaponGetSaveInfo((int16_t *)(data + 0xF50));
    *(int16_t *)(data + 4) = gLevelGameObjCount;
    *(int16_t *)(data + 6) = objectCount;
    *(int16_t *)(data + 8) = npcCount;
    *(int16_t *)(data + 0xA) = gNPCGeneratorCount;
    for (i = 0; i < 1; i++)
        ((int32_t *)(data + 0x1040))[i] = sf2_save_word_8011F9CC[i];
    data[0x188C] = gLevData2[0x2C];
    EGSMiscMemcpy(data + 0x1894, D_8013A6E0, 16);
    *(int32_t *)(data + 0x1890) = gTerrainFog;
    gSaveContinueFlag = 1;
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* SaveRestoreContinue: Restores the level state saved at the last continue point: weapons, objectives, hotbox and generator state, object flags and fog. */
int32_t SaveRestoreContinue(void)
{
    extern uint8_t mLevelData[];
    extern int32_t srcContinueFlag __asm__("gContinueLevel");
    extern uint8_t *gObjectives;
    extern uint8_t **gPlayerCameraF8;
    extern uint8_t *gLevData;
    extern uint8_t *gLevData2;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *D_8012A64C;
    extern int32_t srcExeTick __asm__("gExeTick");
    extern uint8_t *gbfHotboxOn;
    extern int32_t initAllocLength_8011F24C;
    extern int32_t gLevelGameObjCount;
    extern uint8_t **srcGobjs __asm__("gGobjArray");
    extern int32_t gNPCGeneratorCount;
    extern uint16_t *generatorInfo;
    extern int32_t gTerrainFog;
    extern int32_t sf_save_word_f9cc[1];
    extern uint8_t D_801150E8[];
    extern uint32_t D_8011F2F8;
    extern int32_t WeaponRestoreSaveInfo(int16_t *data);
    extern int32_t SavePlayerRestore(void);
    extern void TerrainFuckWithMyHead(uint8_t *player, uint8_t *a, uint8_t *b, int32_t c);
    extern void JoystickCameraRequestCutToBehind(uint8_t *player);
    extern void InterfaceCountdownReset(uint8_t *marker, int32_t value);
    extern void srcBitCopy(uint8_t *dst, uint8_t *src, int32_t count) __asm__("EGSMiscBitCopy");
    extern void srcPost(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7) __asm__("SysPostMessage");
    extern void ScriptRestore(int32_t *data);
    extern void TerrainReplaceVram(uint8_t *pages);
    auto inline int32_t srcBitTest(uint32_t *bits, int32_t index);
    inline int32_t srcBitTest(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
    
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }

    int16_t *sol;
    int16_t *rec;
    uint8_t *gobj;
    int32_t i;

    if (srcContinueFlag == 0)
        return 0;
    WeaponRestoreSaveInfo((int16_t *)(mLevelData + 0xF50));
    SavePlayerRestore();
    if (gObjectives != 0) {
        *(int32_t *)(gObjectives + 0x4) = *(int32_t *)(mLevelData + 0xC);
        *(int32_t *)(gObjectives + 0x8) = *(int32_t *)(mLevelData + 0x10);
        *(int32_t *)(gObjectives + 0xC) = *(int32_t *)(mLevelData + 0x14);
        *(int32_t *)(gObjectives + 0x10) = *(int32_t *)(mLevelData + 0x18);
        *(int32_t *)(gObjectives + 0x14) = *(int32_t *)(mLevelData + 0x1C);
        *(int32_t *)(gObjectives + 0x1C) = *(int32_t *)(mLevelData + 0x20);
        *(int32_t *)(gObjectives + 0x20) = *(int32_t *)(mLevelData + 0x24);
    }
    *(int16_t *)(*gPlayerCameraF8 + 0x1A0) = *(int32_t *)(gLevData + 0x8C) = mLevelData[2];
    TerrainFuckWithMyHead(gPlayerInfo[0], mLevelData + 0x44, mLevelData + 0x34, mLevelData[2]);
    JoystickCameraRequestCutToBehind(gPlayerInfo[0]);
    rec = (int16_t *)(mLevelData + 0x1E0);
    InterfaceCountdownReset(D_8012A64C, *(int32_t *)(mLevelData + 0x28));
    sol = (int16_t *)(mLevelData + 0x5F0);
    srcExeTick = *(int32_t *)(mLevelData + 0x30);
    srcBitCopy(gbfHotboxOn, mLevelData + 0x11C, initAllocLength_8011F24C);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gobj = srcGobjs[i];
        if (gobj != 0) {
            if (!srcBitTest((uint32_t *)(mLevelData + 0x140), i))
                *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = -1;
            if (srcBitTest((uint32_t *)(mLevelData + 0x190), i))
                gobj[0x27] &= ~2;
            else
                gobj[0x27] |= 2;
        }
        if (gobj[0x26] == 2) {
            if (*sol == i) {
                srcPost(0x28, 5, 0xFFFE, i, sol + 2, 0, 0, 0);
                sol += 12;
            } else
                srcPost(0x28, 5, 0xFFFE, i, D_801150E8, 0, 0, 0);
        } else if (*rec == i) {
            srcPost(0x28, 5, 0xFFFE, i, rec + 2, rec + 1, 0, 0);
            rec += 4;
        } else
            srcPost(0x28, 5, 0xFFFE, i, &D_8011F2F8, &D_8011F2F8, 0, 0);
    }
    for (i = 0; i < gNPCGeneratorCount; i++)
        generatorInfo[i * 8] = ((uint16_t *)(mLevelData + 0x54))[i];
    for (i = 0; i < 1; i++)
        sf_save_word_f9cc[i] = ((int32_t *)(mLevelData + 0x1040))[i];
    gLevData2[0x2C] = mLevelData[0x188C];
    ScriptRestore((int32_t *)(mLevelData + 0x1044));
    TerrainReplaceVram(mLevelData + 0x1894);
    gTerrainFog = *(int32_t *)(mLevelData + 0x1890);
    return 1;
}

/* SavePrepareMemoryCardSave: SYPHON.MAP name by position (SF2 port of the SF3 main-b source; SF2 order: before SaveVerifyData).
 * Builds the memory-card image: version 3, the saved options (pad map, display flags, ambient light level, volumes,
 * stereo, difficulty, continue flag, screen offset, timer), the 43 start-of-level slots (SF2: 152-byte records), the player data and the
 * level data, then an xor and a sum checksum over the image; returns the image size. Mirror of SaveMemoryCardLoaded;
 * option field names are authored, gGameOptionFlags and gSaveContinueFlag are guessed names. */
int32_t SavePrepareMemoryCardSave(uint8_t *data)
{
    typedef struct SfSaveOptions {
        uint32_t flag0 : 1;
        uint32_t stereo : 1;
        uint32_t cont : 1;
        uint32_t flag3 : 1;
        uint32_t flag4 : 1;
        uint32_t pad5 : 3;
        uint32_t light : 6;
        uint32_t hard : 1;
        uint32_t pad15 : 1;
        uint8_t volume[3];
        uint8_t joy[8];
        uint8_t pad_0d;
        int16_t screen_x;
        int16_t screen_y;
        uint8_t pad_12[2];
        int32_t timer;
    } SfSaveOptions;

    typedef struct SfSaveImage {
        int32_t version;
        SfSaveOptions options;
        uint8_t sol[43][152];
        uint8_t player[152];
        uint8_t level[1];
    } SfSaveImage;

    typedef struct SfGameOptionFlags {
        uint32_t pad0 : 9;
        uint32_t flag9 : 1;
        uint32_t flag10 : 1;
        uint32_t flag11 : 1;
        uint32_t pad12 : 20;
    } SfGameOptionFlags;

    extern uint8_t mSolData[43][152];

    extern uint8_t mPlayerData[];

    extern uint8_t mLevelData[];

    extern int32_t gJoyMap[8];

    extern SfGameOptionFlags gGameOptionFlags;

    extern int32_t gAmbientLight;

    extern int16_t gScreenOffset[2];

    extern uint8_t gDifficultyHard;

    extern int32_t gSaveTimer;

    extern int32_t gSaveContinueFlag;

    extern int32_t SysSoundGetStereoFlag(void);
    uint32_t check_xor = 0;
    uint32_t check_sum = 0;
    SfSaveImage *save = (SfSaveImage *)data;
    int32_t i;
    uint32_t *word;
    uint32_t *end;

    save->version = 3;
    for (i = 0; i < 8; i++) {
        save->options.joy[i] = gJoyMap[i];
    }
    save->options.flag0 = gGameOptionFlags.flag9;
    save->options.flag3 = gGameOptionFlags.flag10;
    save->options.flag4 = gGameOptionFlags.flag11;
    for (i = 0; i < 43; i++) {
        EGSMiscMemcpy(save->sol[i], mSolData[i], 38);
    }
    EGSMiscMemcpy(save->player, mPlayerData, 38);
    EGSMiscMemcpy(save->level, mLevelData, 1589);
    save->options.light = gAmbientLight;
    save->options.volume[0] = SysSoundGetMasterVolume(0);
    save->options.volume[1] = SysSoundGetMasterVolume(1);
    save->options.volume[2] = SysSoundGetMasterVolume(2);
    save->options.stereo = SysSoundGetStereoFlag();
    save->options.hard = gDifficultyHard;
    save->options.cont = gSaveContinueFlag;
    save->options.screen_x = gScreenOffset[0];
    save->options.screen_y = gScreenOffset[1];
    save->options.timer = gSaveTimer;
    end = (uint32_t *)((uint8_t *)save + 13176);
    for (word = (uint32_t *)save; word < end; word++) {
        check_sum += *word;
        check_xor ^= *word;
    }
    *(uint32_t *)((uint8_t *)save + 13176) = check_xor;
    *(uint32_t *)((uint8_t *)save + 13180) = check_sum;
    return 13184;
}

uint32_t SaveVerifyData(const uint32_t *data)
{
    register uint32_t sum __asm__("$6") = 0;
    register uint32_t checksum __asm__("$5");
    const uint32_t *end = data + 0xcde;
    register uint32_t expected __asm__("$3");
    register uint32_t result __asm__("$2");
    __asm__("" : "=r"(sum) : "0"(sum));
    checksum = 0;
    while (data < end) {
        uint32_t value = *data++;
        sum += value;
        checksum ^= value;
    }
    expected = *data++;
    result = 0;
    if (expected == checksum) {
        result = *data == sum;
    }
    return result;
}

/* SaveMemoryCardLoaded: accepts a loaded memory-card image (version 3, SaveVerifyData), copies the 43 start-of-level slots (152 bytes), the player data and the level data out of it and applies the saved options (pad map, display flags, ambient light, volumes, stereo, difficulty, screen offset, timer, continue flag); returns the level byte. Adapted from the SF3 matcher's reconstruction (claude/sf3-match-main) to SF2's slot count/size and data symbols */
int32_t SaveMemoryCardLoaded(void *image)
{
    typedef struct SfSaveOptions {
        uint32_t flag0 : 1;
        uint32_t stereo : 1;
        uint32_t cont : 1;
        uint32_t flag3 : 1;
        uint32_t flag4 : 1;
        uint32_t pad5 : 3;
        uint32_t light : 6;
        uint32_t hard : 1;
        uint32_t pad15 : 1;
        uint8_t volume[3];
        uint8_t joy[8];
        uint8_t pad_0d;
        int16_t screen_x;
        int16_t screen_y;
        uint8_t pad_12[2];
        int32_t timer;
    } SfSaveOptions;
    typedef struct SfSaveImage {
        int32_t version;
        SfSaveOptions options;
        uint8_t sol[43][152];
        uint8_t player[152];
        uint8_t level[1];
    } SfSaveImage;
    typedef struct SfGameOptionFlags {
        uint32_t pad0 : 9;
        uint32_t flag9 : 1;
        uint32_t flag10 : 1;
        uint32_t flag11 : 1;
        uint32_t pad12 : 20;
    } SfGameOptionFlags;
    extern uint8_t sf_mSolData[43][152] __asm__("mSolData");
    extern uint8_t sf_mPlayerData[] __asm__("mPlayerData");
    extern uint8_t sf_mLevelData[] __asm__("mLevelData");
    extern int32_t sf_gJoyMap[8] __asm__("gJoyMap");
    extern SfGameOptionFlags sf_gGameOptionFlags __asm__("gGameOptionFlags");
    extern int32_t sf_gAmbientLight __asm__("gAmbientLight");
    extern int16_t sf_gScreenOffset[2] __asm__("gScreenOffset");
    extern uint8_t sf_gDifficultyHard __asm__("gDifficultyHard");
    extern int32_t sf_gSaveTimer __asm__("gSaveTimer");
    extern int32_t sf_gContinueLevel __asm__("gContinueLevel");
    extern uint8_t sf_SaveVerifyData(void) __asm__("SaveVerifyData");
    extern void sf_EGSMiscMemcpy(void *dst, void *src, int32_t words) __asm__("EGSMiscMemcpy");
    extern void sf_SysSoundSetMasterVolume(int32_t channel, int32_t volume) __asm__("SysSoundSetMasterVolume");
    extern void sf_SysSoundSetStereoFlag(int32_t stereo) __asm__("SysSoundSetStereoFlag");
    SfSaveImage *save = image;
    SfSaveOptions *options;
    int32_t i;
    int32_t light;

    if (save->version != 3) {
        return 0;
    }
    if (!sf_SaveVerifyData()) {
        return 0;
    }
    for (i = 0; i < 43; i++) {
        sf_EGSMiscMemcpy(sf_mSolData[i], save->sol[i], 38);
    }
    sf_EGSMiscMemcpy(sf_mPlayerData, save->player, 38);
    sf_EGSMiscMemcpy(sf_mLevelData, save->level, 1589);
    options = &save->options;
    for (i = 0; i < 8; i++) {
        sf_gJoyMap[i] = options->joy[i];
    }
    sf_gGameOptionFlags.flag9 = options->flag0;
    sf_gGameOptionFlags.flag10 = options->flag3;
    sf_gGameOptionFlags.flag11 = options->flag4;
    light = options->light;
    sf_gAmbientLight = (light << 16) + (light << 8) + light;
    sf_SysSoundSetMasterVolume(0, options->volume[0]);
    sf_SysSoundSetMasterVolume(1, options->volume[1]);
    sf_SysSoundSetMasterVolume(2, options->volume[2]);
    sf_SysSoundSetStereoFlag(options->stereo);
    sf_gDifficultyHard = options->hard;
    sf_gScreenOffset[0] = options->screen_x;
    sf_gScreenOffset[1] = options->screen_y;
    sf_gSaveTimer = options->timer;
    sf_gContinueLevel = options->cont;
    return sf_mLevelData[0];
}

uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mLevelData[];
    if (gSysInfo < 0x15 && gSysInfo >= mLevelData[1]) {
        mLevelData[1] = gSysInfo;
    }
    return mLevelData[1];
}

int32_t SaveIsPlayerVirginal(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mSolData[];
    return *(uint16_t *)(mSolData + gSysInfo * 0x98) == 0;
}

/* SF2 port of the SF3 main-b routine (no SYPHON.MAP counterpart; authored name from SF3, a GUESS): clears mSolData (6536), mPlayerData (152), mLevelData (6356) with EGSMiscMemset plus two gp save words (sf_save_word_f9cc / gSaveTimer, guessed names). */
void SaveClearData(void)
{
    extern uint32_t mSolData[];

    extern uint32_t mPlayerData[];

    extern uint32_t mLevelData[];

    extern uint32_t sf_save_word_f9cc;

    extern int32_t gSaveTimer;
    EGSMiscMemset(mSolData, 0, 6536);
    EGSMiscMemset(mPlayerData, 0, 152);
    EGSMiscMemset(mLevelData, 0, 6356);
    EGSMiscMemset(&sf_save_word_f9cc, 0, 4);
    gSaveTimer = 0;
}
