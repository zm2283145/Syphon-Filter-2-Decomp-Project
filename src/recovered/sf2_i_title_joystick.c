#include "sf/recovered.h"

void iTitleJoystick(uint32_t titleMode)
{
    typedef struct {
        int32_t count;
        const void *items;
        void (*select)(void);
        void (*change)(int32_t);
        uint32_t other[4];
    } TitleMode;
    typedef struct {
        uint8_t mode;
        uint8_t item;
        uint16_t buttons;
    } TitleCheat;
    typedef struct {
        uint8_t state;
        uint8_t pad0[3];
        uint16_t buttons;
    } TitleController;
    extern int32_t EGSDeviceControllerRead(void *, uint32_t);
    extern void iTitleCheat(int32_t);
    extern void title_078FC(int32_t, uint32_t);
    extern void SysPlaySong(int32_t, int32_t, int32_t, void *);
    extern void iTitlePopMode(void);
    extern volatile TitleMode mModes[];
    extern volatile int32_t mCurItem;
    extern const TitleCheat titleCheats[];
    extern int32_t titlePreviousButtons[];
    extern int32_t titleButtonRepeat[];
    extern const uint32_t titleBackModes[];
    register uint32_t mode __asm__("$19") = titleMode;
    register uint32_t modeOffset __asm__("$3");
    register volatile TitleMode *modes __asm__("$2");
    register volatile TitleMode *active __asm__("$22");
    register int32_t port __asm__("$20");
    const TitleCheat *cheats;
    register uint32_t one __asm__("$21");
    register int32_t *previous __asm__("$18");
    register int32_t repeatOffset __asm__("$23");
    TitleController *controller;
    uint32_t pressed;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define STACK_BITS(addr) __asm__ ("addiu %0,$sp,20" : "=r"(addr) : "m"(pressed))
#define TITLE_TEST(address_, bit_) ({ \
    register uint32_t word_ __asm__("$2"); \
    word_ = bit_ >> 5; \
    bit_ &= 31; \
    __asm__ ("" : "=r"(word_), "=r"(bit_) : "0"(word_), "1"(bit_)); \
    ((uint32_t *)address_)[word_] & (one << bit_); \
})
#define TITLE_ALIGN(address_, tag_, bit_, index, original) \
    __asm__ (".set\tnoreorder\n\tbeq %3,$0,1f\n\taddiu %1,$0,%5\n\t" \
             "sll %2,%3,3\n\taddiu %1,%2,%5\n\taddiu %2,$0,-4\n\t" \
             "and %0,%4,%2\n1:\n\t.set\treorder" \
             : "=r"(address_), "=&r"(bit_), "=&r"(tmp_) \
             : "r"(tag_), "r"(original), "i"(index), "0"(address_))
