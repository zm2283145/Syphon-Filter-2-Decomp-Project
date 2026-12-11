#include "sf/recovered.h"

/* Authored name for the OBJ_LSPT.BNR message dispatcher at module offset zero. */
void OBJ_LSPT_0000(uint8_t *message)
{
    extern void PathHandleEx(uint8_t *, void *, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern int EGSFrameLookAtPoint(int frame, int relative, int *point, int up);
    extern int EGSDisplayFlashlightOn(SfAddress *light);
    extern uint32_t EGSDisplayFlashlightOff(uint32_t *light);
    extern void ObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *display);
    extern void ObjectFlashlightSectorsHide(uint8_t *display);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *detail);
    extern void ObjectBeamCheckAndDestroy(uint8_t *gobj);
    extern void InitFunction_08D70(uint8_t *gobj, int32_t kind);
    extern uint8_t gPathData_80114010[];
    /* Load the object slot before reusing the message register for its type. */
    register int32_t slot __asm__("$2") = *(volatile int32_t *)(message + 8);
    register SfAddress *objects __asm__("$3") = gGobjArray;
    register uint32_t type __asm__("$4") = *(uint16_t *)message;
    register uint8_t *gobj __asm__("$18") = (uint8_t *)(uintptr_t)objects[slot];
    register uint32_t updateMessage __asm__("$3") = 9;
    int32_t saved[4], point[4];
    uint8_t done;
    uint8_t flags;
    uint8_t *detail;

#define PATH_COUNT (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8))
#define PATH_STATE (*(int32_t **)(gobj + 12))
#define OBJECT_INFO ((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo)
#define LIGHT_DISPLAY (*(uint8_t **)(OBJECT_INFO + 36))
    if (type == updateMessage) {
        register int32_t *frame __asm__("$16");
        register int32_t *path __asm__("$17");
        if (!(PATH_COUNT > 0 && (gobj[0] & 2)) && !(gobj[1] & 0x7F))
            return;
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        path = PATH_STATE;
        saved[0] = frame[5];
        saved[1] = frame[6];
        saved[2] = frame[7];
        frame[5] = path[0];
        frame[6] = path[1];
        frame[7] = path[2];
        PathHandleEx(gobj, gPathData_80114010, 1, *(int16_t *)(OBJECT_INFO + 74), -1, -1, &done);
        frame[5] += PATH_STATE[81];
        frame[6] += PATH_STATE[82];
        frame[7] += PATH_STATE[83];
        PATH_STATE[81] = 0;
        PATH_STATE[82] = 0;
        PATH_STATE[83] = 0;
        PATH_STATE[0] = frame[5];
        PATH_STATE[1] = frame[6];
        PATH_STATE[2] = frame[7];
        frame[5] = saved[0];
        frame[6] = saved[1];
        frame[7] = saved[2];
        point[0] = path[0];
        point[1] = path[1];
        point[2] = path[2];
        point[1] = -point[1];
        EGSFrameLookAtPoint((int)(uintptr_t)frame, 0, point, 0);
        if (PATH_COUNT <= 0) {
            register uint32_t countdown __asm__("$2") = gobj[1];
            register uint32_t decremented __asm__("$3") = (countdown & 0x7F) - 1;
            countdown = (countdown & 0x80) | (decremented & 0x7F);
            gobj[1] = countdown;
            /* Test the counter field of the combined byte, not the decrement temporary. */
            __asm__ volatile ("" : "=r" (countdown) : "0" (countdown));
            if (!(countdown & 0x7F))
                gobj[36] = (gobj[36] & ~0x40) | 0x80;
        }
    } else if (type == 5) {
        flags = gobj[0] | 0x40;
        gobj[0] = flags;
        if (PATH_COUNT > 0 && (flags & 2)) {
            EGSDisplayFlashlightOn((SfAddress *)LIGHT_DISPLAY);
            ObjectFlashlightSectorsShow(gobj, LIGHT_DISPLAY);
            gobj[36] |= 0x40;
        }
        CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
    } else if (type == 4) {
        flags = gobj[0];
        gobj[0] = flags & ~0x40;
        if (PATH_COUNT > 0 && (flags & 2)) {
            ObjectFlashlightSectorsHide(LIGHT_DISPLAY);
            EGSDisplayFlashlightOff((uint32_t *)LIGHT_DISPLAY);
            gobj[36] &= ~0x40;
        }
        CobjRemoveBulletCollisionBoxGobj(gobj);
    } else if (type == 12 || type == 40) {
        if (PATH_COUNT > 0)
            return;
        gobj[36] |= 0x80;
        detail = *(uint8_t **)(gobj + 8);
        if (detail[10] & 8)
            EGSAnimShowDetailDef(detail);
        *(uint32_t *)(*(uint8_t **)(gobj + 8) + 24) = 0;
        (*(uint8_t **)(gobj + 8))[9] = 20;
        flags = gobj[0];
        if (flags & 2) {
            gobj[0] = flags & ~2;
            ObjectFlashlightSectorsHide(LIGHT_DISPLAY);
            EGSDisplayFlashlightOff((uint32_t *)LIGHT_DISPLAY);
        }
        ObjectBeamCheckAndDestroy(gobj);
    } else if (type == 2) {
        InitFunction_08D70(gobj, 65);
    }
#undef LIGHT_DISPLAY
#undef OBJECT_INFO
#undef PATH_STATE
#undef PATH_COUNT
}
