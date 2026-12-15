#include "sf/recovered.h"

int32_t ssDistGobjToGobj(int16_t first, int16_t second)
{
    extern void ObjectIDGetPosition(int32_t id, int32_t *position);
    int32_t a[4];
    int32_t b[4];
    int32_t distance;
    ObjectIDGetPosition(first, a);
    ObjectIDGetPosition(second, b);
    EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &distance);
    return distance;
}

/* ssNpcTrackElevator: SYPHON.MAP name by position (SF2 order: after ssDistGobjToGobj, before ssVarSetInfo; references
 * gGobjArray). Sets the height of both corners of an NPC's movement box (+0x158 block, two vectors at +0x44) to the
 * elevator object's root height (Y negated), and sets flag 0x40 / clears flag 0x80 of the box flags (+0x40). Field
 * names are authored. */
void ssNpcTrackElevator(int32_t npc, int32_t elevator)
{
    typedef struct SfTrackVec { int32_t x, y, z, pad; } SfTrackVec;

    typedef struct SfTrackBox { SfTrackVec low, high; } SfTrackBox;
    uint8_t *data = *(uint8_t **)(gGobjArray[(int16_t)npc] + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gGobjArray[(int16_t)elevator] + 8) + 12);
    SfTrackBox box;
    SfTrackVec position;
    uint8_t *target;

    position.x = *(int32_t *)(frame + 20);
    position.y = *(int32_t *)(frame + 24);
    position.z = *(int32_t *)(frame + 28);
    position.y = -position.y;
    box = *(SfTrackBox *)(*(uint8_t **)(data + 344) + 68);
    box.low.y = position.y;
    box.high.y = position.y;
    target = *(uint8_t **)(data + 344);
    *(uint32_t *)(target + 64) = (*(uint32_t *)(target + 64) | 0x40) & ~0x80;
    *(SfTrackBox *)(target + 68) = box;
}

/* Claude MAIN matcher round 8: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ssVarSetInfo: script command: stores an information value into a script variable (bit 15 selects the level script, low byte the slot): kind 0 copies the word at 0x8012A640, kind 1 / other take the magnitude of the current object's field +0x1C / +0x14 scaled down by 32 */
void ssVarSetInfo(uint16_t var, int32_t what)
{
    extern uint8_t *sf_level_serial_8012099c[];
    extern int32_t D_8012A640[];
    extern SfScriptVarView *info_level_script __asm__("ssLevelScript");
    extern SfScriptVarView *info_current_script __asm__("ssCurrentScript");
    uint8_t *gobj = *(uint8_t **)(sf_level_serial_8012099c[0] + 12);
    SfScriptVarView *script;
    uint16_t *slot;
    int32_t v;

    if (var & 0x8000) {
        script = info_level_script;
    } else {
        script = info_current_script;
    }
    slot = (uint16_t *)((uint8_t)var * 2 + (uintptr_t)script->vars_0c);
    if (what == 0) {
        *slot = D_8012A640[0];
    } else {
        if (what == 1) {
            v = *(int32_t *)(gobj + 0x1C);
        } else {
            v = *(int32_t *)(gobj + 0x14);
        }
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    }
}

void ssLevelDisableNPCs(void)
{
    extern int32_t gLevelGameObjCount;
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[i];
        if (object[0x26] == 2) {
            object[0x27] |= 2;
        }
    }
}

void ssLevelDisableGenerators(void)
{
    extern int32_t gNPCGeneratorCount;
    int32_t i;
    for (i = 0; i < gNPCGeneratorCount; i++) {
        NPCDisableGenerator(i);
    }
}

