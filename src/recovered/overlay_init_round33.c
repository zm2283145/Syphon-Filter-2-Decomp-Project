#include "sf/recovered.h"

void EGSLensFlareInitSystem(void *context)
{
    extern SfAddress lensFlareSources_80116BB0;
    extern SfAddress lensFlareResults_8013C9B0;
    extern SfAddress InitCallee_80010654(SfAddress source, void *context);
    int32_t i = 0;
    SfAddress *dest = &lensFlareResults_8013C9B0;
    SfAddress *source = &lensFlareSources_80116BB0;
    while (i < 4) {
        *dest = InitCallee_80010654(*source, context);
        source++;
        dest++;
        i++;
    }
}
