#include "sf/recovered.h"

/* Authored name for the OBJ_PATH.BNR message dispatcher at module offset zero. */
void OBJ_PATH_0000(uint8_t *input)
{
    extern void PathHandleEx(uint8_t *, void *, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern int32_t ObjectRestorePositionNPathInfo(uint8_t *, const uint8_t *);
    extern void PATHObjInit(uint8_t *, int32_t);
    extern uint8_t gPathData_80114010[];
    register uint8_t *message __asm__("$5") = input;
    register uint8_t *gobj __asm__("$16") =
        (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    register uint32_t type __asm__("$4") = *(uint16_t *)message;
    register uint8_t *info __asm__("$2") =
        (uint8_t *)((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo);
    register uint32_t variant __asm__("$6") = info[42];
    register int32_t flags __asm__("$17") = *(int16_t *)(info + 74);
    register uint32_t updateMessage __asm__("$3") = 9;
    /* Preserve the caller's stack allocation around the path completion byte. */
    struct {
        uint8_t done;
        uint8_t scratch[16];
    } result;
    uint8_t state, extra;
    int32_t point;

    if (type == updateMessage) {
        register int32_t flipped __asm__("$2");
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 ||
            !*(uint32_t *)(gobj + 12) || !(gobj[0] & 8))
            goto finish;
        flipped = flags ^ 1;
        result.done = 0;
        flags = flipped & 1;
        variant = 1;
        if (flags)
            variant = 2;
        PathHandleEx(gobj, gPathData_80114010, variant, flags << 1, -1, -1, &result.done);
        if (!result.done || flags)
            goto finish;
        state = gobj[0] & ~8;
        extra = gobj[36] & ~0x40;
        goto set_movement;
    } else if (type == 5) {
        *(volatile uint8_t *)gobj |= 0x40;
        /* Keep the flag test after the object update in the old scheduler. */
        __asm__ volatile ("" : "=r" (flags) : "0" (flags) : "memory");
        if (!(flags & 2))
            CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 0);
    } else if (type == 4) {
        *(volatile uint8_t *)gobj &= ~0x40;
        __asm__ volatile ("" : "=r" (flags) : "0" (flags) : "memory");
        if (!(flags & 2))
            CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    } else if (type == 39) {
        uint8_t storage = gobj[1];
        if (!(storage & 0x80))
            **(uint16_t **)(message + 16) = *(uint16_t *)(*(uint8_t **)(gobj + 24) + 8);
        else if (!(flags & 1))
            **(uint32_t **)(message + 12) = gobj[0] | (storage << 8);
        else
            ObjectSavePosition(gobj, message);
    } else if (type == 40) {
        if (!(gobj[1] & 0x80)) {
            *(uint16_t *)(*(uint8_t **)(gobj + 24) + 8) = **(uint16_t **)(message + 16);
        } else if (!(flags & 1)) {
            gobj[0] = (*(uint8_t **)(message + 12))[0];
            gobj[1] = (*(uint8_t **)(message + 12))[1];
        } else if ((uint8_t)ObjectRestorePositionNPathInfo(gobj, message)) {
            gobj[0] |= 0x20;
        } else {
            point = 0;
            if (gobj[0] & 0x20)
                point = PathGetNumPoints(gobj) - 1;
            PathSetPositionToPoint(gobj, point);
        }
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 &&
            (*(uint32_t *)gobj & 0x8008) == 0x8008)
            gobj[36] |= 0x40;
    } else if (type == 16 || type == 18) {
        if ((*(uint32_t *)gobj & 0x8028) == 0x8000) {
            state = gobj[0] | 0x28;
            extra = gobj[36] | 0x40;
set_movement:
            gobj[0] = state;
            gobj[36] = extra;
        }
    } else if (type == 2) {
        PATHObjInit(gobj, variant);
        if (!(flags & 1)) {
            int32_t index = *(int16_t *)(gobj + 2);
            SysPostMessage(16, 4, index, index, 0, 0, 0, 0);
        }
    }
finish:
    /* Keep the original flags register live through the common exit. */
    __asm__ volatile ("" : : "r" (flags));
}
