#include "sf/recovered.h"

void SetNextTickAllowMsgLongText(uint32_t value)
{
    extern uint32_t gNextTickAllowMsgLongText;
    if (gNextTickAllowMsgLongText < value)
        gNextTickAllowMsgLongText = value;
}
