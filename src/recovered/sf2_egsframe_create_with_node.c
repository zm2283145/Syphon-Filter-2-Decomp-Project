#include "sf/recovered.h"

int EGSFrameCreateWithNode(int *frame, int node)
{
    extern int EGSFrameCreate(int *, int);
    extern int EGSFrameCreateNode(int, int);
    int result;
    if ((result = EGSFrameCreate(frame, node)) != 0)
        return result;
    if ((result = EGSFrameCreateNode(frame[0], node)) != 0)
        return result;
    return 0;
}
