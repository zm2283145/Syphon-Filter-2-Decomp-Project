#include "sf/recovered.h"

/* MovementGobjResetCAS: SYPHON.MAP name. Resets the CAS state of a movement game object: stores the two animation ids,
 * clears flag 2, zeroes the motion/rotation accumulators, sets the 4096 (1.0) scale, the full colour and the visible flag,
 * then resets position and rotation. Arguments a..c are unused. Ported from the SF3 match; field names are authored. */
void MovementGobjResetCAS(uint8_t *gobj_p, int a, int b, int c, int anim0, int anim1)
{
    typedef struct {
        int32_t anim0;
        int32_t anim1;
        uint8_t pad8[56];
        uint32_t flags;
        uint8_t pad68[336];
        uint8_t r, g, b;
        uint8_t visible;
    } CasState;

    typedef struct {
        uint8_t pad0[344];
        CasState *cas;
    } MoveInfo;

    typedef struct {
        uint8_t pad0[12];
        MoveInfo *info;
    } MoveGobj;

    #define CAS_W(mi, o) (*(int32_t *)((uint8_t *)(mi)->cas + (o)))

    extern void iMovementGobjResetCAS_PositionAndRotation_l(MoveGobj *gobj, CasState *cas) __asm__("iMovementGobjResetCAS_PositionAndRotation");
#define gobj ((MoveGobj *)gobj_p)
    MoveInfo *mi = gobj->info;

    if (mi->cas == 0)
        return;
    mi->cas->anim0 = anim0;
    mi->cas->anim1 = anim1;
    mi->cas->flags &= ~2;
    CAS_W(mi, 68) = 0;
    CAS_W(mi, 72) = 0;
    CAS_W(mi, 76) = 0;
    CAS_W(mi, 84) = 0;
    CAS_W(mi, 88) = 0;
    CAS_W(mi, 92) = 0;
    CAS_W(mi, 100) = 0;
    CAS_W(mi, 104) = 0;
    CAS_W(mi, 108) = 0;
    CAS_W(mi, 112) = 0;
    CAS_W(mi, 120) = 0;
    CAS_W(mi, 124) = 0;
    CAS_W(mi, 128) = 0;
    CAS_W(mi, 136) = 0;
    CAS_W(mi, 140) = 4096;
    CAS_W(mi, 144) = 0;
    CAS_W(mi, 152) = 0;
    CAS_W(mi, 156) = 0;
    CAS_W(mi, 160) = 0;
    CAS_W(mi, 168) = 0;
    CAS_W(mi, 172) = 0;
    CAS_W(mi, 176) = 0;
    CAS_W(mi, 184) = 0;
    CAS_W(mi, 188) = 0;
    CAS_W(mi, 192) = 0;
    CAS_W(mi, 200) = 0;
    CAS_W(mi, 204) = 0;
    CAS_W(mi, 208) = 0;
    CAS_W(mi, 216) = 0;
    CAS_W(mi, 220) = 0;
    CAS_W(mi, 224) = 0;
    CAS_W(mi, 232) = 0;
    CAS_W(mi, 244) = 0;
    CAS_W(mi, 248) = 0;
    CAS_W(mi, 252) = 0;
    CAS_W(mi, 304) = 0;
    CAS_W(mi, 308) = 0;
    CAS_W(mi, 312) = 0;
    CAS_W(mi, 320) = 0;
    CAS_W(mi, 324) = 0;
    CAS_W(mi, 328) = 0;
    CAS_W(mi, 336) = 0;
    CAS_W(mi, 340) = 0;
    CAS_W(mi, 344) = 0;
    CAS_W(mi, 352) = 0;
    CAS_W(mi, 356) = 0;
    CAS_W(mi, 360) = 0;
    mi->cas->r = mi->cas->g = mi->cas->b = 255;
    mi->cas->visible = 1;
    iMovementGobjResetCAS_PositionAndRotation_l(gobj, mi->cas);
#undef gobj
#undef CAS_W
}