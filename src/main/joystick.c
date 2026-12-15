#include "sf/recovered.h"

void iJoystickRelTimerCB(short *timer)
{
    extern void CASRequestAction(int, int);
    SfAddress gobj = gGobjArray[timer[11]];
    if (timer[10] > 0)
        CASRequestAction(*(short *)(gobj + 2), *(int *)(timer + 2));
}

void iJoystickClearInfo(int joystick, int player)
{
    struct button { int a; int b; char c; char pad[3]; int d; int e; short f; short g; };
    extern struct button mJoyBtnInfo[][8][16];
    unsigned int i;
    struct button *buttons = mJoyBtnInfo[player][joystick];
    for (i = 9; i < 16; i++) {
        buttons[i].a = 0;
        buttons[i].b = 0;
        buttons[i].c = 0;
        buttons[i].d = 0;
        buttons[i].f = 0;
        buttons[i].g = -1;
    }
}

void iJoystickSetDefaultMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickDefaultMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][0][i] = mJoystickDefaultMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(0, player);
}

void iJoystickSetFixedMode(int player)
{
    struct btn { int32_t f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][1][i] = mJoyBtnInfo[player][0][i];
}

void iJoystickSetHangMode(int player)
{
    struct btn { int32_t f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][3][i] = mJoyBtnInfo[player][0][i];
}

void iJoystickSetSniperMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickSniperMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][2][i] = mJoystickSniperMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(2, player);
}

void iJoystickSetWeaponSelMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickWeaponSelectMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][6][i] = mJoystickWeaponSelectMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(6, player);
}

void iJoystickSetDeactivateDirInputMode(int player)
{
    struct btn { int32_t f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][7][i] = mJoyBtnInfo[player][0][i];
}

/* SysJoystickInit: SYPHON.MAP name (port of SF3 main-a; SF2 player records are 1372 bytes, mapping table at +220).
 * Resets gDemoJoyIndex, fills each player's control-mapping table (entry gJoyMap[i][j] + 7 = j for the 9 actions)
 * and re-installs the six joystick modes. */
void SysJoystickInit(void)
{
    extern int32_t gDemoJoyIndex;
    extern int32_t gJoyMap[2][9];
    extern uint8_t gPlayerInfo[2744];
    extern void iJoystickSetDefaultMode(int32_t player);
    extern void iJoystickSetFixedMode(int32_t player);
    extern void iJoystickSetHangMode(int32_t player);
    extern void iJoystickSetSniperMode(int32_t player);
    extern void iJoystickSetWeaponSelMode(int32_t player);
    extern void iJoystickSetDeactivateDirInputMode(int32_t player);
    int32_t i;
    int32_t off;
    int32_t *map;

    gDemoJoyIndex = -1;
    for (i = 0, map = gJoyMap[0], off = 0; i < 2; i++, off += 1372) {
        int32_t *table = *(int32_t **)(gPlayerInfo + off + 220);
        if (table != 0) {
            int32_t j;
            for (j = 0; j < 9; j++)
                table[map[j] + 7] = j;
        }
        iJoystickSetDefaultMode(i);
        iJoystickSetFixedMode(i);
        iJoystickSetHangMode(i);
        iJoystickSetSniperMode(i);
        iJoystickSetWeaponSelMode(i);
        iJoystickSetDeactivateDirInputMode(i);
        map += 9;
    }
}

/* JoystickInfoReset: SYPHON.MAP name. Restores player 'player''s joystick info to defaults: button table from gJoyMap,
 * mJoyBtnInfo slot, default mode, direction-input / virtual-stick / camtroller tables and cleared state. */
