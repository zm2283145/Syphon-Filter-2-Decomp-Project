#include "sf/recovered.h"

void ssUpdateAndDisplay(void)
{
    extern uint8_t *groupUpdateList;
    extern uint8_t *particleGroupPool;
    extern void (*updateFunc[])(uint8_t *);
    extern void (*drawFunc[])(uint8_t *);
    int i = 0;

    while (groupUpdateList[i] != 255) {
        int id = groupUpdateList[i];
        uint8_t *group = particleGroupPool + id * 60;
        if (group[47]) {
            group[47]--;
        } else {
            int state = *(int *)(group + 52);
            if (state != 7) {
                if ((unsigned int)(state - 1) < 2) {
                    SysPostMessage(9, 5, 0, *(short *)(group + 40), 0, 0, 0, 0);
                } else {
                    updateFunc[state](group);
                }
            }
            if (*(int *)(group + 56) != 5 && drawFunc[*(int *)(group + 56)]) {
                drawFunc[*(int *)(group + 56)](group);
            }
        }
        if (id == groupUpdateList[i]) {
            i++;
        }
    }
}