/* ssGobjForceSorting: SYPHON.MAP name (SF2 counterpart by position, size 180 and references gGobjArray). Sets/clears the forced-sorting flag (bit 24) of a gobj model and its 7-bit depth bias (bits 25-31). The goto layout reproduces retail's linear compare chain with the case bodies in reverse order. */
void ssGobjForceSorting(uint16_t index, int32_t mode)
{
    uint8_t *model;
    int32_t bias;

    model = *(uint8_t **)((uint8_t *)gGobjArray[index] + 8);
    if (mode == 0) {
        *(uint32_t *)(model + 0x14) &= ~0x01000000;
        return;
    }
    *(uint32_t *)(model + 0x14) |= 0x01000000;
    if (mode == 1) goto back2;
    if (mode == 2) goto back1;
    if (mode == 3) goto level;
    bias = 16;
    if (mode != 4) goto set;
    bias = 8;
    goto set;
level:
    bias = 0;
    goto set;
back1:
    bias = -8;
    goto set;
back2:
    bias = -16;
set:
    *(uint32_t *)(model + 0x14) = (*(uint32_t *)(model + 0x14) & 0x01FFFFFF) | (bias << 25);
}

/* ssModelOpCallback: SYPHON.MAP name (SF2 port of the SF3 main-b source; SF2 has no second HMD block). Stream-complete
   callback for script model op 1/2: registers the streamed HMD on the waiting gobj's model record and posts message 1/2. */
void ssModelOpCallback(void)
{
    struct SfMocHeader {
        uint8_t pad_00[16];
        int32_t word_10;
        int32_t pad_14;
        int32_t word_18;
        uint8_t pad_1c[12];
    };
    struct SfMocModel {
        uint8_t pad_00[32];
        uint8_t *hmd_20;
        uint8_t *hmd2_24;
        uint32_t flags_28;
    };
    extern int16_t gStreamingModelGobjID;
    extern int16_t gStreamingModelSlot;
    extern SfHog gStreamingHog;
    extern uint8_t *gStreamingModel;
    extern struct SfMocHeader gModelHeaders[];
    extern void EGSDisplayRegisterHMD(uint8_t *hmd);
    struct SfMocModel *model = *(struct SfMocModel **)(*(uint8_t **)((uint8_t *)gGobjArray[gStreamingModelGobjID] + 8) + 16);
    uint8_t *hmd;

    EGSHogGetBlock(&gStreamingHog, 0, (SfAddress *)&gStreamingModel);
    hmd = gStreamingModel;
    EGSDisplayRegisterHMD(hmd);
    model->hmd_20 = gStreamingModel;
    model->flags_28 &= ~0x800000;
    *(int32_t *)(hmd + 16) = gModelHeaders[gStreamingModelSlot].word_10;
    *(int32_t *)(hmd + 24) = gModelHeaders[gStreamingModelSlot].word_18;
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gStreamingModelGobjID | 0x200000, 0, 0, 0);
}

/* ssGobjUseTerrainModel: SYPHON.MAP name by position (follows ssModelOpCallback, precedes ssSectorOp as in SF2; SF3 body is 188 B, SF2's 276 B has an extra EGSDebugAssert path). Points a gobj's model record at a terrain sector model: copies the 32-byte header, stores the kseg0 HMD pointer (id -1 at +2) and sets model flags 0x09000000 / clears 0x04000000. Index-first address keeps retail's addu order. */
void ssGobjUseTerrainModel(uint16_t id, int32_t index)
{
    typedef struct SfTmModel32 {
        int32_t word[8];
    } SfTmModel32;

    typedef struct SfTmModel {
        SfTmModel32 head_00;
        uint8_t *hmd_20;
        uint8_t *hmd2_24;
        uint32_t flags_28;
    } SfTmModel;

    extern uint8_t *gTerrSector;
    uint8_t **entry = (uint8_t **)((uint32_t)(index << 6) + (uint32_t)gTerrSector);
    SfTmModel *src = *(SfTmModel **)(*entry + 16);
    uint8_t *hmd = (uint8_t *)((uint32_t)src->hmd_20 | 0x80000000);
    SfTmModel *model = *(SfTmModel **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 16);

    *(int16_t *)(hmd + 2) = -1;
    model->hmd_20 = hmd;
    model->head_00 = (*(SfTmModel **)(*entry + 16))->head_00;
    model->flags_28 = (model->flags_28 & ~0x04000000) | 0x09000000;
}

