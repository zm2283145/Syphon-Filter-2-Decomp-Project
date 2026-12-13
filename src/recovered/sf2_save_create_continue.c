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
