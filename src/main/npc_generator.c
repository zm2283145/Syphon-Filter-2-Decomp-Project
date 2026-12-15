#include "sf/recovered.h"

void NPCGeneratorDeactivateNPCsImmediate(int generator)
{
    extern short generatedID;
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray");
    extern int npcGetActive(int start, int kind);
    extern int NPCGetGeneratorIndex(int npc);
    extern void NPCDeactivateImmediate(int npc);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int npc;

    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            NPCDeactivateImmediate(npc);
        }
    }
    if (generatedID >= 0 && NPCGetGeneratorIndex(generatedID) == generator) {
        NPCAbortGenerator(gGobjArrayFar[0][generatedID]);
    }
}

void NPCSetGeneratorMaxActive(uint32_t index, uint32_t limit)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    index = (index << 4) + (uint32_t)sf_npc_generator_table_8011f5b8;
    *(uint32_t *)index = (*(uint32_t *)index & 0xffffc7ffu) | ((limit & 7u) << 11);
}

void NPCSetGeneratorForceFlag(uint32_t index, uint32_t flag)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    index = (index << 4) + (uint32_t)sf_npc_generator_table_8011f5b8;
    *(uint32_t *)index = (*(uint32_t *)index & 0xffffbfffu) | ((flag & 1u) << 14);
}

short NPCFindGobjIDForGenerator(void)
{
    extern short npcGenSlotInc;
    extern short generatorSlotID;
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray+0");
    int i;
    for (i = 0; i < 5; i++) {
        uint8_t *gobj;
        if (++npcGenSlotInc >= 5)
            npcGenSlotInc = 0;
        gobj = gGobjArrayFar[0][generatorSlotID + npcGenSlotInc];
        if (!(**(int **)(gobj + 28) & 0x80))
            return *(short *)(gobj + 2);
    }
    return -1;
}

int NPCGetGeneratorSinglePointPath(int generator)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo+0");
    int result = -1;
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int count = info[4];
    int i;
    for (i = 0; i < count; i++) {
        int8_t *point = (*(int8_t ***)(info + 8))[i];
        if (point[8] <= 0 && point[9] <= 0 && point[10] <= 0) {
            result = i;
            break;
        }
    }
    return result;
}

int32_t NPCFindGeneratorPath(int32_t generator, int32_t exclude)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo");
    extern int16_t generatorSlotID;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int32_t count = info[4];
    int32_t start = rand() % count;
    int32_t i, j, path, data;

    for (i = 0; i < count; i++) {
        path = i + start;
        if (path >= count)
            path -= count;
        if (path == exclude)
            continue;
        data = (*(int32_t **)(info + 8))[path];
        for (j = 0; j < 5; j++) {
            int32_t id = generatorSlotID + j;
            if (*(int16_t *)(*(uint8_t **)((uint8_t *)gGobjArrayFar[0][id] + 24) + 8) > 0
                && *(int32_t *)(gameObjectsInfoFar[0] + id * 76 + 44) == data)
                path = -1;
        }
        if (path >= 0)
            return path;
    }
    return -1;
}

