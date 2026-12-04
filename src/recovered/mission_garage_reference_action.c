#include "sf/recovered.h"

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
