#include "sf/recovered.h"

void EGSDisplayAnimateHMD(SfDisplayHmdRequestView *view)
{
    uint8_t *display = (uint8_t *)view;
    extern void EGSDisplayHAnimate(uint8_t *, uint8_t *, int);
    extern SfAddress gHADoneCallback;
    uint8_t *node = *(uint8_t **)(display + 32);
    uint8_t *obj;
    if (*(int *)(display + 24) && *(int *)(display + 36)) {
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0 || *(int *)(obj + 40) == 0x4000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        node = *(uint8_t **)((uint8_t *)view + 32);
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0x8000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        if (gHADoneCallback)
            ((void (*)(uint8_t *))gHADoneCallback)(display);
    }
}
