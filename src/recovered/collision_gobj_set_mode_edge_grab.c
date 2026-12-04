#include "sf/recovered.h"

/* Name and callee names from the SF2 prototype SYPHON.MAP (same 672-byte size and call sequence as SF2 0x8008C388). */

int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, SfGrabEdge *grab)
{
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void MovementGobjAttachToParent(uint8_t *gobj, int32_t parent);
    extern int32_t CollisionGobjSetModeGrab(uint8_t *gobj, SfGrabEdge *edge);
    extern uint8_t iCollisionGobjGrabEdgeInitCallback[];
    SfGrabMode *mode = *(SfGrabMode **)(*(uint8_t **)(gobj + 0x0c) + 0x160);
    int32_t *edge = EdgeGobjGetUpdatedGrabEdge(gobj);
    SfGrabEdge *target;
    SfEdgeVector position;
    SfEdgeVector delta;
    int32_t distance[2];
    int32_t first;
    uint8_t *frame;

    if (mode->current_118 == &mode->edges[0]) {
        mode->edges[1] = *grab;
        target = &mode->edges[1];
    } else {
        mode->edges[0] = *grab;
        target = &mode->edges[0];
    }
    if ((target->flags_7c & 2) && (*(SfGrabMode **)(*(uint8_t **)(gobj + 0x0c) + 0x160))->opaque_00[0] != 1) {
        frame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x08);
        position.vx = *(int32_t *)(frame + 0x14);
        position.vy = *(int32_t *)(frame + 0x18);
        position.vz = *(int32_t *)(frame + 0x1c);
        position.vy = -position.vy;
        delta.vx = position.vx - edge[0];
        delta.vy = position.vy - edge[1];
        delta.vz = position.vz - edge[2];
        first = EGSMathFIXMul(delta.vx, edge[8]) + EGSMathFIXMul(delta.vz, edge[10]);
        frame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
        position.vx = *(int32_t *)(frame + 0x14);
        position.vy = *(int32_t *)(frame + 0x18);
        position.vz = *(int32_t *)(frame + 0x1c);
        position.vy = -position.vy;
        delta.vx = position.vx - edge[0];
        delta.vy = position.vy - edge[1];
        delta.vz = position.vz - edge[2];
        distance[0] = first;
        distance[1] = EGSMathFIXMul(delta.vx, edge[8]) + EGSMathFIXMul(delta.vz, edge[10]);
        if (abs(distance[0]) > abs(distance[1]))
            target->type_00 = 8;
        else
            target->type_00 = 2;
    }
    MovementGobjAttachToParent(gobj, edge[20]);
    *(uint32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x104) &= ~0x200;
    CollisionGobjSetModeGrab(gobj, target);
    target->callback_18 = (SfAddress)iCollisionGobjGrabEdgeInitCallback;
    target->data_1c = target;
    return 1;
}