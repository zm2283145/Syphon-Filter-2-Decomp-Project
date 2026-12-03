#include "sf/recovered.h"

void ssNpcRadarBlink(void)
{
}

void ssNpcSetVisibilityDistances(uint32_t clueless, uint32_t combat)
{
    extern uint32_t npcCluelessVisibilityOverride[];
    extern uint32_t npcCombatVisibilityOverride[];
    npcCluelessVisibilityOverride[0] = (uint16_t)clueless;
    npcCombatVisibilityOverride[0] = combat;
}

void ssNpcSurrender(uint32_t npc)
{
    extern void NPCSetSurrenderFlag(uint32_t npc);
    NPCSetSurrenderFlag((uint16_t)npc);
}

void ssNpcSetOnFire(uint32_t npc)
{
    extern void NPCPutFireOnNPCMove(uint32_t npc);
    NPCPutFireOnNPCMove((uint16_t)npc);
}

void ssNpcChangeWeapon(uint32_t npc, uint32_t weapon)
{
    extern void NPCChangeWeapon(uint32_t npc, uint32_t weapon);
    NPCChangeWeapon((uint16_t)npc, weapon);
}

void ssNpcActivateImmediate(uint32_t npc)
{
    extern void NPCActivateImmediate(uint32_t npc);
    NPCActivateImmediate((uint16_t)npc);
}

void ssNpcRadarVisible(uint32_t npc)
{
    extern void NPCRadarAdd(uint32_t npc);
    NPCRadarAdd((uint16_t)npc);
}

void ssNpcFakeChangeWeapon(uint32_t npc, uint32_t weapon)
{
    *(uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc] = weapon;
}

void ssNpcCASAction(uint32_t npc, uint32_t action)
{
    extern void CASRequestAction(uint32_t npc, uint32_t action);
    CASRequestAction((uint16_t)npc, action);
}

void ssNpcBeating(uint32_t npc)
{
    extern void CASRequestAction(uint32_t npc, uint32_t action);
    CASRequestAction((uint16_t)npc, 1);
}

void ssMonitorLink(uint32_t npc, uint32_t link)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(object + 4) = link;
}

void ssNpcSetAggression(uint32_t npc, uint32_t aggression)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    (*(uint8_t **)(object + 0x1C))[0x13] = aggression;
}

void ssNpcSetHitpoints(uint32_t npc, uint32_t hitpoints)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = hitpoints;
}

int32_t ssNpcIsAlive(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) > 0;
}

int32_t ssNpcIsDead(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) <= 0;
}

int32_t ssNpcIsActive(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(*(uint32_t **)(object + 8)) != 0;
}

int32_t ssNpcIsEnabled(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return !(object[0x27] & 2);
}

int32_t ssNpcIsIncapacitated(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) == -2;
}

int32_t ssNpcTargetIsLOS(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    return (**(uint32_t **)(object + 0x14) >> 17) & 1;
}

void ssNpcSetAwareness(uint32_t npc, uint32_t level)
{
    extern void npcForceAwarenessLevel(SfAddress gobj, uint32_t level);
    npcForceAwarenessLevel(gGobjArray[(int16_t)npc], level);
}

void ssNpcForcePath(uint32_t npc, uint32_t path)
{
    ((void (*)(SfAddress, uint32_t))npcForcePath)(gGobjArray[(int16_t)npc], path);
}

void ssNpcTeleportToPoint(uint32_t npc, uint32_t point)
{
    extern void npcTeleportToPoint(SfAddress gobj, uint32_t point);
    npcTeleportToPoint(gGobjArray[(int16_t)npc], point);
}

void ssNpcRadio(uint32_t npc, uint32_t message)
{
    extern void NPCRadio(SfAddress gobj, uint32_t message);
    NPCRadio(gGobjArray[(int16_t)npc], message);
}

void ssNpcFlashlight(uint32_t npc, uint32_t on)
{
    extern void NPCFlashlightToggle(SfAddress gobj, uint32_t on);
    NPCFlashlightToggle(gGobjArray[(int16_t)npc], (uint8_t)on);
}

