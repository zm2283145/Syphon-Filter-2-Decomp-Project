#include "sf/recovered.h"

uint8_t *EGSDisplayHAStart3(uint8_t *obj, int anim, int loop, int callback, int extra)
{
    extern void EGSDisplayHAStop_l(uint8_t *obj, int anim) __asm__("EGSDisplayHAStop");
    extern uint8_t *FindFreeHAnimation_l(void) __asm__("FindFreeHAnimation");
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    extern void EGSDisplayHASetCurrentFrame_l(uint8_t *obj, int anim, int frame) __asm__("EGSDisplayHASetCurrentFrame");
    uint8_t *model = *(uint8_t **)(obj + 16);
    uint8_t *data;
    uint8_t **node;
    uint8_t *ha;

    if (*(uint32_t *)(model + 40) & 0x02000000) {
        data = *(uint8_t **)(model + 44);
    } else {
        data = (*(uint8_t ***)(model + 44))[anim];
    }
    node = *(uint8_t ***)(obj + 32);
    if (data[0] == 234) {
        data += data[1] + (data[2] << 8);
    }
    while (node != 0) {
        uint8_t *h = node[0];
        uint8_t **next = (uint8_t **)node[2];
        if (*(uint8_t **)(h + 12) == data) {
            return 0;
        }
        if (*(int32_t *)(h + 40) == callback || callback == 0 || *(int32_t *)(h + 40) == 0) {
            EGSDisplayHAStop_l(obj, *(int16_t *)(h + 4));
        }
        node = next;
    }
    ha = FindFreeHAnimation_l();
    if (ha == 0) {
        return 0;
    }
    *(void **)ha = EGSListAdd_l(obj + 32, ha);
    *(uint32_t *)(ha + 8) = 0x40000000;
    if (loop) {
        *(uint32_t *)(ha + 8) = 0x50000000;
    }
    *(uint8_t **)(ha + 12) = data;
    *(uint8_t **)(ha + 16) = data;
    *(int32_t *)(ha + 20) = -1;
    *(int32_t *)(ha + 24) = -1;
    *(int16_t *)(ha + 4) = anim;
    *(int16_t *)(ha + 6) = extra;
    *(int32_t *)(ha + 48) = 0;
    *(int32_t *)(ha + 32) = 0;
    *(int32_t *)(ha + 28) = 0;
    *(int32_t *)(ha + 36) = 0;
    *(int32_t *)(ha + 40) = callback;
    *(int32_t *)(ha + 44) = loop;
    EGSDisplayHASetCurrentFrame_l(obj, anim, 1);
    return ha;
}
