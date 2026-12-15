#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* ARENA1.OVL +0x90 = first arena1.text routine, Arena1Init in the map.
 * Prototype arena1.bss holds mRandXAFlags then mDeadGobj; retail adds one
 * word before them (AUTHORED name arena1Word_8014C9A8). */
void Arena1Init(void)
{
    extern int32_t arena1Word_8014C9A8;
    extern int32_t mRandXAFlags;
    extern int32_t mDeadGobj;
    arena1Word_8014C9A8 = 0;
    mRandXAFlags = 0;
    mDeadGobj = -1;
    SysSoundSetExciteConstant(100);
}

/* ARENA1.OVL. The offsets for the voice flags, dead actor and last
 * spawn are inferred from their retail uses. The Disc 8 SYPHON.MAP
 * provides the MultiPlayer names, with different prototype addresses. */
void MultiPlayerTrashTalk(uint8_t *actor)
{
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern uint8_t gGameOptionFlags[];
    extern int32_t arenaVoiceBase[];
    extern uint32_t arenaVoiceFlags;
    extern int rand(void);
    extern void SysPlayXA(int32_t, int32_t, int32_t, int32_t, int32_t);
    int player;
    register int first __asm__("$19");
    register int count __asm__("$17");
    int shift, line, i;
    register int attempts __asm__("$16");
    register int voice __asm__("$20");

    if (actor != gPlayerInfo)
        player = actor == sf_gPlayer2Info ? 1 : -1;
    else player = 0;
    {
        register int option __asm__("$3") = gGameOptionFlags[player * 68];
        voice = arenaVoiceBase[option];
    }
    shift = !player << 4;
    attempts = 0;
    if (voice == -1 || rand() % 100 < 35) return;
    count = 11;
    line = rand() % count;
    first = 0;

    if (arenaVoiceFlags & (1u << (line + shift))) {
        int limit = 11;
        do {
            int next = line + 1;
            __asm__ ("" : "=r"(next) : "0"(next));
            line = next;
            if (line > limit) line = first;
            if (attempts++ >= count) {
                for (i = 0; i < count; i++)
                    arenaVoiceFlags &= ~(1u << (first + i + shift));
                attempts = 0;
                line = 0;
            }
        } while (arenaVoiceFlags & (1u << (line + shift)));
    }
    arenaVoiceFlags |= 1u << (line + shift);
    SysPlayXA(voice + line, 0, 0, 0, 80);
}

void MultiPlayerFindSpawnPoint(uint8_t *actor, uint8_t *other)
{
    extern int32_t gLevelGameObjCount, arenaPreviousSpawn;
    extern void ObjectIDGetPosition(int16_t, SfOffset4 *);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(SfOffset4 *, SfOffset4 *, int32_t *);
    extern void ObjectTeleportPlayer(uint8_t *, int32_t, int32_t, int32_t);
    extern int printf(const char *, ...);
    extern const char arenaDistanceFormat[];
    int32_t candidates[20];
    SfOffset4 origin, point;
    int32_t values[4];
    int count = 0, i;
    register int best __asm__("$21");
    register int selected __asm__("$19");
    origin = **(SfOffset4 **)(other + 12);
    for (i = 0; i < gLevelGameObjCount; i++) {
        uint8_t *record = gameObjectsInfo + i * 76;
        if (!record[42] || (record[42] == 91 && *(int32_t *)(record + 48) == -1))
            candidates[count++] = i;
    }
    best = 0;
    selected = 0;
    for (i = 0; i < count; i++) {
        int32_t d, scaled, weight;
        register int bonus __asm__("$5");
        ObjectIDGetPosition(candidates[i], &point);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&origin, &point, values);
        d = values[0];
        /* Retail computes this excess even though the score uses the full distance. */
        bonus = 0;
        if (d > 1600) bonus = d - 1600;
        __asm__ ("" : "=r"(d) : "0"(d), "r"(bonus));
        if (arenaPreviousSpawn != candidates[i]) scaled = d * 100;
        else scaled = 0;
        weight = scaled + *(volatile int *)values;
        __asm__ volatile ("" : "=r"(weight) : "0"(weight) : "memory");
        printf(arenaDistanceFormat, values[0], weight);
        if (weight > best) {
            best = weight;
            selected = candidates[i];
        }
    }
    ObjectTeleportPlayer(actor, selected, 666, 1);
    arenaPreviousSpawn = selected;
}

