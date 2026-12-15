#include "sf/recovered.h"

SfAddress FindFreeCallback(void)
{
    int32_t index;

    if (!sf2_callbacks_initialized) {
        sf2_callbacks_initialized = 1;
        for (index = 4; index >= 0; --index)
            gCallbackArray[index][1] = 0xCACACACAu;
    }
    for (index = 0; index < 5; ++index) {
        if (gCallbackArray[index][1] == 0xCACACACAu) {
            gCallbackArray[index][1] = 0;
            return (SfAddress)(uintptr_t)gCallbackArray[index];
        }
    }
    return 0;
}

void EGSDeviceRender(void)
{
    extern int gFrameCounter;
    extern int gFrameTickCount;
    extern int gGlobalFrameCounter;
    extern struct { int enabled; unsigned int ticks; } gSystemClock;
    extern unsigned int gSystemCounter;
    extern int gLastFrameCount;
    extern unsigned int gFrameTicks[];
    extern void EGSDisplayDraw(void);
    unsigned int elapsed;
    gFrameCounter++;
    gFrameTickCount++;
    gGlobalFrameCounter++;
    if (gFrameTickCount == 100)
        gFrameTickCount = 0;
    gFrameTicks[gFrameTickCount] = gSystemClock.ticks;
    elapsed = gSystemClock.ticks - gSystemCounter;
    if (GetVideoMode() ? elapsed >= 50 : elapsed >= 60) {
        gSystemCounter = gSystemClock.ticks;
        gLastFrameCount = gFrameCounter;
        gFrameCounter = 0;
    }
    EGSDisplayDraw();
}

void EGSDeviceSetVideoType(short mode)
{
    extern SfRectangleView sf_video_clear_rect_8011ede8;
    extern void ResetGraph(int);
    extern void SetVideoMode(int);
    SfRectangleView rect = sf_video_clear_rect_8011ede8;
    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetVideoMode(mode);
}

int EGSDeviceGraphicsInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern void GsInit3D(void);
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
        GsInit3D();
        gScreenWidth = width;
        gScreenHeight = height;
        mColorMode = mode;
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}

int EGSDeviceGraphicsReInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph2(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern struct { unsigned short x, y; } gScreenOffset;
    extern struct { short x, y; char pad[8]; } POSITION;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width <= 0)
        width = gScreenWidth;
    if (height <= 0)
        height = gScreenHeight;
    if (mode >= 2)
        mode = mColorMode;
    GsInitGraph2(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, height & 0xffff);
    gScreenWidth = width;
    gScreenHeight = height;
    mColorMode = mode;
    POSITION.x = gScreenOffset.x + (width >> 1);
    POSITION.y = gScreenOffset.y + (height >> 1);
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}

int EGSDeviceGraphicsClearScreen(unsigned char *color)
{
    extern unsigned int mColorMode;
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern void VSync(int);
    extern void ResetGraph(int);
    struct { short x, y, w, h; } rect;
    rect.x = 0;
    rect.y = 0;
    if (mColorMode == 0)
        rect.w = gScreenWidth;
    else if (mColorMode == 1)
        rect.w = gScreenWidth * 3 / 2;
    else
        return 1;
    rect.h = gScreenHeight * 2;
    VSync(0);
    ResetGraph(1);
    if (!color)
        ClearImage((const SfRectangleView *)&rect, 0, 0, 0);
    else
        ClearImage((const SfRectangleView *)&rect, color[0], color[1], color[2]);
    return 0;
}

int32_t EGSDeviceGraphicsSetColorMode(uint32_t mode)
{
    return EGSDeviceGraphicsReInit((int16_t)sf2_graphics_dimensions.width,
                                  (int16_t)sf2_graphics_dimensions.height, mode);
}

uint32_t EGSDeviceGraphicsGetColorMode(uint32_t *output)
{
    *output = sf2_graphics_color_mode;
    return 0;
}

int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height)
{
    return EGSDeviceGraphicsReInit(width, height, sf2_graphics_color_mode);
}

uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height)
{
    *width = sf2_graphics_dimensions.width;
    *height = sf2_graphics_dimensions.height;
    return 0;
}

