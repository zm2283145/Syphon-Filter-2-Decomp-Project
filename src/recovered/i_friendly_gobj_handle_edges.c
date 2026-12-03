#include "sf/recovered.h"

/* iFriendlyGobjHandleEdges: name from the SF2 prototype SYPHON.MAP (prototype 0x800B6CAC, retail 0x800BC7C8, same 564 bytes and
   callees iEdgeListUpdateMovingEdgePositions, iEdgeFind, iEdgeValidate, CollisionGobj2ConstrainingEdge,
   iEdgeCheckYRange). Finds the best edge of one edge class for the game object, constrains the object
   to it and records which edge modes became available. The constrain info is mEdgeDetectionInfo+0x1524
   (prototype addressing). Layouts partial. */

void iFriendlyGobjHandleEdges(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    extern uint8_t mEdgeDetectionInfo[];
    extern void iEdgeListUpdateMovingEdgePositions(SfHeEdges *edges);
    extern SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges);
    extern uint8_t iEdgeValidate(SfHeEdge *edge, uint8_t *friendly, SfHeEdges *edges);
    extern void CollisionGobj2ConstrainingEdge(SfHeGobj *gobj, uint8_t *faces, int32_t radius, uint8_t *info, SfHeEdge *edge, uint8_t *edge_line, uint8_t *free_a, uint8_t *free_b, int32_t *box);
    extern uint8_t iEdgeCheckYRange(SfHeEdge *edge, int32_t *box, uint8_t *friendly, SfHeEdges *edges);
    SfHeEdge *edge;
    uint8_t ok;
    int32_t box[4];
    uint8_t free_a;
    uint8_t free_b;

    iEdgeListUpdateMovingEdgePositions(edges);
    edge = iEdgeFind(gobj, friendly, edges);
    if (!edge || !iEdgeValidate(edge, friendly, edges)) {
        return;
    }
    ok = 1;
    CollisionGobj2ConstrainingEdge(gobj, edges->faces, iEdgeBitArrayTest((uint32_t *)gobj->bits, 1) ? 24 : 12,
                                   mEdgeDetectionInfo + 0x1524, edge, (uint8_t *)edge + 32, &free_a, &free_b, box);
    if (gobj->bits[12] != 8) {
        ok = iEdgeCheckYRange(edge, box, friendly, edges);
    }
    if (!ok) {
        return;
    }
    if (free_a) {
        edge->flags &= ~1;
    } else {
        edge->flags |= 1;
        if (edges->mode_a != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_a;
        }
    }
    if (free_b) {
        edge->flags &= ~2;
    } else {
        edge->flags |= 2;
        if (edges->mode_b != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_b;
        }
    }
    if (edges->mode_any != -1) {
        gobj->state->edge_modes |= 1 << edges->mode_any;
    }
}