#define TITLE_BIT(address_, index) ({ \
    register uint32_t tag_ __asm__("$2"); \
    register int32_t bit_ __asm__("$3"); \
    tag_ = address_ & 3; \
    __asm__ (".set\tnoreorder\n\tbeq %2,$0,1f\n\taddiu %1,$0,%3\n\t" \
             "sll %2,%2,3\n\taddiu %1,%2,%3\n\taddiu %2,$0,-4\n\t" \
             "and %0,%0,%2\n1:\n\t.set\treorder" \
             : "=r"(address_), "=&r"(bit_), "=r"(tag_) \
             : "i"(index), "0"(address_), "2"(tag_)); \
    TITLE_TEST(address_, bit_); \
})
#define TITLE_PAIR(addr_, index, second) ({ \
    register uint32_t address_ __asm__("$6"); \
    register uint32_t tmp_ __asm__("$2"); \
    register uint32_t tag_ __asm__("$5"); \
    register int32_t bit_ __asm__("$3"); \
    uint32_t result_; \
    __asm__ ("move %0,%1\n\tandi %2,%1,3" \
             : "=r"(address_), "=r"(addr_), "=r"(tag_) : "1"(addr_)); \
    TITLE_ALIGN(address_, tag_, bit_, index, addr_); \
    result_ = TITLE_TEST(address_, bit_); \
    if (!result_) { \
        TITLE_ALIGN(addr_, tag_, bit_, second, addr_); \
        result_ = TITLE_TEST(addr_, bit_); \
    } \
    result_; \
})
    BIND(mode);
    modeOffset = mode * sizeof(TitleMode);
    BIND(modeOffset);
    modes = mModes;
    BIND(modes);
    __asm__ ("addu %0,%1,%2" : "=r"(active) : "r"(modeOffset), "r"(modes));
    port = 0;
    BIND(port);
    cheats = titleCheats;
    BIND(cheats);
    one = 1;
    BIND(one);
    previous = titlePreviousButtons;
    BIND(previous);
    repeatOffset = 0;
    BIND(repeatOffset);
    do {
        register int32_t cheat __asm__("$16");
        register uint32_t down __asm__("$17");
        register const TitleCheat *entry __asm__("$4");
        register int32_t *cheatPrevious __asm__("$5");
        register volatile int32_t *cheatItem __asm__("$6");
        register uint32_t edges __asm__("$5");
        register uint32_t last __asm__("$2");
        register uint32_t bitAddress __asm__("$4");
        register uint32_t smallCheat __asm__("$2");
        register int32_t item __asm__("$2");
        EGSDeviceControllerRead(&controller, (port != 0) * 4);
        if (controller->state == 255)
            return;
        cheat = 0;
        down = controller->buttons;
        BIND(cheat);
        BIND(down);
        cheatItem = &mCurItem;
        BIND(cheatItem);
        cheatPrevious = previous;
        BIND(cheatPrevious);
        entry = cheats;
        BIND(entry);
        do {
            if (mode == entry->mode && *cheatItem == entry->item &&
                down == entry->buttons && (uint32_t)*cheatPrevious != down)
                goto foundCheat;
            ++cheat;
            ++entry;
        } while ((uint32_t)cheat < 2);
        BIND(cheat);
        smallCheat = (uint32_t)cheat < 2;
checkCheat:
        BIND(smallCheat);
        if (smallCheat)
            return;
        {
            register uint32_t previousButtons __asm__("$2") = *previous;
            register int32_t *counters __asm__("$2");
            register int32_t *repeat __asm__("$3");
            register int32_t count __asm__("$2");
            BIND(previousButtons);
            if (down != previousButtons)
                goto resetRepeat;
            counters = titleButtonRepeat;
            BIND(counters);
            __asm__ ("addu %0,%1,%2" : "=r"(repeat) : "r"(repeatOffset), "r"(counters));
            count = *repeat;
            BIND(count);
            if ((*repeat = count - 1) == 0) {
                *repeat = 3;
                *previous = 0;
            }
        }
        goto processButtons;
foundCheat:
        *cheatPrevious = down;
        iTitleCheat(cheat);
        smallCheat = (uint32_t)cheat < 2;
        goto checkCheat;
resetRepeat:
        *(int32_t *)((uint8_t *)titleButtonRepeat + repeatOffset) = 10;
processButtons:
        last = *previous;
        __asm__ ("sw %2,0(%1)\n\tnor %0,$0,%0" : "=r"(last)
                 : "r"(previous), "r"(down), "0"(last) : "memory");
        edges = down & last;
        pressed = edges;
        if (!edges)
            goto next;
        if (mode == 8)
            goto multiplayer;
        bitAddress = (uint32_t)&pressed;
        if (active->select && TITLE_BIT(bitAddress, 6)) {
            if (!port || (mode == 0 && !mCurItem))
                goto select;
            if (mode == 10) {
                item = mCurItem;
                BIND(item);
                if (item == (int32_t)one)
                    goto select;
            }
            if (mode == 13) {
select:
                active->select();
                return;
            }
        }
        bitAddress = (uint32_t)&pressed;
        if (active->change) {
            if (TITLE_PAIR(bitAddress, 14, 13))
                active->change(mCurItem + 1);
            STACK_BITS(bitAddress);
            if (TITLE_PAIR(bitAddress, 12, 15))
                active->change(mCurItem - 1);
        }
        {
            register uint32_t address_ __asm__("$4") = (uint32_t)titleBackModes;
            register uint32_t tag_ __asm__("$2");
            register int32_t bit_ __asm__("$3");
            BIND(address_);
            tag_ = address_ & 3;
            __asm__ (".set\tnoreorder\n\tbeq %2,$0,1f\n\tmove %1,%3\n\t"
                     "sll %2,%2,3\n\taddu %1,%1,%2\n\taddiu %2,$0,-4\n\t"
                     "and %0,%0,%2\n1:\n\t.set\treorder"
                     : "=r"(address_), "=&r"(bit_), "=r"(tag_)
                     : "r"(mode), "0"(address_), "2"(tag_));
            if (!TITLE_TEST(address_, bit_))
                goto next;
        }
        STACK_BITS(bitAddress);
        if (!TITLE_BIT(bitAddress, 4))
            goto next;
        SysPlaySong(5, 0, 0, 0);
        ++previous;
        iTitlePopMode();
        goto nextPort;
multiplayer:
        title_078FC(port, edges);
next:
        ++previous;
nextPort:
        ++port;
        repeatOffset += 4;
    } while (port < 2);
#undef TITLE_BIT
#undef TITLE_PAIR
#undef TITLE_ALIGN
#undef TITLE_TEST
#undef STACK_BITS
#undef BIND
}
