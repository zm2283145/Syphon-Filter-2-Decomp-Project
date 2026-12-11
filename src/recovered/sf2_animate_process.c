#include "sf/recovered.h"
#include "sf/psx_inline.h"

void AnimateProcess(int32_t mode)
{
    extern volatile uint8_t mAnimateAimListInfo[];
    extern int32_t sf_func_8009FD28(uint8_t *);
    extern void LOSGetGobjLOSTestPoint(uint8_t *, int32_t *);
    extern void PlayerEdgeGrabWithLeftHand(char *);
    extern void animateApply(uint8_t *) __asm__("sf_animate_apply");
    extern void animateApplyScratchpad(uint8_t *) __asm__("sf_animate_apply_scratchpad");
    register int32_t offset __asm__("$16");
    register uint8_t *gobj __asm__("$17");
    register uint8_t *record __asm__("$19");
    register int32_t *timer __asm__("$20");
    register uint32_t useCurrentFrame __asm__("$21");
    register uint8_t *base __asm__("$22");
    register int32_t frame __asm__("$23") = mode;

#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
#define READ_WORD(ptr, off) (*(uint32_t *)((ptr) + (off)))
#define ENTRY_BYTE(off) (*(volatile uint8_t *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_PTR(off) (*(uint8_t * volatile *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_WORD(off) (*(volatile int32_t *)(mAnimateAimListInfo + offset + (off)))
    __asm__ ("" : "=r"(frame) : "0"(frame));
    useCurrentFrame = (uint8_t)frame;
    __asm__ ("" : "=r"(useCurrentFrame) : "0"(useCurrentFrame));
    base = (uint8_t *)mAnimateAimListInfo;
    __asm__ ("" : "=r"(base) : "0"(base));
    timer = (int32_t *)(base + 12);
    __asm__ ("" : "=r"(timer) : "0"(timer));
    offset = 0;
    __asm__ ("" : "=r"(offset) : "0"(offset));
    record = base;
    __asm__ ("" : "=r"(record) : "0"(record));
    do {
        uint8_t active = ENTRY_BYTE(1);
        gobj = ENTRY_PTR(4);
        if (active) {
            uint8_t *anim, *geometry, *model, *player;
            register int32_t one __asm__("$18");
            int32_t remaining;
            if ((unsigned)(gobj[38] - 1) >= 2)
                goto processed;
            anim = READ_PTR(gobj, 8);
            if (!(READ_WORD(READ_PTR(anim, 16), 40) & 0x00400000) ||
                (anim[8] & 16))
                goto processed;
            geometry = READ_PTR(gobj, 12);
            if (!geometry)
                goto processed;
            __asm__ ("" : "=r"(gobj) : "0"(gobj));
            if (!gobj)
                goto processed;
            model = READ_PTR(geometry, 344);
            if (!model)
                goto processed;
            remaining = *(volatile int32_t *)timer;
            __asm__ ("" : "=r"(remaining) : "0"(remaining) : "$18");
            if (remaining) {
                uint32_t ready;
                one = 1;
                __asm__ ("" : "=r"(one) : "0"(one));
                if (ENTRY_WORD(20) == one) {
                    LOSGetGobjLOSTestPoint(ENTRY_PTR(24),
                                           (int32_t *)(mAnimateAimListInfo + offset + 24));
                }
                ready = (uint8_t)sf_func_8009FD28(record);
                if (ready != one)
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    uintptr_t tagged;
                    register uint32_t tag __asm__("$2");
                    register int32_t bit __asm__("$3");
                    register int32_t wordIndex __asm__("$2");
                    if (!useCurrentFrame)
                        goto tick;
                    __asm__ ("" : : : "$3");
                    player = ENTRY_PTR(4);
                    tagged = READ_WORD(player, 16);
                    tag = tagged & 3;
                    bit = 17;
                    if (tag) {
                        __asm__ ("" : "=r"(tag) : "0"(tag));
                        bit = tag * 8 + 17;
                        tagged &= ~3u;
                    }
                    wordIndex = bit >> 5;
                    bit &= 31;
                    __asm__ ("" : "=r"(wordIndex), "=r"(bit) : "0"(wordIndex), "1"(bit));
                    if (((const uint32_t *)tagged)[wordIndex] & (ready << bit))
                        goto processed;
                    animateApply(record);
                    if (READ_PTR(gobj, 16)[12] == 8 && ENTRY_WORD(44) > 0) {
                        PlayerEdgeGrabWithLeftHand((char *)ENTRY_PTR(4));
                    }
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_ASM_CALL1(animateApplyScratchpad, record);
                }
            } else {
                register uint32_t kind __asm__("$3") = READ_PTR(gobj, 16)[12];
                __asm__ ("" : "=r"(kind) : "0"(kind));
                if ((kind - 5) < 2 || (uint8_t)kind == 9 || (uint8_t)kind == 12 ||
                    (READ_WORD(model, 64) & 32))
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    if (!useCurrentFrame)
                        goto tick;
                    animateApply(record);
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_ASM_CALL1(animateApplyScratchpad, record);
                }
            }
processed:
            if (!useCurrentFrame) {
                int32_t value;
                uint32_t pending;
tick:
                value = *(volatile int32_t *)timer;
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 12) = value - 1;
                value = ENTRY_WORD(72);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 72) = value - 1;
                value = ENTRY_WORD(80);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 80) = value - 1;
                pending = ENTRY_WORD(12);
                ENTRY_BYTE(68) = 0;
                ENTRY_BYTE(76) = 0;
                if (!pending &&
                    (!ENTRY_BYTE(8) || (!ENTRY_WORD(72) && !ENTRY_WORD(80))))
                    ENTRY_BYTE(1) = 0;
            }
        }
        timer = (int32_t *)((uint8_t *)timer + 100);
        offset += 100;
        record += 100;
    } while ((int32_t)(uintptr_t)timer < (int32_t)(uintptr_t)(mAnimateAimListInfo + 712));
#undef ENTRY_WORD
#undef ENTRY_PTR
#undef ENTRY_BYTE
#undef READ_WORD
#undef READ_PTR
}
