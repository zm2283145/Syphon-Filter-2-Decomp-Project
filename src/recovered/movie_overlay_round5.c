#include "sf/recovered.h"

int32_t UserFuncComplete(void)
{
    extern uint32_t movieUserFuncStatus;
    return movieUserFuncStatus >> 31;
}