int32_t NPCCreateGenerator(uint8_t *gen, int32_t id, int32_t path, int32_t variant)
{
    typedef struct {
        int32_t model;
        int32_t pad04[8];
        int32_t flags;
        int16_t state;
        uint8_t kind, pad2B;
        int32_t pathValue;
        int32_t pad30[7];
    } GameObjectInfo;
    extern uint8_t *gameObjectsModelInfo;
    extern int16_t level;
    extern uint16_t levelGenHitpoints[];
    extern void EGSAnimHMDLinkModel(int32_t, int32_t);
    extern void sf_func_80078D5C(uint8_t *);
    uint8_t *gobj;
    int32_t pathValue;
    int32_t model;
    GameObjectInfo *info;
    uint8_t *anim;
    uint16_t hp;
    register uintptr_t objSlot __asm__("$8");
    register uintptr_t pathSlot __asm__("$6");
    register uint8_t *modelSlot __asm__("$3");
    uintptr_t paths;
    register uintptr_t index __asm__("$17");
    uintptr_t infoOffset;

    objSlot = (uintptr_t)gGobjArray;
    index = id * 4;
    pathSlot = path * 4;
    paths = *(uintptr_t *)(gen + 8);
    objSlot = index + objSlot;
    pathSlot += paths;

    /* Keep the three table addresses live while computing the record offset. */
    __asm__("" : "=r"(index) : "0"(index));
    modelSlot = (*(uint8_t **)(gen + 12)) + variant;
    __asm__("" : "=r"(objSlot), "=r"(pathSlot), "=r"(modelSlot)
                : "0"(objSlot), "1"(pathSlot), "2"(modelSlot));
    /* Scale the four-byte slot index to the 76-byte object record. */
    infoOffset = ((index + id) * 4 - id) * 4;
    info = (GameObjectInfo *)(infoOffset + (uintptr_t)gameObjectsInfo);
    gobj = (uint8_t *)(uintptr_t)*(unsigned *)objSlot;
    pathValue = *(int32_t *)pathSlot;
    model = *modelSlot;
    info->state = 99;
    info->model = model;
    info->pathValue = pathValue;
    info->flags = (*(uint16_t *)(gen + 2)) & 0x7FFF;

    EGSAnimHMDLinkModel(*(int32_t *)(gobj + 8), *(int32_t *)(gameObjectsModelInfo + model * 0x14 + 8));
    ((GameObjectInfo *)(infoOffset + (uintptr_t)gameObjectsInfo))->kind = *(uint16_t *)(gameObjectsModelInfo + model * 0x14);

    anim = *(uint8_t **)(gobj + 0x18);
    hp = levelGenHitpoints[level];
    *(uint16_t *)(anim + 6) = hp;
    *(uint16_t *)(anim + 8) = hp;
    sf_func_80078D5C(gobj);
    **(int32_t **)(gobj + 0x1C) |= 4;
    gobj[0x27] &= 0xFD;
    GSActivateGameObject(gobj);
    return 1;
}

/* ===== NPCGenerate (SF2 0x8008073C) ===== */
/* NPCGenerate: spawns an NPC from generator `id` when the active count is below the level and generator limits.
 * Picks a free gobj slot and a path point (forced when the generator flag 0x4000 is set, the tick is under 100,
 * or the single-point path is near the player); rejects on-screen spawn points close to the player; on
 * NPCCreateGenerator success records generatedID/generatedIDTick and the genData slot. Name from the SF2
 * prototype SYPHON.MAP (0x8007CAAC). */
typedef struct { int32_t vx, vy, vz; } SfNgVec3; typedef struct { int16_t x, y, z; } SfNgSVec3; typedef struct { uint32_t flags; uint8_t b4, b5, b6, b7; SfNgSVec3 **points; int32_t pad; } SfNgSpawnZone; typedef struct { uint8_t zone, point, variant, pad; } SfNgSpawnSlot; typedef struct { uint8_t pad[0xE]; int16_t dist; } SfNgAI; typedef struct { uint8_t pad[0x1C]; SfNgAI *ai; } SfNgGobj; extern SfNgGobj **sfNgGobjs __asm__("gGobjArray"); extern SfNgSpawnZone *generatorInfo; extern uint32_t gExeTick; extern uint8_t *gLevData; extern uint32_t generatedIDTick; extern int16_t generatedID; extern int16_t generatorSlotID; extern uint8_t NPCNumActive; extern uint8_t *gPlayerInfo; extern SfNgVec3 D_801333D4; extern SfNgVec3 D_801333E4; typedef struct { SfNgVec3 v; int32_t pad; } SfNgPcPos; extern SfNgPcPos pcPos; extern SfNgSpawnSlot genData[]; extern void EGSDisplayTransformWorldPointToScreen(SfNgVec3 *pos, int32_t a, SfNgVec3 *out); extern void sfNgFuzzyDist(SfNgVec3 *a, SfNgVec3 *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); extern int32_t NPCFindGobjIDForGenerator(int32_t count, uint32_t flags); extern int32_t NPCGetGeneratorSinglePointPath(int32_t zone); extern int32_t NPCFindGeneratorPath(int32_t zone, int32_t near); extern int32_t NPCCreateGenerator(SfNgSpawnZone *zone, int32_t npc, int32_t point, int32_t variant); extern void NPCRemoveDead(int32_t count, uint32_t flags); extern int rand(void); int32_t NPCGenerate(int32_t id)
{
    int32_t result = -1;
    SfNgSpawnZone *zone = &generatorInfo[id];
    int32_t count = NPCNumActive;
    int32_t force = gExeTick < 100;
    uint32_t flags = zone->flags;
    int32_t npc;
    int32_t point;
    int32_t near;
    int32_t variant;
    SfNgSVec3 *p;
    SfNgVec3 pos;
    int32_t dist;
    int32_t slot;

    force |= (flags >> 14) & 1;

    if (count < *(int16_t *)(gLevData + 0x52) && count < (int32_t)((flags >> 11) & 7)) {
        npc = NPCFindGobjIDForGenerator(count, flags);
        if (npc >= 0) {
            near = NPCGetGeneratorSinglePointPath(id);
            if (near >= 0) {
                pos.vx = zone->points[near]->x;
                pos.vy = zone->points[near]->y;
                pos.vz = zone->points[near]->z;
                sfNgFuzzyDist(&pos, &pcPos.v, &dist);
                if (dist < 0x8C0)
                    force = 1;
                if (!force)
                    goto end;
            }
            point = NPCFindGeneratorPath(id, near);
            if (point >= 0) {
                p = zone->points[point];
                D_801333D4.vx = p->x;
                D_801333D4.vy = p->y;
                D_801333D4.vz = p->z;
                sfNgFuzzyDist(&D_801333D4, &pcPos.v, &dist);
                EGSDisplayTransformWorldPointToScreen(&D_801333D4, **(int32_t **)(*(uint8_t **)(gPlayerInfo + 0x20) + 0xE0), &D_801333E4);
                if (force || dist >= 0x641 || near >= 0 || D_801333E4.vz <= 0 || (uint32_t)(D_801333E4.vx + 200) >= 0x311) {
                    variant = rand() % zone->b5;
                    if (NPCCreateGenerator(zone, npc, point, variant)) {
                        slot = npc - generatorSlotID;
                        sfNgGobjs[npc]->ai->dist = dist;
                        generatedID = npc;
                        generatedIDTick = gExeTick;
                        genData[slot].zone = id;
                        genData[slot].point = point;
                        genData[slot].variant = variant;
                        NPCNumActive++;
                        result = npc;
                    }
                }
            }
        }
    } else {
        NPCRemoveDead(count, flags);
    }
end:
    return result;
}

