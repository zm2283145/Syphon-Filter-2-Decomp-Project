#include "sf/recovered.h"

/* EdgeGobjInit: SYPHON.MAP name by position (between FriendlyRevertPlayerAndCameraFaceListsAfterUse and iEdgeListUpdateMovingEdgePositions); copies mEdgeDetectionInfo (SF2 MAP global, same reference) into the gobj's edge block. */

typedef struct SfEdgeDetectionInfo {
    int32_t words[1341];
} SfEdgeDetectionInfo;

extern SfEdgeDetectionInfo mEdgeDetectionInfo;

void EdgeGobjInit(uint8_t *gobj)
{
    *(SfEdgeDetectionInfo *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 288) + 12532) = mEdgeDetectionInfo;
}