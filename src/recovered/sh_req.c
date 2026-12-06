#include "sf/recovered.h"

/* SHReq (SYPHON.MAP): queue a 'hold' request for object id in gSHArray (id halfword + hold byte per entry), updating an
 * existing entry for the same id. A release (hold 0) is ignored for objects whose flag byte +0x27 bit 0 is set.
 * SF2 port of the SF3 sh_req.c; the parameter is declared uint32_t (as in recovered.h) and narrowed into a uint8_t local. */

void SHReq(int32_t id, uint32_t hold_)
{
    uint8_t hold = hold_;
    typedef struct SfSHEntry {
        int16_t id_00;
        uint8_t hold_02;
        uint8_t pad_03;
    } SfSHEntry;

    extern int32_t gSHCount;

    extern SfSHEntry gSHArray[];
    extern uint8_t **gGobjArray_far[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_far[0][id];
    int32_t unused[1];
    int32_t i;
    SfSHEntry *list;
    SfSHEntry *e;

    if (hold == 0 && (gobj[39] & 1))
        return;
    list = gSHArray;
    for (i = 0; i < gSHCount; i++) {
        if (list[i].id_00 == id) {
            list[i].hold_02 = hold;
            return;
        }
    }
    e = &gSHArray[gSHCount++];
    e->id_00 = id;
    e->hold_02 = hold;
}
