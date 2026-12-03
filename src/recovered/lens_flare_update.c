#include "sf/recovered.h"

void EGSLensFlareUpdateCamera(uint8_t *camera)
{
    extern SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(uint8_t *camera);
    extern void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(uint8_t *camera, SfAddress list);
    SfAddress list;
    if (*(int32_t *)(camera + 0x1D4)) {
        list = 0;
        list = iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(camera);
        iEGSLensFlareCalculatePositionsAndRegisterInDisplay(camera, list);
        EGSListFlush(&list);
    }
}
