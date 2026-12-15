#include "sf/recovered.h"

/* GARAGE.OVL +0x40: level-specific action; names describe retail behavior. */
void SF2Mission_GarageFirstAction(uint8_t *actor)
{
    struct GarageModeBytes { uint8_t value[4]; };
    struct GaragePoint { int32_t x, y, z; };
    extern SfOffset4 garageDefaultVector;
    extern struct GarageModeBytes garageModeBytes;
    extern uint8_t garageByte_8014C920;
    extern uint8_t garagePathStart;
    extern uint8_t garagePathEnd;
    extern int32_t garagePathData;
    extern uint8_t garageModeFlag;
    extern uint8_t SF2Mission_GarageFlag;
    extern uint8_t garageFacingFlag;
    extern int16_t garageDamageAmount;
    extern uint8_t garageDelayCount;
    extern int32_t garagePathIndex;
    extern SfOffset4 garagePathPose;
    extern uint8_t garageLevelPath;
    extern uint8_t *gPlayerInfo;
    extern void Unknown_8006F870(int32_t source, int32_t target,
                                 int32_t *position, int32_t *direction);
    extern void Unknown_800162A8(uint8_t *node, int32_t mode,
                                 int32_t *direction, int32_t *position,
                                 int32_t flags);
    extern void DamageGOBJ(int32_t source, int32_t target, int32_t actor,
                           int32_t amount, int32_t cause);
    extern void LevelGetPathInfo(int16_t actor, int32_t *count, uint8_t **path);
    extern void npcChangePathData(int16_t actor, int32_t path);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *actor, int32_t start,
                                               int32_t end, int32_t mode);
    extern int rand(void);
    uint8_t *player;
    uint8_t *node;
    uint8_t *path;
    int32_t *position_frame;
    uint8_t *position_base;
    uint8_t *axis_base;
    int16_t *axis_frame;
    SfOffset4 direction;
    struct GarageModeBytes modes;
    struct GaragePoint point;
    struct GaragePoint point2;
    SfOffset4 origin;
    int32_t target[3];
    int32_t axes[3];
    int32_t count;
    int32_t index;
    int32_t dx;
    int32_t dz;
    int32_t toward;
    int32_t player_id2;

    direction = garageDefaultVector;
    modes = garageModeBytes;
    if (garageByte_8014C920 != 0) {
        int32_t *wframe;
        uint8_t *base_frame;
        player = gPlayerInfo;
        base_frame = *(uint8_t **)(*(uint8_t **)(player + 8) + 24);
        wframe = *(int32_t **)base_frame;
        point.x = wframe[5];
        point.y = wframe[6];
        point.z = wframe[7];
        point.y = -point.y;
        Unknown_8006F870(-1, *(int16_t *)(player + 2), (int32_t *)&point, (int32_t *)direction.word);
        Unknown_800162A8(*(uint8_t **)(player + 8), modes.value[rand() & 3],
                           (int32_t *)direction.word, (int32_t *)&point, 0);
    }
    if ((*(uint8_t **)(actor + 28))[19] == 0) {
        uint8_t *timer = *(uint8_t **)(actor + 24);
        int32_t player_id = *(int16_t *)(gPlayerInfo + 2);
        if (*(int16_t *)(timer + 8) > 0) {
            DamageGOBJ(player_id, player_id, *(int16_t *)(actor + 2),
                       garageDamageAmount, 17);
        } else {
            uint8_t *base_frame2;
            int32_t *wframe2;
            int32_t choice = modes.value[rand() & 3];
            base_frame2 = *(uint8_t **)(*(uint8_t **)(actor + 8) + 24);
            wframe2 = ((int32_t **)base_frame2)[choice];
            point2.x = wframe2[5];
            point2.y = wframe2[6];
            point2.z = wframe2[7];
            point2.y = -point2.y;
            Unknown_8006F870(player_id, *(int16_t *)(actor + 2),
                               (int32_t *)&point2, (int32_t *)direction.word);
            Unknown_800162A8(*(uint8_t **)(actor + 8), modes.value[rand() & 3],
                               (int32_t *)direction.word, (int32_t *)&point2, 0);
        }
        return;
    }
    if (*(int16_t *)(*(uint8_t **)(actor + 24) + 8) == -1)
        return;
    (*(uint8_t **)(actor + 28))[22] = 255;
    player_id2 = *(int16_t *)(gPlayerInfo + 2);
    if (garageDelayCount != 0) {
        garageDelayCount--;
        if (garageDelayCount == 0)
            *(uint32_t *)(*(uint8_t **)(actor + 28)) |= 0x800000;
        ResetProbTimers(*(void **)(actor + 20));
        *(uint32_t *)(*(uint8_t **)(actor + 28)) &= ~0x200;
    } else {
        LevelGetPathInfo(*(int16_t *)(actor + 2), &count, &path);
        if (path == &garageLevelPath && SF2Mission_GarageFlag != 0) {
            (*(uint8_t **)(actor + 28))[18] = garagePathStart;
            (*(uint8_t **)((*(uint8_t **)(actor + 28)) + 8))[60] = garagePathEnd;
            *(uint32_t *)(*(uint8_t **)(actor + 28)) = (*(uint32_t *)(*(uint8_t **)(actor + 28)) & ~0x200) |
                                 ((garageModeFlag & 1) << 9);
            *(SfOffset4 *)((*(uint8_t **)((*(uint8_t **)(actor + 28)) + 8)) + 16) = garagePathPose;
            npcChangePathData(*(int16_t *)(actor + 2), garagePathData);
            npcMovementGobjSetPathEndPoints(actor, garagePathStart,
                                             garagePathEnd, 0);
            (*(uint8_t **)(actor + 28))[22] = 20;
            *(uint32_t *)(*(uint8_t **)(actor + 28)) &= 0xc77cffff;
        } else {
            *(uint32_t *)(*(uint8_t **)(actor + 28)) |= 0x800000;
        }
    }
    origin = *(SfOffset4 *)(*(uint8_t **)(actor + 12));
    index = garagePathIndex;
    position_base = *(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[index] + 8);
    position_frame = *(int32_t **)(position_base + 12);
    target[0] = position_frame[5];
    target[1] = position_frame[6];
    target[2] = position_frame[7];
    target[1] = -target[1];
    axis_base = *(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[index] + 8);
    axis_frame = *(int16_t **)(axis_base + 12);
    axes[0] = axis_frame[2];
    axes[1] = axis_frame[5];
    axes[2] = axis_frame[8];
    axes[1] = -axes[1];
    dx = target[0] - origin.word[0];
    dz = target[2] - origin.word[2];
    toward = (axes[0] * dx + axes[2] * dz) > 0;
    if (dx * dx + dz * dz <= 65535 && toward != garageFacingFlag) {
        int32_t damage_amount = garageDamageAmount;
        *(uint16_t *)(*(uint8_t **)(actor + 24) + 8) = *(uint16_t *)(*(uint8_t **)(actor + 24) + 6);
        *(uint16_t *)(*(uint8_t **)(actor + 24) + 6) = 0;
        DamageGOBJ(player_id2, player_id2,
                   *(int16_t *)(actor + 2), damage_amount, 17);
        (*(uint8_t **)(actor + 28))[19] = 0;
        *(uint32_t *)(*(uint8_t **)(actor + 28)) = (*(uint32_t *)(*(uint8_t **)(actor + 28)) | 0x20000) & ~0x800000;
    }
    garageFacingFlag = toward;
}

