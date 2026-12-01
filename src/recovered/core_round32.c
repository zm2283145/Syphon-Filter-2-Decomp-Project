#include "sf/recovered.h"

/* Preserve branchless masks, reload order, and retail register lifetimes. */
void iCollisionAugmentBox(const int32_t *delta, uint32_t *box)
{
    register int32_t amount __asm__("$3") = delta[0];
    register int32_t upper __asm__("$6");
    register uint32_t current __asm__("$3");
    register int32_t sign __asm__("$6");
    register int32_t last __asm__("$4");
    uint32_t lower_current;
    uint32_t positive;
    amount &= amount >> 31;
    box[0] += (uint32_t)amount;
    amount = delta[1];
    amount &= amount >> 31;
    box[1] += (uint32_t)amount;
    amount = delta[2];
    lower_current = box[2];
    sign = amount >> 31;
    __asm__("" : "=r"(amount) : "0"(amount), "r"(sign), "r"(lower_current));
    amount &= sign;
    box[2] = lower_current + (uint32_t)amount;
    upper = delta[0];
    current = box[4];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[4] = current;
    upper = delta[1];
    current = box[5];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[5] = current;
    last = delta[2];
    current = box[6];
    positive = (uint32_t)(last > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(last));
    last &= 0u - positive;
    current += (uint32_t)last;
    box[6] = current;
}

/* Preincrement retains the count reload before the loop counter advances. */
void CollisionClearFakeFaces(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *storage =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x108);
    int32_t *count = (int32_t *)(storage + 0x1f78);
    const uint8_t *list_owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    SfAddress *head = (SfAddress *)(list_owner + 0x28);
    int32_t index;
    for (index = -1; *count > ++index;) {
        SfAddress *link = head;
        SfAddress node = *link;
        if (node) {
            SfAddress wanted = (SfAddress)((uintptr_t)count + 4
                                          + (uint32_t)index * 48);
            while (node && node != wanted) {
                link = (SfAddress *)((uintptr_t)node + 4);
                node = *link;
            }
            if (node) {
                *link = *(const SfAddress *)((uintptr_t)node + 4);
            }
        }
    }
    *count = 0;
}