void MultiPlayerCheckInterfacesOff(void)
{
    extern uint32_t gInterface[];
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void GameSysEOL(int32_t);
    int32_t count = 0, i;
    for (i = 0; i < 2; i++) {
        uint32_t interface = gInterface[i];
        if (*(int32_t *)(interface + 100) != 11) {
            count++;
            InterfaceSetMode(interface, 11);
            InterfaceSetDoneCallback(interface, (SfAddress)MultiPlayerCheckInterfacesOff);
        }
    }
    if (!count) {
        (*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 32) + 220))[20] = 0;
        (*(uint8_t **)(*(uint8_t **)(sf_gPlayer2Info + 32) + 220))[20] = 0;
        GameSysEOL(0);
    }
}

/* AUTHORED name. Queued as a display interrupt by MultiPlayerDoDeath. */
void SF2Mission_ArenaResetCamera(uint8_t *actor)
{
    (*(int16_t **)(actor + 24))[3] = 600;
    (*(int16_t **)(actor + 24))[4] = 150;
    (*(int16_t **)(actor + 24))[7] = 0;
    **(uint32_t **)(actor + 20) |= 0x10000;
    EGSCameraSetReferenceAnim(**(uint8_t ***)(*(uint8_t **)(actor + 32) + 224),
                              *(uint32_t **)(actor + 8));
}

/* AUTHORED name. Called after the actor respawns. */
void SF2Mission_ArenaRestoreSliding(uint8_t *actor)
{
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void CollisionGobjAllowSlidingFlag(uint8_t *, int32_t);
    if (actor) {
        if (*(uint8_t **)(actor + 12) && *(int32_t *)(*(uint8_t **)(actor + 12) + 352))
            CollisionGobjAllowSlidingFlag(actor, 1);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info) {
            int32_t *info = *(int32_t **)(actor + 32);
            info[332] = -1;
            info[333] = -1;
            info[334] = -1;
        }
    }
}

