#include "sf/recovered.h"

void iCardWriteFile(int ready)
{
    extern void iCardWaitForCompletion(void);
    extern void iTitlePushMode(int);
    extern void iOperationPush(int);
    extern void iSaveComplete(void);
    extern void (*mCardFailedCallback)(void);
    extern void iTitleRestart(void);

    if (ready) {
        iCardWaitForCompletion();
        iTitlePushMode(5);
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iSaveComplete;
    } else {
        iTitleRestart();
    }
}
