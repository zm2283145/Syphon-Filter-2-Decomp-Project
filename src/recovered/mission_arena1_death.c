#include "sf/recovered.h"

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
