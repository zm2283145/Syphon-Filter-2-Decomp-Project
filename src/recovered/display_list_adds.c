#include "sf/recovered.h"

/* These views cover only the observed list fields and saved node handles. */
int32_t EGSDisplayAddChar(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)object = EGSListAdd((SfAddress *)(display + 0x94),
                                      (SfAddress)(uintptr_t)object);
    return 0;
}

int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)(object + 0x28) = EGSListAdd((SfAddress *)(display + 0x90),
                                              (SfAddress)(uintptr_t)object);
    return 0;
}

int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)object = EGSListAdd((SfAddress *)(display + 0x98),
                                      (SfAddress)(uintptr_t)object);
    return 0;
}
