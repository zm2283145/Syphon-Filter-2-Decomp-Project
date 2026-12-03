#include "sf/recovered.h"

void WeaponAdd(uint8_t *player, int weapon, int ammo)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })

    extern void WeaponAddAmmo(uint8_t *, int, int);
    extern void WeaponSelect(uint8_t *, int, int);
    unsigned char first = WeaponNumAvailable((const uint8_t *)player) == 0;

    BIT_ARRAY_SET(*(uint8_t **)(player + 32) + 60, weapon);
    if (ammo)
        WeaponAddAmmo(player, weapon, ammo);
    if (first)
        WeaponSelect(player, weapon, 0);
}
