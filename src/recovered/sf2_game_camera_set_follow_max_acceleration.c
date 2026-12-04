#include "sf/recovered.h"

/* gameCameraSetFollowMaxAcceleration: SYPHON.MAP name (ported from the SF3 main-a match) (after gameCameraSetFollowSpringiness, 460 bytes
 * in both games). Writes a follow max-acceleration into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+560/+608, +1532/+1580), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1208/+1256). */
void gameCameraSetFollowMaxAcceleration(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 560), (SfOffset4 *)(mode + 608), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1532), (SfOffset4 *)(mode + 1580), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 v;
        SfOffset4 m = sf_camera_xyz_mask_8010941C;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1208), (SfOffset4 *)(mode + 1256), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}