#include "sf/recovered.h"

void Moscow2Init(void)
{
    extern uint32_t fogScrim;
    EGSDisplayRegisterFogScrim((uint32_t)&fogScrim);
}
