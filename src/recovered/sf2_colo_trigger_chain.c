#include "sf/recovered.h"

void SF2Mission_ColoTriggerChain(uint8_t *start)
{
    typedef struct {
        uint8_t reserved[48];
        int32_t next;
        uint8_t tail[24];
    } TriggerInfo;
    extern int32_t mColoState_C964;
    extern void SysPlaySong(int32_t bank, int32_t cue, void *source, int32_t flags);
    extern int32_t PathGetVelocity(void *object);
    register uint8_t *object __asm__("$16") = start;
    register int32_t next __asm__("$17");
    register uint32_t tick __asm__("$18") = gExeTick;
    register uint8_t *origin __asm__("$19");
    int32_t id;
    register int32_t first __asm__("$3");

    *(uint32_t *)(object + 4) = tick;
    SysPlaySong(0, 11, object, 0);
    id = *(int16_t *)(object + 2);
    SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    first = *(int16_t *)(object + 2);
    mColoState_C964 = 1;
    next = ((TriggerInfo *)gameObjectsInfo)[first].next;
    origin = object;
    while (next != -1) {
        register uint32_t flags __asm__("$2");
        object = (uint8_t *)(uintptr_t)gGobjArray[next];
        flags = object[1] & 0x80;
        __asm__("" : "=r"(flags) : "0"(flags));
        if (flags) {
            tick += PathGetVelocity(object);
        } else {
            register int32_t fallback __asm__("$2") = 10;
            __asm__("" : "=r"(fallback) : "0"(fallback));
            tick += fallback;
        }
        *(uint32_t *)(object + 4) = tick;
        SysPostMessage(9, 4, *(int16_t *)(origin + 2), next, 0, 0, 0, 0);
        next = ((TriggerInfo *)gameObjectsInfo)[*(int16_t *)(object + 2)].next;
        mColoState_C964++;
    }
}
