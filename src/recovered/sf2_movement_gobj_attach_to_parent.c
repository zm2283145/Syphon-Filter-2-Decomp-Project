#include "sf/recovered.h"

/* MovementGobjAttachToParent: SYPHON.MAP name. Attaches a movement game object to a parent (or detaches it when the
 * parent is NULL): refuses when the object's frame is itself bound, unlinks the old parent, detaches whatever the new
 * parent carried, clears the two relative-offset records when the parent changes and re-links the frame hierarchy.
 * Ported from the SF3 match; field names are authored. */
void MovementGobjAttachToParent(uint8_t *gobj_p, uint8_t *parent_p)
{
    typedef struct { int32_t v[4]; } Rec16;
    typedef struct MoveGobj MoveGobj;
    typedef struct {
        uint8_t pad0[356];
        Rec16 offset;
        Rec16 offset2;
        MoveGobj *owner;
        MoveGobj *child;
    } MoveInfo;
    typedef struct {
        uint8_t pad0[12];
        uint8_t *frame;
    } MoveModel;
    struct MoveGobj {
        uint8_t pad0[8];
        MoveModel *model;
        MoveInfo *info;
    };
    extern void MovementGobjDetachFromParent_l(MoveGobj *gobj) __asm__("MovementGobjDetachFromParent");
    extern void EGSFrameUpdateNode_l(void *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameAddNode_l(void *frame, void *parent) __asm__("EGSFrameAddNode");
#define GOBJ ((MoveGobj *)gobj_p)
#define PARENT ((MoveGobj *)parent_p)
    uint8_t *parentFrame = 0;
    MoveGobj *old;
    uint8_t *frame;

    if (GOBJ->info->owner == 0) {
        uint8_t *b = *(uint8_t **)(GOBJ->model->frame + 32);
        int32_t bound = 0;
        if (b != 0)
            bound = *(int32_t *)(b + 32);
        if (bound != 0)
            return;
    }
    if (GOBJ != 0 && GOBJ->info == 0)
        return;
    if (PARENT != 0 && PARENT->info == 0)
        return;
    old = GOBJ->info->owner;
    if (old != 0)
        old->info->child = 0;
    GOBJ->info->owner = PARENT;
    frame = GOBJ->model->frame;
    if (PARENT != 0) {
        if (PARENT->info->child != 0)
            MovementGobjDetachFromParent_l(PARENT->info->child);
        PARENT->info->child = GOBJ;
        parentFrame = PARENT->model->frame;
    }
    if (PARENT != old) {
        MoveInfo *mi = GOBJ->info;
        Rec16 zero = { { 0, 0, 0, 0 } };
        mi->offset = zero;
        mi->offset2 = zero;
    }
    EGSFrameUpdateNode_l(frame);
    EGSFrameUpdateNode_l(parentFrame);
    EGSFrameAddNode_l(frame, parentFrame);
#undef GOBJ
#undef PARENT
}