void iControllerResetVibrationInstructions(void)
{
    extern char mVibInstr[];
    int i;
    for (i = 0; i < 96; i += 16) {
        *(int *)(mVibInstr + i + 4) = 0;
        *(int *)(mVibInstr + i) = 0;
        *(int *)(mVibInstr + i + 8) = 0;
        *(int *)(mVibInstr + i + 12) = 0;
    }
}

int EGSDeviceControllerInit(void)
{
    extern void MemCardInit(int);
    extern unsigned char gControllerBufSlot[];
    extern void PadInitDirect(unsigned char *, unsigned char *);
    extern void PadStartCom(void);
    extern void iControllerResetVibrationInstructions(void);
    extern unsigned char gControllerSendFlag;
    MemCardInit(0);
    PadInitDirect(gControllerBufSlot, gControllerBufSlot + 34);
    PadStartCom();
    iControllerResetVibrationInstructions();
    gControllerSendFlag = 1;
    return 0;
}

/* Claude MAIN matcher round 5: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ReadController: decodes one controller receive packet into the pad state: status, type, active-high buttons and stick bytes; arms the DualShock actuators (per-port-group flag and send buffer, index = port >= 4) when the pad reports state 6; derives the digital direction vector from the d-pad bits (cancelling opposing presses); for analog pad types fills both stick vectors (offset by 127, clamped to 127, Y negated) and promotes a stick deflection beyond 96 to a d-pad bit when no d-pad direction is held. Ported from the SF1 decomp (sub_800D7AEC, counterpart_matches.c) with SF2's per-port actuator tables and clamp form */
void ReadController(void *device, uint8_t *packet, int32_t port)
{
    typedef struct SfPadAxis {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPadAxis;
    typedef struct SfPadState {
        uint8_t status;
        uint8_t type;
        uint8_t analog;
        uint8_t pad_3;
        uint16_t buttons;
        uint8_t right_x;
        uint8_t right_y;
        uint8_t left_x;
        uint8_t left_y;
        uint8_t pad_a[2];
        SfPadAxis axis[3];
    } SfPadState;
    extern int32_t PadGetState(int32_t port);
    extern int32_t PadInfoMode(int32_t port, int32_t term, int32_t offs);
    extern int32_t PadSetActAlign(int32_t port, uint8_t *table);
    extern void PadSetAct(int32_t port, uint8_t *table, int32_t len);
    extern uint8_t D_8011EDB8[6];
    extern uint8_t gControllerSendBuf[2][2];
    extern uint8_t D_8011F50C[];
    int32_t state;
    int32_t idx;
    int32_t v;
    int32_t i;
    int32_t x;
    int32_t z;
    int32_t az;
    int32_t lx, ly, rx, ry, cx, cy, dx, dy;
#ifdef SF_PS1_MATCHING
    auto inline int32_t sf_pad_button_test(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        return (((uint32_t *)bits)[word] & mask) != 0;
    }
    auto inline void sf_pad_button_set(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] |= mask;
    }
    auto inline void sf_pad_button_clear(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] &= ~mask;
    }
#else
#define sf_pad_button_test(bits, bit) (((pad->buttons) >> (bit)) & 1)
#define sf_pad_button_set(bits, bit) ((void)(bits), pad->buttons |= (uint16_t)(1 << (bit)))
#define sf_pad_button_clear(bits, bit) ((void)(bits), pad->buttons &= (uint16_t)~(1 << (bit)))
#endif

