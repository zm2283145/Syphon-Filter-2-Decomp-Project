#include "sf/recovered.h"

/* iLOSSetupAnimFace: name is a GUESS (SF3 routine between TransformGobjFaceToWorld and GTELOSFinish; no SF2 counterpart of this size). Fills a 3- or 4-vertex animated face (count from the sign of the poly header word) with pointers into the vertex array using the poly's vertex indices (SF2: byte offset index * 8 / 3; SF3 indexes 4-byte entries). */

void iLOSSetupAnimFace(void *src_, void *face_)
{
    typedef struct SfLosPolySrc {
        uint8_t *poly_00;
        uint8_t *verts_04;
    } SfLosPolySrc;

    typedef struct SfLosAnimFaceOut {
        uint8_t pad_00[0x14];
        int32_t count_14;
        uint32_t *vertex_18[4];
    } SfLosAnimFaceOut;
    SfLosPolySrc *src = (SfLosPolySrc *)src_;
    SfLosAnimFaceOut *face = (SfLosAnimFaceOut *)face_;
    uint8_t *poly;
    int32_t count = 3;

    poly = src->poly_00;

    if (*(int32_t *)poly < 0)
        count = 4;
    face->count_14 = count;
    if (count == 3) {
        face->vertex_18[0] = (uint32_t *)(src->verts_04 + poly[7] * 8 / 3);
        face->vertex_18[1] = (uint32_t *)(src->verts_04 + poly[10] * 8 / 3);
        face->vertex_18[2] = (uint32_t *)(src->verts_04 + poly[11] * 8 / 3);
    } else if (count == 4) {
        face->vertex_18[0] = (uint32_t *)(src->verts_04 + poly[7] * 8 / 3);
        face->vertex_18[1] = (uint32_t *)(src->verts_04 + poly[10] * 8 / 3);
        face->vertex_18[2] = (uint32_t *)(src->verts_04 + poly[8] * 8 / 3);
        face->vertex_18[3] = (uint32_t *)(src->verts_04 + poly[11] * 8 / 3);
    }
}
