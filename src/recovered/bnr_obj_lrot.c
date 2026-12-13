#include "sf/recovered.h"

/* Message dispatcher at OBJ_LROT.BNR +0x0000; the MAP labels only the module. */

void OBJ_LROT_0000(uint8_t *message)
{
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern int iObjectFlashlightSectorsShow(uint8_t *, uint8_t *, int, uint8_t);
    extern int32_t ObjectRotatingFlashlightSectorsShow(uint8_t *, uint8_t *, int32_t);
    extern void ObjectFlashlightSectorsHide(uint8_t *);
    extern void ObjectSpecialLightStart(int *, short *);
    extern void ObjectSpecialLightStop(void *, short *);
    extern void ObjectSoundBlockLoopStart(int *, int, int, short *);
    extern void ObjectSoundBlockLoopStop(int *, uint8_t *);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void ObjectBeamCheckAndDestroy(uint8_t *);
    extern void InitFunction_0837C(uint8_t *, int32_t);
    extern uint8_t **gPlayerCameraF8;
    extern int mFlashlightData[];
    extern int mSirenSndData[];
    register uint8_t *msg __asm__("$4") = message;
    register uint8_t *gobj __asm__("$17") =
        (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 8)];
    register int32_t objectId __asm__("$3") = *(int16_t *)(gobj + 2);
    register uint32_t type __asm__("$5") = *(uint16_t *)msg;
    register uintptr_t tableOffset __asm__("$2") = objectId * 76;
    register uintptr_t table __asm__("$3") = (uintptr_t)gameObjectsInfo;
    register uint8_t *info __asm__("$2") = (uint8_t *)(tableOffset + table);
    register uint32_t kind __asm__("$16") = info[42];
    register uint32_t updateMessage __asm__("$3") = 9;
    uint8_t flags;

#define OBJECT_INFO ((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo)
#define PATH_COUNT (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8))
#define DISPLAY (*(uint8_t **)(OBJECT_INFO + 36))
#define COLOR_DISPLAY ({ \
    register int32_t id __asm__("$3") = *(int16_t *)(gobj + 2); \
    register uintptr_t offset __asm__("$2") = id * 76; \
    register uintptr_t base __asm__("$3") = (uintptr_t)gameObjectsInfo; \
    register uintptr_t address __asm__("$2") = offset + base; \
    *(uint8_t **)(address + 36); \
})
    if (type == updateMessage) {
        register uint32_t count __asm__("$2");
        register uint32_t low __asm__("$3");
        register uint8_t *display __asm__("$3");
        register int32_t color __asm__("$2");
        if ((*(uint32_t *)gobj & 0x62) != 0x62 || PATH_COUNT <= 0)
            return;
        count = *(uint32_t *)(gobj + 4);
        low = count - 1;
        count = (count & ~0xFFu) | (low & 0xFF);
        *(uint32_t *)(gobj + 4) = count;
        __asm__ volatile ("" : "=r" (count) : "0" (count));
        if (count & 0xFF)
            return;
        flags = gobj[0] ^ 1;
        gobj[0] = flags;
        if (flags & 1) {
            display = COLOR_DISPLAY;
            __asm__ volatile ("" : "=r" (display) : "0" (display));
            color = 255;
        } else {
            display = COLOR_DISPLAY;
            color = 0xFF0000;
        }
        *(int32_t *)(display + 28) = color;
        *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xFFu) | 18;
    } else if (type == 5) {
        int32_t linkedId;
        register uint8_t *other __asm__("$3");
        uint8_t *display;
        int32_t rooms;
        flags = gobj[0];
        if (flags & 0x40)
            return;
        gobj[0] = flags | 0x40;
        if (kind != 64)
            CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
        if (!(gobj[0] & 2) || PATH_COUNT <= 0)
            return;
        linkedId = *(int16_t *)(OBJECT_INFO + 72);
        if (linkedId != -1)
            other = (uint8_t *)(uintptr_t)gGobjArray[linkedId];
        else
            other = 0;
        if (gobj[0] & 0x20)
            gobj[36] |= 0x40;
        if (kind != 64 || !other || !(other[1] & 0x80)) {
            display = DISPLAY;
            rooms = iObjectFlashlightSectorsShow(gobj, display, *(int16_t *)(*gPlayerCameraF8 + 416), 0);
            ObjectRotatingFlashlightSectorsShow(gobj, display, rooms);
        }
        ObjectSpecialLightStart(mFlashlightData, (short *)gobj);
        ObjectSoundBlockLoopStart(mSirenSndData, 0, -1, (short *)gobj);
    } else if (type == 4) {
        int32_t linkedId;
        register uint8_t *other __asm__("$3");
        flags = gobj[0];
        if (!(flags & 0x40))
            return;
        gobj[0] = flags & ~0x40;
        if (kind != 64)
            CobjRemoveBulletCollisionBoxGobj(gobj);
        if (!(gobj[0] & 2) || PATH_COUNT <= 0)
            return;
        linkedId = *(int16_t *)(OBJECT_INFO + 72);
        if (linkedId != -1)
            other = (uint8_t *)(uintptr_t)gGobjArray[linkedId];
        else
            other = 0;
        if (gobj[0] & 0x20)
            gobj[36] &= ~0x40;
        if (kind != 64 || !other || !(other[1] & 0x80))
            ObjectFlashlightSectorsHide(DISPLAY);
        ObjectSpecialLightStop(mFlashlightData, (short *)gobj);
        ObjectSoundBlockLoopStop(mSirenSndData, gobj);
    } else if (type == 12 || type == 40) {
        uint8_t *detail;
        if (PATH_COUNT > 0)
            return;
        if (type == 12) {
            if (gobj[0] & 2) {
                register int32_t source __asm__("$5") = *(int32_t *)(msg + 4);
                __asm__ volatile ("" : "=r" (source) : "0" (source), "r" (msg));
                ObjectElectronicDestruction(gobj, source);
                ObjectSpecialLightStop(mFlashlightData, (short *)gobj);
                gobj[0] &= ~2;
                ObjectSoundBlockLoopStop(mSirenSndData, gobj);
            }
            flags = gobj[0];
            if (flags & 0x20) {
                uint8_t displayFlags = gobj[36];
                gobj[0] = flags & ~0x20;
                gobj[36] = displayFlags & ~0x40;
            }
        }
        detail = *(uint8_t **)(gobj + 8);
        if (detail[10] & 8)
            EGSAnimShowDetailDef(detail);
        else
            gobj[39] |= 2;
        ObjectBeamCheckAndDestroy(gobj);
    } else if (type == 2) {
        InitFunction_0837C(gobj, kind);
    }
#undef DISPLAY
#undef COLOR_DISPLAY
#undef PATH_COUNT
#undef OBJECT_INFO
}
