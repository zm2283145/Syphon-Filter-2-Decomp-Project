#include "sf/recovered.h"

void DecDCTout(void *output, int32_t length)
{
    extern void movieDCToutStart(void *, int32_t);
    movieDCToutStart(output, length);
}
