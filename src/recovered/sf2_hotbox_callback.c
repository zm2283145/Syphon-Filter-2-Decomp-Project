#include "sf/recovered.h"

int HotboxCallback(uint8_t **info, int kind, uint8_t *obj)
{
    extern uint8_t ready[] __asm__("gLevelReady");
    extern uint8_t gMissionFailed[], D_8011F68C[];
    extern uint32_t *gbfHotboxOn;
    extern void CASRequestAction(int, int);
    extern void NPCEnableGenerator(int);
    extern void CollisionGobjSetLowCeilingBox(uint8_t *, void *);
    extern void JoystickSetCamtrollerModeFixedPosition(int, uint8_t, int, int, uint8_t);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define FLAGS (*(uint32_t **)(PTR(obj,32)+1344))
    /* Fold the byte offset of an unaligned bit array into its bit index. */
#define BIT_SETUP(bits) \
    int index = id; \
    uint32_t *words = (bits); \
    uint32_t tag = (uintptr_t)words & 3; \
    int word; \
    uint32_t mask; \
    if (tag) { \
        index += tag << 3; \
        words = (uint32_t *)((uintptr_t)words & ~3u); \
    } \
    word = index >> 5; \
    mask = 1u << (index & 31)
#define TEST(bits) ({ BIT_SETUP(bits); (words[word] & mask) != 0; })
#define EVENT(n) SysPostMessage(1, 2, 65535, 65535, ((n) << 16) | (id & 65535), 0, 0, 0)
#define ACTION(n) CASRequestAction(H(obj,2), n)
    uint8_t *box;
    int id, type;
    uint8_t enter;

    if (!ready[0] || gMissionFailed[0] || H(PTR(obj,24),8) <= 0)
        return 0;
    box = *info;
    id = W(box,0) >> 20;
    type = W(box,0) & 255;
    enter = !TEST(FLAGS);
    if (TEST(gbfHotboxOn)) {
        if (type == 3) {
            if (!D_8011F68C[0])
                SysPostMessage(12, 4, 666, H(obj,2), 0, 0, 0, 0);
        } else if ((type == 4 || type == 5) || (type == 6 || type == 7) ||
                   type == 9 || (type == 10 || type == 11)) {
            uint8_t *state = PTR(PTR(obj,12),344);
            uint8_t *data = PTR(PTR(obj,32),220);
            if (!enter) {
                EVENT(4);
                switch (type) {
                case 6:
                case 11:
                    if (!--state[408])
                        ACTION(122);
                    if (type == 11) {
                        H(data,608) = 0;
                        H(data,610) = 0;
                        H(data,612) = 0;
                    }
                    break;
                case 7:
                    if (!--state[409])
                        ACTION(113);
                    break;
                case 4:
                    if (!--state[410])
                        ACTION(55);
                    break;
                case 5:
                    if (!--state[411])
                        ACTION(56);
                    break;
                case 9:
                    if (!--state[412])
                        W(PTR(obj,12),340) &= ~0x08000000;
                    break;
                case 10:
                    W(PTR(obj,12),340) &= ~0x10000000;
                    break;
                }
            } else {
                EVENT(3);
                switch (type) {
                case 6:
                case 11:
                    if (!state[408])
                        ACTION(108);
                    state[408]++;
                    if (type == 11) {
                        int32_t xyz[4];
                        xyz[0] = H(box,32);
                        xyz[1] = H(box,34);
                        xyz[2] = H(box,36);
                        H(data,608) = xyz[0];
                        H(data,610) = xyz[1];
                        H(data,612) = xyz[2];
                    }
                    break;
                case 7:
                    if (!state[409])
                        ACTION(112);
                    state[409]++;
                    break;
                case 4:
                    if (!state[410])
                        ACTION(53);
                    state[410]++;
                    break;
                case 5:
                    if (!state[411])
                        ACTION(54);
                    state[411]++;
                    break;
                case 9:
                    if (!state[412])
                        W(PTR(obj,12),340) |= 0x08000000;
                    state[412]++;
                    break;
                case 10:
                    W(PTR(obj,12),340) |= 0x10000000;
                    CollisionGobjSetLowCeilingBox(obj, box);
                    break;
                }
            }
        } else if (type == 2) {
            if (!enter) {
                EVENT(4);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 0, W(box,68), 0, 1);
            } else {
                EVENT(3);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 1, W(box,68), 0, 1);
            }
        } else if (type == 1) {
            if (!enter) {
                EVENT(4);
                if (W(box,68) >= 0)
                    SysPostMessage(17, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            } else {
                EVENT(3);
                if (W(box,68) < 0)
                    NPCEnableGenerator(W(box,68) & 0x7fffffff);
                else
                    SysPostMessage(16, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            }
        } else if (type == 8) {
            if (!enter)
                EVENT(4);
            else
                EVENT(3);
        }
    }
    if (enter) {
        if (TEST(gbfHotboxOn)) {
            BIT_SETUP(FLAGS);
            words[word] |= mask;
        }
    } else {
        BIT_SETUP(FLAGS);
        words[word] &= ~mask;
    }
    return 1;
#undef PTR
#undef W
#undef H
#undef FLAGS
#undef BIT_SETUP
#undef TEST
#undef EVENT
#undef ACTION
}