void SF2Mission_GarageSetFlagIfZero(const uint8_t *input)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(input + 28);
    if (state[18] == 0) {
        extern uint8_t SF2Mission_GarageFlag;
        SF2Mission_GarageFlag = 1;
    }
}

/* GARAGE.OVL +0x5B4: reference action for the level-specific path. */
void SF2Mission_GarageReferenceAction(uint8_t *actor, int32_t *input, int32_t mode)
{
    typedef struct GarageLos {
        int32_t *from;
        int32_t *to;
        uint8_t *source;
        void *target;
        int32_t *direction;
        void *opaque;
        int32_t length;
        void *result;
        int32_t *point;
        int32_t *normal;
        int32_t flags[3];
    } GarageLos;
    typedef struct GaragePathInfo {
        int32_t count;
        uint8_t *path;
    } GaragePathInfo;
    extern uint8_t garageDelayCount;
    extern uint8_t garagePathValue0[];
    extern int16_t garagePathValue2;
    extern int16_t garagePathValue4;
    extern int16_t garagePointX;
    extern int16_t garagePointY;
    extern int16_t garagePointZ;
    extern uint8_t garagePathStart;
    extern uint8_t garagePathEnd;
    extern uint8_t garagePathMode;
    extern SfAddress garagePathData;
    extern uint8_t SF2Mission_GarageFlag;
    extern SfOffset4 garagePathPose;
    extern int32_t garageSecondaryIndex;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern void LevelGetPathInfo(int16_t index, int32_t *count, uint8_t **path);
    extern void npcChangePathData(int16_t index, uint8_t *path);
    extern void SF2Mission_GarageFirstAction(uint8_t *actor);
    extern void SF2Mission_GarageEvent18Action(uint8_t *actor);
    extern int32_t _LOSPointAlongDirection(GarageLos *los);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *actor, int32_t first,
                                               int32_t second, int32_t mode);
    extern void CASRequestAction(int16_t index, int32_t action);
    extern uint8_t *npcFindGrenade(uint8_t *actor);
    SfOffset4 position;
    SfOffset4 goal;
    SfOffset4 direction;
    GaragePathInfo path_info;
    uint8_t *path;
    SfOffset4 probe;
    SfOffset4 probe_normal;
    GarageLos los;
    int32_t los_result;
    int32_t probe_distance;
    int32_t player_distance;
    int32_t moved;
    uint8_t *state;
    uint8_t *body;
    int32_t index;
    int32_t path_z;
    uint8_t *player;
    int32_t action;
    uint8_t *grenade;
    uint8_t *level_path;
    uint8_t *volatile *path_actor_slot;
    uint8_t *path_actor_start;
    uint8_t *path_actor_mode;
    uint8_t *path_actor_pose;
    uint8_t *path_actor_end;
    uint8_t *path_actor_body_pose;
    uint8_t *path_actor_body_end;
    uint32_t path_actor_flags;
    uint8_t path_end;

    if (*(uint8_t *)(*(uint8_t **)(actor + 28) + 19) == 0 ||
        garageDelayCount != 0)
        return;
    state = *(uint8_t **)(actor + 12);
    garageDelayCount = 10;
    position = *(SfOffset4 *)state;
    LevelGetPathInfo(*(int16_t *)(actor + 2), &path_info.count, &path_info.path);
    moved = 0;
    path = path_info.path;
    position.word[1] = *(int16_t *)(path + 2);
    level_path = garagePathValue0;
    if (path != level_path) {
        *(int16_t *)level_path = position.word[0];
        index = *(uint8_t *)(*(uint8_t **)(actor + 28) + 18);
        path_z = position.word[2];
        garagePathValue2 = *(uint16_t *)(path + index * 12 + 2);
        garagePathData = (SfAddress)path;
        garagePathValue4 = path_z;
        path_actor_slot = (uint8_t *volatile *)(actor + 28);
        path_actor_start = *path_actor_slot;
        path_actor_mode = *path_actor_slot;
        path_actor_pose = *path_actor_slot;
        garagePathStart = *(uint8_t *)(path_actor_start + 18);
        path_actor_flags = *(uint32_t *)path_actor_mode;
        path_actor_end = *path_actor_slot;
        path_actor_body_pose = *(uint8_t **)(path_actor_pose + 8);
        path_actor_body_end = *(uint8_t **)(path_actor_end + 8);
        path_end = *(uint8_t *)(path_actor_body_end + 60);
        garagePathMode = (path_actor_flags >> 9) & 1;
        garagePathEnd = path_end;
        garagePathPose = *(SfOffset4 *)(path_actor_body_pose + 16);
        npcChangePathData(*(int16_t *)(actor + 2), level_path);
        npcSetupHooks(*(int16_t *)(actor + 2), (SfAddress)SF2Mission_GarageFirstAction,
                      (SfAddress)SF2Mission_GarageSetFlagIfZero,
                      (SfAddress)SF2Mission_GarageEvent18Action);
        SF2Mission_GarageFlag = 0;
    }
    direction.word[0] = position.word[0] - input[0];
    direction.word[1] = 0;
    direction.word[2] = position.word[2] - input[2];
    GTEMath_VectorNormal(direction.word, direction.word);
    goal.word[0] = position.word[0] + ((int32_t)direction.word[0] >> 4);
    goal.word[1] = position.word[1];
    goal.word[2] = position.word[2] + ((int32_t)direction.word[2] >> 4);
    direction.word[1] = 0;
    position.word[1] += 64;
    los.from = (int32_t *)position.word;
    los.source = actor;
    los.target = 0;
    los.direction = (int32_t *)direction.word;
    los.length = 6400;
    los.result = &los_result;
    los.point = (int32_t *)probe.word;
    los.normal = (int32_t *)probe_normal.word;
    los.flags[0] = 0;
    los.flags[1] = 0;
    los.flags[2] = 0;
    _LOSPointAlongDirection(&los);
    position.word[1] -= 64;
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)position.word,
                                            (int32_t *)probe.word,
                                            &probe_distance);
    if (probe_distance < 353) {
        moved = 1;
        goal.word[0] = probe.word[0] + (((int32_t)probe_normal.word[0] * 96) >> 12);
        goal.word[2] = probe.word[2] + (((int32_t)probe_normal.word[2] * 96) >> 12);
    }
    if (!moved && mode) {
        player = gPlayerInfo;
        body = *(uint8_t **)(player + 20);
        if (garageSecondaryIndex != *(int16_t *)(body + 66)) {
            EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)position.word,
                                                    (int32_t *)(body + 92),
                                                    &player_distance);
            if (player_distance < 353) {
                goal.word[0] = *(int32_t *)(body + 92) +
                               ((*(int32_t *)(body + 124) * 96) >> 12);
                goal.word[2] = *(int32_t *)(body + 100) +
                               ((*(int32_t *)(body + 132) * 96) >> 12);
            }
        }
    }
    *(int32_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 16) = 0;
    *(int32_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 20) = 0;
    *(int32_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 24) = 0;
    GTEMath_VectorNormal((uint32_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 16),
                         (uint32_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 16));
    garagePointX = goal.word[0];
    garagePointY = garagePathValue2;
    garagePointZ = goal.word[2];
    *(uint8_t *)(*(uint8_t **)(actor + 28) + 18) = 1;
    *(uint8_t *)(*(uint8_t **)(*(uint8_t **)(actor + 28) + 8) + 60) = 1;
    npcMovementGobjSetPathEndPoints(actor, 0, 1, 0);
    direction.word[0] = -(int32_t)direction.word[0];
    direction.word[1] = -(int32_t)direction.word[1];
    direction.word[2] = -(int32_t)direction.word[2];
    los.from = (int32_t *)(uintptr_t)EGSMathFIXMul(direction.word[0], -0x18000);
    los.to = (int32_t *)(uintptr_t)EGSMathFIXMul(direction.word[1], -0x18000);
    los.source = (uint8_t *)(uintptr_t)EGSMathFIXMul(direction.word[2], -0x18000);
    los.to = (int32_t *)((uintptr_t)los.to + 0x10cc0);
    *(int32_t *)(*(uint8_t **)(actor + 12) + 96) = 0;
    *(int32_t *)(*(uint8_t **)(actor + 12) + 100) = 0;
    *(int32_t *)(*(uint8_t **)(actor + 12) + 104) = 0;
    *(int32_t *)(*(uint8_t **)(actor + 12) + 112) += (int32_t)(uintptr_t)los.from;
    *(int32_t *)(*(uint8_t **)(actor + 12) + 116) += (int32_t)(uintptr_t)los.to;
    *(int32_t *)(*(uint8_t **)(actor + 12) + 120) += (int32_t)(uintptr_t)los.source;
    CASRequestAction(*(int16_t *)(actor + 2), 147);
    if (actor == gPlayerInfo || actor == gPlayer2Info) {
        action = *(int32_t *)(*(uint8_t **)(actor + 32) + 204);
    } else {
        index = *(int16_t *)(actor + 2);
        action = *(uint16_t *)(gameObjectsInfo + index * 76 + 36) & 63;
    }
    if (action == 22) {
        grenade = npcFindGrenade(actor);
        if (*(uint16_t *)grenade == 0xff00) {
            grenade[0] = 1;
            *(uint32_t *)(*(uint8_t **)(actor + 28) + 4) |= 0x2000;
        }
    }
}

