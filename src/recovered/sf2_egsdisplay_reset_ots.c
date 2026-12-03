#include "sf/recovered.h"

void EGSDisplayResetOTs(void)
{
    extern struct SfOtblEntry20 { uint32_t first; uint32_t unknown_04[4]; } gOtblEntries[] __asm__("gOtbl");
    int32_t i;

    for (i = 0; i < gCameraID * 2; i++)
        gOtblEntries[i].first = 0;
}
