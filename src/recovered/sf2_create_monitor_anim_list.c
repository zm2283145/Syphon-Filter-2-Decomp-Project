#include "sf/recovered.h"

int CreateMonitorAnimList(char *monitor)
{
    extern void LoopThroughBitField(int *, char *, int, int);
    int list = 0;
    LoopThroughBitField(&list, monitor + 12, 4, 1);
    LoopThroughBitField(&list, monitor + 28, 16, 0);
    return list;
}
