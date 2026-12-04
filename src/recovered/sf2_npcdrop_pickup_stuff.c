#include "sf/recovered.h"

/* NPCDropPickupStuff: SYPHON.MAP name by position (follows LOSOverride as in the prototype; ported from the SF3 main-a
 * match). Makes gobj 'index' drop what it carries: an object without a pickup kind (low 6 bits of its object-info
 * word +36) only drops when it is one of the two players, or it is not class 65 and has flag 0x4000. A grenade carrier
 * (SF2 kind 22/23) first frees its grenade and gets its pickup kind back from its weapon (+28 -> +24); then WeaponDrop runs
 * and the weapon anim's bits 16-20 (+36 of the anim at weapon +8) are cleared. Field names are guesses. */
void NPCDropPickupStuff(int32_t index)
{
    typedef struct {
        uint8_t pad[36];
        uint16_t pickup : 6;
        uint16_t bits6 : 8;
        uint16_t canDrop : 1;
        uint16_t bit15 : 1;
        uint8_t pad2[4];
        uint8_t cls;
        uint8_t pad3[33];
    } SfGameObjectInfo;
    extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
    extern void npcFreeGrenade(uint8_t *npc);
    extern void WeaponReplace(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t flag);
#define GOBJ_INFO(g) ((SfGameObjectInfo *)(*(int16_t *)((g) + 2) * 76 + (uintptr_t)gameObjectsInfo))
    auto inline int32_t iNPCMayDropStuff(uint8_t *gobj, SfGameObjectInfo *info);
    inline int32_t iNPCMayDropStuff(uint8_t *gobj, SfGameObjectInfo *info)
    {
        int16_t drop = 0;

        if (gobj == gPlayer1Gobj || gobj == gPlayer2Gobj)
            drop = 1;
        else if (info->cls != 65 && info->canDrop)
            drop = 1;
        return drop;
    }
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[index];
    SfGameObjectInfo *info = GOBJ_INFO(gobj);
    int32_t kind = info->pickup;

    if (kind == 0 && !iNPCMayDropStuff(gobj, info))
        return;
    if ((uint32_t)(kind - 22) < 2) {
        npcFreeGrenade(gobj);
        GOBJ_INFO(gobj)->pickup = *(uint8_t *)(*(uint8_t **)(gobj + 28) + 24);
        WeaponReplace(gobj);
    }
    WeaponDrop(gobj, 1);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
#undef GOBJ_INFO
}