#include "sf/recovered.h"

/* Script event checks (SYPHON.MAP names evgobjCheck, evgenCheck); ported from SF3 main-b. */

uint32_t evgobjCheck(uint32_t gobj, int32_t data)
{
    extern uint8_t *ssCurrentScript;
    int32_t unused[2];
    uint32_t first = data & 0xff;
    int32_t count = (data >> 8) & 0x7f;
    uint32_t i = 0;
    uint16_t *list;

    if (count != 0) {
        list = (uint16_t *)(first * 2 + *(uint32_t *)(ssCurrentScript + 12));
        do {
            if (gobj == *list++)
                return 1;
            i++;
        } while (i < count);
    }
    return 0;
}

int32_t evgenCheck(int32_t index, uint32_t generator)
{
    extern int32_t NPCGetGeneratorIndex(int32_t index);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    generator &= 0xFF;
    if (object[0x26] == 2) {
        if ((**(uint32_t **)(object + 0x1C) & 4) && NPCGetGeneratorIndex(index) == generator)
            return 1;
        return 0;
    }
    return 0;
}