void NPCAbortGenerator(uint8_t *gobj)
{
    extern short generatedID;
    extern unsigned char NPCNumActive;
    extern uint8_t *gameObjectsInfo_l[3] __asm__("gameObjectsInfo");
    extern void GSDeactivateGameObject_l(uint8_t *gobj) __asm__("GSDeactivateGameObject");
    if (generatedID == *(short *)(gobj + 2)) {
        gobj[39] |= 2;
        NPCNumActive--;
        GSDeactivateGameObject_l(gobj);
        *(int *)(gameObjectsInfo_l[0] + generatedID * 76 + 44) = 0;
        {
            uint8_t *brain = *(uint8_t **)(gobj + 24);
            generatedID = -1;
            *(short *)(brain + 8) = -1;
        }
    }
}

/* NPCCheckGenerators: aborts the last generated NPC after 5 ticks, returns 0 while a generation or NPC pop add/remove is pending; walks the player sector and its neighbour list (alternating direction each spawn) and fires the first enabled generator (bit 0x8000 with a non-zero count) for which NPCGenerate succeeds. Port of the SF3 matcher's reconstruction (claude/sf3-match-main); generatedIDTick, direction and generatorActivationList are the SF2 data words 0x8011F898, 0x8011F8A4 and 0x8011F58C */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][16]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("D_8011F58C");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t **sfGenGobjs[] __asm__("gGobjArray");
    extern uint8_t **sfGenPlayerCamera[] __asm__("gPlayerCameraF8");
