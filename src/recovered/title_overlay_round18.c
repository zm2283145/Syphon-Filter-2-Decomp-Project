#include "sf/recovered.h"

void iSaveGameComplete(void)
{
    extern int32_t iVerifyFileBuffers(void);
    extern void iTitlePopMode(void);
    extern void iSaveCheats(int32_t enabled);

    if (iVerifyFileBuffers()) {
        iTitlePopMode();
        iSaveCheats(1);
    }
}