#define pad ((SfPadState *)device)
#define SF_PAD_BITS ((uint8_t *)&pad->buttons)
    if (packet[0] == 0xFF) {
        pad->status = 0xFF;
        pad->type = 0;
        pad->buttons = 0;
        return;
    }
    pad->status = packet[0];
    pad->type = packet[1] >> 4;
    pad->analog = 0;
    pad->buttons = ~((packet[2] << 8) | packet[3]);
    pad->right_x = packet[4];
    pad->right_y = packet[5];
    pad->left_x = packet[6];
    pad->left_y = packet[7];
    state = PadGetState(port);
    idx = port >= 4;
    if (PadInfoMode(port, 2, 0) != 0 && D_8011F50C[idx] != 0 && state == 6) {
        if (PadSetActAlign(port, D_8011EDB8) != 0) {
            PadSetAct(port, gControllerSendBuf[idx], 2);
        }
    }
    pad->axis[0].x = 0;
    pad->axis[0].y = 0;
    pad->axis[0].z = 0;
    if (sf_pad_button_test(SF_PAD_BITS, 12)) {
        pad->axis[0].z = 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 14)) {
        pad->axis[0].z -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13)) {
        pad->axis[0].x += 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 15)) {
        pad->axis[0].x -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) && sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13) && sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) || sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    } else if (sf_pad_button_test(SF_PAD_BITS, 13) || sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (pad->type == 2 || pad->type == 5 || pad->type == 7) {
        pad->analog = 1;
        lx = pad->left_x - 127;
        if (lx < 127) {
            cx = lx;
        } else {
            cx = 127;
        }
        pad->axis[1].x = cx;
        pad->axis[1].y = 0;
        ly = pad->left_y - 127;
        if (ly < 127) {
            cy = ly;
        } else {
            cy = 127;
        }
        pad->axis[1].z = -cy;
        rx = pad->right_x - 127;
        if (rx < 127) {
            dx = rx;
        } else {
            dx = 127;
        }
        pad->axis[2].x = dx;
        pad->axis[2].y = 0;
        ry = pad->right_y - 127;
        if (ry < 127) {
            dy = ry;
        } else {
            dy = 127;
        }
        pad->axis[2].z = -dy;
        if (pad->axis[0].x == 0 && pad->axis[0].y == 0 && pad->axis[0].z == 0) {
            for (i = 1; i < 2; i++) {
                z = pad->axis[i].z;
                az = z >= 0 ? z : -z;
                if (az > 96 || (pad->axis[i].x >= 0 ? pad->axis[i].x : -pad->axis[i].x) > 96) {
                    x = pad->axis[i].x;
                    if ((x >= 0 ? x : -x) < az) {
                        if (z > 96) {
                            sf_pad_button_set(SF_PAD_BITS, 12);
                        } else if (z < -96) {
                            sf_pad_button_set(SF_PAD_BITS, 14);
                        }
                    } else if (x > 96) {
                        sf_pad_button_set(SF_PAD_BITS, 13);
                    } else if (x < -96) {
                        sf_pad_button_set(SF_PAD_BITS, 15);
                    }
                    break;
                }
            }
        }
    }
#undef SF_PAD_BITS
#undef pad
#ifndef SF_PS1_MATCHING
#undef sf_pad_button_test
#undef sf_pad_button_set
#undef sf_pad_button_clear
#endif
}

/* EGSDeviceControllerPoll: reads both controller ports: a multitap packet (byte 1 == 0x80) decodes four pads through ReadController with port ids (port ? 16 : 0) | k, otherwise pad 0 is decoded from the direct packet and pads 1-3 are marked absent; returns 0 */
int32_t EGSDeviceControllerPoll(void)
{
    typedef struct SfPadDevice {
        uint8_t unknown_00;
        uint8_t present;
        uint8_t unknown_02[58];
    } SfPadDevice;
    extern SfPadDevice padDevice[8] __asm__("gControllerInfo");
    extern uint8_t padBuffer[2][34] __asm__("gControllerBufSlot");
    int32_t port;

    for (port = 0; port < 2; port++) {
        int32_t id = (port != 0) * 16;
        if (padBuffer[port][1] == 0x80) {
            ReadController(&padDevice[port * 4 + 0], &padBuffer[port][2], id);
            ReadController(&padDevice[port * 4 + 1], &padBuffer[port][10], id | 1);
            ReadController(&padDevice[port * 4 + 2], &padBuffer[port][18], id | 2);
            ReadController(&padDevice[port * 4 + 3], &padBuffer[port][26], id | 3);
        } else {
            ReadController(&padDevice[port * 4 + 0], &padBuffer[port][0], id);
            padDevice[port * 4 + 1].present = 0;
            padDevice[port * 4 + 2].present = 0;
            padDevice[port * 4 + 3].present = 0;
        }
    }
    return 0;
}

/* EGSDeviceControllerRead: SYPHON.MAP name (port of SF3's match). Returns the 60-byte gControllerInfo record of 'port'
 * (1 when port >= 8). */
