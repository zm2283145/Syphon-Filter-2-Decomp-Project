#include "sf/recovered.h"

void iTitleMovieDone(void)
{
    extern void TitleScreenDone(void);
    extern void iTitlePushMode(int32_t mode);
    TitleScreenDone();
    iTitlePushMode(12);
}
