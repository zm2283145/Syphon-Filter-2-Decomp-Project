#include "sf/recovered.h"

/* iShadowIsInFrontOfCamera: SYPHON.MAP name by position and role (SF2 counterpart between iShadowCalculateVertices and iShadowAdd: camera-position minus light-position dot light normal). SF3 rewrote it: first RotTrans of the light position (reject when behind, z <= 0), then the sign of (light - camera) . normal. The light record is gobj->12->344 (+374 normal, +392 position); the double stores of the negated Y components and the stored dot product come from the stacked vector locals. */

uint8_t iShadowIsInFrontOfCamera(uint8_t **camera, uint8_t *gobj)
{
    typedef struct SfShVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfShVec;

    typedef struct SfShSVec {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } SfShSVec;

    extern void RotTrans(SfShSVec *in, SfShVec *out, int32_t *flag);
    uint8_t *light = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
    SfShVec pos;
    SfShVec out;
    SfShVec cam;
    SfShVec delta;
    SfShVec normal;
    SfShSVec spos;
    int32_t flag[2];
    uint8_t result;

    pos.x = *(int32_t *)(light + 392);
    pos.y = *(int32_t *)(light + 396);
    pos.z = *(int32_t *)(light + 400);
    pos.y = -pos.y;
    spos.x = pos.x;
    spos.y = pos.y;
    spos.z = pos.z;
    RotTrans(&spos, &out, flag);
    if (out.z > 0) {
        uint8_t *view;
        pos.y = -pos.y;
        view = *camera;
        cam.x = *(int32_t *)(view + 20);
        cam.y = *(int32_t *)(view + 24);
        cam.z = *(int32_t *)(view + 28);
        cam.y = -cam.y;
        delta.x = pos.x - cam.x;
        delta.y = pos.y - cam.y;
        delta.z = pos.z - cam.z;
        normal.x = *(int16_t *)(light + 374);
        normal.y = *(int16_t *)(light + 380);
        normal.z = *(int16_t *)(light + 386);
        flag[1] = delta.x * normal.x + delta.y * normal.y + delta.z * normal.z;
        return flag[1] < 0;
    }
    return 0;
}