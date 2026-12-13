#include "sf/recovered.h"

/* Keep the tagged-bit helper on the declaration line for single-function extraction. */
static inline int32_t joyBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1u << (index & 0x1f); return (bits[word] & mask) != 0; } void JoystickProcess(uint8_t *obj)
{
    typedef struct {
        int press, release;
        uint8_t once, pad[3];
        uint32_t delay, ticks;
        int16_t timer, id;
    } Button;
    typedef struct {
        int8_t x, y, z, pad;
        int16_t buttons;
    } Demo;
    typedef struct {
        uint8_t port, pad[7];
        int mode, last;
        Button *buttons;
        uint8_t lock, noPause;
        uint16_t previous;
    } Joy;
    extern uint16_t skipTicks;
    extern int gDemoJoyIndex;
    extern uint8_t demoFlag[], gPlayerRadioFlag[];
    extern Demo *demoData;
    extern uint8_t *gPlayerInfo[], *gOtherPlayerInfo[];
    extern int32_t EGSDeviceControllerRead(void *, uint32_t);
    extern void srand(unsigned);
    extern void PlayerConfirmOrders(void);
    extern void CASRequestAction(int, int);
    extern void iJoystickFadeCB(void);
    extern void iJoystickRelTimerCB(short *);
    extern void iJoystickHandleDirectionalInput(uint8_t *, const uint8_t *);
    extern int iJoystickDoWeaponSel(uint8_t *);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define U(o, n) (*(uint16_t *)((o) + (n)))
#define DOWN(n) joyBit(&buttons, n)
#define LAST(n) joyBit(&joy->previous, n)
    uint8_t *input;
    uint16_t buttons;
    Joy *joy = 0;
    int port = 0, old, i;
    uint8_t *camera;
    if (obj) {
        joy = (Joy *)P(P(obj, 32), 220);
        if (joy)
            port = joy->port;
    }
    EGSDeviceControllerRead(&input, port);
    buttons = U(input, 4);
    if (*gSystemState == 3) {
        if (skipTicks++ > 40 && (DOWN(6) || buttons == 2048)) {
            skipTicks = 0;
            SysStopMovie();
        }
        return;
    }
    if (!obj || !joy || *gSystemTick < 4)
        return;
    camera = P(P(obj, 32), 224);
    old = joy->mode;
    if (*demoFlag) {
        Demo *d;
        int index;
        int y;
        if (!demoData)
            return;
        if (gDemoJoyIndex == -1) {
            gDemoJoyIndex = 0;
            srand(1);
        }
        index = gDemoJoyIndex;
        d = (Demo *)(index * sizeof(Demo) + (uintptr_t)demoData);
        if (d->buttons == -1 || U(input, 4) || H(P(obj, 24), 6) < 6) {
            int display;
            uint8_t *p = P(obj, 32);
            *demoFlag = 0;
            demoData = 0;
            display = W(p, 216);
            gDemoJoyIndex = -1;
            InterfaceForceOff(display, 0);
            TextInitialize(0);
            SysStall(0, 7, (SfAddress)iJoystickFadeCB);
            return;
        }
        H(input, 4) = d->buttons;
        W(input, 12) = d->x;
        y = d->y;
        gDemoJoyIndex = index + 1;
        W(input, 16) = y;
        W(input, 20) = d->z;
        input[2] = 0;
    }
    if (*gPlayerRadioFlag) {
        if (skipTicks++ > 40 && buttons != joy->previous) {
            if (buttons > joy->previous && DOWN(6)) {
                skipTicks = 0;
                PlayerConfirmOrders();
            } else if (buttons != joy->previous && buttons < joy->previous)
                joy->previous = buttons;
        }
        return;
    }
    if (joy->mode == 5 && W(camera, 308) == 17) {
        if (skipTicks++ > 40 && buttons && buttons != joy->previous) {
            if (buttons > joy->previous && DOWN(6)) {
                int id = H((uint8_t *)GameCameraGetPrimaryGobj(camera), 2);
                SysPostMessage(43, 4, id, id, 0, 0, 0, 0);
                skipTicks = 0;
            } else if (buttons < joy->previous)
                joy->previous = buttons;
        } else
            joy->previous = buttons;
    } else
        skipTicks = 0;
    iJoystickHandleDirectionalInput(obj, input);
    if (joy->mode == 5 || joy->lock)
        return;
    if (W(P(P(obj, 32), 216), 100) == 13 && DOWN(4))
        return;
    /* A counter of 666 marks a press that has already fired. */
    for (i = 0; i < 16; i++) {
        Button *b = &joy->buttons[i];
        if (DOWN(i)) {
            if (b->once && LAST(i) && b->delay < b->ticks)
                continue;
            if (!b->delay || (b->ticks >= b->delay && b->ticks != 666)) {
                b->ticks = 666;
                b->timer = -(b->timer < 0 ? -b->timer : b->timer);
                CASRequestAction(H(obj, 2), b->press);
            } else if (b->ticks != 666)
                ++b->ticks;
        } else if (LAST(i)) {
            if (!b->delay || b->ticks >= b->delay) {
                if (b->timer) {
                    b->timer = b->timer < 0 ? -b->timer : b->timer;
                    joy->buttons[i].id = H(obj, 2);
                    EGSDisplayQueueInterrupt((SfAddress)iJoystickRelTimerCB, b->timer,
                                             (SfAddress)&joy->buttons[i]);
                } else
                    CASRequestAction(H(obj, 2), b->release);
            }
            b->ticks = 0;
        }
    }
    if (old == 6)
        iJoystickDoWeaponSel(obj);
    if (joy->mode != 5 &&
        (!gMultiPlayerFlag || (H(P(*gPlayerInfo, 24), 8) > 0 && P(*gPlayerInfo, 16)[12] != 6 &&
                               P(*gOtherPlayerInfo, 16)[12] != 6 && H(P(*gOtherPlayerInfo, 24), 8) > 0)) &&
        ((DOWN(11) && !LAST(11) && !W(P(obj, 32), 516)) || (input[0] == 255 && *gSystemState != 3)) &&
        !*demoFlag && !joy->noPause && gExeTick > 10) {
        joy->previous = buttons | 2048;
        SysStatePush(7);
    } else
        joy->previous = buttons;
    joy->last = joy->mode;
#undef P
#undef W
#undef H
#undef U
#undef DOWN
#undef LAST
}
