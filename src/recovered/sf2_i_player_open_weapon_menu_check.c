/* iPlayerOpenWeaponMenuCheck: SF3 port (relocation-masked match; guessed SF3
 * name). Unless the held object is of kind 9 or 4, or has state bit 12 or 32,
 * or bit 35 without bit 1, opens the weapon menu through InterfaceWeaponSelect.
 * SF2 keeps the interface pointer at +216 of the player info (SF3: +240). */
void iPlayerOpenWeaponMenuCheck(uint8_t *gobj)
{
    extern void InterfaceWeaponSelect(uint8_t *iface, int32_t on, int32_t mode);
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
        (bits_[word_] & mask_) != 0; \
    })
    uint8_t *obj = *(uint8_t **)(gobj + 16);

    if (obj[12] == 9 || obj[12] == 4)
        return;
    if (BIT_ARRAY_TEST(obj, 12))
        return;
    if (BIT_ARRAY_TEST(obj, 32))
        return;
    if (BIT_ARRAY_TEST(obj, 35) && !BIT_ARRAY_TEST(obj, 1))
        return;
    InterfaceWeaponSelect(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 216), 1, 0);
#undef BIT_ARRAY_TEST
}