/* GARAGE.OVL +0xB8C: react to a destroyed object near the garage source. */
void iGarageDamageDestroyedCallback(int16_t index, int16_t target)
{
    extern int32_t garageSourceIndex;
    extern int32_t garageSecondaryIndex;
    extern uint8_t garageByte_8014C920;
    extern uint8_t *gPlayerInfo;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 int32_t *position,
                                                 int32_t mode);
    uint8_t *source = (uint8_t *)(uintptr_t)gGobjArray[garageSourceIndex];
    SfOffset4 first;
    SfOffset4 second;
    int32_t *first_ptr;
    int32_t distance;
    uint8_t *actor;
    uint8_t *frame;

    if (index == *(int16_t *)(gPlayerInfo + 2) &&
        target == garageSecondaryIndex) {
        garageByte_8014C920 = 1;
        return;
    }
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind != 95)
        return;
    first_ptr = (int32_t *)first.word;
    actor = (uint8_t *)(uintptr_t)gGobjArray[index];
    frame = *(uint8_t **)(*(uint8_t **)(actor + 8) + 12);
    first.word[0] = *(int32_t *)(frame + 20);
    first.word[1] = *(int32_t *)(frame + 24);
    first.word[2] = *(int32_t *)(frame + 28);
    first.word[1] = -(int32_t)first.word[1];
    frame = *(uint8_t **)(*(uint8_t **)(source + 8) + 12);
    second.word[0] = *(int32_t *)(frame + 20);
    second.word[1] = *(int32_t *)(frame + 24);
    second.word[2] = *(int32_t *)(frame + 28);
    second.word[1] = -(int32_t)second.word[1];
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)second.word,
                                            first_ptr, &distance);
    if (distance < 1280)
        SF2Mission_GarageReferenceAction(source, first_ptr, 0);
}

