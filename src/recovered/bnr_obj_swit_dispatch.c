#include "sf/recovered.h"

void OBJ_SWIT_0000(uint8_t *packet)
{
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
#define OBJECT_AT(id) ((uint8_t *)(uintptr_t)gGobjArray[(id)])
#define REF_OF(id) (*(int32_t *)(gameObjectsInfo + (id) * 76 + 0x30))
#define ANIM_OF(obj) (*(uint8_t **)((obj) + 8))
#define IS_PLAYER(id) ((id) == OBJECT_ID(gPlayerInfoFirst) || \
                       (gMultiPlayerFlag && (id) == OBJECT_ID(gPlayerInfoSecond)))

    extern uint8_t *gPlayerInfoFirst __asm__("gPlayerInfo");
    extern uint8_t *gPlayerInfoSecond __asm__("sf_gPlayer2Info");
    extern uint8_t gMultiPlayerFlag;
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern int32_t UseItemAlreadyInList(int32_t, int32_t);
    extern uint8_t UseStringAlreadyInList(int32_t, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int32_t, int32_t, uint8_t, uint8_t,
                                           int32_t, int32_t, int32_t, int32_t);
    extern void ObjectIDGetPosition(int32_t, SfOffset4 *);
    extern void ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *, SfOffset4 *);
    extern void UseActionStringMsg(int32_t, int32_t, int32_t, int32_t);
    extern void SysExeTickQueueTimer(void *, int32_t, uint8_t *);
    extern void UseObjReactivate(uint8_t *);
    extern void ObjectBeaconUpdate(uint8_t *, int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    extern void SWITCHObjInit(uint8_t *, int32_t);
    register int32_t objectIndex __asm__("$2") = *(int32_t *)(packet + 8);
    register volatile SfAddress *objects __asm__("$3") = (volatile SfAddress *)gGobjArray;
    uint8_t *object;
    register uint32_t message __asm__("$4");
    register int32_t id __asm__("$7");
    register uint8_t *recordBase __asm__("$3");
    register uint8_t *record __asm__("$2");
    register uint32_t firstMessage __asm__("$3");
    register int32_t kind __asm__("$16");
    register int32_t sound __asm__("$19");
    SfOffset4 position;
    int32_t actor;
    register uint8_t *anim __asm__("$4");
    register uint32_t flags __asm__("$3");

    __asm__ ("" : "=r"(objectIndex), "=r"(objects) : "0"(objectIndex), "1"(objects));
    object = (uint8_t *)(uintptr_t)objects[objectIndex];
    message = *(volatile uint16_t *)packet;
    id = OBJECT_ID(object);
    __asm__ ("" : "=r"(id), "=r"(message) : "0"(id), "1"(message) : "memory");
    recordBase = gameObjectsInfo;
    __asm__ ("" : "=r"(message), "=r"(id), "=r"(recordBase)
                : "0"(message), "1"(id), "2"(recordBase));
    record = (uint8_t *)((uint32_t)id * 76 + (uintptr_t)recordBase);
    __asm__ ("" : "=r"(record) : "0"(record));
    firstMessage = 5;
    __asm__ ("" : "=r"(firstMessage) : "0"(firstMessage));
    kind = record[0x2a];
    sound = *(int16_t *)(record + 0x4a);
    __asm__ ("" : "=r"(kind), "=r"(sound) : "0"(kind), "1"(sound));
    if (message == firstMessage) {
        CobjAddBulletCollisionBoxGobj(object, 1, 0, (uint32_t)(kind - 88) < 2 || kind == 90);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 0);
    } else if (message == 4) {
        CobjRemoveBulletCollisionBoxGobj(object);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
    } else if (message == 16) {
        uint32_t enabled = object[0] | 4;
        object[0] = enabled;
        if (!(enabled & 0x20)) {
            SysPostMessage(18, 3, OBJECT_ID(object), *(int32_t *)(packet + 12), 0, 0, 0, 0);
            UseAddUseString(*(int32_t *)(packet + 12), object, 35);
        }
    } else if (message == 17) {
        register uint32_t active __asm__("$2") = object[0];
        register uint32_t cleared __asm__("$3");
        cleared = active & 0xfb;
        __asm__ ("" : "=r"(cleared) : "0"(cleared), "r"(active));
        active &= 0x20;
        __asm__ ("" : "=r"(active) : "0"(active));
        object[0] = cleared;
        if (!active) {
            if ((uint8_t)UseItemAlreadyInList(*(int32_t *)(packet + 12), OBJECT_ID(object)))
                SysPostMessage(23, 4, OBJECT_ID(object), *(int32_t *)(packet + 12), 0, 0, 0, 0);
            if (UseStringAlreadyInList(*(int32_t *)(packet + 12), OBJECT_ID(object)))
                UseRemoveUseString(*(int32_t *)(packet + 12), OBJECT_ID(object));
        }
    } else if (message == 12) {
        if (kind == 90) {
            register uint8_t more __asm__("$19") = 1;
            register int32_t target __asm__("$16") = id;
            __asm__ ("" : "=r"(more), "=r"(target) : "0"(more), "1"(target));
            do {
                target = REF_OF(target);
                if (target != -1) {
                    uint8_t *next = OBJECT_AT(target);
                    if (next != 0) {
                        if (next[0x26] == 4)
                            more = 0;
                        else if (next[0x26] == 8 && (ANIM_OF(next)[10] & 8))
                            EGSAnimShowDetailDef(ANIM_OF(next));
                    }
                    SysPostMessage(18, 3, *(int32_t *)(packet + 4), target, 0, 0, 0, 0);
                } else {
                    more = 0;
                }
            } while (more);
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)OBJECT_ID(object) | 0xa0000, 0, 0, 0);
            anim = ANIM_OF(object);
            __asm__ ("" : "=r"(anim) : "0"(anim));
            if (!(anim[10] & 8))
                object[0x27] |= 2;
            else
                EGSAnimShowDetailDef(anim);
        } else {
            register int32_t source __asm__("$3") = *(int32_t *)(packet + 4);
            register uint32_t proximityKind __asm__("$2");
            __asm__ ("" : "=r"(source) : "0"(source));
            if (IS_PLAYER(source)) {
                proximityKind = (uint32_t)(kind - 88);
                __asm__ ("" : "=r"(proximityKind) : "0"(proximityKind));
                if (proximityKind < 2)
                    SysPostMessage(18, 5, *(int32_t *)(packet + 4), id, 0, 0, 0, 0);
            }
        }
    } else if (message == 18) {
        register uint32_t switched __asm__("$4");
        flags = object[0];
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (!(flags & 0x10)) {
            if (flags & 0x20)
                return;
            switched = flags | 0x20;
            __asm__ ("" : "=r"(switched) : "0"(switched));
            object[0] = switched;
            if (kind == 86) {
                register int32_t source __asm__("$3") = *(int32_t *)(packet + 4);
                register uint32_t cleared __asm__("$2");
                __asm__ ("" : "=r"(source) : "0"(source));
                if (IS_PLAYER(source)) {
                    cleared = switched & 0xdf;
                    __asm__ ("" : "=r"(cleared) : "0"(cleared));
                    object[0] = cleared;
                } else {
                    SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)OBJECT_ID(object) | 0xa0000, 0, 0, 0);
                    ObjectRefMultiSYSPOSTMSG4Ex(OBJECT_ID(object), *(int16_t *)(packet + 4),
                                               18, 3, 0, 0, 0, 0);
                }
                return;
            }
            {
                register int32_t source __asm__("$3") = *(int32_t *)(packet + 4);
                register int32_t firstPlayer __asm__("$4") = OBJECT_ID(gPlayerInfoFirst);
                __asm__ ("" : "=r"(source), "=r"(firstPlayer) : "0"(source), "1"(firstPlayer));
                if (source != firstPlayer &&
                    (!gMultiPlayerFlag || source != OBJECT_ID(gPlayerInfoSecond)))
                    *(int32_t *)(packet + 4) = firstPlayer;
            }
            ObjectIDGetPosition(OBJECT_ID(object), &position);
            ObjectPlaySong(kind, sound, 0, 0, 3, 0, &position);
            actor = *(int32_t *)(packet + 4);
            if (IS_PLAYER(actor))
                UseActionStringMsg(actor, kind, 35, sound);
            if (kind != 85) {
                ObjectRefMultiSYSPOSTMSG4Ex(OBJECT_ID(object), *(int16_t *)(packet + 4),
                                           18, 3, 0, 0, 0, 0);
            } else {
                register int32_t reference __asm__("$7") = REF_OF(OBJECT_ID(object));
                __asm__ ("" : "=r"(reference) : "0"(reference));
                if (reference != -1) {
                    /* Keep the message in its full O32 argument register for the delay slot. */
                    extern void postControlMessage(uint32_t, uint32_t, uint32_t, uint32_t,
                                                   uint32_t, uint32_t, uint32_t, uint32_t)
                        __asm__("SysPostMessage");
                    register uint32_t controlMessage __asm__("$4") = 33;
                    register int32_t source __asm__("$6") = *(int32_t *)(packet + 4);
                    __asm__ ("" : "=r"(source), "=r"(controlMessage) : "0"(source), "1"(controlMessage));
                    postControlMessage(controlMessage, 3, source, reference, -1, 0, 0, 0);
                }
            }
            if (object[1] & 1) {
                actor = *(int32_t *)(packet + 4);
                if (IS_PLAYER(actor) && UseStringAlreadyInList(actor, OBJECT_ID(object))) {
                    object[0] |= 0x80;
                    SysExeTickQueueTimer(UseObjReactivate, 20, object);
                }
                *(uint16_t *)(*(uint8_t **)(object + 24) + 8) =
                    *(uint16_t *)(*(uint8_t **)(object + 24) + 6);
                object[0] &= ~0x20;
            } else {
                ObjectBeaconUpdate(object, 0);
            }
            actor = *(int32_t *)(packet + 4);
            if (IS_PLAYER(actor) && UseStringAlreadyInList(actor, OBJECT_ID(object)))
                UseObject(*(int32_t *)(packet + 4), object);
            anim = ANIM_OF(object);
            __asm__ ("" : "=r"(anim) : "0"(anim));
            flags = anim[10];
            __asm__ ("" : "=r"(flags) : "0"(flags));
            if (flags & 8) {
                register uint32_t toggled __asm__("$2") = flags ^ 4;
                __asm__ ("" : "=r"(toggled) : "0"(toggled));
                anim[10] = toggled;
            }
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)OBJECT_ID(object) | 0xa0000, 0, 0, 0);
            LevelCheckObjectives(object, kind, 0);
        } else {
            UseLockedStringMsg(*(int32_t *)(packet + 4), id, kind);
        }
    } else if (message == 47) {
        flags = object[0];
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (!(flags & 0x10)) {
            register uint32_t locked __asm__("$2") = flags | 0x10;
            __asm__ ("" : "=r"(locked) : "0"(locked));
            object[0] = locked;
        }
    } else if (message == 25) {
        flags = object[0];
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (flags & 0x10) {
            register uint32_t unlocked __asm__("$2") = flags & 0xef;
            __asm__ ("" : "=r"(unlocked) : "0"(unlocked));
            object[0] = unlocked;
        }
    } else if (message == 39) {
        **(uint32_t **)(packet + 12) = (object[0x27] >> 1) & 1;
        flags = object[0];
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (!(flags & 0x80)) {
            **(uint16_t **)(packet + 16) = flags;
        } else {
            flags &= 0x5f;
            object[0] = flags;
            **(uint16_t **)(packet + 16) = flags;
            object[0] |= 0xa0;
        }
    } else if (message == 40) {
        int32_t snapshot = **(uint16_t **)(packet + 16);
        object[0] = snapshot;
        if (snapshot & 0x20) {
            anim = ANIM_OF(object);
            __asm__ ("" : "=r"(anim) : "0"(anim));
            if (anim[10] & 8)
                EGSAnimShowDetailDef(anim);
            if (!(object[1] & 1))
                ObjectBeaconUpdate(object, 0);
        }
        if (**(uint32_t **)(packet + 12)) {
            object[0x27] |= 2;
            if (kind == 90) {
                register int32_t target __asm__("$16") = OBJECT_ID(object);
                register uint8_t more __asm__("$17") = 1;
                __asm__ ("" : "=r"(target), "=r"(more) : "0"(target), "1"(more));
                do {
                    target = REF_OF(target);
                    if (target != -1) {
                        uint8_t *next = OBJECT_AT(target);
                        if (next != 0) {
                            register int32_t nextKind __asm__("$3") = next[0x26];
                            __asm__ ("" : "=r"(nextKind) : "0"(nextKind));
                            if (nextKind == 4)
                                more = 0;
                            else if (nextKind == 8 && (ANIM_OF(next)[10] & 8))
                                EGSAnimShowDetailDef(ANIM_OF(next));
                        }
                    } else {
                        more = 0;
                    }
                } while (more);
            }
        }
    } else if (message == 2) {
        SWITCHObjInit(object, kind);
    }
#undef IS_PLAYER
#undef ANIM_OF
#undef REF_OF
#undef OBJECT_AT
#undef OBJECT_ID
}
