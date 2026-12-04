#include "sf/recovered.h"

/* iCollisionIsIntersectPoint2CoplanarFace (SYPHON.MAP name; SF2 prototype, same callees iCollisionINTVectorModulus,
 * Lzc and OuterProduct0). Tests whether a sphere (centre given relative to the face's first vertex, in 20.12 fixed
 * point; radius in 20.12) that lies in the face's plane touches the face: for each edge the inward edge normal
 * (edge x face normal, edge pre-scaled to 12 significant bits) rejects centres farther outside than the radius, and
 * centres beyond an edge's end points are checked against the distance to that vertex. Returns 1 when the sphere
 * reaches the face, else 0. Local names are authored. Ported unchanged from SF3 main-b. */

int32_t iCollisionIsIntersectPoint2CoplanarFace(int32_t *point, void *face_, int32_t radius)
{
    typedef struct SfCfVec { int32_t x, y, z, pad; } SfCfVec;

    typedef struct SfCfVertex { int16_t x, y, z; } SfCfVertex;

    typedef struct SfCfFace {
        uint8_t pad_00[12];
        int16_t nx, ny, nz;
        uint8_t pad_12[2];
        int32_t count_14;
        SfCfVertex *verts_18[4];
    } SfCfFace;
    SfCfFace *face = (SfCfFace *)face_;

    extern int32_t iCollisionINTVectorModulus(SfCfVec *vector);

    extern int32_t Lzc(int32_t value);

    extern void OuterProduct0(SfCfVec *a, SfCfVec *b, SfCfVec *out);
    SfCfVec normal;
    SfCfVec p;
    SfCfVec edge;
    SfCfVec scaled;
    SfCfVec cross;
    SfCfVec d;
    int32_t dot[2];
    SfCfVec f;
    int32_t count;
    int32_t last;
    SfCfVertex **verts;
    int32_t r;
    int32_t i;
    int32_t next;
    int32_t len;
    int32_t shift;
    int32_t bits;
    int32_t lenScaled;

    count = face->count_14;
    verts = face->verts_18;
    last = count - 1;
    r = radius / 4096;
    p.x = point[0] / 4096;
    p.y = point[1] / 4096;
    p.z = point[2] / 4096;
    p.x = face->verts_18[0]->x + p.x;
    p.y = face->verts_18[0]->y + p.y;
    p.z = face->verts_18[0]->z + p.z;
    normal.x = face->nx;
    normal.y = face->ny;
    normal.z = face->nz;
    for (i = 0; i < count; i++) {
        next = 0;
        if (i != last)
            next = i + 1;
        edge.x = verts[next]->x - verts[i]->x;
        edge.y = verts[next]->y - verts[i]->y;
        edge.z = verts[next]->z - verts[i]->z;
        len = iCollisionINTVectorModulus(&edge);
        bits = 31 - Lzc(len);
        shift = 12 - bits;
        if (shift >= 0) {
            lenScaled = len << shift;
            scaled.x = edge.x << shift;
            scaled.y = edge.y << shift;
            scaled.z = edge.z << shift;
        } else {
            lenScaled = len >> shift;
            scaled.x = edge.x >> shift;
            scaled.y = edge.y >> shift;
            scaled.z = edge.z >> shift;
        }
        OuterProduct0(&scaled, &normal, &cross);
        cross.x /= 4096;
        cross.y /= 4096;
        cross.z /= 4096;
        d.x = p.x - verts[i]->x;
        d.y = p.y - verts[i]->y;
        d.z = p.z - verts[i]->z;
        dot[0] = d.x * cross.x + d.y * cross.y + d.z * cross.z;
        if (dot[0] > 0) {
            int32_t m;

            if (r * lenScaled < dot[0])
                return 0;
            dot[1] = d.x * edge.x + d.y * edge.y + d.z * edge.z;
            if (dot[1] < 0) {
                m = iCollisionINTVectorModulus(&d);
            } else {
                if (!(len * len < dot[1]))
                    continue;
                f.x = p.x - verts[next]->x;
                f.y = p.y - verts[next]->y;
                f.z = p.z - verts[next]->z;
                m = iCollisionINTVectorModulus(&f);
            }
            if (r < m)
                return 0;
        }
    }
    return 1;
}