void ssNpcSetCoverFire(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~8) | ((on & 1) << 3);
}

void ssNpcSetHeadShot(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~1) | (on & 1);
}

void ssNpcSetMissFire(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~0x10) | ((on & 1) << 4);
}

void ssNpcSetTargetHitProbability(uint32_t npc, uint32_t probability)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 12);
    *flags = (*flags & ~0xC0) | ((probability & 3) << 6);
}

void ssNpcStop(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = *(uint32_t **)(object + 0x1C);
    *flags = (*flags | 0x20000) & ~0x800000;
}

void ssNpcDeath(uint32_t npc, uint32_t type)
{
    extern void DamageGOBJ(int32_t a, int32_t b, int32_t npc, int32_t damage, int32_t type);
    DamageGOBJ(-1, -1, (int16_t)npc, 0x7D00, (int16_t)type);
}

void ssGabeTeleport(uint32_t destination, uint32_t facing)
{
    extern SfAddress gPlayerInfo;
    extern void ObjectTeleportPlayer(SfAddress player, uint32_t destination, uint32_t facing, uint32_t flag);
    ObjectTeleportPlayer(gPlayerInfo, (uint16_t)destination, facing, 1);
}

void ssHumanSetDirection(uint32_t npc, uint32_t direction)
{
    extern void ObjectOrientHuman(SfAddress gobj, uint32_t direction);
    ObjectOrientHuman(gGobjArray[(int16_t)npc], direction);
}

void ssNpcInvulnerable(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *human = *(uint8_t **)(object + 0x18);
    if (*(int16_t *)(human + 8) > 0) {
        *(int16_t *)(human + 8) = 0x7FFF;
    }
}

void ssNpcSetHeadAimingTarget(uint32_t npc, uint32_t target)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) |= 0x80000;
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = target;
}

void ssNpcDisable(uint32_t npc)
{
    extern void NPCDeactivateImmediate(uint32_t npc);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    object[0x27] |= 2;
    NPCDeactivateImmediate((uint16_t)npc);
}

void ssNpcSetCluelessAiming(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~0x10000000) | ((on & 1) << 28);
}

void ssNpcBlind(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~0x1000000) | ((on & 1) << 24);
}

void ssNpcReport(uint32_t npc, uint32_t on)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint32_t *flags = (uint32_t *)(*(uint8_t **)(object + 0x1C) + 4);
    *flags = (*flags & ~0x4000000) | ((on & 1) << 26);
}

void ssNpcMakeCop(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) |= 0x10000;
    **(int16_t **)(object + 0x14) = -1;
}

void ssNpcMakeRobber(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) &= ~0x10000;
    **(int16_t **)(object + 0x14) = -1;
}

void ssNpcMoveNormal(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    (*(uint8_t **)(object + 0x1C))[0x16] = 20;
    **(uint32_t **)(object + 0x1C) &= 0xC77CFFFF;
}

int32_t ssNpcIsDown(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t hitpoints = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
    int32_t down = 0;
    if (hitpoints <= 0 || hitpoints == -2) {
        down = 1;
    }
    return down;
}

void ssNpcFakeSetTarget(uint32_t npc, uint32_t target)
{
    extern uint8_t *gameObjectsInfo;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 0x4C + 0x4A) = target;
}

void ssNpcFakeSetTargetNormal(uint32_t npc)
{
    extern uint8_t *gameObjectsInfo;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 0x4C + 0x4A) = -1;
}

void ssNpcEnable(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t hitpoints = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
    if (hitpoints > 0 || hitpoints == -2) {
        object[0x27] &= ~2;
    }
}

int32_t ssGabeIsWalking(void)
{
    extern uint32_t ssGabeIsRunning(uint32_t a, uint32_t b);
    extern uint32_t ssGabeIsCrouching(uint32_t a, uint32_t b);
    int32_t walking = 0;
    if ((uint8_t)ssGabeIsRunning(0, 0)) {
        walking = (uint8_t)ssGabeIsCrouching(0, 0) != 0;
    }
    return walking;
}

