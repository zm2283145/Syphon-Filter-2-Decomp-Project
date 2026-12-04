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
