#include "sf/recovered.h"

uint32_t SaveCreateContinue(void)
{
    void iSaveCreateContinue(void);
    EGSDisplayQueueInterrupt((SfAddress)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}
