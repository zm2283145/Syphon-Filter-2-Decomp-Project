#include "sf/recovered.h"

void InitFunction_0C930(void)
{
    extern uint32_t initBlock_80114704[];
    EGSMiscMemset(initBlock_80114704, 0, 0x374);
    initBlock_80114704[3] = (uint32_t)-1;
    initBlock_80114704[4] = (uint32_t)-1;
}
