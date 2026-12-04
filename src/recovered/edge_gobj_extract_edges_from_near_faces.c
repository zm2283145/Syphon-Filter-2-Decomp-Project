#include "sf/recovered.h"

/* iEdgeGobjExtractEdgesFromNearFaces: SYPHON.MAP name by position (SF2 order EdgeGobjUpdateBeforeCollision, iEdgeGobjExtractEdgesFromNearFaces, iFriendlyGobjEdgeProcess; same size; callees GTEMath_VectorNormal, EGSFrameTransformPoint, global gGobjArray). Walks the gobj's near-face list and appends each flagged face edge (2 bits per edge in the face's edge mask) to the edge work block (up to 30 x 116-byte edges at +1880, count at +5360): end points ordered by the face normal, direction, horizontal perpendicular, climb flag from the face's flag byte, owning gobj (face info bits 4..13) and the end points in that gobj's frame; edges already present only get the climb flag. Field names are authored. */

void iEdgeGobjExtractEdgesFromNearFaces(uint8_t *gobj, void *work_)
{
    typedef struct SfXeVec { int32_t x, y, z, w; } SfXeVec;

    typedef struct SfXeEdge {
        SfXeVec a;
        SfXeVec b;
        SfXeVec d;
        SfXeVec perp;
        uint8_t pad_40[4];
        uint32_t sides : 2;
        uint32_t climb : 1;
        uint32_t pad_bits : 5;
        uint32_t type : 8;
        uint32_t pad_bits2 : 16;
        SfXeVec a_local;
        SfXeVec b_local;
        uint8_t *gobj;
        uint8_t pad_6c[8];
    } SfXeEdge;

    typedef struct SfXeWork {
        uint8_t pad_000[1880];
        SfXeEdge edges[30];
        int32_t count;
    } SfXeWork;
    SfXeWork *work = (SfXeWork *)work_;

    typedef struct SfXeFace {
        uint8_t pad_00[4];
        uint8_t *flags;
        int16_t *normal;
        uint8_t pad_0c[6];
        uint16_t info;
        int32_t count;
        int16_t *verts[4];
    } SfXeFace;

    typedef struct SfXeNode {
        uint8_t pad_00[4];
        struct SfXeNode *next;
        SfXeFace face;
    } SfXeNode;
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    SfXeNode *node;
    SfXeFace *face;
    SfXeEdge *e;
    int32_t normal[4];
    uint8_t mask;
    uint8_t bit;
    uint8_t *p;
    int16_t **verts;
    int32_t count;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t idx;
    uint8_t *frame;

    for (node = *(SfXeNode **)(*(uint8_t **)(gobj + 8) + 40); node; node = node->next) {
        face = &node->face;
        mask = *face->flags;
        if (mask == 0) {
            continue;
        }
        if (face->count == 4) {
            p = face->flags - 1;
        } else {
            p = face->flags - 12;
        }
        bit = (*p >> 3) & 1;
        count = face->count;
        verts = face->verts;
        normal[0] = face->normal[0];
        normal[1] = face->normal[1];
        normal[2] = face->normal[2];
        for (i = 0; i < count; i++) {
            if (!((mask >> (i * 2)) & 3)) {
                continue;
            }
            if (work->count >= 30) {
                return;
            }
            j = i + 1;
            e = &work->edges[work->count];
            if (j == count) {
                j = 0;
            }
            if (normal[1] >= 2896) {
                e->a.x = verts[i][0];
                e->a.y = verts[i][1];
                e->a.z = verts[i][2];
                e->b.x = verts[j][0];
                e->b.y = verts[j][1];
                e->b.z = verts[j][2];
            } else {
                e->a.x = verts[j][0];
                e->a.y = verts[j][1];
                e->a.z = verts[j][2];
                e->b.x = verts[i][0];
                e->b.y = verts[i][1];
                e->b.z = verts[i][2];
            }
            e->d.x = e->b.x - e->a.x;
            e->d.y = e->b.y - e->a.y;
            e->d.z = e->b.z - e->a.z;
            for (k = 0; k < work->count; k++) {
                if (work->edges[k].a.x == e->a.x && work->edges[k].a.y == e->a.y && work->edges[k].a.z == e->a.z &&
                    work->edges[k].b.x == e->b.x && work->edges[k].b.y == e->b.y && work->edges[k].b.z == e->b.z) {
                    break;
                }
            }
            if (k >= work->count) {
            e->perp.x = -e->d.z;
            e->perp.y = 0;
            e->perp.z = e->d.x;
            GTEMath_VectorNormal((uint32_t *)&e->perp, (uint32_t *)&e->perp);
            e->gobj = 0;
            e->type = (mask >> (i * 2)) & 3;
            e->climb = bit;
            idx = ((uint32_t)face->info << 18 >> 22) - 1;
            if (idx >= 0 && *(uint8_t **)(sGobjArray[idx] + 12)) {
                e->gobj = sGobjArray[idx];
            }
            if (e->gobj) {
                frame = *(uint8_t **)(*(uint8_t **)(e->gobj + 8) + 12);
                EGSFrameTransformPoint((uint32_t *)&e->a, 0, (SfFrame *)frame, (uint32_t *)&e->a_local);
                EGSFrameTransformPoint((uint32_t *)&e->b, 0, (SfFrame *)frame, (uint32_t *)&e->b_local);
            }
                work->count++;
            } else if (bit) {
                work->edges[k].climb = 1;
            }
        }
    }
}