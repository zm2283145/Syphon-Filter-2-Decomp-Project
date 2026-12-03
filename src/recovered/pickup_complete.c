#include "sf/recovered.h"

void PickupObjectAddUseStrings(uint8_t *use, uint8_t *gobj, int32_t arg2, uint32_t packed)
{
    extern uint8_t gWeaponInfo[];
    extern int16_t mPickupTable[];
    extern void UseAddUseString(uint8_t *, uint8_t *, int32_t);
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    int16_t item, weapon;
    int32_t ammo;
    PickupSetDataIDs((uint8_t)packed, (uint16_t *)&item, (uint16_t *)&weapon);
    ammo = 0;
    if (weapon != 0) {
        UseAddUseString(use, gobj, gWeaponInfo[weapon * 0x24 + 0x1C]);
        ammo = iPickupObjectDetermineAmmo(use, gobj, 0x48, arg2, weapon);
    }
    if (item != 0)
        UseAddUseString(use, gobj, mPickupTable[item]);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, ammo, 1);
}

/* Authored name: retail-only helper split out of the MAP's iPickupComplete; no SYPHON.MAP counterpart. */
void sf_pickup_complete_notify(uint8_t *gobj, int32_t arg)
{
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    if (gObjectInteractionCallback != 0)
        gObjectInteractionCallback(*(int16_t *)(gobj + 2));
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    LevelCheckObjectives(gobj, arg, 0);
}

void iPickupComplete(uint8_t *gobj, int32_t arg)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern int16_t gSysInfo[];
    extern void UseObjReactivate();
    extern void SysExeTickQueueTimer(SfAddress, int32_t, uint8_t *);
    extern void sf_pickup_complete_notify(uint8_t *, int32_t);
    uint16_t bit6, data_id;
    gobj[0] |= 0x20;
    sf_pickup_complete_notify(gobj, arg);
    PickupSetDataIDs(gobj[1], &bit6, &data_id);
    if (gMultiPlayerFlag_far[0] != 0 || gSysInfo[0] == 20)
        SysExeTickQueueTimer((SfAddress)UseObjReactivate, 600, gobj);
}

void PickupItemFromCrateComplete(uint8_t *use, int32_t index, int32_t arg)
{
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iPickupEquipSound(uint8_t *);
    extern void iPickupComplete(uint8_t *, int32_t);
    extern void UseObject(uint8_t *, uint8_t *);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    uint8_t *info;
    int32_t t, v;
    if (!(gobj[0] & 0x20)) {
        info = gameObjectsInfo_far[0];
        t = *(int16_t *)(info + *(int16_t *)(gobj + 2) * 0x4C + 0x48);
        if (t != -1)
            v = info[t * 0x4C + 0x2A];
        else
            v = -1;
        if (v != 73)
            iPickupEquipSound(gobj);
        iPickupComplete(gobj, arg);
        UseObject(use, gobj);
    }
}

void iPickupAutomaticActionMsgHandler(uint8_t *use, uint8_t *gobj, int32_t arg, int32_t arg3)
{
    typedef struct { int32_t model; uint8_t pad[0x48]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern uint8_t PickupObjectTake(uint8_t *, int32_t);
    extern void iPickupComplete(uint8_t *, int32_t);
    int16_t item, weapon;
    PickupSetDataIDs(gobj[1], (uint16_t *)&item, (uint16_t *)&weapon);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, iPickupObjectDetermineAmmo(use, gobj, 0x47, arg3, weapon), 0);
    if (PickupObjectTake(use, 0)) {
        iPickupComplete(gobj, arg);
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0)
            *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) |= 8;
    } else
        SysPostMessage(9, 4, (uint32_t)use, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}
