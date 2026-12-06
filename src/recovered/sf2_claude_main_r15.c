#include "sf/recovered.h"

/* Claude MAIN matcher round 15: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* JoystickGobjShouldCollideWithEdges: for a player gobj (gPlayerInfo / player-2 record gobj): edge collision applies when the movement type byte (+0x10 -> +0xC) is 10, 12 or 2 (or 1 with camera byte +0x211 == 2), when type bits 0x29/0x28/0x0F are set, or when bit 0x21 is set and the type is not 4, bits 0x0C/0x20 are clear and camera word +0x18 has no bit 8; then it is refused while fast-walking back, while flag 0x80 of the +0xC record is set with its +0x24 above -94662, while flag 0x20000 or 0x20000000 is set, or when the type is 9 or 6. Bit tests use the tagged bit-array statement-expression macro (pointer low bits add 8 per tag step). Fresh C */
int32_t JoystickGobjShouldCollideWithEdges(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        uint32_t one_ = 1; \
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
    extern uint8_t *sfEdgePlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfEdgePlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t sfFastWalkBack(uint8_t *gobj) __asm__("JoystickGobjIsInFastWalkBack");
    uint8_t *type;
    uint8_t *cam;
    uint8_t t;
    uint32_t flags;

    if (gobj != sfEdgePlayer1 && gobj != sfEdgePlayer2)
        return 0;
    type = *(uint8_t **)(gobj + 0x10);
    t = type[0xc];
    cam = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xdc);
    if (t == 10 || BIT_ARRAY_TEST(type, 0x29) || BIT_ARRAY_TEST(type, 0x28) || BIT_ARRAY_TEST(type, 0xf)
        || t == 12 || t == 2 || (t == 1 && cam[0x211] == 2)
        || (BIT_ARRAY_TEST(type, 0x21) && t != 4 && !BIT_ARRAY_TEST(type, 0xc) && !BIT_ARRAY_TEST(type, 0x20)
            && !(*(int32_t *)(cam + 0x18) & 8))) {
        if (sfFastWalkBack(gobj))
            return 0;
        flags = *(uint32_t *)(*(uint8_t **)(gobj + 0xc) + 0x154);
        if ((flags & 0x80) && *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0x24) > -94662)
            return 0;
        if (flags & 0x20000)
            return 0;
        t = (*(uint8_t **)(gobj + 0x10))[0xc];
        if (t != 9 && t != 6 && !(flags & 0x20000000))
            return 1;
    }
    return 0;
#undef BIT_ARRAY_TEST
}
