#include "sf/recovered.h"

uint32_t ssObjectiveIsEnabled(uint32_t objective)
{
    extern uint8_t *gObjectives;
    uint8_t *state = gObjectives;
    uint32_t result = 0;
    uint32_t mask;
    if (state != 0 && (*(uint32_t *)(state + 12) & (mask = 1u << objective))) {
        result = iObjectiveIsIncomplete(state, mask);
    }
    return result;
}

uint32_t ssBoxIsInUse(uint16_t box)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(box, *(uint32_t *)(*(uint8_t **)(gPlayerInfo + 0x20) + 0x540));
}

uint32_t ssGabeIsRunning(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(3, *(uint32_t *)(gPlayerInfo + 0x10));
}

uint32_t ssGabeIsCrouching(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(0x14, *(uint32_t *)(gPlayerInfo + 0x10));
}

void ssBoxEnable(uint16_t box)
{
    extern uint32_t *gbfHotboxOn;
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)(uintptr_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uintptr_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] |= mask;
}

void ssBoxDisable(uint16_t box)
{
    extern uint32_t *gbfHotboxOn;
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)(uintptr_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uintptr_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] &= ~mask;
}

uint32_t ssGabeIsClimbing(void)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)(uintptr_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uintptr_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *gPlayerInfo;
    uint8_t *state = *(uint8_t **)(gPlayerInfo + 0x10);
    return state[0xc] == 8 || BIT_ARRAY_TEST(state, 13);
}

void ssGabeAddAmmo(weapon, clips) uint16_t weapon; int32_t clips;
{
    typedef struct SfWeaponAmmoView36 {
        uint8_t pad_00[12];
        uint8_t pickup_ammo_0c;
        uint8_t pickup_ammo_alt_0d;
        uint8_t pad_0e[22];
    } SfWeaponAmmoView36;
    extern SfWeaponAmmoView36 gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    void WeaponAdd();
    int32_t rounds;
    if (gWeaponInfo[(uint16_t)weapon].pickup_ammo_0c) {
        rounds = clips * gWeaponInfo[(uint16_t)weapon].pickup_ammo_0c;
    } else {
        rounds = clips * gWeaponInfo[(uint16_t)weapon].pickup_ammo_alt_0d;
    }
    WeaponAdd(gPlayerInfo, weapon, rounds);
}