void JoystickInfoReset(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[216]; uint8_t *joy; uint8_t pad2[1148]; } PlayerRec;
    typedef struct { int map[9]; } JoyMap;
    typedef struct {
        uint32_t b0 : 1; uint32_t b1 : 1; uint32_t b2 : 1; uint32_t b3 : 1;
        uint32_t b4 : 1; uint32_t b5 : 1; uint32_t b6 : 1; uint32_t rest : 25;
    } JoyFlags;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern JoyMap gJoyMap[];
    extern uint8_t mJoyBtnInfo[];
    extern uint8_t mJoystickDirInput[];
    extern uint8_t mJoystickDirInputToVirtualStickMaps[];
    extern uint8_t mJoystickMap_DirInputMapType_To_RotationMode[];
    extern uint8_t mJoystickCamtrollerModeMaps[];
    extern void JoystickSetMode(uint8_t *info, int mode);
    extern void iJoystickSetCamtrollerMode(uint8_t *info, int mode, int flag);
    uint8_t *info = gPlayerInfo_r[player].joy;
    int i;

    for (i = 0; i < 9; i++) {
        ((int *)(info + 28))[((JoyMap *)((int)gJoyMap + player * 36))->map[i]] = i;
    }
    *(uint8_t **)(info + 16) = mJoyBtnInfo + player * 3072;
    *(int *)(info + 8) = 0;
    *(int *)(info + 12) = 0;
    ((JoyFlags *)(info + 24))->b4 = 0;
    ((JoyFlags *)(info + 24))->b5 = 0;
    ((JoyFlags *)(info + 24))->b6 = 0;
    info[25] = 0;
    info[26] = 0;
    JoystickSetMode(info, 0);
    *(int16_t *)(info + 92) = 4055;
    *(int16_t *)(info + 94) = 1644;
    *(uint8_t **)(info + 96) = mJoystickDirInput;
    ((JoyFlags *)(info + 24))->b1 = 0;
    ((JoyFlags *)(info + 24))->b2 = 0;
    ((JoyFlags *)(info + 24))->b3 = 0;
    for (i = 0; i < 6; i++) {
        *(int *)(info + i * 60 + 144) = 0;
        *(int *)(info + i * 60 + 148) = 0;
        *(int *)(info + i * 60 + 152) = 0;
    }
    *(uint8_t **)(info + 460) = mJoystickDirInputToVirtualStickMaps;
    *(uint8_t **)(info + 464) = mJoystickMap_DirInputMapType_To_RotationMode;
    *(uint8_t **)(info + 468) = mJoystickCamtrollerModeMaps;
    *(int *)(info + 472) = 0;
    *(int *)(info + 476) = 0;
    iJoystickSetCamtrollerMode(info, *(int *)(info + 472), 1);
    *(int *)(info + 480) = -1;
    *(int *)(info + 484) = -1;
    *(int *)(info + 488) = 0;
    *(int *)(info + 492) = 0;
    *(int *)(info + 496) = 0;
    *(int *)(info + 500) = 0;
    *(int *)(info + 504) = 0;
    *(int *)(info + 508) = 0;
    info[512] = 0;
    info[20] = 0;
    info[21] = 0;
    *(int *)(info + 516) = 0;
    *(int *)(info + 520) = 0;
    *(int *)(info + 524) = 0;
    info[528] = 1;
    info[529] = 1;
    *(int *)(info + 532) = 0;
    *(int *)(info + 536) = 0;
    *(int *)(info + 540) = 0;
    *(int *)(info + 544) = 0;
    *(int *)(info + 548) = 0;
    *(int *)(info + 552) = 0;
    *(int *)(info + 556) = 0;
    *(int *)(info + 564) = 0;
    *(int *)(info + 568) = 0;
    *(int *)(info + 572) = 0;
    *(int *)(info + 580) = -1;
    *(int *)(info + 584) = 0;
    *(int *)(info + 588) = 0;
    *(uint8_t **)(info + 592) = info + 444;
    *(uint8_t **)(info + 596) = info + 100;
    *(int16_t *)(info + 600) = 0;
    *(int16_t *)(info + 602) = 0;
    *(int16_t *)(info + 604) = 0;
    *(int16_t *)(info + 608) = 0;
    *(int16_t *)(info + 610) = 0;
    *(int16_t *)(info + 612) = 0;
    *(int16_t *)(info + 700) = 0;
    *(int16_t *)(info + 702) = 0;
    *(int16_t *)(info + 704) = 0;
    *(int16_t *)(info + 708) = 0;
    *(int16_t *)(info + 710) = 0;
    *(int16_t *)(info + 712) = 0;
    *(int16_t *)(info + 716) = 0;
    *(int16_t *)(info + 718) = 0;
    *(int16_t *)(info + 720) = 0;
    *(int16_t *)(info + 724) = 0;
    *(int16_t *)(info + 726) = 0;
    *(int16_t *)(info + 728) = 0;
    *(int16_t *)(info + 732) = 0;
    *(int16_t *)(info + 22) = 0;
}

