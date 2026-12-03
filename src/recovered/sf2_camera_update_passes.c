#include "sf/recovered.h"

void cameraUpdate(char *camera)
{
    typedef struct SfCameraModeOps {
        void *unknown_00;
        void (*update_targets)(char *camera);
        void (*update_moves)(char *camera);
    } SfCameraModeOps;
    extern void iCameraUpdateFrameInfoList(char *camera);
    extern void iCameraUpdateMoveInfoList(char *camera);
    extern void cameraUpdateModeIndependentMoveInfo(char *camera);
    SF_SCRATCHPAD_ASM_CALL1(iCameraUpdateFrameInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_targets(camera);
    SF_SCRATCHPAD_ASM_CALL1(iCameraUpdateMoveInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_moves(camera);
    SF_SCRATCHPAD_ASM_CALL1(cameraUpdateModeIndependentMoveInfo, camera);
    SF_LOAD_DELAY();
}
