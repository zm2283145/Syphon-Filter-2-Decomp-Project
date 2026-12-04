/* iFriendlyLinkUpEdges: SF3 port (relocation-masked match). Groups the friendly
 * edge list (count at +0x14F0, 116-byte edges at +0x758): two edges of different
 * groups are linked when endpoints are within 8 units or one endpoint lies on the
 * other edge, and their normals agree (dot >= 3974). */
void iFriendlyLinkUpEdges(uint8_t *state)
{
    typedef struct SfFleVec { int32_t x, y, z, pad; } SfFleVec;
    typedef struct SfFleEdge {
        SfFleVec p0;
        SfFleVec p1;
        uint8_t pad_20[0x10];
        int32_t nx, ny, nz;
        uint8_t pad_3c[0x30];
        struct SfFleEdge *group_6c;
        struct SfFleEdge *next_70;
    } SfFleEdge;
    extern int32_t iFriendlyGetFuzzyDistancePoint2Point(SfFleVec *p, SfFleVec *q);
    extern void EGSGeometryINT_GetDistancePointToPoint(SfFleVec *p, SfFleVec *q, int32_t *out);
#define CLOSE(p, q) ((uint32_t)((p).x - (q).x + 8) < 17 && (uint32_t)((p).y - (q).y + 8) < 17 && (uint32_t)((p).z - (q).z + 8) < 17)
    int32_t d[4];
    SfFleEdge *edges;
    int32_t n;
    int32_t i;
    int32_t j;
    uint8_t link;

    n = *(int32_t *)(state + 5360);
    edges = (SfFleEdge *)(state + 1880);
    for (i = 0; i < n; i++) {
        edges[i].group_6c = &edges[i];
        edges[i].next_70 = 0;
    }
    for (i = 0; i < n; i++) {
        SfFleEdge *a = &edges[i];

        for (j = i + 1; j < n; j++) {
            SfFleEdge *b = &edges[j];

            if (a->group_6c == b->group_6c)
                continue;
            if (CLOSE(a->p0, b->p0) || CLOSE(a->p0, b->p1) || CLOSE(a->p1, b->p0) || CLOSE(a->p1, b->p1)) {
                link = 1;
            } else {
                d[0] = iFriendlyGetFuzzyDistancePoint2Point(&b->p0, &b->p1);
                d[1] = iFriendlyGetFuzzyDistancePoint2Point(&a->p0, &b->p0);
                d[2] = iFriendlyGetFuzzyDistancePoint2Point(&a->p0, &b->p1);
                link = 0;
                if (d[1] + d[2] <= d[0] + 40) {
                    link = 1;
                } else {
                    d[1] = iFriendlyGetFuzzyDistancePoint2Point(&a->p1, &b->p0);
                    d[2] = iFriendlyGetFuzzyDistancePoint2Point(&a->p1, &b->p1);
                    if (d[1] + d[2] <= d[0] + 40)
                        link = 1;
                }
                if (link) {
                    link = 0;
                    EGSGeometryINT_GetDistancePointToPoint(&b->p0, &b->p1, &d[0]);
                    EGSGeometryINT_GetDistancePointToPoint(&a->p0, &b->p0, &d[1]);
                    EGSGeometryINT_GetDistancePointToPoint(&a->p0, &b->p1, &d[2]);
                    if (d[1] + d[2] <= d[0] + 8) {
                        link = 1;
                    } else {
                        EGSGeometryINT_GetDistancePointToPoint(&a->p1, &b->p0, &d[1]);
                        EGSGeometryINT_GetDistancePointToPoint(&a->p1, &b->p1, &d[2]);
                        if (d[1] + d[2] <= d[0] + 8)
                            link = 1;
                    }
                }
            }
            if (link) {
                d[3] = EGSMathFIXMul(a->nx, b->nx) + EGSMathFIXMul(a->ny, b->ny) + EGSMathFIXMul(a->nz, b->nz);
                link = d[3] >= 3974;
                if (link) {
                    SfFleEdge *g = a->group_6c;
                    SfFleEdge *e;

                    while (g->next_70)
                        g = g->next_70;
                    g->next_70 = b->group_6c;
                    for (e = b->group_6c; e; e = e->next_70)
                        e->group_6c = a->group_6c;
                }
            }
        }
    }
#undef CLOSE
}