/* JoystickInit: SYPHON.MAP name. Allocates player 'player''s 736-byte joystick info, links it to the player record
 * (+220) and the player gobj, selects the pad port (0 for player 1, 4 for player 2), enables it and resets it. */
uint8_t *JoystickInit(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[216]; uint8_t *joy; uint8_t pad2[1148]; } PlayerRec;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern void JoystickInfoReset(int player);
    uint8_t *gobj = gPlayerInfo_r[player].gobj;
    uint8_t *info;

    info = (uint8_t *)EGSMemMalloc(736);
    gPlayerInfo_r[player].joy = info;
    *(uint8_t **)(info + 4) = gobj;
    if (player == 0) {
        info[0] = 0;
    } else if (player == 1) {
        info[0] = 4;
    }
    *(uint32_t *)(info + 24) |= 1;
    JoystickInfoReset(player);
    return info;
}

void iJoystickGobjReset(char *joystick)
{
    extern void iJoystickResetRotationInfo(char *, int *);
    iJoystickResetRotationInfo(joystick, 0);
    *(int *)(joystick + 0x234) = 0;
    *(int *)(joystick + 0x238) = 0;
    *(int *)(joystick + 0x23c) = 0;
    *(int *)(joystick + 0x20c) = 0;
    *(short *)(joystick + 0x2c4) = 0;
    *(short *)(joystick + 0x2c6) = 0;
    *(short *)(joystick + 0x2c8) = 0;
    *(short *)(joystick + 0x2cc) = 0;
    *(short *)(joystick + 0x2ce) = 0;
    *(short *)(joystick + 0x2d0) = 0;
    *(short *)(joystick + 0x2d4) = 0;
    *(short *)(joystick + 0x2d6) = 0;
    *(short *)(joystick + 0x2d8) = 0;
    *(unsigned int *)(joystick + 0x18) &= ~2;
    *(unsigned int *)(joystick + 0x18) &= ~4;
}

void iJoystickFadeCB(void)
{
    SysStatePop();
    SysHalt(5);
}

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

int JoystickSetMode(char *joy, int mode)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    struct btn { int f[4]; int value; int f5; };
    extern struct btn mJoyBtnInfo[][8][16];
    int player;
    int old = *(int *)(joy + 8);
    int i;
    player = *(char **)(joy + 4) == gPlayerInfo[0].gobj ? 0 : *(char **)(joy + 4) == gPlayerInfo[1].gobj ? 1 : -1;
    *(int *)(joy + 8) = mode;
    *(struct btn **)(joy + 16) = mJoyBtnInfo[player][mode];
    for (i = 0; i < 16; i++)
        (*(struct btn **)(joy + 16))[i].value = mJoyBtnInfo[player][old][i].value;
    return old;
}

void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    *(uint32_t *)(input + 0x1fc) = value;
    input[0x200] = state;
}

int32_t JoystickIsDirInputDeactivated(const uint8_t *object)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    const uint8_t *input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xdc);
    int32_t result = 0;
    if (*(const uint32_t *)(input + 0x1fc) ||
        input[0x200] == 1 ||
        *(const uint32_t *)(input + 8) == 5 ||
        *(const uint32_t *)(input + 8) == 7 ||
        !(uint8_t)iJoystickGobjShouldAllowTurning(object) ||
        input[0x14] == 1)
        result = 1;
    return result;
}

uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    register const uint8_t *input __asm__("$5") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    register uint32_t matched __asm__("$6") = 0;
    if (*(const uint32_t *)(input + 8) != 5 &&
        *(const uint32_t *)(input + 0x1f4) - 2u < 2u) {
        const uint8_t *action =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x10);
        uint8_t state = action[0x0c];
        if (state == 1 || state == 2 || state == 9) {
            const uint8_t *movement =
                (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
            if (!(*(const uint32_t *)(movement + 0x154) & 0x04000000)) {
                matched = 1;
            }
        }
    }
    return matched;
}

int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(uint8_t *object)
{
    uint8_t *state = *(uint8_t **)(object + 0x20);
    register uint8_t *movement __asm__("$4") = *(uint8_t **)(state + 0xdc);
    register int32_t result __asm__("$3") = 0;
    if (movement[0x1a]) {
        register uint32_t mode __asm__("$2") = *(uint32_t *)(movement + 0x1f4);
        result = (mode - 2) < 2;
    }
    return result;
}

int32_t JoystickGobjIsInRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf2_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf2_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xdc);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t JoystickGobjIsInFullRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf2_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf2_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xdc);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t JoystickGobjIsInFastWalkBack(const uint8_t *object)
{
    const uint8_t *state, *owner;
    register const uint8_t *input __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    uint32_t retreat;
    if ((SfAddress)(uintptr_t)object != sf2_joystick_actor_0 &&
        (SfAddress)(uintptr_t)object != sf2_joystick_actor_1)
        goto no_walk;
    state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x10);
    if (state[0x0c] != 1)
        goto no_walk;
    retreat = (uint8_t)JoystickGobjIsInFullRetreat(object);
    __asm__("" : "=r"(retreat) : "0"(retreat));
    if (!retreat)
        goto no_walk;
    owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xdc);
    type = input[0x211];
    expected = 2;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_walk;
    result = 1;
    goto done;
no_walk:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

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

/* JoystickGobjAlterHipMotion: Scales a player's stick value by joystick mode and movement-type bits, then limits hip speed by the vertical velocity. */
void JoystickGobjAlterHipMotion(uint8_t *gobj, uint8_t *stick)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfHipVec;
    extern uint8_t *sfHipPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info;
#define SF_HIP_BIT_TEST(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *joy;
    uint8_t *type;
    int32_t bit;
    int32_t lim;
    register int32_t max __asm__("$9");
    int32_t a;
    SfHipVec v;

    if (gobj != sfHipPlayer1 && gobj != sf_gPlayer2Info)
        return;
    joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xdc);
    if (*(uint32_t *)(joy + 0x1ec) >= 2) {
        if (!(uint8_t)JoystickGobjIsInFastWalkBack(gobj))
            *(int32_t *)(stick + 8) = -*(int32_t *)(stick + 8);
        else if (SF_HIP_BIT_TEST(*(uint8_t **)(gobj + 0x10), 2))
            *(int32_t *)(stick + 8) = -(*(int32_t *)(stick + 8) * 2);
    } else {
        uint8_t *cur = *(uint8_t **)(gobj + 0x10);

        if (SF_HIP_BIT_TEST(cur, 0x24))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 4;
        else if (cur[0xc] == 1 && SF_HIP_BIT_TEST(cur, 2))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 2;
    }
    type = *(uint8_t **)(gobj + 0x10);
    bit = SF_HIP_BIT_TEST(type, 0x24);
    if (!bit && type[0xc] == 1 && SF_HIP_BIT_TEST(type, 3)) {
        max = *(int32_t *)(joy + 0x20c);
        v = *(SfHipVec *)(*(uint8_t **)(gobj + 0xc) + 0xa0);
        lim = (0x155555 - __builtin_abs(v.vy)) / 341;
        lim &= -(lim > bit);
        a = max;
        if (lim < a)
            a = lim;
        *(int32_t *)(stick + 8) = EGSMathFIXMul(*(int32_t *)(stick + 8), a);
    }
}
#undef SF_HIP_BIT_TEST