/* GARAGE.OVL +0xCFC: dispatch the internal action when a point is near. */
void SF2Mission_GarageNearAction(const int32_t *other)
{
    extern int32_t garageSourceIndex;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 const int32_t *position,
                                                 int32_t mode);
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[garageSourceIndex];
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(actor + 8) + 12);
    SfOffset4 position;
    int32_t distance;

    position.word[0] = *(int32_t *)(frame + 20);
    position.word[1] = *(int32_t *)(frame + 24);
    position.word[2] = *(int32_t *)(frame + 28);
    position.word[1] = -(int32_t)position.word[1];
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)position.word,
                                            other, &distance);
    if (distance < 640)
        SF2Mission_GarageReferenceAction(actor, other, 0);
}

/* GARAGE.OVL +0xDA0: act on an actor carrying event 18 in player mode 9. */
void SF2Mission_GarageEvent18Action(uint8_t *actor)
{
    extern int32_t garagePlayerMode;
    extern uint8_t *gPlayerInfo;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 SfOffset4 *position,
                                                 int32_t mode);
    SfOffset4 position;

    if (*(int16_t *)(*(uint8_t **)(actor + 24) + 14) == 18 &&
        garagePlayerMode == 9) {
        position = *(SfOffset4 *)(*(uint8_t **)(gPlayerInfo + 12));
        SF2Mission_GarageReferenceAction(actor, &position, 1);
    }
}

