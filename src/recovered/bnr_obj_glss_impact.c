#include "sf/recovered.h"

/* OBJ_GLSS.BNR +0x534. The glass dispatcher calls this impact check at +0x264. */
void OBJ_GLSS_0534(uint8_t *object, int32_t kind, int32_t source)
{
    extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
    int32_t glass[4], other[4];
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[source];

    auto inline void position(uint8_t *obj, int32_t *out)
    {
        uint8_t *node = *(uint8_t **)(obj + 8);
        uint8_t *frame = *(uint8_t **)(node + 12);
        out[0] = *(int32_t *)(frame + 20);
        out[1] = *(int32_t *)(frame + 24);
        out[2] = *(int32_t *)(frame + 28);
        out[1] = -out[1];
    }

    /* Keep both loads in v1 as in the retail position read. */
    {
        register uint8_t *node __asm__("$3") = *(uint8_t **)(object + 8);
        register uint8_t *frame __asm__("$3") = *(uint8_t **)(node + 12);
        glass[0] = *(int32_t *)(frame + 20);
        glass[1] = *(int32_t *)(frame + 24);
        glass[2] = *(int32_t *)(frame + 28);
        glass[1] = -glass[1];
    }
    position(actor, other);
    if (kind == 37 || ((kind == 43 || glass[1] < other[1] + 105) &&
        ((iBitArrayTest(3, *(uint32_t *)(actor + 16)) && (*(uint8_t **)(actor + 16))[12] == 1)
         || (*(uint8_t **)(actor + 16))[12] == 8
         || iBitArrayTest(10, *(uint32_t *)(actor + 16))))) {
        DamageGOBJ(-1, (int16_t)source, *(int16_t *)(object + 2),
                   *(int16_t *)(*(uint8_t **)(object + 24) + 8), 16);
    }
}