void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, int32_t *out, uint8_t flag)
{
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

    struct v4 { int32_t v[4]; };
    extern struct v4 sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *st = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    struct v4 dir = sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *bits = *(uint8_t **)(gobj + 16);

    if ((uint32_t)(bits[12] - 1) < 2 && !BIT_ARRAY_TEST(bits, 15) && !BIT_ARRAY_TEST(bits, 23) && !flag) {
        dir.v[0] = *(int16_t *)(st + 724);
        dir.v[1] = *(int16_t *)(st + 726);
        dir.v[2] = *(int16_t *)(st + 728);
    }
    if (dir.v[0] == 0 && dir.v[1] == 0 && dir.v[2] == 0) {
        int16_t *m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir.v[0] = m[2];
        dir.v[1] = m[5];
        dir.v[2] = m[8];
        dir.v[1] = -dir.v[1];
    }
    *(struct v4 *)out = dir;
}

int32_t iJoystickGobjShouldAllowTurning(const uint8_t *object)
{
    const uint8_t *flags = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    register const uint8_t *current __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    if (flags[0x0c] == 5)
        goto no_turn;
    if (SF_BITFIELD_TEST(flags, 29) &&
        !SF_BITFIELD_TEST(flags, 41) &&
        !SF_BITFIELD_TEST(flags, 40))
        goto no_turn;
    current = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    type = current[0x0c];
    expected = 16;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_turn;
    result = 1;
    goto done;
no_turn:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int iJoystickIsThereAnyDirectionalInput(uint8_t *joy)
{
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

    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 220) + 96);
    uint8_t *state = *(uint8_t **)(joy + 16);
    int i;
    if (state[12] == 9)
        return 1;
    if (BIT_ARRAY_TEST(state, 10))
        return 1;
    for (i = 0; i < 4; i++) {
        if (dirs[i].x || dirs[i].y || dirs[i].z)
            return 1;
    }
    return 0;
}

void iJoystickUpdateStrafeDir(uint8_t *joy, uint8_t *buttons)
{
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

    typedef struct {
        uint8_t pad0[24];
        uint32_t b0 : 5;
        uint32_t left : 1;
        uint32_t right : 1;
        uint32_t b7 : 1;
        uint8_t prevDir;
        uint8_t dir;
        uint8_t pad2[13];
        int32_t rightButton;
        int32_t leftButton;
    } StrafeState;
    StrafeState *st = *(StrafeState **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t wasLeft;
    uint8_t wasRight;

    st->prevDir = st->dir;
    wasLeft = st->left;
    wasRight = st->right;
    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 216) + 2848) <= 0) {
        uint8_t *bits = buttons + 4;
        st->left = BIT_ARRAY_TEST(bits, st->leftButton);
        st->right = BIT_ARRAY_TEST(bits, st->rightButton);
    } else {
        st->left = 0;
        st->right = 0;
    }
    if (st->left && st->right) {
        if (st->dir == 3 || st->dir == 4) {
            st->dir = 1;
        } else if (!wasLeft) {
            st->dir = 1;
        } else if (!wasRight) {
            st->dir = 2;
        }
    } else if (st->left) {
        st->dir = 1;
    } else if (st->right) {
        st->dir = 2;
    } else {
        st->dir = 0;
    }
}

