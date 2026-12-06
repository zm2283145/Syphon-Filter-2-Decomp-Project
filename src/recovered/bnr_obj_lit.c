#include "sf/recovered.h"

/* OBJ_LIT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_lit_* section symbols. */

/* AUTHORED name: OBJ_LIT.BNR +0x0748 (no SYPHON.MAP symbol). Object-kind predicate (not 99, 57 or 62); bal callers +0xD0, +0x298, +0x4FC, +0x564. */
int32_t OBJ_LIT_0748(int32_t kind)
{
    int32_t result = 0;
    if (kind != 99 && kind != 57)
        result = kind != 62;
    return result;
}

/* AUTHORED name: OBJ_LIT.BNR +0x0770 (no SYPHON.MAP symbol). Object-kind predicate (not 59, 60 or 53); bal callers +0xE4, +0x2AC, +0x398. */
int32_t OBJ_LIT_0770(int32_t kind)
{
    int32_t result = 0;
    if (kind != 59 && kind != 60)
        result = kind != 53;
    return result;
}

/* AUTHORED name: OBJ_LIT.BNR +0x0A0C (no SYPHON.MAP symbol). Lens flare size by flags/kind; bal callers +0x1B0, +0x234, +0x35C, +0x8D8. */
void OBJ_LIT_0A0C(uint8_t *gobj, SfAddress model, int32_t kind, uint8_t mode)
{
    extern void MultiPlayerLensFlare(SfAddress model, int32_t a, int32_t size, int32_t b, int32_t c);
    uint8_t flags = gobj[0];
    uint16_t size;
    if ((flags & 0x80) || kind == 98)
        size = 0x2000;
    else if (kind == 63 || (flags & 0x20))
        size = 0x30A;
    else
        size = 0;
    if (size)
        MultiPlayerLensFlare(model, mode, size, 0, 0);
}
