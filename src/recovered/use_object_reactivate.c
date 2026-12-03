#include "sf/recovered.h"

void iUseObjectReactivateMessage(uint8_t *gobj, uint32_t target, int32_t index)
{
    uint32_t bits = *(uint32_t *)(*(uint8_t **)(gobj + 0x20) + 0x540);
    uint32_t tag = bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag * 8;
        bits &= ~3u;
    }
    word = index >> 5;
    mask = 1u << (index & 0x1f);
    if (((uint32_t *)bits)[word] & mask) {
        int16_t id = *(int16_t *)(gobj + 2);
        SysPostMessage(0x10, 3, id, target, id, 0, 0, 0);
    }
}

void UseObjReactivate(uint8_t *gobj)
{
    typedef struct { int32_t model; uint8_t pad[0x26]; uint8_t kind; uint8_t pad2[0x21]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void EGSAnimHideDetailDef(SfAddress);
    extern void HotboxIDMatchToObjectID(int32_t, int32_t *);
    extern void iUseObjectReactivateMessage(uint8_t *, uint32_t, int32_t);
    int32_t flags = gobj[0];
    int32_t kind = gobj[0x26];
    int32_t index;
    gobj[0] = flags & 0xDF;
    if (kind == 13)
        gobj[0] = flags & 0x5F;
    else if (kind == 10) {
        gobj[0] = flags & 0xDB;
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0) {
            if (((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].kind != 0x47) {
                EGSDisplayRemoveDamage(gobj);
                EGSAnimHideDetailDef(*(SfAddress *)(gobj + 8));
            } else
                *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) &= 0xF7;
        }
    }
    HotboxIDMatchToObjectID(*(int16_t *)(gobj + 2), &index);
    if (index != -1) {
        iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0], *(int16_t *)(gobj + 2), index);
        if (gMultiPlayerFlag_far[0] != 0)
            iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0x157], *(int16_t *)(gobj + 2), index);
    }
}