/* Bulk sweep round 13: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* sf_func_80050EC4: Builds a steering vector: scales the input by 4096 with Y cleared, then shrinks it by the object's radius relative to its modulus; otherwise returns a sign-based diagonal or axis vector. */
void sf_func_80050EC4(uint8_t *obj, int32_t *in, int32_t flag, int32_t *out) {
    int32_t mod;
    int32_t r;
    int32_t d;
    int32_t k;
    int32_t s;
    /* Register hint: retail keeps the second sign in a1 (in is dead by then); emits no instructions. */
    register int32_t t __asm__("$5");
    int32_t x;
    int32_t h;

    if (flag & 0xFF) {
        h = *(int16_t *)(obj + 0x5E);
        out[0] = in[0] << 12;
        out[1] = in[1] << 12;
        out[2] = in[2] << 12;
        out[1] = 0;
        r = h * 0x7F;
        EGSMath_VectorModulus((int32_t)out, (int32_t)&mod);
        if (r >= mod) {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        }
        if (mod > 0x7EFFF) {
            GTEMath_VectorNormal((int32_t)out, (int32_t)out);
            return;
        }
        d = mod - r;
        k = EGSMathFIXMul(mod, 0x7F000 - r);
        out[0] = EGSMathFIXMul(out[0], d);
        out[1] = out[1];
        out[2] = EGSMathFIXMul(out[2], d);
        out[0] = EGSMathFIXDiv(out[0], k);
        out[1] = out[1];
        out[2] = EGSMathFIXDiv(out[2], k);
        return;
    }
    out[1] = 0;
    if (in[0] != 0 && in[2] != 0) {
        s = 1; if (in[0] <= 0) s = in[0] >> 31;
        out[0] = s * 0xB50;
        t = 1; if (in[2] <= 0) t = in[2] >> 31;
        out[2] = t * 0xB50;
    } else {
        x = in[0]; if (x > 0) x = 1; else x >>= 31;
        out[0] = x << 12;
        x = in[2]; if (x > 0) x = 1; else x >>= 31;
        out[2] = x << 12;
    }
}

void iJoystickHandleDirectionalInputDeactivation(uint8_t *joy)
{
    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(joy + 96);
    int i;
    if (joy[512] == 1) {
        joy[512] = 0;
        for (i = 0; i < 4; i++) {
            if (dirs[i].x || dirs[i].y || dirs[i].z) {
                joy[512] = 1;
                break;
            }
        }
    }
    if ((unsigned char)JoystickIsDirInputDeactivated(*(uint8_t **)(joy + 4))) {
        for (i = 0; i < 4; i++) {
            dirs[i].x = 0;
            dirs[i].y = 0;
            dirs[i].z = 0;
        }
        joy[26] = 0;
    }
    if (*(int *)(joy + 508) > 0)
        *(int *)(joy + 508) -= 1;
}

