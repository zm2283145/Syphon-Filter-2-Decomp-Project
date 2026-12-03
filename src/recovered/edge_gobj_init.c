#include "sf/recovered.h"

/* EdgeGobjInit: SYPHON.MAP name by position (between FriendlyRevertPlayerAndCameraFaceListsAfterUse and iEdgeListUpdateMovingEdgePositions); copies mEdgeDetectionInfo (SF2 MAP global, same reference) into the gobj's edge block (SF2: work area at gobj->0x20->0x108; port of SF3 main-b). */

void EdgeGobjInit(uint8_t *gobj)
{
    extern SfEdgeDetectionInfo mEdgeDetectionInfo;
    *(SfEdgeDetectionInfo *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 264) + 12532) = mEdgeDetectionInfo;
}