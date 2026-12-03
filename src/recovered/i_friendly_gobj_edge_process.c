#include "sf/recovered.h"

/* iFriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (prototype 0x800BB9A8, retail 0x800BD944,
   904 bytes, followed by FriendlyGobjEdgeProcess). Once per frame it snapshots the game object's position,
   two bone vectors and its velocity into the friendly-edge work area, links up and classifies the
   collected edges, then runs the edge handler selected by the mode (switch, jump table 0x8010B52C).
   Callee names from the same MAP (the first call is JoystickGobjGetIntendedClimbDir).
   The work-area layout is partial (offsets as in retail). */

void iFriendlyGobjEdgeProcess(SfFeGobj *gobj, int32_t mode)
{
    extern void JoystickGobjGetIntendedClimbDir(SfFeGobj *gobj, uint8_t *area, int32_t jump);
    extern int32_t FriendlyGobjGetReferenceY(SfFeGobj *gobj, int32_t mode);
    extern void iFriendlyLinkUpEdges(SfFeWork *work);
    extern void iFriendlyGobjClassifyEdge(SfFeGobj *gobj, SfFeWork *work, uint8_t *edge);
    extern void iFriendlyGobjHandleEdges0(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges0Jump(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges4(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges8(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges8Up(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges12(SfFeGobj *gobj, SfFeWork *work);
    uint8_t *base = *(uint8_t **)(gobj->player + 264);
    SfFeWork *work = (SfFeWork *)(base + 12532);
    SfFeBone *bone;
    SfFeMotion *motion;
    int32_t i;

    JoystickGobjGetIntendedClimbDir(gobj, base + 14328, mode == 3 || mode == 5);
    if (!work->processed) {
        work->processed = 1;
        work->pos = *gobj->pos;
        bone = gobj->info->skeleton->bone32;
        work->bone0[0] = bone->x;
        work->bone0[1] = bone->y;
        work->bone0[2] = bone->z;
        work->bone0[1] = -work->bone0[1];
        bone = gobj->info->skeleton->bone8;
        work->bone1[0] = bone->x;
        work->bone1[1] = bone->y;
        work->bone1[2] = bone->z;
        work->bone1[1] = -work->bone1[1];
        work->ref = work->pos;
        work->ref.y = FriendlyGobjGetReferenceY(gobj, 0);
        work->vel[0] = ((SfFeMotion *)gobj->pos)->a[0] + ((SfFeMotion *)gobj->pos)->b[0];
        work->vel[1] = ((SfFeMotion *)gobj->pos)->a[1] + ((SfFeMotion *)gobj->pos)->b[1];
        work->vel[2] = ((SfFeMotion *)gobj->pos)->a[2] + ((SfFeMotion *)gobj->pos)->b[2];
        work->vel[0] /= 4096;
        work->vel[1] /= 4096;
        work->vel[2] /= 4096;
        work->ptr_0754 = (uint8_t *)gobj->info + 40;
        iFriendlyLinkUpEdges(work);
        work->handler[0].done = 0;
        work->handler[1].done = 0;
        work->handler[2].done = 0;
        work->handler[3].done = 0;
        work->handler[4].done = 0;
        work->last_done = 0;
        work->handler[0].count = 0;
        work->handler[1].count = 0;
        work->handler[2].count = 0;
        work->handler[3].count = 0;
        work->handler[4].count = 0;
        work->last_count = 0;
        for (i = 0; i < work->edge_count; i++) {
            iFriendlyGobjClassifyEdge(gobj, work, (uint8_t *)work + 1880 + i * 116);
        }
    }
    switch (mode) {
    case 2:
        if (!work->handler[0].done) {
            work->handler[0].done = 1;
            iFriendlyGobjHandleEdges0(gobj, work);
        }
        break;
    case 3:
        if (!work->handler[1].done) {
            work->handler[1].done = 1;
            iFriendlyGobjHandleEdges0Jump(gobj, work);
        }
        break;
    case 4:
        if (!work->handler[2].done) {
            work->handler[2].done = 1;
            iFriendlyGobjHandleEdges4(gobj, work);
        }
        break;
    case 5:
        if (!work->handler[3].done) {
            work->handler[3].done = 1;
            iFriendlyGobjHandleEdges8(gobj, work);
        }
        break;
    case 21:
        if (!work->handler[4].done) {
            work->handler[4].done = 1;
            iFriendlyGobjHandleEdges8Up(gobj, work);
        }
        break;
    case 6:
        if (!work->last_done) {
            work->last_done = 1;
            iFriendlyGobjHandleEdges12(gobj, work);
        }
        break;
    }
}