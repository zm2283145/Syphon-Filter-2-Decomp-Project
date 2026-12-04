#include "sf/recovered.h"

/* gameCameraSetFollowSpringiness: SYPHON.MAP name (ported from the SF3 main-a match) (before gameCameraSetFollowMaxAcceleration, 656
 * bytes in both games). Writes a follow springiness into the game camera's move channels through the camera's scratch
 * packet (+168): a vector into the first follow channel (+576/+624) and, scaled per positive component by 'scale'
 * (12-bit fixed point), into the second (+1548/+1596); and/or a scalar replicated to x/y/z (mask
 * sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1224/+1272). */
void gameCameraSetFollowSpringiness(uint8_t *cam, SfOffset4 *vec, SfOffset4 *scale, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;
    SfOffset4 v;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 576), (SfOffset4 *)(mode + 624), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        v = *vec;
        if (scale) {
            if ((int32_t)v.word[0] > 0)
                v.word[0] = (int32_t)(v.word[0] * scale->word[0]) / 4096;
            if ((int32_t)v.word[1] > 0)
                v.word[1] = (int32_t)(v.word[1] * scale->word[1]) / 4096;
            if ((int32_t)v.word[2] > 0)
                v.word[2] = (int32_t)(v.word[2] * scale->word[2]) / 4096;
        }
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1548), (SfOffset4 *)(mode + 1596), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 m = sf_camera_xyz_mask_8010941C;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1224), (SfOffset4 *)(mode + 1272), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}