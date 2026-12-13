#include "sf/recovered.h"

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
