#include "sf/recovered.h"

void iInitializeSave(void)
{
    extern int32_t titleModeWord;
    extern void titleContinueSaveInitialization(void);

    titleModeWord = 1;
    titleContinueSaveInitialization();
}
