#include "sf/recovered.h"

void PostEventCAS(short id, int event)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, ((id | (event << 9)) & 0xffff) | 0x1d0000, 0, 0, 0);
}