int32_t EGSDeviceControllerRead(void *out_arg, uint32_t port)
{
    typedef struct { uint8_t data[60]; } ControllerState;
    extern ControllerState gControllerInfo[];
    ControllerState **out = out_arg;
    if (port >= 8) {
        return 1;
    }
    *out = &gControllerInfo[port];
    return 0;
}

void EGSDeviceControllerUpdateVibration(void)
{
    struct vib { int type; int port; int value; int count; };
    extern struct vib mVibInstr[];
    extern uint8_t gControllerSendBuf[2][2];
    int vib[2][2];
    int i;
    int j;

    EGSMiscMemset((uint32_t *)vib, 0, 16);
    for (i = 0; i < 6; i++) {
        if (mVibInstr[i].count > 0) {
            int port = mVibInstr[i].port;
            int type = mVibInstr[i].type;
            int value = mVibInstr[i].value;
            if (type == 0) {
                port[vib][0] |= value;
            } else {
                int lim = 255;
                port[vib][type] += value;
                if (port[vib][type] < 255) {
                    lim = port[vib][type];
                }
                port[vib][type] = lim;
            }
            mVibInstr[i].count--;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            gControllerSendBuf[i][j] = vib[i][j];
        }
    }
}

/* EGSDeviceControllerVibrate (SYPHON.MAP name): queues a vibration instruction for the controller group of 'port'
 * (commands 0/1, when the group's actuator is enabled), clears the group's motors (2), or enables/disables the
 * group's actuator (3/4); returns 7 when the group's actuator is enabled, else 6. The parameters keep the
 * shared header's 32-bit prototype and are narrowed to the retail widths on entry. Found by the Claude MAIN
 * matcher (claude/sf2-match-main, candidate 2428_a.c); the header prototype's return type was corrected from
 * void to int32_t, which leaves every matched caller byte-identical. */
