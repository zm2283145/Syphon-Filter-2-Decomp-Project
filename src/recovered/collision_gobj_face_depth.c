#include "sf/recovered.h"

/* iCollisionGobjFaceScreenDepth: GUESSED name (SF3-only routine between GobjClampByInfoField2 and CollisionAnimFaceGetTextureClass, no SYPHON.MAP counterpart). For player 1/2 gobjs it averages EGSFastCalculateZ over the face vertices in the gobj camera's world-to-screen transform (sum>>4, or sum*3>>6 for quads), clamped at 0. */

int32_t iCollisionGobjFaceScreenDepth(uint8_t *gobj, void *face_arg)
{
    typedef struct SfFaceDepthVertex { int16_t x, y, z; } SfFaceDepthVertex;

    typedef struct SfFaceDepthFace {
        uint8_t pad_00[20];
        int32_t count_14;
        SfFaceDepthVertex *verts_18[4];
    } SfFaceDepthFace;

    extern uint8_t *gPlayerInfo;

    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x55C");

    extern void PushMatrix(void);

    extern void PopMatrix(void);

    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t *camera);

    extern int32_t EGSFastCalculateZ(int32_t x, int32_t y, int32_t z);
#define face ((SfFaceDepthFace *)face_arg)
    int32_t result = 0;
    int32_t sum;
    int32_t i;
    int32_t n;
    uint8_t *camera;
    SfFaceDepthVertex **verts;

    if (face != 0 && (gobj == gPlayerInfo || gobj == gPlayer2Gobj[0])) {
        sum = 0;
        i = 0;
        camera = **(uint8_t ***)(*(uint8_t **)(gobj + 32) + 224);
        n = face->count_14;
        verts = face->verts_18;
        PushMatrix();
        EGSDisplaySetupTransformWorldToScreen(camera);
        for (; i < n; i++) {
            sum += EGSFastCalculateZ(verts[i]->x, verts[i]->y, verts[i]->z);
        }
        PopMatrix();
        if (n == 4) {
            result = (sum * 3) >> 6;
        } else {
            result = sum >> 4;
        }
        if (result < 0) {
            result = 0;
        }
    }
    return result;
#undef face
}
