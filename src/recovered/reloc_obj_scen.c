#include "sf/recovered.h"

/* RELOC_OBJ_SCEN: SYPHON.MAP name by position (SF2 0x800C2A24, same size and references: gGobjArray, gTrainSpeed,
 * gTunnelMode, gTunnelCount, UpdateScenery, DamageGOBJDestroy, LevelCreateGOBJ, PathSetupEX, RegisterScenery,
 * memset, dummyMoveInfo). Message handler of scenery objects: 15 sets the train speed or the tunnel mode/count,
 * 9 updates the scenery, 24 destroys the given object, 2 creates the scenery object, registers it and gives it the
 * static move info with the train speed as its velocity. mSceneryZeroVector (SF2 0x8010B67C) is a guessed name. */
void RELOC_OBJ_SCEN(void *message)
{
    typedef struct SfSceneryVec { int32_t x, y, z, pad; } SfSceneryVec;
    typedef struct SfSceneryMsg {
        uint16_t type;
        uint16_t pad_02;
        uint32_t data;
        int32_t gobj;
    } SfSceneryMsg;
    typedef struct SfSceneryMoveInfo {
        uint8_t pad_00[16];
        SfSceneryVec speed_10;
    } SfSceneryMoveInfo;

    extern int32_t gTrainSpeed;
    extern int16_t gTunnelMode;
    extern int16_t gTunnelCount;
    extern SfSceneryMoveInfo dummyMoveInfo;
    extern const SfSceneryVec mSceneryZeroVector;
    extern void UpdateScenery(void);
    extern void DamageGOBJDestroy(SfAddress gobj, SfAddress source, int32_t damage);
    extern void LevelCreateGOBJ(int32_t id, int32_t flags);
    extern void PathSetupEX(uint8_t *gobj, int32_t mode);
    extern void RegisterScenery(uint8_t *gobj);
    extern void *memset(void *dst, int32_t value, uint32_t size);
    SfSceneryMsg *msg = message;
    uint8_t *gobj = (uint8_t *)gGobjArray[msg->gobj];
    uint32_t type = msg->type;
    SfSceneryVec speed;
    SfSceneryVec v;

    if (type == 15) {
        int32_t kind = (msg->data >> 12) & 0xFF;
        int32_t value = msg->data & 0x3FF;
        if (kind == 1) {
            gTrainSpeed = value;
        } else if (kind == 2) {
            gTunnelMode = 1;
            if (value != 666) {
                gTunnelCount = value;
            } else {
                gTunnelCount = 32000;
            }
        }
    }
    if (type == 9) {
        UpdateScenery();
    } else if (type == 24) {
        DamageGOBJDestroy(gGobjArray[msg->data], (SfAddress)gobj, 96);
    } else if (type == 2) {
        gobj[38] = 0;
        LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = 32767;
        PathSetupEX(gobj, 1);
        RegisterScenery(gobj);
        memset(&v, 0, 16);
        v.x = gTrainSpeed << 12;
        v.y = 0;
        v.z = 0;
        speed = v;
        v = mSceneryZeroVector;
        *(uint8_t *)(*(uint8_t **)(gobj + 8) + 11) |= 0x40;
        *(uint8_t *)(*(uint8_t **)(gobj + 8) + 11) |= 0x04;
        *(SfSceneryMoveInfo **)(gobj + 12) = &dummyMoveInfo;
        dummyMoveInfo.speed_10 = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 80) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 32) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 96) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 48) = v;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 112) = v;
    }
}