void ssGabeForceWalk(uint32_t on)
{
    extern uint8_t *sf_gPlayerInfo_alias __asm__("gPlayerInfo");
    extern void sf_cASRequestAction_alias(int32_t index, uint32_t action) __asm__("CASRequestAction");
    if ((uint16_t)on) {
        sf_cASRequestAction_alias(*(int16_t *)(sf_gPlayerInfo_alias + 2), 0x81);
    } else {
        sf_cASRequestAction_alias(*(int16_t *)(sf_gPlayerInfo_alias + 2), 0x82);
    }
}

void ssNpcThrowGrenade(uint32_t npc, uint32_t target)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *npcData = *(uint8_t **)(object + 0x1C);
    if (!(*(uint32_t *)npcData & 0x100)) {
        *(uint32_t *)(npcData + 4) |= 0x800;
        (*(uint8_t **)(object + 0x1C))[0x14] = target;
    }
}

void ssLevelDisableNPCs(void)
{
    extern int32_t gLevelGameObjCount;
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[i];
        if (object[0x26] == 2) {
            object[0x27] |= 2;
        }
    }
}

void ssNpcFakeMakeCop(uint32_t npc, uint32_t cop)
{
    extern uint8_t *gameObjectsInfo;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t *target;
    if (cop) {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) |= 0x100;
    } else {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) &= ~0x100;
    }
    target = *(int16_t **)(object + 0x14);
    if (target) {
        *target = -1;
    }
}

void ssNpcCrouch(uint32_t npc, uint32_t crouch)
{
    extern void sf_CASRequestAction_361(int32_t index, uint32_t action) __asm__("CASRequestAction");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    if (crouch) {
        data = *(uint8_t **)(object + 0x1C);
        if (*(uint32_t *)data & 0x80) {
            if (!(*(uint32_t *)(data + 4) & 0x100)) {
                sf_CASRequestAction_361(*(int16_t *)(object + 2), 11);
            }
        } else {
            *(uint32_t *)(data + 4) |= 0x100;
        }
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) &= ~0x200;
        (*(uint8_t **)(object + 0x1C))[0x16] = 0xFF;
        return;
    }
    npcCrouchRelease(object);
}

void ssNpcFollowGabe(uint32_t npc, uint32_t distance)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (distance) {
        **(uint32_t **)(object + 0x1C) |= 0x20800000;
        **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
        npcCrouchRelease(object);
        (*(uint8_t **)(object + 0x1C))[0x15] = distance;
        return;
    }
    **(uint32_t **)(object + 0x1C) |= 0x20800000;
    **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
    npcCrouchRelease(object);
    (*(uint8_t **)(object + 0x1C))[0x15] = 0xFF;
}

void ssNpcRun(uint32_t npc, uint32_t run)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    **(uint32_t **)(object + 0x1C) &= ~0x40000000;
    **(uint32_t **)(object + 0x1C) = (**(uint32_t **)(object + 0x1C) & 0x7FFFFFFF) | (run << 31);
}

void ssNpcWalk(uint32_t npc, uint32_t walk)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    **(uint32_t **)(object + 0x1C) &= 0x7FFFFFFF;
    **(uint32_t **)(object + 0x1C) = (**(uint32_t **)(object + 0x1C) & ~0x40000000) | ((walk & 1) << 30);
}

void ssNpcDestinationPoint(uint32_t npc, uint32_t point)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    **(uint32_t **)(object + 0x1C) |= 0x10800000;
    **(uint32_t **)(object + 0x1C) &= 0xD7FCFFFF;
    data = *(uint8_t **)(object + 0x1C);
    if (*(uint32_t *)data & 0x100) {
        *(uint32_t *)(data + 4) |= 0x2000;
    }
    (*(uint8_t **)(object + 0x1C))[0x15] = point;
}