/* iJoystickModifyVirtualStickDestination: Adjusts the virtual-stick destination from the linked trigger and link records, testing and setting their bit-array flags. */
void iJoystickModifyVirtualStickDestination(uint8_t *obj)
{
    typedef struct { int32_t a; int32_t b; } SfVsdPair;
    typedef struct { int32_t a; int32_t b; int32_t pad[4]; int32_t idx; } SfVsdRec;
    typedef struct { int32_t id; int32_t bit; int32_t val; } SfVsdLink;
    typedef struct { int32_t pad[2]; int32_t bit; } SfVsdTrig;
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })
    uint8_t *vs = *(uint8_t **)(*(uint8_t **)(obj + 32) + 220);
    SfVsdRec *rec = *(SfVsdRec **)(vs + 96);
    SfVsdPair *dst;
    SfVsdLink *link;
    uint32_t mask;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t id;
    int32_t bit;
    int32_t trig;
    SfVsdPair *base;

    auto inline int32_t bitTest(void *ptr, int32_t index);
    auto inline int32_t bitTest(void *ptr, int32_t index)
    {
        uint32_t *bits = ptr;
        int32_t word;
        uint32_t mask;
        if ((uint32_t)bits & 3) {
            index += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    auto inline void fix(int32_t *f, int32_t *v);
    auto inline void fix(int32_t *f, int32_t *v)
    {
        if (!BIT_ARRAY_TEST(f, 7))
            *f = *v;
    }

    base = (SfVsdPair *)(*(uint8_t **)(vs + 460) + (*(int32_t *)(vs + 580) << 5));
    for (i = 0; i < 4; i++, rec++) {
        dst = base + rec->idx;
        fix(&rec->a, &dst->a);
        fix(&rec->b, &dst->b);
    }
    trig = *(int32_t *)(vs + 472);
    mask = 0;
    *(int32_t *)(vs + 584) = *(int32_t *)(vs + 588);
    for (j = 0; j < 19; j++) {
        if (bitTest(vs + 476, j))
            BIT_ARRAY_SET(&mask, (*(SfVsdTrig **)(vs + 468))[trig].bit);
    }
    link = *(SfVsdLink **)(vs + 464);
    k = 0;
    id = link[0].id;
    while (id != *(int32_t *)(vs + 580) && id != -1) {
        k++;
        id = link[k].id;
    }
    if (id != *(int32_t *)(vs + 580))
        return;
    bit = link[k].bit;
    while (!BIT_ARRAY_TEST(&mask, bit) && bit != -1) {
        if (id != *(int32_t *)(vs + 580))
            return;
        k++;
        id = link[k].id;
        bit = link[k].bit;
    }
    if (id == *(int32_t *)(vs + 580))
        *(int32_t *)(vs + 588) = link[k].val;
#undef BIT_ARRAY_TEST
#undef BIT_ARRAY_SET
}

/* iJoystickModifyVirtualStickTurn: while either stick mode (+256/+260) is 0 or 2 and a turn vector is pending (+220), drops the turn when its angle is well inside the dead band (|ratan2| between the limit 227/284 and 2048 - limit); otherwise, when the stick shares the turn's id, re-normalises the stick vector (+160) and releases it, then clears the pending turn. The register-asm hint on stick ($17) emits no instruction; it keeps the stick vector in s1 as retail does */
void iJoystickModifyVirtualStickTurn(uint8_t *joy)
{
    extern int ratan2(int y, int x);
    int32_t *turn = (int32_t *)(joy + 220);
    /* Register hint (SF1-derived technique): retail keeps the stick vector in s1. */
    register int32_t *stick __asm__("$17") = (int32_t *)(joy + 160);
    int32_t mode = *(int32_t *)(joy + 256);
    int32_t lim;
    int32_t a;

    if (mode == 0 || mode == 2 || (mode = *(int32_t *)(joy + 260)) == 0 || mode == 2) {
        if (turn[0] == 0)
            return;
        lim = 284;
        if (*(int32_t *)(joy + 472) == 0)
            lim = 227;
        a = __builtin_abs(ratan2(turn[0], turn[2]));
        if (a > lim && a < 2048 - lim)
            return;
        if (stick[9] == turn[9]) {
            stick[0] = 0;
            GTEMath_VectorNormal((uint32_t *)stick, (uint32_t *)(stick + 4));
            stick[8] = stick[2];
            stick[9] = -1;
        }
        turn[0] = 0;
        turn[1] = 0;
        turn[2] = 0;
        turn[4] = 0;
        turn[5] = 0;
        turn[6] = 0;
        turn[8] = 0;
        turn[9] = -1;
        turn[10] = -1;
    }
}

void JoystickSetCamtrollerModeStrafe(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 1, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeHang(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 6, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeTarget(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 2, -1, enable ? joystick : 0, enable ? target : 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeElevator(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 3, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 4, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}

void JoystickSetCamtrollerModeTaser(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 7, -1, enable ? target : 0, enable ? joystick : 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeLook(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 9, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeAim(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 10, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeSniper(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 11, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeGrenade(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 12, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeParachute(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 8, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeRadio(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 14, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeInteraction(int joystick, unsigned char enable, int object, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 13, -1, enable ? object : 0, 0, position, 0, target, enable, arg);
}

void JoystickSetCamtrollerModeScripted(int joystick, unsigned char enable, int a, int b, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 18, -1, enable ? a : 0, enable ? b : 0, 0, 0, 0, enable, arg);
}

void JoystickSetCamtrollerModeDeathFreeze(int joystick, unsigned char a, int b, int c, unsigned char d)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 15, -1, 0, 0, 0, b, c, a, d);
}

void JoystickSetCamtrollerModeDeathFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 16, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}

void JoystickSetCamtrollerModeDeathCircle(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 17, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}
