#include "sf/recovered.h"

int32_t CollisionDetectorAddToList(uint8_t *node, int32_t index, uint8_t **head)
{
    uint8_t *previous = 0;
    int32_t count = 0;
    uint8_t *current = *head;
    while (current != 0) {
        if (count >= index && index >= 0) {
            break;
        }
        previous = current;
        current = *(uint8_t **)(current + 0x16C);
        count++;
    }
    if (previous != 0) {
        *(uint8_t **)(previous + 0x16C) = node;
    } else {
        *head = node;
    }
    *(uint8_t **)(node + 0x16C) = current;
    return 1;
}