void ssSectorOp(uint32_t clear, uint32_t sector)
{
    extern struct { uint8_t *info; uint8_t pad[60]; } *gTerrSector;
    uint8_t *entry = gTerrSector[sector].info;
    if (!(uint16_t)clear) {
        entry[8] |= 8;
    } else {
        entry[8] &= ~8;
    }
}

/* ssModelOp: name from the SF2 prototype SYPHON.MAP (prototype 0x800AAC5C, retail 0x800AFF4C,
   940 bytes; op switch uses the 7-entry jump table at 0x8010B480, right after the NPC.HOG path
   format at 0x8010B470). Script model operation: op 1/2 stream an NPC model HOG into a
   free model slot (op 1 waits for the stream), op 3 unloads one and deactivates the game objects
   using it, op 4/6 copy a model pointer between the player and a game object, op 5 restores the
   player model, op 0 calls the overlay routine ModelStreamInit (MAP name).
   Global names from the SF2 MAP (gModelLoaded, gStreamingModelGobjID, gStreamingModelName,
   gStreamingModelSlot, gStreamingHog, gModelHogs, gModelStreamHeader, gLevelNames);
   gModelLoadedGobj and gModelHogExt are authored names for the MAP's gModelLoaded+4/+8 slots.
   Ported from SF3 main-b; SF2 op 3 drops matching display anims (EGSDisplayDeleteAnim) instead of
   deactivating NPCs. */
void ssModelOp(uint16_t op, int32_t id)
{
    extern SfMoGobj *gPlayerInfo;
    extern int32_t gLevelGameObjCount;
    extern SfMoObjInfo *gameObjectsInfo_far __asm__("gameObjectsInfo");
    extern SfMoModelInfo *gameObjectsModelInfo_far __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo[];
    extern char *gLevelNames[];
    extern uint8_t *gModelHogs[];
    extern int16_t gModelLoaded[2];
    extern SfMoGobj *gModelLoadedGobj;
    extern char gModelHogExt[8];
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern int16_t gStreamingModelGobjID;
    extern char *gStreamingModelName;
    extern int16_t gStreamingModelSlot;
    extern uint8_t *gStreamingHog;
    extern SfMoGobj *WeaponGetAnim(SfMoGobj *gobj);
    extern void ModelStreamInit(uint16_t id);
    extern void EGSDisplayDeleteAnim(uint8_t *camera, SfMoInfo *info);
    extern void NPCDeactivateImmediate(int32_t id);
    extern int strlen(const char *s);
    extern char *strcat(char *dst, const char *src);
    extern void ssModelOpCallback();
    SfMoGobj *player = gPlayerInfo;
    SfMoGobj *anim = WeaponGetAnim(player);
    SfMoGobj *gobj;
    SfMoInfo *info;
    uint8_t *hog;
    char *name;
    char path[56];
    int32_t i;
    int32_t slot;
    uint8_t found;

    switch (op) {
    case 0:
        ModelStreamInit(id);
        break;
    case 6:
        gModelLoadedGobj = ((SfMoGobj **)gGobjArray)[id];
        player->info_08->model_10 = gModelLoadedGobj->info_08->model_10;
        break;
    case 4:
        gobj = ((SfMoGobj **)gGobjArray)[id];
        gobj->info_08->model_10 = player->info_08->model_10;
        gModelLoadedGobj = gobj;
        player->info_08->flags_08 |= 8;
        if (anim) {
            ((uint8_t *)anim)[8] |= 8;
        }
        break;
    case 5:
        if (gModelLoadedGobj) {
            gModelLoadedGobj->flags_27 |= 2;
            NPCDeactivateImmediate(gModelLoadedGobj->id_02);
            gModelLoadedGobj = 0;
            player->info_08->flags_08 &= ~8;
            if (anim) {
                ((uint8_t *)anim)[8] &= ~8;
            }
        }
        break;
    case 3:
        found = 0;
        info = ((SfMoGobj **)gGobjArray)[id]->info_08;
        for (i = 0; i < 2; i++) {
            if (gModelLoaded[i] == id) {
                gModelLoaded[i] = -1;
                found = 1;
            }
        }
        if (found) {
            info->model_10->flags_28 |= 0x800000;
            for (i = 0; i < gLevelGameObjCount; i++) {
                SfMoGobj *obj = ((SfMoGobj **)gGobjArray)[i];
                if (obj) {
                    info = obj->info_08;
                    if (info && info->model_10 && (info->model_10->flags_28 & 0x800000))
                        EGSDisplayDeleteAnim(gCameraArray, info);
                }
            }
        }
        break;
    case 1:
    case 2:
        hog = 0;
        {
            int32_t model = gameObjectsInfo_far[id].model_00;

            name = gameObjectsModelInfo_far[model].name_04;
            sprintf(path, "\\%s\\NPC.HOG;1", gLevelNames[gSysInfo[0]], model);
        }
        OpenHogForStreaming(path, gModelStreamHeader);
        gStreamingModelGobjID = id;
        gStreamingModelName = name;
        name[strlen(name) - 4] = 0;
        strcat(name, gModelHogExt);
        for (slot = 0; slot < 2; slot++) {
            if (gModelLoaded[slot] == -1) {
                hog = gModelHogs[slot];
                gModelLoaded[slot] = id;
                gStreamingModelSlot = slot;
                break;
            }
            if (gModelLoaded[slot] == id) {
                return;
            }
        }
        if (hog) {
            gStreamingHog = hog;
            StreamHogBlock(name, (SfAddress)hog, 0x4000, 0xCD00CD00, (SfAddress)ssModelOpCallback);
            if (op == 1) {
                StreamSynchronous();
            }
        }
        break;
    }
}

