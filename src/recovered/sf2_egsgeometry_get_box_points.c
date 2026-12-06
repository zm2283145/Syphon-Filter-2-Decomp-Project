#include "sf/recovered.h"

/* EGSGeometry_GetBoxPoints: SYPHON.MAP name. Expands an axis-aligned box (min at +0, max at +16, 4-word vectors)
 * into its 8 corner points (SVECTORs): corner 0 is the min point (transformed by 'matrix' when given), the edge
 * vectors are the columns of the matrix scaled by the box extent (ScaleMatrix) or of a diagonal identity copy, and
 * corner i adds column 0/1/2 to corner i-1 for bits 0/1/2 of i. Returns 1 for a null box or output, else 0. */
int32_t EGSGeometry_GetBoxPoints(int32_t *box, void *points_, void *matrix_)
{
    typedef struct { int16_t vx, vy, vz, pad; } SfBoxPoint;
    typedef struct { int32_t vx, vy, vz, pad; } SfBoxVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfBoxMatrix;
    extern void *ApplyMatrixSV(SfBoxMatrix *m, SfBoxPoint *in, SfBoxPoint *out);
    extern void *ScaleMatrix(SfBoxMatrix *m, SfBoxVec *v);
#define points ((SfBoxPoint *)points_)
#define matrix ((SfBoxMatrix *)matrix_)
    extern SfBoxMatrix gEGSIdentityMatrix;
    SfBoxVec size;
    SfBoxMatrix m;
    SfBoxVec col;
    SfBoxPoint *p;
    int i;

    if (box == 0 || points == 0)
        return 1;
    points[0].vx = box[0];
    points[0].vy = box[1];
    points[0].vz = box[2];
    if (matrix != 0) {
        ApplyMatrixSV(matrix, points, points);
        points[0].vx += matrix->t[0];
        points[0].vy += matrix->t[1];
        points[0].vz += matrix->t[2];
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m = *matrix;
        ScaleMatrix(&m, &size);
    } else {
        m = gEGSIdentityMatrix;
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m.m[0][0] = size.vx;
        m.m[1][1] = size.vy;
        m.m[2][2] = size.vz;
    }
    for (i = 1; i < 8; i++) {
        p = &points[i];
        *p = *points;
        if (i & 1) {
            col.vx = m.m[0][0];
            col.vy = m.m[1][0];
            col.vz = m.m[2][0];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 2) {
            col.vx = m.m[0][1];
            col.vy = m.m[1][1];
            col.vz = m.m[2][1];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 4) {
            col.vx = m.m[0][2];
            col.vy = m.m[1][2];
            col.vz = m.m[2][2];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
    }
    return 0;
#undef points
#undef matrix
}