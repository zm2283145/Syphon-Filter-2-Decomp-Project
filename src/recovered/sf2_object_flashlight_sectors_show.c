#include "sf/recovered.h"

void ObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *display)
{
    struct activation { int count; uint8_t **list; };
    extern uint8_t *gLevData;
    extern struct activation *objActivationList;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    int count = *(int *)(gLevData + 136);
    int i;
    int j;
    for (i = 0; i < count; i++) {
        struct activation *act = &objActivationList[i];
        for (j = 0; j < act->count; j++) {
            if (*(short *)(*(uint8_t **)(act->list[j] + 52) + 2) == *(short *)(obj + 2)) {
                EGSDisplayFlashlightSector(display, i, 1);
                break;
            }
        }
    }
}