void MultiPlayerDoDeath(void)
{
#define INFO(a) (*(uint8_t **)((a) + 32))
#define STATS(a) (*(int32_t **)(INFO(a) + 0x52c))
#define CONTROLS(a) (*(uint8_t **)(INFO(a) + 220))
#define CAMERA(a) (*(uint8_t **)(INFO(a) + 224))
#define UI(a) (*(uint32_t *)(INFO(a) + 216))
#define ID(a) (*(int16_t *)((a) + 2))
    extern uint8_t *arenaDeadActor, *gPlayerInfo, *sf_gPlayer2Info;
    extern uint8_t *sf_mp_interface_80114a74, *gLevData2;
    typedef struct { uint32_t flags, pad[7], wins, pad2[8]; } Opt;
    typedef struct { uint8_t pad[0x52c]; int32_t *stats; uint8_t tail[44]; } Slot;
    typedef struct { uint8_t base, pad, count, mode, rest[32]; } Ammo;
    extern Ammo gWeaponPickupAmmo[];
    extern Opt gGameOptionFlags[];
    extern Slot arenaSlots[] __asm__("gPlayerInfo");
    extern uint8_t arenaWinLimit;
    extern const char arenaScoreFormat[];
    extern uint32_t TextReplaceString(uint32_t, char *);
    extern void MultiPlayerCheckInterfacesOff(void);
    extern void CASReset(int32_t);
    extern void SF2Mission_ArenaResetCamera(uint8_t *);
    extern void GameCameraResetModeToDefault(uint8_t *, int32_t);
    extern void JoystickInfoReset(int32_t);
    extern void WeaponDrop(uint8_t *, int32_t);
    extern void WeaponSetAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponAdd(uint8_t *, int32_t, int32_t);
    extern void PlayerCASInit(uint8_t *, int32_t);
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void InterfaceWeaponChange(uint32_t);
    extern void MultiPlayerFindSpawnPoint(uint8_t *, uint8_t *, int32_t);
    extern void MultiPlayerTrashTalk(uint8_t *, int32_t);
    extern void sf_func_8003A478(uint8_t *);
    extern void SF2Mission_ArenaRestoreSliding(uint8_t *);
    uint8_t *actor, *other, *scoreboard;
    register uint8_t *inventory __asm__("$17");
    int scoreIndex;
    int first, elapsed, i, id, weapon;
    char score[32];

    if (!arenaDeadActor) return;
    {
        register uint8_t *one __asm__("$2") = gPlayerInfo;
        actor = arenaDeadActor;
        __asm__ ("" : "=r"(one) : "0"(one), "r"(actor));
        other = one;
    }
    first = actor == other;
    if (first) other = sf_gPlayer2Info;
    {
        register int mask __asm__("$4") = ~256;
        uint8_t *aInfo = INFO(actor);
        uint8_t *bInfo = INFO(other);
        register uint8_t *board __asm__("$7") = sf_mp_interface_80114a74;
        int start;
        /* Capture both player records before reading the timer. */
        __asm__ ("" : : "r"(aInfo), "r"(bInfo));
        start = (*(int32_t **)(aInfo + 0x52c))[4];
        elapsed = *gSystemTick - start;
        (*(int32_t **)(bInfo + 0x52c))[5]++;
        gGameOptionFlags[!first].flags &= mask;
        __asm__ ("" : "=r"(board) : "0"(board));
        scoreboard = board;
    }
    if (elapsed && (!STATS(actor)[3] || elapsed < STATS(actor)[3]))
        STATS(actor)[3] = elapsed;
    STATS(actor)[4] = *gSystemTick;
    for (scoreIndex = 0; scoreIndex < 2; scoreIndex++) {
        int32_t value = arenaSlots[scoreIndex].stats[5];

        if (value > 999) value = 999;
        sprintf(score, arenaScoreFormat, value);
        ((uint32_t *)(scoreboard + 0x2d8))[scoreIndex] =
            TextReplaceString(((uint32_t *)(scoreboard + 0x2d8))[scoreIndex], score);
        __asm__ volatile ("" : : : "memory");
        if (arenaWinLimit && value >= arenaWinLimit) {
            ++gGameOptionFlags[scoreIndex].wins;
            CONTROLS(other)[20] = 1;
            InterfaceSetMode(UI(other), 11);
            InterfaceSetDoneCallback(UI(other), (SfAddress)MultiPlayerCheckInterfacesOff);
            arenaDeadActor = 0;
            return;
        }
    }
    CASReset(ID(actor));
    EGSDisplayQueueInterrupt((SfAddress)SF2Mission_ArenaResetCamera, 1, (uint32_t)actor);
    EGSCameraSetReferenceAnim(*(uint8_t **)CAMERA(actor), *(uint32_t **)(actor + 8));
    CONTROLS(actor)[21] = 0;
    CONTROLS(other)[21] = 0;
    GameCameraResetModeToDefault(CAMERA(actor), 1);
    if (actor != gPlayerInfo) id = actor == sf_gPlayer2Info ? 1 : -1;
    else id = 0;
    JoystickInfoReset(id);
    inventory = INFO(actor) + 60;
    {
        int equipped = *(int32_t *)(INFO(actor) + 204);
        if (equipped != 20 && *(uint16_t *)((uintptr_t)inventory + (equipped << 2) + 10))
            WeaponDrop(actor, 1);
    }
    *(uint32_t *)inventory = 0;
    *(uint32_t *)(inventory + 4) = 0;
    for (i = 0; i < 34; i++) WeaponSetAmmo(actor, i, 0);
    {
        int j;
        if (gLevData2[21]) {
            /* Retire the saved inventory pointer before restoring the loadout. */
            __asm__ volatile ("" : : : "$17");
            for (j = 0; *(gLevData2 + j + 21) && j < 10; j += 2) {
                int amount, units;
                weapon = *(gLevData2 + j + 21);
                units = *(gLevData2 + j + 22);
                if (gWeaponPickupAmmo[weapon].mode & 7)
                    amount = gWeaponPickupAmmo[weapon].base * units;
                else
                    amount = gWeaponPickupAmmo[weapon].count * units;
                WeaponAdd(actor, weapon, amount);
            }
        }
    }
    weapon = gLevData2[21];
    PlayerCASInit(actor, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(actor, weapon, 1);
    WeaponReplace(actor);
    InterfaceWeaponChange(UI(actor));
    MultiPlayerFindSpawnPoint(actor, other, first);
    MultiPlayerTrashTalk(other, 5);
    InterfaceSetMode(UI(actor), 1);
    CONTROLS(actor)[20] = 0;
    arenaDeadActor = 0;
    sf_func_8003A478(actor);
    SF2Mission_ArenaRestoreSliding(actor);
#undef INFO
#undef STATS
#undef CONTROLS
#undef CAMERA
#undef UI
#undef ID
}

int32_t MultiPlayerHandleDeath(uint8_t *actor)
{
    extern uint8_t *arenaDeadActor;
    extern void MultiPlayerDoDeath(void);
    int32_t result;
    if (!arenaDeadActor) {
        (*(uint8_t **)(*(uint8_t **)(actor + 32) + 220))[20] = 1;
        InterfaceSetMode(*(uint32_t *)(*(uint8_t **)(actor + 32) + 216), 11);
        InterfaceSetDoneCallback(*(uint32_t *)(*(uint8_t **)(actor + 32) + 216), (SfAddress)MultiPlayerDoDeath);
        arenaDeadActor = actor;
        result = 1;
    } else result = arenaDeadActor == actor;
    return result;
}

void MultiPlayerDamageRadius(int16_t sourceIndex, int32_t *position, int32_t damage,
                             int32_t inner, int32_t outer, int32_t type, int32_t flags)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct {
        Vec origin, point;
        int32_t distance, pad;
        uint32_t query[14];
        uint8_t result[8];
    } Scratch;
    typedef struct {
        uint32_t unused, depth, type;
        uint8_t padding[60];
        uint8_t *object;
    } Hit;
    extern int32_t D_8011FA4C, D_8011FA50, D_8011FA54;
    typedef struct { uint8_t *actor; uint8_t pad[0x558]; } PlayerSlot;
    extern PlayerSlot gPlayerInfo[];
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern Hit *losHitsSorted[];
    extern void _LOSPoint2Point(uint32_t *);
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    Scratch work;
    int32_t index;
    register int16_t owner __asm__("$21") = sourceIndex;
    uint8_t *source = (uint8_t *)gGobjArray[(int16_t)sourceIndex];

#define GET_POSITION(vec, actor) { \
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)((actor) + 8) + 12); \
    (vec).x = *(int32_t *)(frame + 20); \
    (vec).y = *(int32_t *)(frame + 24); \
    (vec).z = *(int32_t *)(frame + 28); \
    (vec).y = -(vec).y; \
}
    if (!position) {
        GET_POSITION(work.origin, source);
    } else {
        work.origin = *(Vec *)position;
    }

    D_8011FA4C = work.origin.x;
    D_8011FA50 = work.origin.y;
    D_8011FA54 = work.origin.z;
    for (index = 0; index < 2; index++) {
        uint8_t *player = gPlayerInfo[index].actor;
        if ((*(int16_t **)(player + 24))[4] > 0) {
            uint8_t blocked;
            uint32_t i;
            register int amount __asm__("$7");
            GET_POSITION(work.point, player);
            EGSGeometry_GetFuzzyDistancePoint2Point(&work.point.x, &work.origin.x, &work.distance);
            if (work.distance <= 0) work.distance = 1;
            if (work.distance > outer) continue;
            blocked = 0;
            work.result[0] = 0;
            work.query[0] = (uint32_t)&work.point;
            work.query[1] = (uint32_t)&work.origin;
            work.query[2] = 0;
            work.query[3] = 0;
            work.query[7] = (uint32_t)work.result;
            work.query[8] = 0;
            work.query[9] = 0;
            work.query[10] = 0;
            work.query[11] = 0;
            work.query[12] = 0;
            _LOSPoint2Point(work.query);
            for (i = 0; i < losSortedCount; i++) {
                Hit *hit = losHitsSorted[i];
                int32_t id;
                if (hit->depth > (uint32_t)losEndPointZ) break;
                if (!hit->type) {
                    blocked = 1;
                    break;
                }
                id = hit && (uint32_t)(hit->type - 1) < 2
                    ? *(uint16_t *)(hit->object + 20) & 1023 : -1;
                if (id != -1) {
                    register int pattern __asm__("$3") = 0x80000;
                    if ((*(uint32_t *)(gGobjArray[id] + 36) & 0xff0010) == pattern) {
                        blocked = 1;
                        break;
                    }
                }
                /* Reload the sorted hit count on each iteration. */
                __asm__ volatile ("" : "=m"(losSortedCount) : "m"(losSortedCount));
            }
            if (blocked) continue;
            if (work.distance <= inner) {
                DamageGOBJ(-1, owner, *(int16_t *)(player + 2), damage, type);
            } else {
                int32_t scaled = damage * (outer - work.distance) / (outer - inner);
                amount = 1;
                if (scaled > amount) amount = scaled;
                DamageGOBJ(-1, owner, *(int16_t *)(player + 2), amount, type);
            }
        }
    }
#undef GET_POSITION
}

int32_t MultiPlayerWpnSnd(int32_t item)
{
    extern int8_t gWeaponPickupAmmo[];
    int32_t sound = -1;
    switch (item) {
    case 4: sound = 0; break;
    case 3: sound = 3; break;
    case 6: sound = 4; break;
    case 8: sound = 5; break;
    case 14:
    case 15: sound = 10; break;
    case 21: sound = 21; break;
    case 10: sound = 2; break;
    case 22: sound = 11; break;
    }
    if (sound == -1) sound = gWeaponPickupAmmo[item * 36 + 6];
    return sound;
}
