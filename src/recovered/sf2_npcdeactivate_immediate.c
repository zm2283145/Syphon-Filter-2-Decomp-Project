#include "sf/recovered.h"

void NPCDeactivateImmediate(int index)
{
    extern void EGSDisplayDeleteAnim(uint8_t *, int);
    extern void NPCDeactivate(int);
    EGSDisplayDeleteAnim(gCameraArray, *(int *)(gGobjArray[index] + 8));
    NPCDeactivate(index);
}
