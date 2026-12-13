#include "sf/recovered.h"

void OBJ_DORP_08A4(int32_t actor, uint8_t *object, int32_t event, int32_t parameter)
{
    typedef struct {
        uint8_t before[48];
        int32_t linked;
        uint8_t after[24];
    } DoorRecord;
    extern DoorRecord *DoorObjectRecords;
    extern uint8_t *DoorPrimaryActor;
    extern uint8_t *DoorSecondActor;
    extern uint8_t gMultiPlayerFlag;
    extern void DoorReadPathState(uint8_t *object, int32_t a, int32_t b, int32_t c,
                                  int32_t d, int32_t e, uint8_t *state);
    extern void OBJ_DORP_0CA4(uint8_t *object, int32_t event, int32_t parameter);
    extern void DoorRefreshActorUse(int32_t actor, int16_t object);
    uint8_t state[2];
    uint8_t *linked;
    int32_t index;
    uint8_t opening = 0;

    state[1] = 0;
    DoorReadPathState(object, 0, 1, 0, -1, -1, &state[0]);
    if (event == 15) {
        index = DoorObjectRecords[*(int16_t *)(object + 2)].linked;
        if (index != -1) {
            linked = (uint8_t *)(uintptr_t)gGobjArray[index];
            DoorReadPathState(linked, 0, 1, 0, -1, -1, &state[1]);
            if (state[0] != state[1]) {
                uint32_t *data = *(uint32_t **)(object + 12);
                uint32_t *peer = *(uint32_t **)(linked + 12);
                if (state[0]) {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    peer[0x12c / 4] = data[0x12c / 4];
                    low = object[1];
                    high = linked[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    linked[1] = high;
                } else {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    data[0x12c / 4] = peer[0x12c / 4];
                    low = linked[1];
                    high = object[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    object[1] = high;
                }
                if (!data[0x124 / 4]) {
                    data[0x124 / 4] = 1;
                    peer[0x124 / 4] = 1;
                } else {
                    data[0x124 / 4] = 0;
                    peer[0x124 / 4] = 0;
                }
            }
        }
    }

    if (!state[0] && !state[1]) {
        SysPostMessage(9, 4, actor, *(int16_t *)(object + 2), 0, 0, 0, 0);
        return;
    }

    index = *(int16_t *)(object + 2);
    {
        register uint32_t flags __asm__("$3") = object[1];
        register uint32_t high __asm__("$2");
        if (flags & 0x7f) {
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
        } else {
            __asm__ ("" : "=r"(flags) : "0"(flags));
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            high |= 1;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
            opening = 1;
        }
    }
    do {
        linked = (uint8_t *)(uintptr_t)gGobjArray[index];
        if (linked && linked[0x26] == 8) {
            register uint32_t low __asm__("$3");
            register uint32_t high __asm__("$2");
            linked[0] &= ~8;
            __asm__ ("" : : : "memory");
            low = object[1];
            high = linked[1];
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            low &= 0x7f;
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            high = (high & 0x80) | low;
            __asm__ ("" : "=r"(high) : "0"(high));
            linked[1] = high;
            __asm__ ("" : : : "memory");
            if (opening)
                linked[0] &= ~1;
            if (!(linked[0] & 2)) {
                linked[0] &= 0x7f;
                linked[0x24] |= 0x80;
            }
            OBJ_DORP_0CA4(linked, event, parameter);
            if (actor == *(int16_t *)(DoorPrimaryActor + 2)
                    || (gMultiPlayerFlag && actor == *(int16_t *)(DoorSecondActor + 2))) {
                DoorRefreshActorUse(actor, *(int16_t *)(linked + 2));
            }
        }
        if (event != 15)
            break;
        index = DoorObjectRecords[index].linked;
    } while (index != -1);
}
