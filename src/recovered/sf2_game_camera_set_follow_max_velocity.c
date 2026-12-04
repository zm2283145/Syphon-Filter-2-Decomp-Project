#include "sf/recovered.h"

/* gameCameraSetFollowMaxVelocity: SYPHON.MAP name (ported from the SF3 main-a match) (after gameCameraSetFollowMaxAcceleration, 460 bytes
 * in both games). Writes a follow max-velocity into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+544/+592, +1516/+1564), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1192/+1240). */
void gameCameraSetFollowMaxVelocity(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 544), (SfOffset4 *)(mode + 592), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1516), (SfOffset4 *)(mode + 1564), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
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
        CameraSetMoveValue((SfOffset4 *)(mode + 1192), (SfOffset4 *)(mode + 1240), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}