void ssNpcSetTargetNormal(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data = *(uint8_t **)(object + 0x1C);
    int16_t *target;
    if (*(uint32_t *)data & 0x80) {
        *(uint32_t *)(*(uint8_t **)(data + 8) + 0x24) &= 0xFFE0FFFF;
        target = *(int16_t **)(object + 0x14);
        if (*target == *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10)) {
            *target = -1;
        }
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = -1;
    **(uint32_t **)(object + 0x1C) &= ~0x40000;
}

void ssNpcGetAmmoCountFcn(int16_t index)
{
    /* gGobjArray_far: authored alias of gGobjArray; the incomplete array type keeps absolute LUI addressing. */
    extern SfAddress *gGobjArray_far[];
    extern int32_t WeaponGetTotalAmmoCount(SfAddress gobj);
    ssData = WeaponGetTotalAmmoCount(gGobjArray_far[0][index]);
}

void ssNpcGetHitpointsFcn(int16_t index)
{
    /* gGobjArray_far: authored alias of gGobjArray; the incomplete array type keeps absolute LUI addressing. */
    extern SfAddress *gGobjArray_far[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray_far[0][index];
    ssData = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
}

void ssNpcSetFireMode(uint32_t npc, uint32_t mode)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *aim;
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) = (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) & ~0xF) | (mode & 0xF);
    if (mode) {
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) |= 0x40;
        if (**(uint32_t **)(object + 0x1C) & 0x80) {
            aim = *(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8);
            if ((*(uint32_t *)(aim + 0x24) & 0x1F0000) == 0) {
                aim[0x38] = 0;
            }
        }
    }
}

void ssNpcSetTarget(uint32_t npc, uint32_t target)
{
    void NPCChangingTarget(int32_t id, uint32_t target, int32_t current);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (**(uint32_t **)(object + 0x1C) & 0x80) {
        NPCChangingTarget(*(int16_t *)(object + 2), target, **(int16_t **)(object + 0x14));
        (*(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8))[0x38] = 0;
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = target;
}

void ssNpcSetTargetModifier(uint32_t npc, int32_t modifier)
{
    typedef struct SfObjectInfoMod {
        uint8_t pad_00[0x24];
        uint16_t low_24 : 8;
        uint16_t target_modifier_24 : 4;
        uint16_t high_24 : 4;
        uint8_t pad_26[76 - 0x26];
    } SfObjectInfoMod;
    extern SfObjectInfoMod *gObjectInfoMod __asm__("gameObjectsInfo");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoMod[*(int16_t *)(object + 2)].target_modifier_24 = modifier - 7;
}

void ssNpcFakeSetFireMode(uint32_t npc, uint32_t value)
{
    typedef struct SfObjectInfoFlags28 {
        uint8_t pad_00[0x28];
        uint32_t low_28 : 4;
        uint32_t fire_mode_28 : 4;
        uint32_t mid_28 : 5;
        uint32_t miss_fire_28 : 1;
        uint32_t high_28 : 18;
        uint8_t pad_2c[76 - 0x2C];
    } SfObjectInfoFlags28;
    extern SfObjectInfoFlags28 *gObjectInfoFlags28 __asm__("gameObjectsInfo");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoFlags28[*(int16_t *)(object + 2)].fire_mode_28 = value;
}

void ssNpcFakeSetMissFire(uint32_t npc, uint32_t value)
{
    typedef struct SfObjectInfoFlags28 {
        uint8_t pad_00[0x28];
        uint32_t low_28 : 4;
        uint32_t fire_mode_28 : 4;
        uint32_t mid_28 : 5;
        uint32_t miss_fire_28 : 1;
        uint32_t high_28 : 18;
        uint8_t pad_2c[76 - 0x2C];
    } SfObjectInfoFlags28;
    extern SfObjectInfoFlags28 *gObjectInfoMissFire28 __asm__("gameObjectsInfo");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoMissFire28[*(int16_t *)(object + 2)].miss_fire_28 = value;
}
