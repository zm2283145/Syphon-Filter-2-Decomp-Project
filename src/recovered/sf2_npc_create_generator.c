#include "sf/recovered.h"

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