#define SF_GEN_GABE (*(int16_t *)(sfGenPlayerCamera[0][0] + 0x1A0))
#define SF_GEN_GET_SECTOR(id) ((id) < sfGenSectorCount[0] && (id) >= 0 ? sfGenTerrSector[0] + (id) * 64 : 0)
    extern int16_t generatedID;
    extern uint32_t generatedIDTick __asm__("D_8011F898");
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint8_t direction __asm__("D_8011F8A4");
    extern int32_t NPCGenerate(int32_t generator);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    uint32_t w;
    uint8_t *gen;

    if (generatedID >= 0 && sfGenExeTick[0] - generatedIDTick >= 5) {
        NPCAbortGenerator(sfGenGobjs[0][generatedID]);
    }
    if (generatedID >= 0) {
        return 0;
    }
    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        return 0;
    }
    tried = 0;
    i = 0;
    cnt = sfGenSectorCount[0];
    terr = sfGenTerrSector[0];
    adj = ((SfGenLevel *)sfGenLevData[0])->adj[SF_GEN_GABE];
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 64) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &sfGenActivation[0][sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = sfGenInfo[0] + g * 16;
                w = *(uint32_t *)gen;
                tried |= bit;
                if ((w & 0x8000) && (w & 0x7FF) && NPCGenerate(g) >= 0) {
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
#undef SF_GEN_GABE
#undef SF_GEN_GET_SECTOR
}

int NPCDeactivateGenerated(char *gobj)
{
    int deactivated = 0;
    if (**(int **)(gobj + 8)) {
        GSDeactivateGameObject((const uint8_t *)gobj);
        deactivated = 1;
    }
    return deactivated;
}

void npcInitGenerator(int index)
{
    extern char *generatorInfo[];
    unsigned int *p = (unsigned int *)(generatorInfo[0] + index * 16);
    *p = (*p & ~0x3800 | 0x2800) & ~0x4000;
}

void NPCInitTerrainGenerator(int index)
{
    struct generator { unsigned int flags; int pad[3]; };
    extern struct generator *generatorInfo;
    extern void npcInitGenerator(int);
    npcInitGenerator(index);
    generatorInfo[index].flags |= 0x8000;
}

void NPCInitHotBoxGenerator(int index)
{
    struct generator { unsigned int flags; int pad[3]; };
    extern struct generator *generatorInfo;
    extern void npcInitGenerator(int);
    npcInitGenerator(index);
    generatorInfo[index].flags &= ~0x8000;
}

void NPCDisableGenerator(uint32_t index)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    uint32_t mask = 0xffff7fff;
    uint32_t base = (uint32_t)sf_npc_generator_table_8011f5b8;
    index = (index << 4) + base;
    *(uint32_t *)index &= mask;
}

void NPCEnableGenerator(int index)
{
    extern char *generatorInfo[];
    unsigned int *p = (unsigned int *)(generatorInfo[0] + index * 16);
    unsigned int v = *p;
    if (v & 0x7ff)
        *p = v | 0x8000;
}

/* NPCTryToDeactivate: Picks the lowest-priority active NPC that is out of view (or any when forced) and deactivates it, rate-limited by tick. */
void NPCTryToDeactivate(int32_t force, int32_t id)
{
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerCameraF8_l[] __asm__("gPlayerCameraF8");
    extern uint32_t deactivatedIDTick;
    extern int16_t generatedID;
    extern uint32_t D_8011F898;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    extern uint8_t sf_func_800777FC(int32_t id);
    extern uint8_t EGSDisplayHMDInActiveSector(uint8_t *camera, uint8_t *frame);
    extern void NPCDeactivateImmediate(int32_t id);
    uint32_t tick = gExeTick_l[0];
    int32_t player = **(int16_t **)(gPlayerInfo_l[0] + 20);
    int32_t best = 0;
    uint8_t *bestG;
    int32_t n;
    uint8_t *g;

    bestG = 0;
    if (tick - deactivatedIDTick < 6)
        return;
    if (generatedID >= 0 && tick - D_8011F898 < 21)
        return;
    for (n = npcGetActive(0, 5); n >= 0; n = npcGetActive(-1, 5)) {
        uint32_t *info;
        int32_t score;

        g = ((uint8_t **)gGobjArray_l[0])[n];
        info = *(uint32_t **)(g + 28);
        if (g[39] & 1)
            continue;
        if (sf_func_800777FC(n) && !(*info & 4))
            continue;
        if (!force && !(*info & 4)
            && (*(int16_t *)(*(uint8_t **)(g + 24) + 8) != -1 || g[38] == 17
                || (*(uint8_t **)(g + 8))[8] & 0x40)
            && EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8)))
            continue;
        if (n == player)
            continue;
        score = (int16_t)((int16_t *)info)[7];
        if (*info & 4)
            score += 100;
        if (!EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8))) {
            score += 1000000;
        } else {
            if (g[38] != 17 && !((*(uint8_t **)(g + 8))[8] & 0x40))
                score += 100000;
            if (*(int16_t *)(*(uint8_t **)(g + 24) + 8) == -1)
                score += 10000;
            if (!(*info & 0x40))
                score += 1000;
        }
        if (best < score) {
            best = score;
            bestG = g;
        }
    }
    if (bestG) {
        uint16_t rid = *(uint16_t *)(bestG + 2);

        NPCPopAddID = id;
        NPCPopRemoveID = rid;
        deactivatedIDTick = gExeTick_l[0];
        NPCDeactivateImmediate((int16_t)rid);
    } else {
        uint8_t *self = ((uint8_t **)gGobjArray_l[0])[id];

        if (!(self[39] & 1) && !sf_func_800777FC(id))
            self[39] |= 2;
    }
}

