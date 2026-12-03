#include "sf/recovered.h"

/* iFriendlyGobjPutUpFakeEdgePolys: name from the SF2 prototype SYPHON.MAP (prototype 0x800B6EE0, retail 0x800BC9FC, same 580 bytes,
   callees JoystickGobjShouldCollideWithEdges, EGSMathFIXMul, CollisionGobjAddFakeFace). For every edge in
   the list it builds a 192-unit tall quad just in front of the edge (pushed out along the edge normal
   by 8/4096) and adds it as a fake collision face facing back. Layouts partial. */

void iFriendlyGobjPutUpFakeEdgePolys(uint8_t *gobj, SfFpEdgeList *list)
{
    extern uint8_t JoystickGobjShouldCollideWithEdges(uint8_t *gobj);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void CollisionGobjAddFakeFace(uint8_t *gobj, SfFpFace *face, int32_t id, int32_t flags);
    SfFpFace face;
    SfFpVec a;
    SfFpVec b;
    SfFpVec n;
    SfFpVec d;
    SfFpEdge **edges;
    int32_t i;
    int32_t count;

    if (!JoystickGobjShouldCollideWithEdges(gobj)) {
        return;
    }
    i = 0;
    count = list->count;
    face.count = 4;
    edges = list->edges;
    for (; i < count; i++) {
        a = edges[i]->p0;
        b = edges[i]->p1;
        n = edges[i]->normal;
        d.x = EGSMathFIXMul(n.x, 8);
        d.y = EGSMathFIXMul(n.y, 8);
        d.z = EGSMathFIXMul(n.z, 8);
        a.x += d.x;
        a.y += d.y;
        a.z += d.z;
        b.x += d.x;
        b.y += d.y;
        b.z += d.z;
        face.v[0] = b;
        face.v[1] = a;
        face.v[2] = a;
        face.v[3] = b;
        face.v[2].y += 192;
        face.v[3].y += 192;
        face.normal.x = -n.x;
        face.normal.y = -n.y;
        face.normal.z = -n.z;
        CollisionGobjAddFakeFace(gobj, &face, edges[i]->id_68, 0);
    }
}