int32_t EGSDeviceControllerVibrate(uint32_t command_, uint32_t port_, uint32_t value_, uint32_t ticks_)
{
    int32_t command = command_;
    uint16_t port = port_;
    uint8_t value = value_;
    uint8_t ticks = ticks_;
    typedef struct SfVibrateSlot { int32_t command; int32_t port; int32_t value; int32_t ticks; } SfVibrateSlot;
    extern uint8_t D_8011F50C[];
    extern uint8_t D_8011F508[][2];
    extern SfVibrateSlot D_8012321C[6];
    extern void iControllerResetVibrationInstructions(void);
    int32_t pad = port >= 4;
    int32_t i;

    switch (command) {
    case 0:
    case 1:
        if (D_8011F50C[pad]) {
            for (i = 0; i < 6; i++) {
                if (!D_8012321C[i].ticks)
                    break;
            }
            if (i < 6) {
                D_8012321C[i].port = pad;
                D_8012321C[i].command = command;
                D_8012321C[i].value = command ? value : value != 0;
                D_8012321C[i].ticks = ticks;
            }
        }
        break;
    case 2:
        D_8011F508[pad][0] = 0;
        D_8011F508[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    case 3:
        D_8011F50C[pad] = 1;
        break;
    case 4:
        D_8011F50C[pad] = 0;
        D_8011F508[pad][0] = 0;
        D_8011F508[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    }
    return D_8011F50C[pad] ? 7 : 6;
}

/* Claude MAIN matcher round 1: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ServiceCallbacks: root-counter interrupt service: advances the device tick; when a protected call (EGSDeviceProtectedCall) overruns its tick budget it runs the timeout callback once and redirects the interrupted thread (TCB at 0x110: +136 EPC, +132 saved word) to EGSDeviceProtectReturn; counts clock ticks while enabled; then runs the periodic counter callbacks whose countdown reaches 1. Ported from the SF3 decomp (service_callbacks.c) with SF2 gp globals; the empty memory barrier keeps retail's order (both callback fields read before the countdown reload) and emits no instructions */
void ServiceCallbacks(void)
{
    extern uint32_t D_8011EDF4;
    extern uint32_t D_8011EE04;
    extern uint32_t D_8011EE0C;
    extern SfAddress D_8011EE10;
    extern uint8_t D_8011EE16;
    extern uint8_t D_8011EDC4;
    extern uint32_t sf2_clock_counter_word;
    extern void EGSDeviceProtectReturn(void);
    typedef struct SfCounterCallback {
        void (*fn)(struct SfCounterCallback *self);
        uint32_t period;
        uint32_t countdown;
        struct SfCounterCallback *next;
    } SfCounterCallback;
    uint8_t *tcb = *(uint8_t **)0x110;
    SfCounterCallback *cb;
    SfCounterCallback *next;
    uint32_t ra;
    void (*fn)(SfCounterCallback *);

    D_8011EDF4++;
    if (D_8011EE04 != 0 && D_8011EE16 == 0 && D_8011EE04 + 1 < D_8011EDF4) {
        if (D_8011EE10 != 0)
            ((void (*)(void))D_8011EE10)();
        ra = D_8011EE0C;
        D_8011EE16 = 1;
        *(SfAddress *)(tcb + 136) = (SfAddress)EGSDeviceProtectReturn;
        *(uint32_t *)(tcb + 132) = ra;
    }
    if (D_8011EDC4 == 1)
        sf2_clock_counter_word++;
    cb = (SfCounterCallback *)gCounterCallbackList;
    if (cb != 0 && gIsCounterCallbackCodeInProgress != 1) {
        gIsCounterCallbackCodeInProgress = 1;
        do {
            next = cb->next;
            if (cb->countdown == 1) {
                uint32_t period = cb->period;
                fn = cb->fn;
#ifdef SF_PS1_MATCHING
                __asm__("" ::: "memory");
#endif
                cb->countdown = period;
                fn(cb);
            } else {
                cb->countdown--;
            }
            cb = next;
        } while (cb != 0);
        gIsCounterCallbackCodeInProgress = 0;
    }
}

uint32_t EGSDeviceCounterInitSystemClock(void)
{
    sf2_clock_counter_word = 0;
    gCounterCallbackList = 0;
    gIsCounterCallbackCodeInProgress = 0;
    VSyncCallback((SfAddress)(uintptr_t)sf2_clock_callback_entry);
    return 0;
}

uint32_t EGSDeviceCounterSetPeriodicCallback(SfAddress callback, uint32_t value,
                                           SfAddress *output)
{
    uint8_t previous_flag = gIsCounterCallbackCodeInProgress;
    uint32_t *node;
    SfAddress previous_head;

    if (!callback || !value)
        return 1;
    gIsCounterCallbackCodeInProgress = 1;
    node = (uint32_t *)(uintptr_t)FindFreeCallback();
    if (!node || (SfAddress)(uintptr_t)node == 0xFFFFFFFFu) {
        gIsCounterCallbackCodeInProgress = previous_flag;
        return 3;
    }
    previous_head = gCounterCallbackList;
    node[0] = callback;
    node[1] = value;
    node[2] = value;
    gCounterCallbackList = (SfAddress)(uintptr_t)node;
    node[3] = previous_head;
    *output = (SfAddress)(uintptr_t)node;
    gIsCounterCallbackCodeInProgress = previous_flag;
    return 0;
}

int EGSDeviceCounterUnsetPeriodicCallback(int *callback)
{
    int *node;
    int *previous;
    uint8_t saved;
    if (callback == 0)
        return 1;
    node = (int *)gCounterCallbackList;
    saved = gIsCounterCallbackCodeInProgress;
    gIsCounterCallbackCodeInProgress = 1;
    previous = 0;
    while (node && node != callback) {
        previous = node;
        node = (int *)node[3];
    }
    if (node == 0) {
        gIsCounterCallbackCodeInProgress = saved;
        return 1;
    }
    if (previous == 0)
        gCounterCallbackList = node[3];
    else
        previous[3] = node[3];
    node[1] = 0xcacacaca;
    gIsCounterCallbackCodeInProgress = saved;
    return 0;
}

uint32_t EGSDeviceGraphicsGetDrawingEnvironment(SfAddress *output)
{
    *output = (SfAddress)(uintptr_t)GsDRAWENV;
    return 0;
}

uint32_t EGSDeviceCdInit(void)
{
    CdInit();
    CdControl(14, (const SfCdLocation *)(uintptr_t)0x80, 0);
    return 0;
}
