#include "sf/recovered.h"

void DecDCToutCallback(void *callback)
{
    extern void movieDCTSetCallback(int32_t, void *);
    movieDCTSetCallback(1, callback);
}