void ssCheatEnable(uint32_t cheat)
{
    extern uint32_t gCheatInfo;
    gCheatInfo |= 1 << cheat;
}

int32_t ssXAIsDone(void)
{
    return 0;
}

int32_t ssXAIsPlaying(uint32_t quip)
{
    return SysXAGetQuipID() == (uint16_t)quip;
}

int32_t ssNpcIsEnabled(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return !(object[0x27] & 2);
}

int32_t ssNpcIsAlive(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) > 0;
}

uint32_t ssVarIsEqual(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == value;
}

int32_t ssTimerIsEqual(uint32_t timer, uint32_t value)
{
    extern uint8_t *ssCurrentScript;
    return (*(int16_t **)(ssCurrentScript + 16))[(uint16_t)timer] == value;
}

uint8_t ssObjectiveIsCompleted(uint32_t objective)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 4) & (1 << objective) : 0;
}

uint32_t ssObjectiveIsEnabled(uint32_t objective)
{
    extern uint8_t *gObjectives;
    uint8_t *state = gObjectives;
    uint32_t result = 0;
    uint32_t mask;
    if (state != 0 && (*(uint32_t *)(state + 12) & (mask = 1u << objective))) {
        result = iObjectiveIsIncomplete(state, mask);
    }
    return result;
}

uint32_t ssVarIsZero(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == 0;
}

int32_t ssGeneratorIsEmpty(uint32_t index)
{
    return NPCGetGeneratorNumRemaining((uint16_t)index) == 0;
}

int32_t ssGeneratorIsInactive(uint32_t index)
{
    extern uint32_t NPCGetGeneratorNumAlive(uint32_t index);
    return NPCGetGeneratorNumAlive((uint16_t)index) == 0;
}

int32_t ssGeneratorIsDead(uint32_t index)
{
    extern uint32_t NPCGetGeneratorNumAlive(uint32_t index);
    int32_t dead = 0;
    index = (uint16_t)index;
    if (NPCGetGeneratorNumRemaining(index) == 0) {
        dead = NPCGetGeneratorNumAlive(index) == 0;
    }
    return dead;
}

uint32_t ssVarIsGreaterThan(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] > value;
}

uint32_t ssVarIsLessThan(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] < value;
}

int32_t ssGabeIsNear(uint32_t index, uint32_t distance)
{
    extern uint8_t *sf_gPlayerInfo_alias __asm__("gPlayerInfo");
    extern uint32_t ssDistGobjToGobj(int32_t first, int32_t second);
    return ssDistGobjToGobj(*(int16_t *)(sf_gPlayerInfo_alias + 2), (int16_t)index) <= (distance << 5);
}

