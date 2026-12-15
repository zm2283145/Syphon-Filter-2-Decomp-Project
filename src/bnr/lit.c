#include "sf/recovered.h"

void OBJ_LIT_0000(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define TARGET(obj) (*(int16_t **)((obj) + 24))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern int32_t OBJ_LIT_0748(int32_t);
    extern int32_t OBJ_LIT_0770(int32_t);
    extern void OBJ_LIT_0790(uint8_t *, SfAddress, int32_t);
    extern void OBJ_LIT_091C(uint8_t *, int32_t);
    extern void OBJ_LIT_0A0C(uint8_t *, SfAddress, int32_t, uint8_t);
    extern void LIGHTObjInit(uint8_t *, int32_t);
    extern void CobjAddWindowGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveWindowGobj(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectBlinkingLightUpdateForShow(uint8_t *);
    extern void ObjectSetLightState(uint8_t *, int32_t);
    extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void ObjectStopAmbientSoundCheck(int32_t, int32_t, int32_t);
    extern void ObjectBeamCheckAndDestroy(uint8_t *);
    extern void DamageDestroyImmediately(uint32_t, int32_t);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void ObjectGlassForceShatter(int32_t, uint8_t *, int32_t, int32_t, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern uint8_t *gPlayerInfo;
    register uint8_t *msg __asm__("$18") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t kind __asm__("$17");
    register SfAddress model __asm__("$19");
    register int32_t sound __asm__("$20");
    register uint32_t first __asm__("$4");
    register int32_t hideMessage __asm__("$21");
    register uint32_t message __asm__("$3");
    register SfAddress *objects __asm__("$3");
    register int32_t index __asm__("$2");
    register int32_t id __asm__("$5");
    register uint8_t *record __asm__("$2");
    register uint8_t *anim __asm__("$3");

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    obj = (uint8_t *)(uintptr_t)objects[index];
    __asm__ volatile ("" : "=r"(obj) : "0"(obj) : "memory");
    first = 9;
    __asm__ ("" : "=r"(first) : "0"(first), "r"(obj));
    id = OBJECT_ID(obj);
    __asm__ ("" : "=r"(id) : "0"(id) : "memory");
    {
        register int32_t offset __asm__("$2");
        register uint8_t *base __asm__("$3") = gameObjectsInfo;
        __asm__ ("" : "=r"(id), "=r"(base) : "0"(id), "1"(base));
        offset = id * 76;
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
    }
    __asm__ ("" : "=r"(record) : "0"(record) : "memory");
    anim = ANIM(obj);
    kind = record[42];
    __asm__ ("" : "=r"(anim), "=r"(kind) : "0"(anim), "1"(kind));
    model = *(SfAddress *)(anim + 12);
    message = *(volatile uint16_t *)msg;
    sound = *(int16_t *)(record + 74);
    __asm__ ("" : "=r"(model), "=r"(message), "=r"(sound) : "0"(model), "1"(message), "2"(sound));

    if (message == first) {
        if (obj[0] & 0x20)
            OBJ_LIT_0790(obj, model, kind);
    } else if (message == 5) {
        uint32_t flags = obj[0];
        if (flags & 0x40)
            return;
        if (!(flags & 0x10))
            goto disableImmediately;
        obj[0] = flags | 0x40;
        if ((uint8_t)OBJ_LIT_0748(kind)) {
            if ((uint8_t)OBJ_LIT_0770(kind))
                CobjAddWindowGobj(obj, 1, 0, 0);
            else
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        flags = obj[0];
        if (flags & 0x20) {
            register uint32_t lit __asm__("$2");
            ObjectBlinkingLightUpdateForShow(obj);
            flags = obj[0];
            lit = flags & 1;
            __asm__ ("" : "=r"(lit) : "0"(lit));
            if (lit && (flags & 0x40) && TARGET(obj)[4] > 0)
                obj[36] |= 0x40;
        } else if (flags & 2) {
            goto flareOn;
        } else {
            ObjectSetLightState(obj, 1);
        }
        if (obj[0] & 2) {
flareOn:
            OBJ_LIT_0A0C(obj, model, kind, 1);
            ObjectStartAmbientSoundCheck(kind, sound, 1, (int32_t)(uintptr_t)obj, 0);
        }
        if (kind == 128)
            OBJ_LIT_091C(obj, obj[0] & 2);
        return;
disableImmediately:
        DamageDestroyImmediately(-1, id);
    } else {
        hideMessage = 4;
        __asm__ ("" : "=r"(hideMessage) : "0"(hideMessage));
        if (message == hideMessage) {
            uint32_t flags = obj[0];
            if (!(flags & 0x40))
                return;
            obj[0] = flags & 0xbf;
            if (flags & 2) {
                OBJ_LIT_0A0C(obj, model, kind, 0);
                ObjectStopAmbientSoundCheck(kind, sound, 1);
            }
            {
                register uint32_t lit __asm__("$2");
                flags = obj[0];
                lit = flags & 0x20;
                __asm__ ("" : "=r"(lit) : "0"(lit));
                if (lit) {
                    lit = flags & 1;
                    __asm__ ("" : "=r"(lit) : "0"(lit));
                    if (lit && (flags & 0x40) && TARGET(obj)[4] > 0)
                        obj[36] &= ~0x40;
                }
            }
            if ((uint8_t)OBJ_LIT_0748(kind)) {
                if ((uint8_t)OBJ_LIT_0770(kind))
                    CobjRemoveWindowGobj(obj);
                else
                    CobjRemoveBulletCollisionBoxGobj(obj);
            }
        } else if (message == 12) {
            uint32_t flags;
            uint8_t *anim;
            if (TARGET(obj)[4] > 0)
                return;
            ObjectBeamCheckAndDestroy(obj);
            flags = obj[0];
            obj[0] = flags & 0xef;
            if (flags & 2) {
                ObjectSetLightState(obj, 0);
                if (kind == 128)
                    OBJ_LIT_091C(obj, 0);
                if (obj[0] & 0x40) {
                    OBJ_LIT_0A0C(obj, model, kind, 0);
                    ObjectStopAmbientSoundCheck(kind, sound, 1);
                    if (TARGET(obj)[1] == hideMessage)
                        ObjectElectronicDestruction(obj, *(int32_t *)(msg + 4));
                }
            }
            if ((uint8_t)OBJ_LIT_0770(kind)) {
                if (obj[0] & 0x20) {
                    obj[0] &= ~1;
                    obj[36] &= ~0x40;
                }
                obj[39] |= 2;
                return;
            }
            if (obj[0] & 0x40) {
                int32_t type = TARGET(obj)[1];
                register int32_t amount __asm__("$6");
                if ((uint32_t)(type - 5) >= 2 && type != 10) {
                    volatile int32_t position[4];
                    register int32_t *frame __asm__("$3");
                    register int32_t y __asm__("$2");
                    register int32_t z __asm__("$3");
                    register int32_t *point __asm__("$7");
                    amount = 10;
                    __asm__ ("" : "=r"(amount) : "0"(amount));
                    frame = *(int32_t **)(ANIM(obj) + 12);
                    __asm__ volatile ("" : "=r"(frame) : "0"(frame) : "memory");
                    position[0] = frame[5];
                    y = frame[6];
                    __asm__ volatile ("" : "=r"(y) : "0"(y) : "memory");
                    point = (int32_t *)position;
                    __asm__ ("" : "=r"(point) : "0"(point));
                    position[1] = y;
                    z = frame[7];
                    __asm__ ("" : "=r"(z) : "0"(z));
                    position[1] = -y;
                    *(int32_t *)&position[2] = z;
                    if (kind != 59)
                        amount = 5;
                    ObjectGlassForceShatter(*(int32_t *)(msg + 4), obj, amount,
                                            (int32_t)(uintptr_t)point, (int32_t)(uintptr_t)point);
                }
            }
            anim = ANIM(obj);
            if (!(anim[10] & 8))
                return;
            EGSAnimShowDetailDef(anim);
            if (obj[0] & 0x40)
                EGSDisplayRemoveDamage(obj);
            *(uint32_t *)(*(uint8_t **)(ANIM(obj) + 16) + 40) &= ~0x100000u;
        } else if (message - 18 < 2) {
            if (TARGET(obj)[4] > 0) {
                if (!(uint8_t)OBJ_LIT_0748(kind))
                    TARGET(obj)[4] = 1;
                if (obj[0] & 0x20)
                    obj[0] &= ~1;
                obj[1] |= 0x80;
                DamageDestroyImmediately(OBJECT_ID(gPlayerInfo), OBJECT_ID(obj));
            } else {
                if ((uint8_t)OBJ_LIT_0748(kind))
                    TARGET(obj)[4] = TARGET(obj)[3];
                else
                    TARGET(obj)[4] = 32767;
                if (obj[0] & 0x20)
                    obj[0] |= 1;
                obj[1] &= ~0x80;
                ObjectSetLightState(obj, 1);
            }
            goto updateLinked;
        } else if (message == 39) {
            if (TARGET(obj)[4] > 0) {
                register uint32_t flags __asm__("$4");
                **(int16_t **)(msg + 16) = ((obj[0] >> 4) ^ 1) & 1;
                flags = obj[0];
                __asm__ ("" : "=r"(flags) : "0"(flags));
                if (flags & 0x20) {
                    register uint32_t lit __asm__("$2") = flags & 1;
                    register uint32_t *out __asm__("$3");
                    __asm__ ("" : "=r"(lit) : "0"(lit) : "memory");
                    out = *(uint32_t **)(msg + 12);
                    *out = lit;
                }
            }
        } else if (message == 40) {
            if (TARGET(obj)[4] > 0) {
                if (**(int16_t **)(msg + 16))
                    obj[0] &= ~0x10;
                if (obj[0] & 0x20) {
                    if (**(int32_t **)(msg + 12)) {
                        obj[0] |= 1;
                    } else {
                        uint8_t *anim = ANIM(obj);
                        if (anim[10] & 8)
                            EGSAnimShowDetailDef(anim);
                    }
                }
            } else {
                obj[1] |= 0x80;
                obj[0] &= ~0x10;
            }
updateLinked:
            if (kind == 128)
                OBJ_LIT_091C(obj, TARGET(obj)[4] > 0);
        } else if (message == 2) {
            LIGHTObjInit(obj, kind);
        }
    }
#undef OBJECT_ID
#undef TARGET
#undef ANIM
}

/* OBJ_LIT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_lit_* section symbols. */

/* AUTHORED name: OBJ_LIT.BNR +0x0748 (no SYPHON.MAP symbol). Object-kind predicate (not 99, 57 or 62); bal callers +0xD0, +0x298, +0x4FC, +0x564. */
int32_t OBJ_LIT_0748(int32_t kind)
{
    int32_t result = 0;
    if (kind != 99 && kind != 57)
        result = kind != 62;
    return result;
}

/* AUTHORED name: OBJ_LIT.BNR +0x0770 (no SYPHON.MAP symbol). Object-kind predicate (not 59, 60 or 53); bal callers +0xE4, +0x2AC, +0x398. */
int32_t OBJ_LIT_0770(int32_t kind)
{
    int32_t result = 0;
    if (kind != 59 && kind != 60)
        result = kind != 53;
    return result;
}

/* AUTHORED name: OBJ_LIT.BNR +0x0790 (no SYPHON.MAP symbol); bal caller +0x98. */
void OBJ_LIT_0790(uint8_t *gobj, SfAddress model, int32_t kind)
{
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void OBJ_LIT_0A0C(uint8_t *gobj, SfAddress model, int32_t kind, uint8_t mode);
    extern void OBJ_LIT_091C(uint8_t *gobj, int32_t on);
    register uint32_t flags __asm__("$3") = gobj[0];
    register uint32_t enabled __asm__("$2");
    register uint32_t count __asm__("$2");
    register uint32_t countdown __asm__("$3");
    uint8_t *anim;

    if (!(flags & 0x40))
        return;
    /* Keep the native flag tests separate; this emits no instructions. */
    __asm__ ("" : "=r"(flags) : "0"(flags));
    enabled = flags & 1;
    if (!enabled || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)
        return;
    count = gobj[1];
    countdown = (count & 0x7f) - 1;
    count = (count & 0x80) | (countdown & 0x7f);
    gobj[1] = count;
    if (count & 0x7f)
        return;

    ObjectSetLightState(gobj, ((gobj[0] >> 1) ^ 1) & 1);
    gobj[0] |= 0x10;
    anim = *(uint8_t **)(gobj + 8);
    gobj[1] = (gobj[1] & 0x80) | (gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 74] & 0x7f);
    if (anim[10] & 8) {
        if (!(gobj[0] & 2))
            EGSAnimShowDetailDef(anim);
        else
            EGSAnimHideDetailDef(anim);
    }

    SF_SCRATCHPAD_CALL(OBJ_LIT_0A0C(gobj, model, kind, (gobj[0] >> 1) & 1));
    if (kind == 128)
        OBJ_LIT_091C(gobj, gobj[0] & 2);
}

/* AUTHORED name: OBJ_LIT.BNR +0x091C (no SYPHON.MAP symbol). Switches the linked lights on or off along the gameObjectsInfo chain; bal callers +0x1E0, +0x338, +0x700, +0x8F8. */
void OBJ_LIT_091C(uint8_t *gobj, int32_t on)
{
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    while (index != -1) {
        uint8_t *light = (uint8_t *)(uintptr_t)gGobjArray[index];
        if (!light)
            return;
        if (light[0x26] == 8 && !(light[0] & 0x20))
            return;
        if (on) {
            *(int32_t *)(*(uint8_t **)(light + 8) + 0x18) = 0;
            (*(uint8_t **)(light + 8))[9] = 23;
        } else
            (*(uint8_t **)(light + 8))[9] = 64;
        index = *(int32_t *)(gameObjectsInfo + index * 76 + 0x30);
    }
}

/* AUTHORED name: OBJ_LIT.BNR +0x0A0C (no SYPHON.MAP symbol). Lens flare size by flags/kind; bal callers +0x1B0, +0x234, +0x35C, +0x8D8. */
void OBJ_LIT_0A0C(uint8_t *gobj, SfAddress model, int32_t kind, uint8_t mode)
{
    extern void MultiPlayerLensFlare(SfAddress model, int32_t a, int32_t size, int32_t b, int32_t c);
    uint8_t flags = gobj[0];
    uint16_t size;
    if ((flags & 0x80) || kind == 98)
        size = 0x2000;
    else if (kind == 63 || (flags & 0x20))
        size = 0x30A;
    else
        size = 0;
    if (size)
        MultiPlayerLensFlare(model, mode, size, 0, 0);
}
