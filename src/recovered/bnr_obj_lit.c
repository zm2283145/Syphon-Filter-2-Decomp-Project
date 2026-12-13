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

/* AUTHORED name: OBJ_LIT.BNR +0x0790 (no SYPHON.MAP symbol); bal caller +0x98. */
void OBJ_LIT_0790(uint8_t *gobj, SfAddress model, int32_t kind)
{
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void OBJ_LIT_0A0C(uint8_t *gobj, SfAddress model, int32_t kind, uint8_t mode);
    extern void OBJ_LIT_091C(uint8_t *gobj, int32_t on);
    register uint32_t flags __asm__("$3") = gobj[0];
    register uint32_t enabled __asm__("$2");
    register uint32_t count __asm__("$2");
    register uint32_t countdown __asm__("$3");
    uint8_t *anim;

    if (!(flags & 0x40))
        return;
    /* Keep the native flag tests separate; this emits no instructions. */
    __asm__ ("" : "=r"(flags) : "0"(flags));
    enabled = flags & 1;
    if (!enabled || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)
        return;
    count = gobj[1];
    countdown = (count & 0x7f) - 1;
    count = (count & 0x80) | (countdown & 0x7f);
    gobj[1] = count;
    if (count & 0x7f)
        return;

    ObjectSetLightState(gobj, ((gobj[0] >> 1) ^ 1) & 1);
    gobj[0] |= 0x10;
    anim = *(uint8_t **)(gobj + 8);
    gobj[1] = (gobj[1] & 0x80) | (gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 74] & 0x7f);
    if (anim[10] & 8) {
        if (!(gobj[0] & 2))
            EGSAnimShowDetailDef(anim);
        else
            EGSAnimHideDetailDef(anim);
    }

    SF_SCRATCHPAD_CALL(OBJ_LIT_0A0C(gobj, model, kind, (gobj[0] >> 1) & 1));
    if (kind == 128)
        OBJ_LIT_091C(gobj, gobj[0] & 2);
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

/* AUTHORED name: OBJ_LIT.BNR +0x091C (no SYPHON.MAP symbol). Switches the linked lights on or off along the gameObjectsInfo chain; bal callers +0x1E0, +0x338, +0x700, +0x8F8. */
void OBJ_LIT_091C(uint8_t *gobj, int32_t on)
{
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    while (index != -1) {
        uint8_t *light = (uint8_t *)(uintptr_t)gGobjArray[index];
        if (!light)
            return;
        if (light[0x26] == 8 && !(light[0] & 0x20))
            return;
        if (on) {
            *(int32_t *)(*(uint8_t **)(light + 8) + 0x18) = 0;
            (*(uint8_t **)(light + 8))[9] = 23;
        } else
            (*(uint8_t **)(light + 8))[9] = 64;
        index = *(int32_t *)(gameObjectsInfo + index * 76 + 0x30);
    }
}
