#include "sf/recovered.h"

/* The saved handle fields are the minimum views observed in these wrappers. */
int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x94),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)(object + 0x28);
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x90),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)(object + 0x28) = 0;
        }
    }
    return 0;
}

int32_t EGSDisplayDeletePoly(SfAddress display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(uintptr_t)(display + 0x98),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}
