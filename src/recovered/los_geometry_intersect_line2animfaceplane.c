#include "sf/recovered.h"

/* LOSGeometry_GetIntersectLine2AnimFacePlane: name from the SF2 prototype SYPHON.MAP (same position and size, 636 bytes). Transforms an animated face into LOS-line space (losMatrix.310/inverseLosMatrix.311 are function statics in the SF2 MAP, linked as losMatrix/inverseLosMatrix), intersects it with iLOSGeometry_GetIntersectXYPoint2Face and maps the hit back to world space. SDK callees named from the SF2 MAP LIBGTE order (RotTrans, SetTransMatrix, ApplyRotMatrix, SetRotMatrix). Ported from SF3 main-b. losZeroVector (SF2 rodata 0x8010AAF0) is an authored name. Struct layouts are guesses. */

int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(SfLgLine *line, SfLgAnimFace *face, SfLgVec *out, SfLgVec *normal)
{
    extern const SfLgVec losZeroVector;
    extern SfMatrixRotation32View losMatrix;
    extern SfMatrixRotation32View inverseLosMatrix;
    extern void AnimFaceCalculateUnitNormal(SfLgAnimFace *face);
    extern void PushMatrix(void);
    extern void PopMatrix(void);
    extern void EGSGeometry_UnitVectorToRotationMatrix(SfLgVec *dir, int32_t roll, SfMatrixRotation32View *m);
    extern void SetRotMatrix(SfMatrixRotation32View *m);
    extern void SetTransMatrix(SfMatrixRotation32View *m);
    extern void RotTrans(SfLgSVec *v, SfLgVec *out, int32_t *flag);
    extern void ApplyRotMatrix(SfLgSVec *v, SfLgVec *out);
    extern uint8_t iLOSGeometry_GetIntersectXYPoint2Face(const SfLgVec *point, SfLgPoly *poly, int32_t flags, SfLgVec *out);
    SfLgPoly poly;
    SfLgVec origin;
    SfLgVec dir;
    int32_t flag;
    int32_t count = face->count;
    int32_t i;
    SfLgSVec *n;
    uint8_t hit;

    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    n = face->normal;
    AnimFaceCalculateUnitNormal(face);
    normal->x = n->x;
    normal->y = n->y;
    normal->z = n->z;
    origin = losZeroVector;
    poly.count = count;
    PushMatrix();
    GTEMath_VectorNormal((const uint32_t *)&line->dir, (uint32_t *)&dir);
    EGSGeometry_UnitVectorToRotationMatrix(&dir, 0, &losMatrix);
    losMatrix.translation[0] = line->pos.x;
    losMatrix.translation[1] = line->pos.y;
    losMatrix.translation[2] = line->pos.z;
    EGSMath_MatrixInvert((const SfMatrixTranslation32View *)&losMatrix, (SfMatrixTranslation32View *)&inverseLosMatrix);
    SetRotMatrix(&inverseLosMatrix);
    SetTransMatrix(&inverseLosMatrix);
    for (i = 0; i < count; i++) {
        RotTrans(face->verts[i], &poly.pts[i], &flag);
    }
    ApplyRotMatrix(face->normal, &poly.normal);
    hit = iLOSGeometry_GetIntersectXYPoint2Face(&origin, &poly, 0x2140, out);
    if (hit) {
        ApplyMatrixLV((const uint8_t *)&losMatrix, (const uint32_t *)out, (uint32_t *)out);
        out->x += losMatrix.translation[0];
        out->y += losMatrix.translation[1];
        out->z += losMatrix.translation[2];
    }
    PopMatrix();
    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    face->normal->y = -face->normal->y;
    return hit == 0;
}
