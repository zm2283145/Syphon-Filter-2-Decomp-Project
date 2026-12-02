#include "sf/recovered.h"

int32_t LoadHogFile(const char *directory, const char *stem,
                    SfAddress *hog, uint32_t parameter)
{
    extern const char loadHogFormat_80158AB0[];
    char path[32];
    sprintf(path, loadHogFormat_80158AB0, directory, stem);
    return EGSHogOpen(path, parameter, hog) == 0;
}
