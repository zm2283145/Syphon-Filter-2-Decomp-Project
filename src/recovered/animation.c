#include "sf/recovered.h"

int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)animation->bounds;
    SfOffset4 *destination = (SfOffset4 *)output;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    const volatile uint32_t *source = (const volatile uint32_t *)sf_address_to_pointer(animation->bounds);
    volatile uint32_t *destination = output->word;
    uint32_t a, b, c, d;
    (void)reserved;
    a = source[0]; b = source[1];
    c = source[2]; d = source[3];
    destination[0] = a; destination[1] = b;
    destination[2] = c; destination[3] = d;
    a = source[4]; b = source[5];
    c = source[6]; d = source[7];
    destination[4] = a; destination[5] = b;
    destination[6] = c; destination[7] = d;
#endif
    return 0;
}
