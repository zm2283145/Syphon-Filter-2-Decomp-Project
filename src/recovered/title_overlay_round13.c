#include "sf/recovered.h"

void iUpdateDemo(void)
{
    extern uint8_t movieOpenFlag;
    extern void iTitlePopMode(void);
    if (movieOpenFlag == 0) {
        iTitlePopMode();
    }
}

void iUpdateIntro(void)
{
    extern uint8_t movieOpenFlag;
    extern void iExecuteIntro(void);
    if (movieOpenFlag == 0) {
        iExecuteIntro();
    }
}
