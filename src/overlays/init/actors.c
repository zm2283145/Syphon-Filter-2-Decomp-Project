#include "sf/recovered.h"

/* NPCInit: January SYPHON.MAP name. Resets the NPC activation, generator, pop and visibility globals and initialises
 * the five movement info records. */
void NPCInit(void) {
    extern int16_t D_8011F860;
    extern int16_t D_8011F870;
    extern int16_t D_8011F874;
    extern int8_t D_8011F880;
    extern int32_t D_8011F898;
    extern uint8_t D_8011F89C;
    extern int16_t D_8011F8C8[3];
    extern int16_t D_8011F8D8;
    extern int32_t D_801348DC[11];
    extern uint8_t D_801340E8[5][0x190];
    extern int8_t NPCEndActivationFlag;
    extern int8_t NPCNumActive;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int16_t aimID;
    extern int16_t bossSafeThreshold;
    extern int16_t generatedID;
    extern int16_t generatorSlotID;
    extern int32_t npcCluelessVisibilityOverride;
    extern int32_t npcCombatVisibilityOverride;
    extern int8_t npcDeathfallScreamFlag;
    extern void LOSOverride(int32_t a, int32_t b);
    extern void MovementInfoInit(void *m);
    int32_t i;
    { int32_t v = -1; for (i = 10; i >= 0; i--) { D_801348DC[i] = v; } }
    { int16_t v = -1; for (i = 2; i >= 0; i--) { D_8011F8C8[i] = v; } }

    NPCNumActive = 0;
    NPCEndActivationFlag = 0;
    aimID = -1;
    generatedID = -1;
    D_8011F898 = -0x28;
    generatorSlotID = -1;
    D_8011F870 = -1;
    D_8011F874 = -1;
    npcDeathfallScreamFlag = 0;
    D_8011F880 = 0;
    LOSOverride(0, -1);
    D_8011F89C = 0x8C;
    NPCPopRemoveID = -1;
    NPCPopAddID = -1;
    D_8011F860 = -1;
    bossSafeThreshold = 0x800;
    D_8011F8D8 = -1;
    for (i = 0; i < 5; i++) {
        MovementInfoInit(D_801340E8[i]);
    }
    npcCluelessVisibilityOverride = -1;
    npcCombatVisibilityOverride = -1;
}

void NPCInitData(void)
{
    extern uint8_t npcData_8013490C[];
    extern uint32_t npcSlots_801340D4[];
    extern uint8_t npcFlag_8011F8D0;
    extern int16_t npcIndex_8011F8AC;
    extern void InitCallee_800875C4(int32_t value);
    extern void InitCallee_800875D4(int32_t value);
    int16_t *first;
    int16_t *second;
    uint32_t *third;
    uint8_t *base;
    int32_t i;
    int16_t sentinel;
    uint8_t active;
    int32_t slotSentinel;
    i = 0;
    sentinel = -1;
    active = 2;
    base = npcData_8013490C;
    third = (uint32_t *)(base + 0x20);
    second = (int16_t *)(base + 0xC);
    first = (int16_t *)base;
    for (; i < 6; i++) {
        *first = sentinel;
        *second = 0;
        npcData_8013490C[0x18 + i] = active;
        *third = 0;
        ++third;
        ++second;
        ++first;
    }
    InitCallee_800875C4(0);
    InitCallee_800875D4(0);
    npcFlag_8011F8D0 = 0;
    npcIndex_8011F8AC = -1;
    slotSentinel = -1;
    for (i = 4; i >= 0; --i) {
        npcSlots_801340D4[i] = slotSentinel;
    }
}

