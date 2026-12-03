#include "sf/recovered.h"

/* MovementGobjInitCAS: SYPHON.MAP name. Allocates the 416-byte CAS state of a movement game object (+344 of its
 * movement info) on first use, resets it through MovementGobjResetCAS and clears its five request bytes. Returns 0
 * when the object has no movement info or the allocation fails. Ported from the SF3 match; field names are authored. */
int MovementGobjInitCAS(uint8_t *gobj_p, int a, int b, int c, int d, int e, uint8_t f)
{
    typedef struct {
        uint8_t pad0[408];
        uint8_t request[5];
    } CasState;
    typedef struct {
        uint8_t pad0[344];
        CasState *cas;
    } MoveInfo;
    typedef struct {
        uint8_t pad0[12];
        MoveInfo *info;
    } MoveGobj;
    extern void MovementGobjResetCAS(uint8_t *gobj, int a, int b, int c, int d, int e, uint8_t f);
#define GOBJ ((MoveGobj *)gobj_p)
    MoveInfo *mi;
    CasState **cas;

    if (GOBJ == 0)
        return 0;
    mi = GOBJ->info;
    if (mi == 0)
        return 0;
    cas = &mi->cas;
    if (*cas == 0) {
        *cas = (CasState *)EGSMemMalloc(416);
        if (*cas == 0)
            return 0;
    }
    MovementGobjResetCAS(gobj_p, a, b, c, d, e, f);
    (*cas)->request[0] = 0;
    (*cas)->request[1] = 0;
    (*cas)->request[2] = 0;
    (*cas)->request[3] = 0;
    (*cas)->request[4] = 0;
    return 1;
#undef GOBJ
}