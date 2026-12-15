#include "sf/recovered.h"

/* AUTHORED name: OBJ_INTR.BNR +0x0000, interaction message dispatcher.
 * Local BALs at +0xAC8 and +0xAEC reach the helper at +0xD74. */
void OBJ_INTR_0000(uint8_t *msg)
{
#define AT(index) ((uint8_t *)(uintptr_t)gGobjArray[index])
#define ID(o) (*(int16_t *)((o) + 2))
#define INDEX (*(int32_t *)(msg + 8))
#define ACTOR (*(int32_t *)(msg + 4))
#define ARG (*(int32_t *)(msg + 12))
#define PLAYER(i) ((i) == ID(gPlayerInfo) || (gMultiPlayerFlag && (i) == ID(sf_gPlayer2Info)))
#define ANIM (*(uint8_t **)(obj + 8))
#define HEALTH (*(int16_t **)(obj + 24))
#define MODELS (**(uint8_t **)(gameObjectsModelInfo + 20 * *(int32_t *)(gameObjectsInfo + 76 * INDEX) + 4))
#define INV(o) (*(uint8_t **)((o) + 32))
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info, *gameObjectsModelInfo;
    extern int16_t gSysInfo;
    extern uint8_t gWeaponPickupAmmo[];
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern uint8_t UseStringAlreadyInList(int32_t, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int32_t, int32_t, uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t);
    extern void ObjectIDGetPosition(int32_t, int32_t *);
    extern void ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *, int32_t *);
    extern void UseActionStringMsg(int32_t, int32_t, int32_t, int32_t);
    extern void ObjectBeaconUpdate(uint8_t *, int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    extern void ObjectRadarAdd(int32_t);
    extern void ObjectRadarRemove(int32_t);
    extern int32_t func_8014C8A4(int32_t);
    extern void WeaponSpecialUse(uint8_t *, int32_t);
    extern void WeaponRemove(uint8_t *, int32_t);
    extern void WeaponFlameThrower(uint8_t *, int32_t);
    extern void ObjectHugeExplosion(uint8_t *, int32_t);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void INTERACTObjInit(uint8_t *, int32_t, int32_t);
    extern void OBJ_INTR_0D74(uint8_t *, uint8_t *);
    extern int rand(void);

    /* Item bits are indexed from a byte pointer which can be unaligned. */
    auto inline int32_t hasItem(int32_t bit, uint8_t *ptr)
    {
        int offset = (uintptr_t)ptr & 3;
        if (offset) {
            bit += offset << 3;
            ptr = (uint8_t *)((uintptr_t)ptr & ~3);
        }
        {
            int word = bit >> 5;
            uint32_t mask = 1u << (bit & 31);
            return ((uint32_t *)ptr)[word] & mask;
        }
    }

    uint8_t *obj = AT(INDEX);
    int32_t message = *(uint16_t *)msg;
    register int32_t kind __asm__("$18") = gameObjectsInfo[76 * ID(obj) + 42];
    int32_t flags = *(int16_t *)(gameObjectsInfo + 76 * ID(obj) + 74);
    int32_t pos[4], other[4];

    if (message == 5) {
        if (!MODELS) return;
        if (kind == 11) {
            if (*obj & 32) {
                if (!(flags & 2)) {
                    /* Keep the used and unused paths separate in both collision cases. */
                    __asm__ volatile ("" : : "r"(flags));
                    return;
                }
            } else if (!(flags & 1)) return;
        }
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, (uint32_t)(kind - 11) < 2);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 0);
        if ((obj[39] & 32) && !(*obj & 32)) ObjectRadarAdd(ID(obj));
    } else if (message == 4) {
        if (!MODELS) return;
        if (kind == 11) {
            if (*obj & 32) {
                if (!(flags & 2)) return;
                __asm__ volatile ("" : : "r"(flags));
            } else if (!(flags & 1)) return;
        }
        CobjRemoveBulletCollisionBoxGobj(obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        if ((obj[39] & 32) && !(*obj & 32)) ObjectRadarRemove(ID(obj));
    } else if (message == 16) {
        int32_t actor, action, style;
        if (*obj & 4) return;
        actor = ARG;
        *obj |= 4;
        if (*obj & 32) return;
        if (!(*obj & 16) || (obj[1] && hasItem(obj[1], INV(AT(actor)) + 60))) {
            uint8_t *part;
            ObjectIDGetPosition(ID(obj), pos);
            part = *(uint8_t **)(AT(actor) + 12);
            other[0] = *(int16_t *)(part + 264);
            other[1] = *(int16_t *)(part + 266);
            other[2] = *(int16_t *)(part + 268);
            if (kind != 12) {
                if (kind != 119) {
                    action = 34;
                    if (pos[1] >= other[1] + 64) {
                        action = 18;
                        if (kind == 49 && gSysInfo == 4 && pos[1] >= other[1] + 192)
                            action = 46;
                    }
                } else {
                    action = 27;
                }
                style = 34;
            } else {
                action = 19;
                style = 32;
            }
            if (!UseStringAlreadyInList(actor, ID(obj))) {
                SysPostMessage(action, 4, ID(obj), actor, 0, 0, 0, 0);
                UseAddUseString(actor, obj, style);
            }
        } else UseLockedStringMsg(ARG, ID(obj), kind);
    } else if (message == 17) {
        int32_t actor;
        if (!(*obj & 4)) return;
        actor = ARG;
        *obj &= ~4;
        if (*obj & 32) return;
        if (!(*obj & 16) || (obj[1] && hasItem(obj[1], INV(AT(actor)) + 60))) {
            UseRemoveUseString(actor, ID(obj));
            SysPostMessage(23, 4, ID(obj), actor, 0, 0, 0, 0);
        }
    } else if (message == 18 || message == 34 || message == 19 || message == 46 || message == 27) {
        uint8_t *actor = AT(ACTOR);
        if (!PLAYER(ACTOR)) {
            *obj |= 32;
            if (ANIM[10] & 8) EGSAnimShowDetailDef(ANIM);
            EGSDisplayRemoveDamage(obj);
            if (kind == 11) ObjectBeaconUpdate(obj, 0);
        } else {
            int32_t mode, sound;
            if (*obj & 32) return;
            if ((*obj & 16) && (!obj[1] || !hasItem(obj[1], INV(actor) + 60))) return;
            *obj |= 32;
            if (ID(actor) == ACTOR)
                UseActionStringMsg(ID(actor), kind, kind != 12 ? 34 : 32, flags);
            mode = 1;
            sound = 20;
            if (obj[1]) {
                int32_t alt = gMultiPlayerFlag ? func_8014C8A4(obj[1])
                                              : (int8_t)gWeaponPickupAmmo[36 * obj[1] + 6];
                if (alt >= 0) sound = alt;
            }
            if (MODELS && kind != 12) {
                if (ANIM[10] & 8) EGSAnimShowDetailDef(ANIM);
                EGSDisplayRemoveDamage(obj);
            }
            if (kind == 11) {
                int32_t item = obj[1];
                WeaponSpecialUse(actor, item);
                if (!gWeaponPickupAmmo[36 * item]) {
                    register uint8_t *entry __asm__("$2") = INV(actor);
                    entry += 4 * item;
                    if (!*(uint16_t *)(entry + 70))
                        WeaponRemove(actor, item);
                }
                if (!(flags & 2)) obj[39] |= 2;
                if (flags & 1) ObjectBeaconUpdate(obj, 0);
                else {
                    ANIM[8] &= ~8;
                    HEALTH[4] = HEALTH[3];
                }
            } else if (kind == 12) {
                if (PLAYER(ACTOR)) {
                    mode = 2;
                    sound = (rand() & 1) ? 33 : 34;
                    ObjectRefMultiSYSPOSTMSG4Ex(ID(obj), *(int16_t *)(msg + 4), 18, 3, 0, 0, 0, 0);
                }
            } else if (kind == 107) {
                int32_t item = obj[1];
                WeaponSpecialUse(actor, item);
                if (!gWeaponPickupAmmo[36 * item]) {
                    register uint8_t *entry __asm__("$2") = INV(actor);
                    entry += 4 * item;
                    if (!*(uint16_t *)(entry + 70))
                        WeaponRemove(actor, item);
                }
            } else if (kind == 119) WeaponSpecialUse(actor, obj[1]);
            ObjectIDGetPosition(ID(obj), pos);
            ObjectPlaySong(kind, flags, 0, mode, sound, 0, pos);
            UseObject(ACTOR, obj);
        }
        if (gObjectInteractionCallback) gObjectInteractionCallback(ID(obj));
        SysPostMessage(1, 2, 65535, 65535, (uint16_t)ID(obj) | 0xa0000, 0, 0, 0);
        LevelCheckObjectives(obj, kind, 0);
    } else if (message == 47) {
        if (!(*obj & 16)) *obj |= 16;
    } else if (message == 25) {
        if (*obj & 16) *obj &= ~16;
    } else if (message == 6) {
        if (kind == 103) WeaponFlameThrower(gPlayerInfo, 1);
    } else if (message == 7) {
        if (kind == 103) WeaponFlameThrower(gPlayerInfo, 0);
    } else if (message == 12) {
        if (HEALTH[4] > 0) return;
        OBJ_INTR_0D74(gPlayerInfo, obj);
        if (gMultiPlayerFlag) OBJ_INTR_0D74(sf_gPlayer2Info, obj);
        if (obj[39] & 32) ObjectRadarRemove(ID(obj));
        if (kind == 11) {
            if (flags & 1) ObjectBeaconUpdate(obj, 0);
            if (!(flags & 4)) ObjectHugeExplosion(obj, ACTOR);
            obj[39] |= 2;
        } else if (kind == 12) ObjectElectronicDestruction(obj, ACTOR);
    } else if (message == 39) {
        *(int32_t *)ARG = obj[39];
        **(uint16_t **)(msg + 16) = *obj;
    } else if (message == 40) {
        obj[39] = *(int32_t *)ARG;
        *obj = **(uint16_t **)(msg + 16);
        if (kind != 11) {
            if (MODELS && (ANIM[10] & 8)) {
                if (kind != 12) {
                    if ((*(uint32_t *)obj & 40) == 32) EGSAnimShowDetailDef(ANIM);
                } else if (HEALTH[4] <= 0) EGSAnimShowDetailDef(ANIM);
            }
        } else if (HEALTH[4] > 0) {
            if (flags & 1) {
                if ((*obj & 32) && !(flags & 2)) {
                    ObjectBeaconUpdate(obj, 0);
                    obj[39] |= 2;
                } else ANIM[8] &= ~8;
            } else if (flags & 2) {
                if (*obj & 32) ANIM[8] &= ~8;
                else ANIM[8] |= 8;
            }
        } else ANIM[8] |= 8;
    } else if (message == 2) INTERACTObjInit(obj, kind, flags);

#undef AT
#undef ID
#undef INDEX
#undef ACTOR
#undef ARG
#undef PLAYER
#undef ANIM
#undef HEALTH
#undef MODELS
#undef INV
}

/* OBJ_INTR.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_intr_* section symbols. */

/* AUTHORED name: OBJ_INTR.BNR +0x0D74 (no SYPHON.MAP symbol). Posts message 17 when the use string is listed and flag 0x20 is clear; bal callers +0xAC8, +0xAEC. */
void OBJ_INTR_0D74(uint8_t *user, uint8_t *used)
{
    extern uint8_t UseStringAlreadyInList(int32_t a, int32_t b);
    if (UseStringAlreadyInList(*(int16_t *)(user + 2), *(int16_t *)(used + 2)) && !(used[0] & 0x20))
        SysPostMessage(17, 5, *(int16_t *)(user + 2), *(int16_t *)(used + 2),
                       *(int16_t *)(user + 2), 0, 0, 0);
}