void NPCDispatchInit(uint8_t *npc)
{
    extern void InitCallee_8015BB50(int16_t id, void *destination);
    extern SfAddress InitCallee_80025AD0(int32_t size);
    extern void InitCallee_8002D2B4(int16_t id, void *out);
    extern void InitCallee_80024D48(SfAddress data, int32_t option, void *out);
    extern void InitCallee_80078D5C(uint8_t *npc);
    extern uint8_t InitGlobal_8012A1D4;
    uint8_t local[0x1C];
    if (!*(SfAddress *)(npc + 0x1C)) {
        InitCallee_8015BB50(*(int16_t *)(npc + 2), &InitGlobal_8012A1D4);
        *(SfAddress *)(npc + 0x1C) = InitCallee_80025AD0(0x1C);
        InitCallee_8002D2B4(*(int16_t *)(npc + 2), local);
        InitCallee_80024D48(*(SfAddress *)(uintptr_t)(*(SfAddress *)(npc + 8) + 0xC), 0, local);
        npc[0x24] |= 0x40;
        InitCallee_80078D5C(npc);
        npc[0x25] = 0;
    }
    *(int32_t *)(npc + 4) = -1;
}

/* Claude overlay matcher round co10: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* ParticleInit: Particle system init: 40 particle groups (pool and update list), the second-camera particle buffer in multiplayer, resets the group pool, the 120 particles and all particle state words, creates the two point-source lights with their frames, posts the particle-ready message, fills the 32-entry cosine table and runs ParticleUpdateGlass. */
void ParticleInit(void)
{
    struct PGroup { int32_t f0; uint8_t pad04[0x1c]; int16_t f20; uint8_t pad22[6]; int16_t f28; uint8_t pad2a[2]; uint8_t f2c; uint8_t f2d; uint8_t f2e; uint8_t f2f; uint8_t f30; uint8_t pad31[11]; };
    struct PPart { uint32_t f0; uint8_t pad04[2]; int16_t f6; uint8_t pad08[0x6c]; };
    struct PLight { uint8_t pad00[0x2c]; SfAddress frame; uint8_t pad30[4]; };
    extern int16_t numGroups;
    extern struct PGroup *particleGroupPool;
    extern uint8_t *groupUpdateList;
    extern SfAddress camera2Particle;
    extern int16_t groupUpdateListIndex;
    extern int16_t D_8011F800;
    extern struct PPart D_8012FCBC[];
    extern struct PLight D_80133350[];
    extern int16_t D_8011F7C0;
    extern int16_t numActiveGroups;
    extern int16_t numActiveParticles;
    extern int16_t D_8011F7D0;
    extern uint32_t sf_particle_find_floor_override_8011f7c8;
    extern int16_t D_8011F83C;
    extern int8_t D_8011F7E4;
    extern int32_t fireLightGroup;
    extern int32_t prevFireLightGroup;
    extern int16_t particleTaserState;
    extern int32_t tracerGroup;
    extern int32_t shellGroup;
    extern int32_t D_8011F804;
    extern int8_t particleHotboxFlag;
    extern int8_t D_8011F82C;
    extern int8_t D_8011F828;
    extern int32_t D_80133304;
    extern int32_t D_80133300;
    extern int32_t particleWind;
    extern int8_t externalWindFlag;
    extern int32_t D_8011F7D4;
    extern int8_t D_8011F7E0;
    extern int16_t cosTable[];
    extern int32_t EGSFrameCreate(SfAddress *frame);
    extern void ParticleUpdateGlass(struct PGroup *pool);
    int32_t i;

    numGroups = 40;
    particleGroupPool = (struct PGroup *)EGSMemMalloc(numGroups * sizeof(struct PGroup));
    groupUpdateList = (uint8_t *)EGSMemMalloc(numGroups + 1);
    if (gMultiPlayerFlag != 0)
        camera2Particle = EGSMemMalloc(0x2D00);
    for (i = 0; i < numGroups; i++) {
        struct PGroup *g = &particleGroupPool[i];
        g->f2c = 0xFF;
        g->f2f = 0;
        g->f2d = 0;
        g->f2e = 0;
        g->f30 = i;
        g->f0 = 0;
        g->f28 = -1;
        g->f20 = 0;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[numGroups] = 0xFF;
    groupUpdateListIndex = 0;
    D_8011F800 = 0;
    for (i = 0; i < 120; i++) {
        D_8012FCBC[i].f6 = -0x8000;
        D_8012FCBC[i].f0 &= 0xF9FFFFFF;
    }
    D_8011F7C0 = 0;
    numActiveGroups = 0;
    numActiveParticles = 0;
    D_8011F7D0 = 0;
    sf_particle_find_floor_override_8011f7c8 = 0x80000001;
    D_8011F83C = 0;
    D_8011F7E4 = 0;
    fireLightGroup = 0;
    prevFireLightGroup = 0;
    particleTaserState = 0;
    tracerGroup = 0;
    shellGroup = 0;
    D_8011F804 = 0;
    particleHotboxFlag = 0;
    D_8011F82C = 0;
    D_8011F828 = 0;
    D_80133304 = 0;
    D_80133300 = 0;
    particleWind = 0;
    externalWindFlag = 0;
    D_8011F7D4 = 0;
    D_8011F7E0 = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((uint8_t *)&D_80133350[i]);
        EGSFrameCreate(&D_80133350[i].frame);
        EGSDisplayPointSourceFrame((uint32_t *)&D_80133350[i], D_80133350[i].frame);
        EGSDisplayPointSourceParams((uint8_t *)&D_80133350[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    for (i = 0; i < 32; i++)
        cosTable[i] = rcos(i << 7);
    ParticleUpdateGlass(particleGroupPool);
}

void TargetInit(void)
{
    extern uint8_t initArray_8012C94C[];
    extern SfAddress initOwner_8011F6E0;
    extern uint32_t initMarker_8011F614;
    extern uint16_t initResult_8011408E;
    int16_t sentinel = -1;
    int32_t offset = 0x38;
    uint16_t value;
    for (; offset >= 0; offset -= 8)
        *(int16_t *)(initArray_8012C94C + offset) = sentinel;
    value = *(uint16_t *)(uintptr_t)(initOwner_8011F6E0 + 0x4C);
    initMarker_8011F614 = 0;
    initResult_8011408E = value;
}

#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0xC4B8 (1,128 bytes): InitFunction_0C4B8. Placeholder offset name; no SF1/SF2
 * name is attested. Scrim setup: sets the camera's scrim flag depending on whether the level model is found,
 * then builds the thirteen DR_MOVE scrim primitives and their source rectangles and creates the scrim
 * animation. Fresh C from the SF3 disassembly. */
void InitFunction_0C254(uint8_t *camera)
{
typedef struct { int16_t x, y, w, h; } SfRect;
typedef struct { int16_t vx, vy; } SfDVec;
typedef struct { uint32_t tag; uint32_t code[5]; } SfDrMove;
typedef struct { void *next; int16_t flag; int16_t pad; SfDrMove prim; } SfScrimMove;

extern uint8_t *gLevData;
extern SfScrimMove mPMI[13];
extern SfRect D_8012A16C[13];
extern char D_80158C38[];
extern char D_80158C44[];
extern uint8_t *GameCameraCreateScrimAnim(uint8_t *camera, uint8_t *model);


    uint8_t *model = 0;
    uint8_t found = 0;
    uint8_t *anim;
    int i;
    SfScrimMove *m;

    if (camera == 0)
        return;
    for (i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            LevelGetModel((uint32_t)D_80158C38, (uint32_t *)&model);
            break;
        case 1:
            LevelGetModel((uint32_t)D_80158C44, (uint32_t *)&model);
            break;
        }
        if (model) {
            anim = GameCameraCreateScrimAnim(camera, model);
            ((uint8_t **)(camera + 0x1320))[i] = anim;
            found = 1;
            *(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) |= 0x20000000;
        }
    }
    if (found)
        GameCameraSetScrimFlag(camera, 1);
    else
        ((void (*)(void *, int))GameCameraSetScrimFlag)(camera, -1);
    if (*(int16_t *)(gLevData + 0x54)) {
        SfDVec vram, tex;

        vram.vx = *(int16_t *)(gLevData + 0x54);
        vram.vy = *(int16_t *)(gLevData + 0x56);
        tex.vx = *(int16_t *)(gLevData + 0x58);
        tex.vy = *(int16_t *)(gLevData + 0x5A);
        D_8012A16C[0].x = vram.vx;        D_8012A16C[0].y = vram.vy;        D_8012A16C[0].w = 1; D_8012A16C[0].h = 0x40;
        D_8012A16C[1].x = vram.vx + 0x3F; D_8012A16C[1].y = vram.vy + 0x40; D_8012A16C[1].w = 1; D_8012A16C[1].h = 0x40;
        D_8012A16C[2].x = vram.vx;        D_8012A16C[2].y = vram.vy + 0x40; D_8012A16C[2].w = 1; D_8012A16C[2].h = 0x40;
        D_8012A16C[3].x = vram.vx;        D_8012A16C[3].y = vram.vy + 0x80; D_8012A16C[3].w = 1; D_8012A16C[3].h = 0x40;
        D_8012A16C[4].x = vram.vx + 0x3F; D_8012A16C[4].y = vram.vy + 0xC0; D_8012A16C[4].w = 1; D_8012A16C[4].h = 0x40;
        D_8012A16C[5].x = vram.vx;        D_8012A16C[5].y = vram.vy + 0xC0; D_8012A16C[5].w = 1; D_8012A16C[5].h = 0x40;
        for (i = 0; i < 6; i++) {
            SetDrawMove((SfDrawMove24View *)&mPMI[i].prim, (const SfRectangleWords8View *)&D_8012A16C[i], tex.vx + i, tex.vy);
            m = &mPMI[i];
            m->flag = 1;
            m->next = 0;
        }
        D_8012A16C[6].x = vram.vx + 1; D_8012A16C[6].y = vram.vy; D_8012A16C[6].w = 0x3F; D_8012A16C[6].h = 0x100;
        SetDrawMove((SfDrawMove24View *)&mPMI[6].prim, (const SfRectangleWords8View *)&D_8012A16C[6], vram.vx, vram.vy);
        mPMI[6].flag = 1;
        mPMI[6].next = 0;
        for (i = 7; i < 13; i++) {
            int16_t x = tex.vx - 7;

            D_8012A16C[i].x = x + i;
            D_8012A16C[i].y = tex.vy;
            D_8012A16C[i].w = 1;
            D_8012A16C[i].h = 0x40;
        }
        SetDrawMove((SfDrawMove24View *)&mPMI[7].prim, (const SfRectangleWords8View *)&D_8012A16C[7], vram.vx + 0x3F, vram.vy + 0x40);
        mPMI[7].flag = 1;
        mPMI[7].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[8].prim, (const SfRectangleWords8View *)&D_8012A16C[8], vram.vx + 0x3E, vram.vy + 0x40);
        mPMI[8].flag = 1;
        mPMI[8].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[9].prim, (const SfRectangleWords8View *)&D_8012A16C[9], vram.vx + 0x3F, vram.vy);
        mPMI[9].flag = 1;
        mPMI[9].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[10].prim, (const SfRectangleWords8View *)&D_8012A16C[10], vram.vx + 0x3F, vram.vy + 0xC0);
        mPMI[10].flag = 1;
        mPMI[10].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[11].prim, (const SfRectangleWords8View *)&D_8012A16C[11], vram.vx + 0x3E, vram.vy + 0xC0);
        mPMI[11].flag = 1;
        mPMI[11].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[12].prim, (const SfRectangleWords8View *)&D_8012A16C[12], vram.vx + 0x3F, vram.vy + 0x80);
        mPMI[12].flag = 1;
        mPMI[12].next = 0;
        GameCameraSetScrimFR(camera, 1);
    } else {
        GameCameraSetScrimFR(camera, 0);
    }
}

void InitFunction_0C6B4(uint8_t *object)
{
    extern int32_t initAllocLength_8011F24C;
    extern int32_t initAllocBytes_8011F250;
    int32_t bytes = initAllocLength_8011F24C;
    if (bytes) {
        SfAddress first;
        SfAddress second;
        initAllocBytes_8011F250 = ((bytes + 31) / 32) * 4;
        first = EGSMemMalloc(initAllocBytes_8011F250);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x540) = first;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x540), 0, initAllocBytes_8011F250);
        second = EGSMemMalloc(initAllocBytes_8011F250);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x544) = second;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x544), 0, initAllocBytes_8011F250);
    }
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