void NPCRemoveDead(void)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern int npcGetActive(int, int);
    extern void NPCDeactivateGenerated(uint8_t *npc);
    int32_t oldest = 0;
    uint8_t *victim = 0;
    int32_t id;

    for (id = npcGetActive(0, 5); id >= 0; id = npcGetActive(-1, 5)) {
        uint8_t *npc = (uint8_t *)gGobjArray[id];
        uint8_t *ai;
        int32_t age;
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) != -1)
            continue;
        if (npc[38] == 17)
            continue;
        if ((*(uint8_t **)(npc + 8))[8] & 0x40)
            continue;
        if (id == **(int16_t **)(gPlayerInfo[0].gobj + 20))
            continue;
        ai = *(uint8_t **)(npc + 28);
        age = *(int16_t *)(ai + 14);
        if (*(uint32_t *)ai & 4)
            age += 100;
        if (oldest < age) {
            oldest = age;
            victim = npc;
        }
    }
    if (victim) {
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(victim + 28) + 8) + 36) &= 0xffe0ffff;
        if (**(uint32_t **)(victim + 28) & 4)
            NPCDeactivateGenerated(victim);
        else
            victim[39] |= 2;
    }
}

int NPCActivationOK(int id)
{
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint32_t deactivatedIDTick;
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t NPCNumActive;
    extern uint8_t NPCEndActivationFlag;
    extern int16_t generatedID;
    extern uint8_t *gLevData_l[] __asm__("gLevData");
    extern void LevelGetPathInfo_l(int id, int32_t *a, int32_t *path) __asm__("LevelGetPathInfo");
    extern void NPCTryToDeactivate_l(int a, int id) __asm__("NPCTryToDeactivate");
    int ok = 1;
    uint8_t *g;
    uint8_t numActive;
    int32_t info;
    int32_t path;

    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        if (NPCPopAddID != id && gExeTick_l[0] - deactivatedIDTick < 5) {
            return 0;
        }
        NPCPopAddID = -1;
    }
    g = (*(uint8_t ***)gGobjArray_l)[id];
    if (**(uint32_t **)(g + 28) & 8) {
        return 1;
    }
    numActive = NPCNumActive;
    LevelGetPathInfo_l(id, &info, &path);
    if (path != 0) {
        if (NPCEndActivationFlag) {
            return 0;
        }
        if (generatedID == id) {
            generatedID = -1;
        } else {
            int16_t n = *(int16_t *)(*(uint8_t **)(g + 24) + 8);
            if (!(n > 0 || n == -2)) {
            deny:
                g[39] |= 2;
                return 0;
            }
            if (numActive >= *(int16_t *)((*(uint8_t **)gLevData_l) + 82)) {
                if (NPCPopRemoveID < 0) {
                    NPCTryToDeactivate_l(0, id);
                }
                ok = 0;
            }
        }
    } else {
        goto deny;
    }
    if (ok && !(**(uint32_t **)(g + 28) & 4)) {
        NPCNumActive++;
    }
    return ok;
}

/* NPCIncapacitate: SYPHON.MAP name. Knocks the NPC out: clears its active bit, plays action 45, clears its AI state bits
 * 16-20, resets its target and LOS sighting, and removes its collision box if it has one (+28 state bit 0x8000). */
void NPCIncapacitate(int32_t id)
{
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void NPCSetLOSFirstSeen_l(uint8_t *gobj, int32_t seen) __asm__("NPCSetLOSFirstSeen");
    extern void CobjRemoveCollisionBoxGobj_l(uint8_t *gobj) __asm__("CobjRemoveCollisionBoxGobj");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    gobj[39] &= ~1;
    CASRequestAction_l(*(int16_t *)(gobj + 2), 45);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 46) = -1;
    **(int16_t **)(gobj + 20) = -1;
    NPCSetLOSFirstSeen_l(gobj, 0);
    if (**(uint32_t **)(gobj + 28) & 0x8000) {
        CobjRemoveCollisionBoxGobj_l(gobj);
        **(uint32_t **)(gobj + 28) &= ~0x8000;
    }
}
