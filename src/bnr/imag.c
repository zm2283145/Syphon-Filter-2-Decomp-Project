#include "sf/recovered.h"

/* Authored name for the OBJ_IMAG.BNR message dispatcher at module offset zero. */
void OBJ_IMAG_0000(uint8_t *message)
{
    extern void PathHandleEx(uint8_t *, void *, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern int EGSFrameLookAtPoint(int frame, int relative, int *point, int up);
    extern void EGSDisplayMonitorOn(uint8_t *anim);
    extern void EGSDisplayMonitorOff(uint8_t *unusedAnim);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *object);
    extern void EGSAnimShowDetailDef(uint8_t *detail);
    extern void EGSDisplayRemoveDamage(int object);
    extern void ObjectBeaconUpdate(uint8_t *obj, uint8_t on);
    extern void InitFunction_08D70(uint8_t *gobj, int32_t kind);
    extern uint8_t *EGSDisplayMonitorInit(int32_t owner);
    extern void IMAGEObjInit(uint8_t *object, int32_t mode, int32_t option);
    extern void EGSDisplayGetGMDTextureInfo(SfAddress model, void *result);
    extern uint8_t gPathData_80114010[];
    /* Runtime texture information is outside the module's credited code. */
    extern uint8_t OBJ_IMAG_D_0570[];
    register uint8_t *msg __asm__("$4") = message;
    register SfAddress *objects __asm__("$8") = gGobjArray;
    register uint8_t *gobj __asm__("$18") =
        (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 8)];
    register int32_t objectId __asm__("$3") = *(int16_t *)(gobj + 2);
    register uint32_t type __asm__("$7") = *(uint16_t *)msg;
    register uintptr_t tableOffset __asm__("$2") = objectId * 76;
    register uintptr_t table __asm__("$3") = (uintptr_t)gameObjectsInfo;
    register uint8_t *info __asm__("$2") = (uint8_t *)(tableOffset + table);
    register int32_t option __asm__("$6") = *(int16_t *)(info + 74);
    register int32_t variant __asm__("$5") = info[42];
    register uint32_t updateMessage __asm__("$3") = 9;
    int32_t saved[4];
    uint8_t done;