uint8_t ssObjectiveIsFailed(uint32_t objective)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 8) & (1 << objective) : 0;
}

uint8_t ssParameterIsFailed(uint32_t parameter)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 0x1C) & (1 << parameter) : 0;
}

int32_t ssNpcIsIncapacitated(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) == -2;
}

uint32_t ssVarIsNonZero(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] != 0;
}

uint32_t ssBoxIsInUse(uint16_t box)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(box, *(uint32_t *)(*(uint8_t **)(gPlayerInfo + 0x20) + 0x540));
}

int32_t ssNpcIsDead(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) <= 0;
}

int32_t ssNpcTargetIsLOS(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return (**(uint32_t **)(object + 0x14) >> 17) & 1;
}

uint32_t ssProbIsPct(uint16_t percent)
{
    extern int rand(void);
    return rand() % 100 <= percent;
}

int32_t ssNpcIsActive(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(*(uint32_t **)(object + 8)) != 0;
}

uint32_t ssGabeIsRunning(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(3, *(uint32_t *)(gPlayerInfo + 0x10));
}

uint32_t ssGabeIsCrouching(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(0x14, *(uint32_t *)(gPlayerInfo + 0x10));
}

int32_t ssGabeIsWalking(void)
{
    extern uint32_t ssGabeIsRunning(uint32_t a, uint32_t b);
    extern uint32_t ssGabeIsCrouching(uint32_t a, uint32_t b);
    int32_t walking = 0;
    if ((uint8_t)ssGabeIsRunning(0, 0)) {
        walking = (uint8_t)ssGabeIsCrouching(0, 0) != 0;
    }
    return walking;
}

uint32_t ssGabeIsClimbing(void)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)(uintptr_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uintptr_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *gPlayerInfo;
    uint8_t *state = *(uint8_t **)(gPlayerInfo + 0x10);
    return state[0xc] == 8 || BIT_ARRAY_TEST(state, 13);
}

int32_t ssDATAIsEqual(uint32_t identity)
{
    return ssData == (identity & 0xFFFFU);
}

int32_t ssTHISIsEqual(uint32_t identity)
{
    return ssThis == (identity & 0xFFFFU);
}

uint32_t ssHARD(void)
{
    extern uint8_t gDifficultyHard[];
    return gDifficultyHard[0];
}

int32_t ssNpcIsDown(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t hitpoints = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
    int32_t down = 0;
    if (hitpoints <= 0 || hitpoints == -2) {
        down = 1;
    }
    return down;
}

int32_t ssModelIsLoaded(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(object + 8) + 0x10);
    return !((*(uint32_t *)(model + 0x28) >> 23) & 1);
}

uint32_t ssWeaponIsEqual(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == value;
}

int32_t ssCheatIsEnabled(uint32_t cheat)
{
    extern uint32_t sf_gCheatInfo_alias[] __asm__("gCheatInfo");
    return (sf_gCheatInfo_alias[0] & (1 << cheat)) != 0;
}

/* SF2 port of the SF3 main-b script condition (no SYPHON.MAP counterpart) (player state byte == 10); name is a guess. */
uint32_t ssGabeIsActionMode10(void)
{
    extern SfAddress gPlayerInfo;
    return *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x10u) + 0xcu) == 10;
}

void ssGabeAddAmmo(weapon, clips) uint16_t weapon; int32_t clips;
{
    typedef struct SfWeaponAmmoView36 {
        uint8_t pad_00[12];
        uint8_t pickup_ammo_0c;
        uint8_t pickup_ammo_alt_0d;
        uint8_t pad_0e[22];
    } SfWeaponAmmoView36;
    extern SfWeaponAmmoView36 gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    void WeaponAdd();
    int32_t rounds;
    if (gWeaponInfo[(uint16_t)weapon].pickup_ammo_0c) {
        rounds = clips * gWeaponInfo[(uint16_t)weapon].pickup_ammo_0c;
    } else {
        rounds = clips * gWeaponInfo[(uint16_t)weapon].pickup_ammo_alt_0d;
    }
    WeaponAdd(gPlayerInfo, weapon, rounds);
}
