#include "sf/recovered.h"

/* iShadowBuildAndAddPolys: SYPHON.MAP name by position and shape (SF2 counterpart 396 B: same four-vertex z test, EGSDisplayBuildPoly4FT with a stacked texture record and mode 2, flag 0x02 at poly+19, sort depth at poly+8, EGSDisplayAddPoly). SF3 adds the gobj argument for GobjDisplaySortDepth and stores the camera at poly+52. Texture record field names are guesses. */

int32_t iShadowBuildAndAddPolys(uint8_t *camera, uint8_t *gobj, uint8_t *poly, uint8_t *view, void *verts,
                                int32_t unused, uint8_t *color)
{
    typedef struct SfShadowVertex {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfShadowVertex;

    typedef struct SfShadowTexture {
        int32_t pad_00[3];
        int32_t mode_0c;
        int16_t clut_x_10;
        int16_t clut_y_12;
        int16_t w_14;
        int16_t h_16;
        int16_t pad_18[2];
        int16_t tpage_x_1c;
        int16_t tpage_1e;
        int32_t pad_20[4];
    } SfShadowTexture;

    extern void EGSDisplayBuildPoly4FT(uint8_t *packet, int32_t xy0, int32_t xy1, int32_t xy3, int32_t xy2, uint32_t color,
                                       SfShadowTexture *texture, int32_t mode);

    extern int32_t GobjDisplaySortDepth(const uint8_t *camera, uint8_t *gobj, uint8_t *view);
    SfShadowVertex *v = verts;
    SfShadowTexture tex;
    int32_t result = 0;

    if (v[0].z > 0 && v[1].z > 0 && v[2].z > 0 && v[3].z > 0) {
        tex.mode_0c = 2;
        tex.clut_x_10 = 992;
        tex.clut_y_12 = 288;
        tex.w_14 = 16;
        tex.h_16 = 32;
        tex.tpage_x_1c = 768;
        tex.tpage_1e = 483;
        EGSDisplayBuildPoly4FT(poly + 4, v[0].x - (v[0].y << 16), v[1].x - (v[1].y << 16), v[3].x - (v[3].y << 16),
                               v[2].x - (v[2].y << 16), ((color[2] >> 2) << 16) + ((color[1] >> 2) << 8) + (color[0] >> 2),
                               &tex, 2);
        poly[19] |= 2;
        *(int16_t *)(poly + 8) = GobjDisplaySortDepth(camera, gobj, view);
        EGSDisplayAddPoly(camera, poly + 4);
        *(uint8_t **)(poly + 52) = camera;
        result = 1;
    }
    return result;
}