#define PATH_COUNT (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8))
#define PATH_STATE (*(int32_t **)(gobj + 12))
#define OBJECT_INFO ((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo)
    if (type == updateMessage) {
        register int32_t *frame __asm__("$16");
        register int32_t *path __asm__("$17");
        if (!(PATH_COUNT > 0 && (gobj[0] & 2))) {
            register uint32_t count __asm__("$2") = gobj[1];
            register uint32_t dec __asm__("$3") = (count & 0x7F) - 1;
            count = (count & 0x80) | (dec & 0x7F);
            gobj[1] = count;
            __asm__ volatile ("" : "=r" (count) : "0" (count));
            if (!(count & 0x7F))
                return;
        }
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
        EGSFrameLookAtPoint((int)(uintptr_t)frame, 0, path, 0);
        if (gobj[0] & 0x40) {
            int32_t id = *(int16_t *)(gobj + 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (type == 15) {
        register uint32_t command __asm__("$3") = *(uint32_t *)(msg + 4);
        register uint8_t *state __asm__("$4") = *(uint8_t **)(gobj + 4);
        register uint8_t *bits __asm__("$6");
        register int32_t index __asm__("$4");
        if (command & 0x8000) {
            bits = state + 12;
            index = command & 0xFF;
            goto set_bit;
        }
        if (command & 0x2000) {
            register int32_t wordIndex __asm__("$3");
            register uint32_t bitIndex __asm__("$5");
            register uint32_t mask __asm__("$4");
            register uint32_t *word __asm__("$3");
            register uint32_t value __asm__("$2");
            bits = state + 28;
            index = command & 0x3FF;
set_bit:
            if ((uintptr_t)bits & 3) {
                index += ((uintptr_t)bits & 3) << 3;
                bits = (uint8_t *)((uintptr_t)bits & ~3u);
            }
            wordIndex = index >> 5;
            bitIndex = index & 31;
            mask = 1;
            /* Keep the aligned word address and the mask in distinct registers. */
            __asm__ volatile ("" : "=r" (mask) : "0" (mask), "r" (wordIndex), "r" (bitIndex));
            word = (uint32_t *)((uint32_t)(wordIndex * 4) + (uintptr_t)bits);
            __asm__ volatile ("" : "=r" (word) : "0" (word));
            mask <<= bitIndex;
            value = *word | mask;
            *word = value;
        } else if (command & 0x1000) {
            register uint8_t *clearBits __asm__("$5") = state + 28;
            register int32_t clearIndex __asm__("$3") = command & 0x3FF;
            register int32_t wordIndex __asm__("$4");
            register uint32_t *word __asm__("$4");
            register int32_t bitIndex __asm__("$2");
            register uint32_t mask __asm__("$3");
            register uint32_t value __asm__("$2");
            if ((uintptr_t)clearBits & 3) {
                clearIndex += ((uintptr_t)clearBits & 3) << 3;
                clearBits = (uint8_t *)((uintptr_t)clearBits & ~3u);
            }
            wordIndex = clearIndex >> 5;
            __asm__ volatile ("" : "=r" (wordIndex) : "0" (wordIndex));
            bitIndex = clearIndex & 31;
            mask = 1u << bitIndex;
            word = (uint32_t *)((uint32_t)(wordIndex * 4) + (uintptr_t)clearBits);
            __asm__ volatile ("" : "=r" (word) : "0" (word));
            value = *word & ~mask;
            *word = value;
        } else if (command & 0x800) {
            register uint16_t indexField __asm__("$2") = command & 0x3FF;
            *(uint16_t *)(state + 6) = indexField;
        }
    } else if (type - 16 < 2) {
        uint8_t *target = (uint8_t *)(uintptr_t)objects[*(int32_t *)(gobj + 4)];
        uint8_t *anim = *(uint8_t **)(target + 4);
        if (type == 16)
            EGSDisplayMonitorOn(anim);
        else
            EGSDisplayMonitorOff(anim);
    } else if (type == 5) {
        gobj[0] |= 0x40;
        if (variant == 47 && PATH_STATE) {
            int32_t id = *(int16_t *)(gobj + 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
        CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
    } else if (type == 4) {
        gobj[0] &= ~0x40;
        CobjRemoveBulletCollisionBoxGobj(gobj);
    } else if (type == 40 || type == 12) {
        uint8_t *detail;
        if (PATH_COUNT > 0 || (gobj[0] & 0x80))
            return;
        gobj[0] |= 0x80;
        detail = *(uint8_t **)(gobj + 8);
        if (!(detail[10] & 8)) {
            gobj[39] |= 2;
            ObjectRemoveAndIgnoreBulletHoles(gobj);
        } else {
            EGSAnimShowDetailDef(detail);
            EGSDisplayRemoveDamage((int)(uintptr_t)gobj);
        }
        ObjectBeaconUpdate(gobj, 0);
    } else if (type == 2) {
        if (variant == 47) {
            InitFunction_08D70(gobj, 47);
            *(uint8_t **)(gobj + 4) =
                EGSDisplayMonitorInit(*(int32_t *)(*(uint8_t **)(gobj + 8) + 12));
        } else {
            IMAGEObjInit(gobj, variant, option);
            EGSDisplayGetGMDTextureInfo(
                *(SfAddress *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 16) + 32),
                OBJ_IMAG_D_0570);
            (*(uint8_t **)(gobj + 8))[9] = 129;
            *(int32_t *)(gobj + 4) = -1;
        }
    }
#undef OBJECT_INFO
#undef PATH_STATE
#undef PATH_COUNT
}
