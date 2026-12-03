#include "sf/recovered.h"

void EGSFastInitFaceList(void *d_arg)
{
    typedef struct { uint8_t pad[0xf4]; uint8_t *faceList; } DisplayInfo;
    extern uint8_t *gFaceCache;
    DisplayInfo *d = d_arg;
    gFaceCache = d->faceList;
    EGSFaceListInit(d->faceList, 150);
}