/* GARAGE.OVL +0xE2C: finish object initialization for three event kinds. */
void iGarageFinishInit(SF2MissionActor *actor, int32_t kind)
{
    extern int32_t garageSourceIndex;
    extern int32_t garageSecondaryIndex;
    extern int16_t garageDamageAmount;
    extern uint8_t garageDelayCount;
    extern void SF2Mission_GarageFirstAction(uint8_t *actor);
    extern void SF2Mission_GarageEvent18Action(uint8_t *actor);

    if (kind == 1) {
        int32_t index = actor->id;
        if (((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 17) {
            garageSourceIndex = index;
            npcSetupHooks(index, (SfAddress)SF2Mission_GarageFirstAction, 0,
                          (SfAddress)SF2Mission_GarageEvent18Action);
            garageDamageAmount = actor->health->maximum / 4;
            garageDelayCount = 0;
            actor->health->current = 32767;
            npcCrouchRelease((const uint8_t *)actor);
            return;
        }
    }
    if (kind == 25) {
        int32_t index = actor->id;
        if (((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 0) {
            garageSecondaryIndex = index;
            return;
        }
    }
    if (kind == 45)
        ((uint8_t *)actor->node)[8] |= 8;
}

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* GARAGE.OVL +0xF64 (map GarageInit).  +0xE2C is iGarageFinishInit and +0xB8C
 * is iGarageDamageDestroyedCallback; garageByte_8014C920 is an AUTHORED name. */
void GarageInit(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    extern void iGarageFinishInit(uint8_t *object, int32_t event);
    extern void iGarageDamageDestroyedCallback(int16_t index);
    extern uint8_t garageByte_8014C920;
    extern uint8_t gSndChopperFlag;
    gLevelSpecificFinishGobjInitCallback = iGarageFinishInit;
    DamageSetDestroyedCallback((uint32_t)(uintptr_t)iGarageDamageDestroyedCallback);
    garageByte_8014C920 = 0;
    gSndChopperFlag = 1;
}
