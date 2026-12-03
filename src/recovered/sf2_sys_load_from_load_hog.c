#include "sf/recovered.h"

int SysLoadFromLoadHog(char *path, SfAddress *dest, unsigned char alloc)
{
    extern SfHog *gLoadHogFile;
    SfHog *hog = gLoadHogFile;
    char *p;
    char *name = path;
    int id;
    uint32_t size;
    SfAddress block;
    p = strrchr(name, '\\');
    if (p)
        name = p + 1;
    p = strrchr(name, ';');
    if (p)
        *p = 0;
    id = EGSHogGetIdByName(hog, name);
    if (id >= 0) {
        EGSHogGetBlockSize(hog, id, &size);
        EGSHogGetBlock(hog, id, &block);
        if (alloc)
            *dest = EGSMemMalloc(size);
        EGSMiscMemcpy(alloc ? (void *)*dest : (void *)dest, (void *)block, (int)size >> 2);
        return size;
    }
    return 0;
}
