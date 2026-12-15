#include "sf/recovered.h"

/* Localized PAL interface, display and menu variants. The label buffers
 * shift subsequent HUD fields. Menu arrays use separate localized strides. */

void SysPlayMovieCB(void)
{
    typedef struct {
        uint8_t unknown_00[3];
        uint8_t playing;
        int16_t width;
        int16_t height;
        uint8_t unknown_08[12];
        int32_t bufferSize;
    } SfMovieInfo;
    extern SfMovieInfo gMovieInfo;
    extern uint8_t sf2_change_overlay_destination[];
    extern int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size);
    extern void EGSDisplayFlush(void);
    extern int32_t gSystemState_s __asm__("gSystemState");
    extern void snd_PrepareMovieSound(int32_t a, int32_t b);
    extern int32_t EGSDisplayAddMovie_l(uint8_t *camera, int32_t flag) __asm__("EGSDisplayAddMovie");

    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    EGSDisplayMovieMalloc(sf2_change_overlay_destination, gMovieInfo.bufferSize);
    if (gSystemState_s != 4) {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    gMovieInfo.playing = 1;
    EGSDisplayFlush();
    EGSDeviceGraphicsSetResolution(gMovieInfo.width, gMovieInfo.height);
    InterfaceForceOff(0, 0);
    EGSDisplayAddMovie_l(gCameraArray, 1);
    snd_PrepareMovieSound(100, 0);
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
    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 216) + HUD_OFFSET(2848)) <= 0) {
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

void iDeleteDoodads(uint8_t *iface)
{
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[16]; } Doodad24;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[24]; } Doodad32;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[20]; } Doodad28;
    typedef struct {
        uint8_t pad[108];
        Doodad24 lines[36];
        Doodad32 quads[26];
        Doodad28 tris[8];
        Doodad28 marks[4];
    } DoodadSet;
    DoodadSet *set = (DoodadSet *)(iface + HUD_OFFSET(3164));
    SfAddress camera = *(SfAddress *)(iface + 28);
    int i;

    for (i = 0; i < 36; i++) {
        Doodad24 *p = &set->lines[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 26; i++) {
        Doodad32 *p = &set->quads[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 8; i++) {
        Doodad28 *p = &set->tris[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 4; i++) {
        Doodad28 *p = &set->marks[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
}

void iInterfaceHUDColor(uint8_t *iface, uint32_t dark, uint32_t light, uint32_t text)
{
#define W(p, o) (*(uint32_t *)((uint8_t *)(p) + (o)))
#define SEMI(p, o) (((uint8_t *)(p))[(o) + 3] |= 2)
    extern void TextSetStringIntensity(int handle, int r, int g, int b);
    uint8_t *col = iface + HUD_OFFSET(3164);
    uint8_t *ln = iface + 112;
    uint8_t *rec = iface + HUD_OFFSET(2604);
    uint8_t *hud = iface + HUD_OFFSET(740);
    int r, g, b;
    int i;

    dark &= 0xFFFFFF;
    light &= 0xFFFFFF;
    text &= 0xFFFFFF;
    W(iface, HUD_OFFSET(3168)) = dark;
    W(iface, HUD_OFFSET(3164)) = light;
    W(iface, HUD_OFFSET(3172)) = text;
    for (i = 0; i < 2; i++) {
        W(hud, 1588 + i * 32) = dark | 0x28000000;
        SEMI(hud, 1588 + i * 32);
    }
    W(hud, 1652) = 0x30000000;
    SEMI(hud, 1652);
    W(hud, 1660) = dark;
    W(hud, 1668) = dark;
    for (i = 0; i < 5; i++) {
        W(hud, 1688 + i * 24) = light | 0x40000000;
        SEMI(hud, 1688 + i * 24);
    }
    for (i = 0; i < 4; i++) {
        W(col, 24 + i * 24) = light | 0x40000000;
        SEMI(col, 24 + i * 24);
    }
    for (i = 0; i < 6; i++) {
        W(ln, 140 + i * 24) = light | 0x40000000;
        SEMI(ln, 140 + i * 24);
    }
    W(hud, 1816) = light;
    W(hud, 1836) = light | 0x30000000;
    W(hud, 1844) = dark;
    W(hud, 1852) = dark;
    W(hud, 1808) = text | 0x50000000;
    r = ((uint8_t *)&text)[0];
    g = ((uint8_t *)&text)[1];
    b = ((uint8_t *)&text)[2];
    if (W(ln, 272) != -1)
        TextSetStringIntensity(W(ln, 272), r, g, b);
    if (W(ln, 276) != -1)
        TextSetStringIntensity(W(ln, 276), r, g, b);
    if (W(ln, 280) != -1)
        TextSetStringIntensity(W(ln, 280), r, g, b);
    for (i = 0; i < 3; i++) {
        rec[i * 44 + 20] = r;
        rec[i * 44 + 21] = g;
        rec[i * 44 + 22] = b;
    }
    TextSetStringIntensity(W(iface, HUD_OFFSET(2844)), r, g, b);
    W(iface, HUD_OFFSET(3160)) = 3;
}

void iInterfaceThreatMaxFlash(uint8_t *iface, int32_t i, int32_t x, int32_t y)
{
    typedef struct SfFlashPt { int16_t x, y; } SfFlashPt;
    extern int ratan2(int y, int x);
    extern int rsin(int a);
    extern int rcos(int a);
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    SfFlashPt pts[3];
    uint8_t *t;
    uint32_t *poly;
    int32_t ang;
    int32_t a;
    int32_t s;
    int32_t c;
    int32_t base;
    int32_t k;

    t = iface + ((i << 7) + HUD_OFFSET(0x2E8));
    ang = ratan2(y, x);
    poly = (uint32_t *)(t + 0x28);
    if (poly[0] == 0)
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    for (k = 0; k < 2; k++) {
        if (k != 0)
            a = ang - 0xaa;
        else
            a = ang + 0xaa;
        s = rsin(a);
        c = rcos(a);
        if (s == 0) {
            pts[k].y = 0;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else if (c == 0) {
            pts[k].x = 0;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        } else if (__builtin_abs(0x18000 / c) < __builtin_abs(0x14000 / s)) {
            pts[k].y = s * 31 / 4096;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else {
            pts[k].x = c * 31 / 4096;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        }
    }
    if (pts[0].x == pts[1].x || pts[0].y == pts[1].y) {
        pts[2].x = (pts[0].x + pts[1].x) / 2;
        pts[2].y = (pts[0].y + pts[1].y) / 2;
    } else {
        if (__builtin_abs(pts[0].x) < __builtin_abs(pts[1].x))
            pts[2].x = pts[1].x;
        else
            pts[2].x = pts[0].x;
        if (__builtin_abs(pts[0].y) < __builtin_abs(pts[1].y))
            pts[2].y = pts[1].y;
        else
            pts[2].y = pts[0].y;
    }
    base = *(int32_t *)(iface + HUD_OFFSET(0x2e4));
    poly[4] = base;
    poly[6] = XYAdd(base, (uint16_t)pts[0].x | ((uint16_t)pts[0].y << 16));
    poly[8] = XYAdd(base, (uint16_t)pts[1].x | ((uint16_t)pts[1].y << 16));
    poly[10] = XYAdd(base, (uint16_t)pts[2].x | ((uint16_t)pts[2].y << 16));
    poly[3] = 0x38400040;
    poly[5] = 0xff;
    poly[7] = 0xff;
    poly[9] = 0xff;
    ((uint8_t *)poly)[0xf] |= 2;
}

void iInterfaceThreatBlink(uint8_t *iface)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    extern uint32_t sfTick __asm__("gSystemTick");
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    int32_t i;
    uint8_t *t;
    uint32_t *poly;
    uint8_t *obj;
    uint8_t *cam;
    uint32_t a;
    uint32_t b;

    for (i = 0; i < 12; i++) {
        t = iface + ((i << 7) + HUD_OFFSET(0x2E8));
        poly = (uint32_t *)(t + 0x54);
        obj = *(uint8_t **)t;
        if (obj != 0) {
            cam = **(uint8_t ***)(iface + 0x20);
            if (**(int16_t **)(cam + 0x14) == *(int16_t *)(obj + 2) && (*(uint8_t **)(cam + 0x20))[0x548]) {
                a = *(uint32_t *)(t + 0x14) & 0xffffff;
                b = a;
                a = iInterpColor(b, 0x503028, 4, sfTick);
                b = iInterpColor(0x503028, b, 4, sfTick);
                goto set;
            }
            if (*(uint8_t **)t != 0 && ((*(uint8_t **)t)[0x27] & 0x20)) {
                a = iInterpColor(*(uint32_t *)(t + 0x14), 0x503028, 8, sfTick);
                b = a;
                goto set;
            }
        }
        if (poly[0] != 0 && poly[3] == 0x38503028) {
            EGSDisplayDeletePoly(*(int32_t *)(iface + 0x1c), (uint8_t *)poly);
            continue;
        }
        poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
        poly[5] = iFadeColor(poly[5], 0x503028);
        poly[7] = iFadeColor(poly[7], 0x503028);
        poly[9] = iFadeColor(poly[9], 0x503028);
        continue;
set:
        poly[3] = a | 0x38000000;
        poly[5] = b;
        poly[7] = b;
        poly[9] = a;
        poly[4] = XYAdd(*(int32_t *)(t + 0x18), 0xFFFFFFFF);
        poly[6] = XYAdd(*(int32_t *)(t + 0x1c), 0xFFFF0001);
        poly[8] = XYAdd(*(int32_t *)(t + 0x20), 0x0001FFFF);
        poly[10] = XYAdd(*(int32_t *)(t + 0x24), 0x00010001);
        if (poly[0] == 0)
            EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    }
}

void iInterfaceThreatSetPosition(uint8_t *interface, const uint8_t *matrix)
{
    typedef union {
        uint32_t packed;
        uint16_t component[2];
    } ScreenPosition;
    struct {
        volatile int32_t relative[4];
        volatile int32_t world[4];
        volatile ScreenPosition translated;
        volatile ScreenPosition offset;
        uint32_t unused[2];
        const uint8_t *volatile transform;
        uint32_t unused44;
        volatile uint32_t anchor;
        uint32_t unused4c;
    } scratch;
    extern void RadarUpdateBrightThreat(uint8_t *iface, int index, int32_t x, int32_t y);
    register uint8_t *iface __asm__("$19") = interface;
    register int32_t x __asm__("$18") = 0;
    register int32_t y __asm__("$17") = 0;
    int32_t maxX = 24;
    register int32_t maxY __asm__("$23") = 20;
    register int32_t index __asm__("$20") = 0;
    register int32_t minX __asm__("$22") = -24;
    register int32_t minY __asm__("$21");
    register uint32_t anchor __asm__("$8");

    __asm__ ("" : "=r"(iface), "=r"(x), "=r"(y), "=r"(maxX), "=r"(maxY)
                : "0"(iface), "1"(x), "2"(y), "3"(maxX), "4"(maxY));
    __asm__ ("" : "=r"(index), "=r"(minX) : "0"(index), "1"(minX));
    scratch.transform = matrix;
    anchor = *(uint32_t *)(iface + HUD_OFFSET(740));
    __asm__ ("" : "=r"(anchor) : "0"(anchor));
    minY = -20;
    __asm__ ("" : "=r"(minY), "=r"(anchor) : "0"(minY), "1"(anchor));
    scratch.anchor = anchor;
    do {
        register int32_t entryOffset __asm__("$2") = index * 128 + HUD_OFFSET(744);
        register uint8_t *entry __asm__("$16");
        register int32_t *relative __asm__("$5") = (int32_t *)scratch.relative;
        __asm__ ("" : "=r"(entryOffset) : "0"(entryOffset));
        entry = iface + entryOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(iface));
        if (*(uint8_t **)entry) {
            uint8_t *object = *(uint8_t **)entry;
            uint8_t *animation = *(uint8_t **)(object + 8);
            int32_t *frame = *(int32_t **)(animation + 12);
            register int32_t wx __asm__("$4");
            register int32_t wy __asm__("$3");
            register int32_t wz __asm__("$7");
            register uint32_t *packet __asm__("$7");
            register int32_t corner __asm__("$6");
            register int32_t localZ __asm__("$2");
            register const uint8_t *rotation __asm__("$4");
            register uint32_t *transformed __asm__("$6");
            int32_t *local;

            __asm__ ("" : "=r"(relative) : "0"(relative));
            wx = frame[5];
            __asm__ ("" : "=r"(wx) : "0"(wx) : "memory");
            scratch.world[0] = wx;
            wy = frame[6];
            __asm__ ("" : "=r"(wy) : "0"(wy) : "memory");
            scratch.world[1] = wy;
            wz = frame[7];
            __asm__ ("" : "=r"(wz), "=r"(wy) : "0"(wz), "1"(wy));
            wy = -wy;
            __asm__ ("" : "=r"(wy) : "0"(wy));
            scratch.world[1] = wy;
            scratch.world[2] = wz;
#define PLAYER_FRAME() (*(int32_t **)(**(uint8_t **volatile *)(iface + 32) + 12))
            local = PLAYER_FRAME();
            scratch.relative[0] = wx - local[0];
            local = PLAYER_FRAME();
            scratch.relative[1] = wy - local[1];
            local = PLAYER_FRAME();
            __asm__ volatile ("" : "=r"(local) : "0"(local) : "$6");
            transformed = (uint32_t *)relative;
            __asm__ ("" : "=r"(transformed), "=r"(local) : "0"(transformed), "1"(local));
            localZ = local[2];
#undef PLAYER_FRAME
            __asm__ volatile ("" : "=r"(localZ), "=r"(wz) : "0"(localZ), "1"(wz) : "$4");
            rotation = scratch.transform;
            __asm__ ("" : "=r"(rotation), "=r"(wz), "=r"(localZ)
                        : "0"(rotation), "1"(wz), "2"(localZ));
            wz -= localZ;
            __asm__ ("" : "=r"(wz) : "0"(wz));
            ((int32_t *)scratch.relative)[2] = wz;
            ApplyMatrixLV(rotation, (const uint32_t *)relative, transformed);
            x = scratch.relative[0];
            y = scratch.relative[1];
            if (maxX < x)
                x = maxX;
            else if (x < minX)
                x = minX;
            if (maxY < y)
                y = maxY;
            else if (y < minY)
                y = minY;
            packet = (uint32_t *)(entry + 8);
            __asm__ ("" : "=r"(packet) : "0"(packet));
            corner = 0;
            do {
                register int32_t adjust __asm__("$4") = 1;
                register int32_t axis __asm__("$3");
                register uint32_t packed __asm__("$2");
                register uint32_t base __asm__("$8");
                register uint32_t offX __asm__("$4");
                register uint32_t offY __asm__("$5");
                register uint32_t baseX __asm__("$2");
                register uint32_t baseY __asm__("$3");
                register uint32_t screen __asm__("$3");
                register uint32_t yBit __asm__("$2");
                register int32_t yClamp __asm__("$2");
                if (corner >= 4)
                    adjust = 2;
                __asm__ ("" : "=r"(adjust) : "0"(adjust));
                if (corner & 1) {
                    axis = x + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (maxX < axis)
                        axis = maxX;
                } else {
                    axis = x - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (axis < minX)
                        axis = minX;
                }
                yBit = corner & 2;
                __asm__ ("" : "=r"(axis), "=r"(yBit) : "0"(axis), "1"(yBit));
                offY = axis;
                if (yBit) {
                    axis = y + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = maxY < axis;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = maxY;
                } else {
                    axis = y - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = axis < minY;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = minY;
                }
                packed = (uint16_t)offY;
                axis = (uint32_t)axis << 16;
                __asm__ ("" : "=r"(axis), "=r"(packed) : "0"(axis), "1"(packed));
                base = scratch.anchor;
                __asm__ ("" : "=r"(axis), "=r"(base) : "0"(axis), "1"(base));
                packed |= axis;
                scratch.offset.packed = packed;
                offX = scratch.offset.component[0];
                offY = scratch.offset.component[1];
                __asm__ ("" : "=r"(offX), "=r"(offY), "=r"(base)
                            : "0"(offX), "1"(offY), "2"(base));
                scratch.translated.packed = base;
                baseX = scratch.translated.component[0];
                baseY = scratch.translated.component[1];
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                baseX += offX;
                baseY += offY;
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                ((ScreenPosition *)&scratch.translated)->component[0] = baseX;
                ((ScreenPosition *)&scratch.translated)->component[1] = baseY;
                screen = scratch.translated.packed;
                switch (corner) {
                case 0:
                    packet[4] = screen;
                    break;
                case 1:
                    packet[5] = screen;
                    break;
                case 2:
                    packet[6] = screen;
                    break;
                case 3:
                    packet[7] = screen;
                    break;
                }
            } while (++corner < 4);
        }

        {
            register uint32_t mask __asm__("$3") = 0x00ff0000;
            register uint32_t color __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            color = *(uint32_t *)(entry + 68);
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            mask |= 0xffff;
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            if (color & mask) {
                register uint32_t half __asm__("$5") = 0x007f7f7f;
                register uint32_t polygon __asm__("$4") = 0x38000000;
                register uint32_t fade __asm__("$3");
                __asm__ ("" : "=r"(half), "=r"(polygon) : "0"(half), "1"(polygon));
                color = *(uint32_t *)(entry + 52);
                fade = *(uint32_t *)(entry + 68);
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                color = ((color >> 1) & half) | polygon;
                fade >>= 1;
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                *(uint32_t *)(entry + 52) = color;
                color = entry[55];
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                fade &= half;
                *(uint32_t *)(entry + 76) = fade;
                *(uint32_t *)(entry + 68) = fade;
                *(uint32_t *)(entry + 60) = fade;
                __asm__ ("" : "=r"(color) : "0"(color) : "memory");
                entry[55] = color | 2;
            } else if (*(int32_t *)(entry + 4) >= 3686 && *(uint32_t *)entry) {
                RadarUpdateBrightThreat(iface, index, x, y);
            } else if (*(uint32_t *)(entry + 40)) {
                EGSDisplayDeletePoly(*(SfAddress *)(iface + 28), entry + 40);
            }
        }
    } while (++index < 12);
}

void iInterfaceThreatAdd(uint8_t *iface, int32_t i)
{
    typedef struct { int32_t hdr[2]; int32_t prim[3]; int32_t code; int32_t xy[4]; } Threat;
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    Threat *t = (Threat *)(iface + ((i << 7) + HUD_OFFSET(0x2E8)));
    EGSDisplayAddPoly(*(int32_t *)(iface + 0x1C), t->prim);
    t->code = 0x28FFFFFF;
    t->xy[0] = XYAdd(t->xy[0], 0x0003FFFD);
    t->xy[1] = XYAdd(t->xy[1], 0xFFFDFFFD);
    t->xy[2] = XYAdd(t->xy[2], 0x00030003);
    t->xy[3] = XYAdd(t->xy[3], 0xFFFD0003);
}

void iInterfaceThreatRemove(uint8_t *iface, int index)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *t = iface + (index * 128 + HUD_OFFSET(744));
    uint32_t *poly2 = (uint32_t *)(t + 8);
    uint32_t *poly = (uint32_t *)(t + 84);

    if (poly[0]) {
        if (poly[3] != 0x38503028) {
            poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
            poly[5] = iFadeColor(poly[5], 0x503028);
            poly[7] = iFadeColor(poly[7], 0x503028);
            poly[9] = iFadeColor(poly[9], 0x503028);
        } else {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly);
        }
    }
    if (poly2[0]) {
        if (poly2[3] != 0x28503028) {
            poly2[3] = iFadeColor(poly2[3], 0x503028) | 0x28000000;
        } else if (*(int *)(t + 40) == 0 && *(int *)(t + 84) == 0) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly2);
        }
    }
}

void iInterfaceRadarDeactivate(uint8_t *iface)
{
    uint8_t *radar = iface + HUD_OFFSET(740);
    int display = *(int *)(iface + 28);
    int i;

    for (i = 0; i < 12; i++) {
        uint8_t *t = radar + (i * 128 + 4);
        if (*(int *)(t + 8)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 8);
        }
        if (*(int *)(t + 40)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 40);
        }
        if (*(int *)(t + 84)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 84);
        }
    }
    EGSDisplayDeletePoly(display, radar + 1540);
    EGSDisplayDeletePoly(display, radar + 1576);
    EGSDisplayDeletePoly(display, radar + 1608);
    EGSDisplayDeletePoly(display, radar + 1796);
    EGSDisplayDeletePoly(display, radar + 1824);
    EGSDisplayDeletePoly(display, radar + 1640);
    for (i = 0; i < 5; i++) {
        EGSDisplayDeletePoly(display, radar + 1676 + i * 24);
    }
}

void iInterfaceRadarActivate(uint8_t *radar)
{
    struct radar_polys { char pad[1676]; char poly[5][24]; };
    uint8_t *display = *(uint8_t **)(radar + 28);
    struct radar_polys *polys = (struct radar_polys *)(radar + HUD_OFFSET(740));
    int i;
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2280));
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2316));
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2348));
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2564));
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2536));
    EGSDisplayAddPoly(display, radar + HUD_OFFSET(2380));
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly(display, (uint8_t *)polys->poly[i]);
}

void InterfaceRadarAddGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + HUD_OFFSET(740);
    int32_t slot = -1;
    int32_t i;
    int32_t off;
    uint8_t **p;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    i = 0;
    off = 4;
loop:
        p = (uint8_t **)(radar + off);
        if (*p == 0) {
            if (slot < 0) {
                slot = i;
            }
        } else if (*p == gobj) {
            slot = i;
        }
    i++;
    off += 128;
    if (i < 12)
        goto loop;
    if (slot >= 0) {
        p = (uint8_t **)(radar + (slot * 128 + 4));
        i = slot;
    }
    if (i < 12) {
        *p = gobj;
    }
}

void InterfaceRadarRemoveGobj(uint8_t *iface, int32_t id)
{
    extern uint8_t *gInterface[];
    uint8_t *radar = iface + HUD_OFFSET(740);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t **p;
    int32_t off;
    int32_t i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceRadarRemoveGobj(gInterface[i], id);
            }
        }
        return;
    }
    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == gobj) {
            break;
        }
    }
    if (i < 12) {
        p[0] = 0;
        p[1] = 0;
    }
}

void iInterfaceUpdateRadar(uint8_t *interface)
{
    typedef struct { int16_t xyz[3]; } RadarAxis;
    typedef struct { RadarAxis axis[3]; } RadarRotation;
    typedef struct {
        RadarRotation rotation;
        int16_t pad;
        int32_t origin[3];
    } RadarTransform;
    extern uint16_t RadarHorizontalScale[];
    extern const RadarAxis RadarVerticalAxis;
    extern const SfVector3Words12 RadarBasisOrigin;
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern void RadarNormalizeMatrix(RadarTransform *src, RadarTransform *dst);
    extern void RadarTransposeMatrix(const RadarTransform *src, RadarTransform *dst);
    extern void RadarComposeMatrices(const RadarTransform *lhs, const RadarTransform *rhs,
                                     RadarTransform *out);
    extern void iInterfaceUpdatePointers(uint8_t *iface, RadarTransform *transform);
    extern void iInterfaceThreatSetPosition(uint8_t *iface, RadarTransform *transform);
    extern int32_t iInterfaceThreatSetLevel(uint8_t *entry);
    extern int32_t EGSMathFIXMul(int32_t lhs, int32_t rhs);
    extern void iInterfaceThreatAdd(uint8_t *iface, int index);
    extern void iInterfaceThreatRemove(uint8_t *iface, int index);
    extern void iInterfaceThreatBlink(uint8_t *iface);
    RadarTransform view, basis, prepared;
    RadarRotation axes;
    RadarAxis x, z;
    register uint8_t *iface __asm__("$17") = interface;
    register uint32_t *anchor __asm__("$20");
    register RadarTransform *viewPtr __asm__("$16");
    register int32_t index __asm__("$18");
    register int32_t slotOffset __asm__("$19");
    register int32_t component __asm__("$2");
    register int32_t depth __asm__("$3");
    register RadarTransform *viewSource __asm__("$4");
    register RadarTransform *viewTarget __asm__("$5");
    uint8_t *seat, *camera;
    uint32_t position;
    register const volatile RadarTransform *input __asm__("$3");
    int32_t level;

    __asm__ volatile ("" : "=r"(iface) : "0"(iface) : "memory");
    component = RadarHorizontalScale[0];
    __asm__ ("" : "=r"(component) : "0"(component));
    x.xyz[1] = 0;
    x.xyz[2] = 0;
    x.xyz[0] = component;
    axes.axis[0] = x;
    __asm__ ("" : : : "memory");
    component = RadarHorizontalScale[1];
    __asm__ ("" : "=r"(component) : "0"(component));
    z.xyz[0] = 0;
    z.xyz[1] = 0;
    z.xyz[2] = component;
    axes.axis[1] = z;
    axes.axis[2] = RadarVerticalAxis;
    prepared.rotation = axes;
    *(SfVector3Words12 *)prepared.origin = RadarBasisOrigin;
    basis = prepared;

    {
        register int32_t left __asm__("$3") = *(int32_t *)(iface + 12);
        register int32_t top __asm__("$2") = *(int32_t *)(iface + 24);
        register uint32_t previous __asm__("$4") = *(uint32_t *)(iface + HUD_OFFSET(740));
        __asm__ ("" : "=r"(left), "=r"(top), "=r"(previous) : "0"(left), "1"(top), "2"(previous));
        left += 24;
        top -= 20;
        __asm__ ("" : "=r"(left), "=r"(top) : "0"(left), "1"(top));
        left &= 0xffff;
        top = (uint32_t)top << 16;
        left |= top;
        __asm__ ("" : "=r"(left) : "0"(left));
        position = left;
        anchor = (uint32_t *)(iface + HUD_OFFSET(740));
        if (previous != position) {
            uint8_t multiplayer = gMultiPlayerFlag;
            *(uint32_t *)(iface + HUD_OFFSET(740)) = position;
            if (!multiplayer) {
                iInterfaceRadarDeactivate(iface);
                iInterfaceRadarActivate(iface);
            }
        }
    }
    __asm__ ("" : "=r"(anchor) : "0"(anchor));

    seat = *(uint8_t **)(iface + 32);
    camera = **(uint8_t ***)(seat + 224);
    input = *(const volatile RadarTransform **)camera;
    __asm__ ("" : "=r"(input) : "0"(input));
#define RADAR_LOAD(axisIndex, componentIndex)                                 \
    component = (uint16_t)input->rotation.axis[axisIndex].xyz[componentIndex]; \
    __asm__ ("" : "=r"(component), "=r"(input) : "0"(component), "1"(input))
#define RADAR_SAVE(axisIndex, componentIndex, sign)                          \
    component = sign component;                                             \
    __asm__ ("" : "=r"(component) : "0"(component));                          \
    view.rotation.axis[axisIndex].xyz[componentIndex] = component;           \
    __asm__ ("" : : : "memory")
#define RADAR_COPY(axisIndex, componentIndex, sign) \
    RADAR_LOAD(axisIndex, componentIndex);         \
    RADAR_SAVE(axisIndex, componentIndex, sign)
    RADAR_COPY(0, 0, +);
    RADAR_COPY(0, 1, -);
    RADAR_COPY(0, 2, +);
    RADAR_COPY(1, 0, -);
    RADAR_COPY(1, 1, +);
    RADAR_COPY(1, 2, -);
    RADAR_LOAD(2, 0);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$16");
    viewPtr = &view;
    __asm__ ("" : "=r"(viewPtr), "=r"(component) : "0"(viewPtr), "1"(component));
    RADAR_SAVE(2, 0, +);
    RADAR_LOAD(2, 1);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$4");
    viewSource = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewSource) : "0"(component), "1"(viewSource));
    RADAR_SAVE(2, 1, -);
    RADAR_LOAD(2, 2);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$5");
    viewTarget = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewTarget) : "0"(component), "1"(viewTarget));
    RADAR_SAVE(2, 2, +);
#undef RADAR_COPY
#undef RADAR_SAVE
#undef RADAR_LOAD
    component = input->origin[0];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$18");
    index = 0;
    __asm__ ("" : "=r"(index), "=r"(component) : "0"(index), "1"(component));
    view.origin[0] = component;
    component = input->origin[1];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$19");
    slotOffset = 4;
    __asm__ ("" : "=r"(slotOffset), "=r"(component) : "0"(slotOffset), "1"(component));
    view.origin[1] = -component;
    __asm__ ("" : : : "memory");
    depth = input->origin[2];
    __asm__ ("" : "=r"(depth), "=r"(index), "=r"(slotOffset)
                : "0"(depth), "1"(index), "2"(slotOffset));
    view.rotation.axis[2].xyz[1] = 0;
    view.rotation.axis[1].xyz[2] = 0;
    view.rotation.axis[1].xyz[0] = 0;
    view.rotation.axis[0].xyz[1] = 0;
    view.rotation.axis[1].xyz[1] = 4096;
    view.origin[2] = depth;
    RadarNormalizeMatrix(viewSource, viewTarget);
    RadarTransposeMatrix(viewPtr, viewPtr);
    {
        volatile int32_t *origin = view.origin;
        int32_t x = origin[0], y = origin[1], z = origin[2];
        view.origin[0] = x;
        view.origin[1] = y;
        view.origin[2] = z;
    }
    iInterfaceUpdatePointers(iface, viewPtr);
    RadarComposeMatrices(&basis, viewPtr, viewPtr);
    iInterfaceThreatSetPosition(iface, viewPtr);

    do {
        register uint8_t *entry __asm__("$16") = (uint8_t *)anchor + slotOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(index));
        if (*(uint32_t *)entry) {
            int32_t amount = iInterfaceThreatSetLevel(entry);
            level = amount;
            if (amount > 0) {
                amount = EGSMathFIXMul(*(int32_t *)(iface + 92), 4096 - amount);
                level = amount;
                *(int32_t *)(iface + 92) = amount;
            }
            __asm__ ("" : : "m"(level));
            if (!*(uint32_t *)(entry + 8))
                iInterfaceThreatAdd(iface, index);
        } else if (*(uint32_t *)(entry + 8)) {
            iInterfaceThreatRemove(iface, index);
        }
        ++index;
        slotOffset += 128;
    } while (index < 12);
    iInterfaceThreatBlink(iface);
}

void iInterfaceUpdateBars(uint8_t *iface)
{
    typedef struct {
        int32_t unknown[3];
        uint32_t color;
        int16_t x0, y0, x1, y1, x2, y2, x3, y3;
    } Bar;
    typedef struct {
        int16_t x, y;
    } Point;
    typedef struct {
        Bar bars[4];
        uint8_t box[3][48];
        int32_t ids[3];
        uint8_t strings[LABEL_ONE + LABEL_TWO + 80];
    } Group;
    typedef union {
        uint32_t word;
        uint8_t c[4];
    } Color;
    extern int32_t TextAddPersistentString(char *, void *, int16_t, int16_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern void TextRemoveString(int32_t);
    extern void iAnimateBarBox(void *, Point *, uint8_t);
    extern char *D_80138578, *D_8013857C, *D_80138580, *D_80138584;
    extern uint32_t D_8010A494, D_8010A498, D_8010A49C;
#define FIELD(n) (*(int32_t *)(iface + (n)))
#define HIDDEN ((0xf81 >> FIELD(96)) & 1)
#define SET_COLOR(b, v)            \
    (b)->color = (v) | 0x28000000; \
    ((uint8_t *)&(b)->color)[3] |= 2
#define ADD_LABEL(k, t)                                                                  \
    if ((g->ids[k] = TextAddPersistentString(t, g->strings + ((k) == 0 ? 0 : (k) == 1 ? LABEL_ONE : LABEL_ONE + LABEL_TWO), pos.x + (int16_t)(x + 2), \
                                             pos.y + (int16_t)(y - 8))) != -1)           \
        TextSetStringIntensity(g->ids[k], iface[HUD_OFFSET(3172)], iface[HUD_OFFSET(3173)], iface[HUD_OFFSET(3174)])
#define REMOVE_LABEL(k)          \
    TextRemoveString(g->ids[k]); \
    g->ids[k] = -1
#define LIMIT(a, n)          \
    a = maximum(a, (n) - 5); \
    a = minimum(a, (n) + 5)
/* Interpolate the three color channels, leaving the command byte clear. */
#define PULSE(b, v, w)                                        \
    {                                                         \
        uint8_t *p, *q, *r;                                   \
        Color *result;                                        \
        int32_t u, t;                                         \
        colors[0].word = v;                                   \
        colors[1].word = w;                                   \
        u = ((int32_t)rcos(gSystemTick[0] << 8) + 4096) >> 5; \
        t = 256 - u;                                          \
        result = &out;                                        \
        __asm__("" : "=r"(result) : "0"(result));             \
        r = result->c;                                        \
        q = colors[1].c;                                      \
        p = colors[0].c;                                      \
        out.c[3] = 0;                                         \
        do {                                                  \
            int32_t value = u * *p++ + t * *q;                \
            value >>= 8;                                      \
            __asm__("" : "=r"(value) : "0"(value));           \
            {                                                 \
                register uint8_t *h __asm__("$6");            \
                __asm__("" : "=r"(h) : "0"(q));               \
                q = h;                                        \
            }                                                 \
            __asm__("" : "=r"(q) : "0"(q), "r"(value));       \
            *r++ = value;                                     \
            q++;                                              \
        } while ((int32_t)r < (int32_t)(out.c + 3));          \
        (b)->color = out.word | 0x28000000;                   \
    }
    /* Clamp each change to five pixels. The lower bound has three
       register allocations across the four original call sites. */
    auto inline int32_t maximum(int32_t a, int32_t b);
    inline int32_t maximum(int32_t a, int32_t b)
    {
        if (a < b)
            a = b;
        return a;
    }
    auto inline int32_t minimum(int32_t a, int32_t b);
    inline int32_t minimum(int32_t a, int32_t b)
    {
        if (a > b)
            a = b;
        return a;
    }

    auto inline int maxThird(int a, int b);
    inline int maxThird(int a, int b)
    {
        {
            register int v __asm__("$6");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    auto inline int maxFourth(int a, int b);
    inline int maxFourth(int a, int b)
    {
        {
            register int v __asm__("$3");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    register Group *g __asm__("$19") = (Group *)(iface + 112);
    uint8_t *obj = **(uint8_t ***)(iface + 32);
    int32_t x, y;
    Point pos;
    /* The third word preserves the gap before the interpolated color. */
    Color colors[3], out;
    Bar *first = &g->bars[0];
    Bar *second;
    register Bar *b __asm__("$17");
    register char *title __asm__("$5");
    int32_t innerWidth;
    int32_t totalWidth;
    int32_t previousWidth;
    int32_t previousTotal;
    __asm__("" : "=r"(first) : "0"(first));
    second = (Bar *)(iface + 144);
    pos.x = FIELD(12) + 7;
    pos.y = FIELD(16) + 6;
    x = FIELD(4);
    y = FIELD(8);

    if (!HIDDEN && FIELD(40) > 0) {
        int16_t *hp = *(int16_t **)(obj + 24);
        int a = hp[3];
        innerWidth = a / 12;
        {
            int h = hp[4];
            totalWidth = h / 3;
        }
        if (!innerWidth) {
            PULSE(second, 255, 0);
            __asm__("" ::: "memory");
            title = D_80138578;
        } else {
            SET_COLOR(second, D_8010A494);
            title = D_8013857C;
        }
    } else {
        totalWidth = 0;
        innerWidth = 0;
        title = 0;
    }
    {
        int x1 = first->x1, x0 = first->x0, x2 = second->x1;
        __asm__("" ::"r"(x1), "r"(x0), "r"(x2));
        previousWidth = x1 - x0;
        previousTotal = x2 - x0;
    }
    {
        register int32_t tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    __asm__("" ::"r"(innerWidth), "r"(first));

    if (title) {
        int32_t id = g->ids[0];
        if (id != -1) {
            if (previousWidth > 0 && innerWidth == 0)
                g->ids[0] = TextReplaceString(id, title);
            else if (previousWidth == 0 && innerWidth > 0)
                g->ids[0] = TextReplaceString(g->ids[0], title);
        } else {
            __asm__("" : : : "$4");
            ADD_LABEL(0, title);
        }
    } else if (g->ids[0] != -1) {
        REMOVE_LABEL(0);
    }

    iAnimateBarBox(g->box[0], &pos, FIELD(40) > 0 && !HIDDEN);
    {
        register int tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    if (innerWidth != previousWidth) {
        int32_t width;
        width = maximum(innerWidth, previousWidth - 5);
        width = minimum(width, previousWidth + 5);
        first->x1 = second->x0 = first->x0 + width;
        first->x3 = second->x2 = first->x2 + width;
        totalWidth = maximum(totalWidth, width);
    } else {
        {
            register int tmp __asm__("$21");
            __asm__("" : "=r"(tmp) : "0"(previousWidth));
            previousWidth = tmp;
        }
        totalWidth = maximum(totalWidth, innerWidth);
    }
    if (totalWidth != previousTotal) {
        LIMIT(totalWidth, previousTotal);
        second->x1 = first->x0 + totalWidth;
        second->x3 = first->x2 + totalWidth;
    }

    /* The lower two bars have their own show and hide thresholds. */
    if (!gMultiPlayerFlag) {
        int32_t previousFourth, level;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[2];
        if (FIELD(40) > 0) {
            level = -1;
            if ((*(uint8_t **)(obj + 32))[0x548]) {
                int16_t *state = *(int16_t **)(obj + 20);
                if (state[0] >= 0) {
                    int v = minimum(state[31], 100);
                    level = ((int)((unsigned)v >> 31) + v) >> 1;
                }
            }
        } else
            level = -1;
        {
            unsigned int t;
            int x1 = b->x1;
            b->color = D_8010A498 | 0x28000000;
            t = ((uint8_t *)b)[15];
            __asm__("" ::: "memory");
            {
                t |= 2;
                previousWidth = x1 - b->x0;
            }
            ((uint8_t *)b)[15] = t;
        }
        if (g->ids[1] == -1) {
            if (level >= 0) {
                ADD_LABEL(1, D_80138580);
            }
        } else if (level < 0) {
            REMOVE_LABEL(1);
        }
        iAnimateBarBox(g->box[1], &pos, level != -1);
        if (level < 0)
            level = 0;
        if (level != previousWidth) {
            level = maxThird(level, previousWidth - 5);
            level = minimum(level, previousWidth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }

        level = 0;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[3];
        if (FIELD(40) > 0) {
            level = 50 - FIELD(92) * 50 / 4096;
            if (level < 3)
                level = 0;
            else if (level > 50)
                level = 50;
        }
        if (level >= 49) {
            PULSE(b, 0, 255);
        } else {
            SET_COLOR(b, D_8010A49C);
        }
        previousFourth = b->x1 - b->x0;
        if (g->ids[2] == -1) {
            if (level > 0) {
                ADD_LABEL(2, D_80138584);
            }
        } else if (!level) {
            REMOVE_LABEL(2);
        }
        iAnimateBarBox(g->box[2], &pos, level);
        if (level != previousFourth) {
            level = maxFourth(level, previousFourth - 5);
            level = minimum(level, previousFourth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }
        FIELD(92) = 4096;
    }
#undef FIELD
#undef HIDDEN
#undef SET_COLOR
#undef ADD_LABEL
#undef REMOVE_LABEL
#undef LIMIT
#undef PULSE
}

typedef struct { int32_t x, y, z, pad; } SfUpVec; typedef struct { uint8_t pad0[HUD_OFFSET(0x8f8)]; int32_t p0; int32_t pad1; int32_t p1; } SfUpIfc; typedef struct { int16_t m[3][3]; int32_t t[3]; } SfUpMat; void iInterfaceUpdatePointers(uint8_t *iface, uint8_t *mat)
{
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    extern int16_t gSysInfo;
    extern int abs(int);
    SfUpVec v;
    SfUpVec *vp;
    int16_t *src;
    int32_t sx;
    int32_t sz;
    int32_t a;
    int32_t b;
    int32_t c;
    register int32_t e __asm__("$4");
    uint8_t *p;
    int32_t x0;
    int32_t y0;
    int32_t angA;
    int32_t angB;
    int32_t i;
    int32_t dx;
    int32_t dy;
    int32_t px;
    int32_t base;
    int32_t py;

    src = *(int16_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 0x20) + 8) + 0xc);
    vp = &v;
    v.x = src[2];
    v.y = src[5];
    v.z = src[8];
    v.y = 0;
    GTEMath_VectorNormal((uint32_t *)vp, (uint32_t *)vp);
    ApplyMatrixLV(mat, (uint32_t *)vp, (uint32_t *)vp);
    sx = v.x < 0 ? -1 : 1;
    sz = v.z < 0 ? -1 : 1;
    a = (v.x * 24 / 4096 - sx) / 8;
    b = (-v.z * 20 / 4096 - sz) / 8;
    c = (v.x * 20 / 4096 - sx) / 6;
    e = (-v.z * 24 / 4096 - sz) / 6;
    base = *(int32_t *)(iface + HUD_OFFSET(0x2e4));
    {
        int32_t k;
        ((SfUpIfc *)iface)->p0 = XYAdd(base, (uint16_t)a | ((uint16_t)b << 16));
        ((SfUpIfc *)iface)->p1 = XYAdd(base, (uint16_t)(e - a) | ((uint16_t)(-c - b) << 16));
        *(int32_t *)(iface + HUD_OFFSET(0x908)) = XYAdd(base, (uint16_t)(-e - a) | ((uint16_t)(c - b) << 16));
    }
    if (gSysInfo >= 7) goto dflt;
    if (gSysInfo < 5) {
    dflt:
        v.x = v.y = 0;
        v.z = 0x1000;
    } else {
        SfUpMat lm;
        int16_t *m;

        m = *(int16_t **)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(iface + 0x20) + 0xe0) + 0x1320) + 0xc);
        lm.m[0][0] = m[0];
        lm.m[0][1] = -m[1];
        lm.m[0][2] = m[2];
        lm.m[1][0] = -m[3];
        lm.m[1][1] = m[4];
        lm.m[1][2] = -m[5];
        lm.m[2][0] = m[6];
        lm.m[2][1] = -m[7];
        lm.m[2][2] = m[8];
        v.x = lm.m[0][2];
        v.y = lm.m[1][2];
        v.z = lm.m[2][2];
    }
    ApplyMatrixLV(mat, (uint32_t *)&v, (uint32_t *)&v);
    p = iface + HUD_OFFSET(0x2e4);
    x0 = *(int16_t *)(iface + HUD_OFFSET(0x2e4));
    y0 = *(int16_t *)(iface + HUD_OFFSET(0x2e6));
    {
        int32_t ang = ratan2(v.z, v.x);
        angA = ang + 0x71;
        angB = ang - 0x71;
    }
    dx = v.x;
    dy = -v.z;
    for (i = 0; i < 3; i++) {
        if (abs(dx) > abs(dy)) {
            dy = dy * 20;
            if (dx > 0) {
                dy = dy / dx;
                dx = 24;
            } else {
                dy = dy / -dx;
                dx = -24;
            }
        } else {
            dx = dx * 24;
            if (dy > 0) {
                dx = dx / dy;
                dy = 20;
            } else {
                dx = dx / -dy;
                dy = -20;
            }
        }
        switch (i) {
        case 0:
            px = x0 + dx;
            *(int32_t *)(p + 0x714) = (uint16_t)px | ((uint16_t)(y0 + dy) << 16);
            py = y0 + dy;
            {
                int32_t tx = v.x * 9 / 4096;
                int32_t tz = v.z * 7 / 4096;
                *(int32_t *)(p + 0x71c) = *(int32_t *)(p + 0x730) = (uint16_t)(px + tx) | ((uint16_t)(py - tz) << 16);
            }
            dx = rcos(angA);
            dy = -rsin(angA);
            break;
        case 1:
            *(int32_t *)(p + 0x738) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            dx = rcos(angB);
            dy = -rsin(angB);
            break;
        case 2:
            *(int32_t *)(p + 0x740) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            break;
        }
    }
}

int iAddTargetCursor(uint8_t *iface, int type)
{
    typedef struct {
        int32_t tag;
        uint8_t pad4[2];
        int16_t active;
        uint8_t pad8[7];
        uint8_t code;
        uint8_t pad16[12];
    } Prim28;
    extern void iCreateLines(uint8_t *lines, int count, int color, int flag, void *ot);
    extern void BuildLineG(Prim28 *p, int a, int b, int c, int d) __asm__("EGSDisplayBuildLineG");
    extern void BuildPoly3F(Prim28 *p, int a, int b, int c, int d) __asm__("EGSDisplayBuildPoly3F");
    extern void AddPoly(void *ot, Prim28 *p) __asm__("EGSDisplayAddPoly");
    void *ot = **(void ***)(*(uint8_t **)(iface + 32) + 224);
    uint8_t *tc;
    Prim28 *q;
    int i;

    *(int32_t *)(iface + 84) = -1;
    tc = iface + HUD_OFFSET(3272);
    if (*(int32_t *)tc == 0) {
    switch (type) {
    case 0:
        break;
    case 1:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 8, 0x1EC01E, 0, ot);
        iCreateLines(tc + 480, 8, 0x19A019, 0, ot);
        iCreateLines(tc + 672, 8, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 2:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 6, 0x1EC01E, 0, ot);
        iCreateLines(tc + 432, 6, 0x19A019, 0, ot);
        iCreateLines(tc + 576, 6, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            BuildLineG((Prim28 *)(iface + HUD_OFFSET(5192)) + i, 0, 0x04000400, 0x04000400, 0);
            AddPoly(ot, (Prim28 *)(iface + HUD_OFFSET(5192)) + i);
            q = (Prim28 *)(iface + HUD_OFFSET(5192)) + i;
            if (i == 0)
                q->active = 1;
        }
        iCreateLines(tc, 12, 0, 1, ot);
        for (i = 0; i < 3; i++)
            *(int16_t *)(tc + i * 96 + 6) = 1;
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            q = (Prim28 *)(iface + HUD_OFFSET(4968)) + i;
            BuildPoly3F(q, 17920, 0x04000400, 0x04000400, 0x04000400);
            q->code |= 2;
            q->active = 1;
            if (q->tag == 0)
                AddPoly(ot, q);
        }
        iCreateLines(tc, 36, 0x40FF40, 1, ot);
        for (i = 0; i < 36; i++)
            *(int16_t *)(tc + i * 24 + 6) = 0;
        break;
    }
    *(int32_t *)(iface + HUD_OFFSET(5316)) = type;
    return 1;
    }
    return 0;
}

void iDeleteTargetCursor(uint8_t *iface)
{
    typedef struct { int32_t active; uint8_t rest[20]; } CursorPoly24;
    typedef struct { int32_t active; uint8_t rest[24]; } CursorPoly28;
    CursorPoly24 *lines = (CursorPoly24 *)(iface + HUD_OFFSET(3272));
    CursorPoly28 *corners = (CursorPoly28 *)(iface + HUD_OFFSET(5192));
    CursorPoly28 *marks = (CursorPoly28 *)(iface + HUD_OFFSET(4968));
    SfAddress camera = **(SfAddress **)(*(uint8_t **)(iface + 32) + 224);
    int i;

    if (*(int32_t *)(iface + HUD_OFFSET(5316)) == 0)
        return;
    for (i = 0; i < 36; i++, lines++) {
        if (lines->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)lines);
    }
    for (i = 0; i < 4; i++, corners++) {
        if (corners->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)corners);
    }
    for (i = 0; i < 8; i++, marks++) {
        if (marks->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)marks);
    }
    *(int32_t *)(iface + HUD_OFFSET(5316)) = 0;
    *(int32_t *)(iface + 84) = -1;
}

void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int32_t trail)
{
    typedef struct SfTcPrim { uint32_t tag; uint16_t z; uint8_t pad06[6]; uint32_t col; uint32_t xy0, xy1; } SfTcPrim;
#define XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
    SfTcPrim *prims = (SfTcPrim *)(iface + HUD_OFFSET(3272));
    int32_t i;
    int32_t s;
    int32_t m;
    int32_t t;
    int32_t h;
    int32_t w;
    int32_t k;
    int32_t size;
    int32_t r;

    for (i = 35; i >= 20; i--) {
        prims[i].xy0 = prims[i - 8].xy0;
        prims[i].xy1 = prims[i - 8].xy1;
        prims[i].z = prims[i - 8].z + 4;
    }
    if (trail) {
        for (i = 20; i >= 12; i--) {
            prims[i].xy0 = prims[i - 8].xy0;
            prims[i].xy1 = prims[i - 8].xy1;
            prims[i].z = prims[i - 8].z + 4;
        }
    } else {
        for (i = 20; i >= 12; i--) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
    if (pos[2] > 0 && (k = *(int32_t *)(iface + 84)) >= 0) {
        s = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 224) + 4) * 60 / pos[2];
        m = s;
        if (m < 4)
            m = 4;
        s = m * k / 4;
        h = s / 2;
        t = s;
        s = s * k / 4;
        prims[0].xy0 = XY(pos[0] - s * 2, pos[1]);
        prims[0].xy1 = XY(pos[0] - s, pos[1]);
        prims[1].xy0 = XY(pos[0] + s, pos[1]);
        prims[1].xy1 = XY(pos[0] + s * 2, pos[1]);
        prims[2].xy0 = XY(pos[0], pos[1] - t);
        prims[2].xy1 = XY(pos[0], pos[1] - h);
        prims[3].xy0 = XY(pos[0], pos[1] + h);
        prims[3].xy1 = XY(pos[0], pos[1] + t);
        w = s / 3;
        prims[4].xy0 = XY(pos[0] - w, pos[1] - h);
        prims[4].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[5].xy0 = XY(pos[0] - w, pos[1] + h);
        prims[5].xy1 = XY(pos[0] + w, pos[1] + h);
        w = s - w;
        prims[6].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[6].xy1 = XY(pos[0] - s, pos[1] + h);
        prims[7].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[7].xy1 = XY(pos[0] + s, pos[1] + h);
        prims[8].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[8].xy1 = XY(pos[0] - w, pos[1] - h);
        prims[9].xy0 = XY(pos[0] - s, pos[1] + h);
        prims[9].xy1 = XY(pos[0] - w, pos[1] + h);
        prims[10].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[10].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[11].xy0 = XY(pos[0] + s, pos[1] + h);
        prims[11].xy1 = XY(pos[0] + w, pos[1] + h);
        size = (pos[2] >> 3) - 10;
        size = size <= 0 ? 1 : size;
        for (i = 0; i < 12; i++) {
            r = rand() & 31;
            prims[i].col = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x40000000;
            prims[i].z = size;
            ((uint8_t *)&prims[i].col)[3] |= 2;
        }
    } else {
        for (i = 0; i < 12; i++) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
#undef XY
}

void iDrawSniperCursor(uint8_t *interface, int32_t *position,
                       int32_t locked, int32_t depthBias)
{
    typedef struct {
        uint32_t next;
        uint16_t depth;
        uint8_t pad[6];
        uint32_t color, first, last;
    } CursorLine;
    extern int32_t cursorRand(void) __asm__("rand");
    register uint8_t *view __asm__("$11") = interface;
    register volatile int32_t *point __asm__("$5") = position;
    register CursorLine *lines __asm__("$9");
    register CursorLine *copy __asm__("$8");
    register int32_t i __asm__("$16");
    register int32_t zoom __asm__("$10");
    const uint32_t hidden = 0x04000400;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define WRITE_H(line, vertex, op, offset) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = ((volatile uint16_t *)point)[2]; \
    __asm__ ("" : "=r"(x_), "=r"(y_) : "0"(x_), "1"(y_)); \
    lines[line].vertex = ((uint16_t)(x_ op (offset))) | (y_ << 16); \
} while (0)
#define WRITE_V(line, vertex, op, offset, rx, ry) do { \
    register uint32_t y_ __asm__(ry) = point[1]; \
    register uint32_t x_ __asm__(rx) = ((volatile uint16_t *)point)[0]; \
    __asm__ ("" : "=r"(y_), "=r"(x_) : "0"(y_), "1"(x_)); \
    lines[line].vertex = x_ | ((y_ op (offset)) << 16); \
} while (0)
#define WRITE_CORNER(line, vertex, xop, h, yop, v) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = point[1]; \
    BIND(x_); BIND(y_); \
    lines[line].vertex = (uint16_t)(x_ xop (h)) | ((y_ yop (v)) << 16); \
} while (0)
    BIND(view);
    lines = (CursorLine *)(view + HUD_OFFSET(0xcc8));
    BIND(lines);
    i = 29;
    BIND(i);
    copy = (CursorLine *)(view + HUD_OFFSET(0xf80));
    BIND(copy);
    do {
        register uint32_t first __asm__("$3");
        register uint32_t last __asm__("$4");
        register uint32_t depth __asm__("$2");
        --i;
        first = copy[-6].first;
        depth = copy[-6].depth;
        last = copy[-6].last;
        __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                   : "0"(first), "1"(depth), "2"(last));
        depth += 4;
        BIND(depth);
        copy->first = first;
        copy->last = last;
        copy->depth = depth;
        --copy;
    } while (i >= 18);

    i = 17;
    if (locked) {
        register CursorLine *p __asm__("$6") = lines + 17;
        BIND(p);
        do {
            register uint32_t first __asm__("$3");
            register uint32_t last __asm__("$4");
            register uint32_t depth __asm__("$2");
            --i;
            first = p[-8].first;
            depth = p[-8].depth;
            last = p[-8].last;
            __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                       : "0"(first), "1"(depth), "2"(last));
            depth += 4;
            BIND(depth);
            p->first = first;
            p->last = last;
            p->depth = depth;
            --p;
        } while (i >= 12);
    } else {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4") = hidden;
        BIND(blank);
        p = lines + 17;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            --i;
            --p;
        } while (i >= 12);
    }

    {
        register int32_t height __asm__("$4") = point[2];
        BIND(height);
        if (height <= 0)
            goto hidePrimary;
        zoom = *(int32_t *)(view + 84);
        if (zoom >= 0) {
            uint8_t *state = *(uint8_t **)(view + 32);
            uint8_t *camera = **(uint8_t ***)(state + 224);
            register int32_t projection __asm__("$3") = *(uint16_t *)(camera + 4);
            register int32_t dividend __asm__("$2");
            register int32_t size __asm__("$6");
            register int32_t clamped __asm__("$4");
            register int32_t horizontalProduct __asm__("$2");
            register int32_t needsClamp __asm__("$2");
            register int32_t r __asm__("$8");
            register int32_t doubled __asm__("$6");
            register int32_t verticalProduct __asm__("$4");
            register int32_t fullHeight __asm__("$6");
            register int32_t h __asm__("$10");
            register int32_t hSign __asm__("$11");
            register int32_t hQuarter __asm__("$6");
            register int32_t finalX __asm__("$4");
            register int32_t finalY __asm__("$6");
            register int32_t depth __asm__("$18");
            register CursorLine *colorLine __asm__("$17");
            register uint32_t lineOpcode __asm__("$19");
            BIND(projection);
            dividend = projection * 30;
            BIND(dividend);
            size = dividend / height;
            BIND(size);
            clamped = size;
            BIND(clamped);
            needsClamp = size < 4;
            BIND(needsClamp);
            if (needsClamp)
                clamped = 4;
            horizontalProduct = clamped * zoom;
            BIND(horizontalProduct);
            r = horizontalProduct / 4;
            BIND(r);
            verticalProduct = r * zoom;
            doubled = r * 2;
            if (verticalProduct < 0)
                verticalProduct += 3;
            WRITE_H(0, first, -, doubled);
            WRITE_H(0, last, -, r);
            WRITE_H(1, first, +, r);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = ((volatile uint16_t *)point)[2];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + doubled) | (y << 16);
                BIND(x);
                fullHeight = verticalProduct >> 2;
                clamped = fullHeight + ((uint32_t)verticalProduct >> 31);
                BIND(clamped);
                h = clamped >> 1;
                hSign = clamped >> 31;
                BIND(h);
                BIND(hSign);
                __asm__ ("move %0,%1" : "=r"(finalX) : "r"(r), "r"(hSign));
                lines[1].last = x;
            }
            WRITE_V(2, first, -, fullHeight, "$2", "$3");
            WRITE_V(2, last, -, h, "$2", "$3");
            WRITE_V(3, first, +, h, "$3", "$2");
            WRITE_V(3, last, +, fullHeight, "$3", "$2");
            WRITE_CORNER(4, first, -, r, -, h);
            WRITE_CORNER(4, last, +, r, -, h);
            WRITE_CORNER(5, first, -, r, +, h);
            WRITE_CORNER(5, last, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x - r) | ((y - h) << 16);
                BIND(x);
                y = h - hSign;
                BIND(y);
                hQuarter = (int32_t)y >> 1;
                BIND(hQuarter);
                lines[6].first = x;
            }
            WRITE_CORNER(6, last, -, r, -, hQuarter);
            WRITE_CORNER(7, first, -, r, +, h);
            WRITE_CORNER(7, last, -, r, +, hQuarter);
            WRITE_CORNER(8, first, +, r, -, h);
            WRITE_CORNER(8, last, +, r, -, hQuarter);
            WRITE_CORNER(9, first, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                register int32_t mul __asm__("$2");
                register int32_t high __asm__("$12");
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + finalX) | ((y + hQuarter) << 16);
                BIND(x);
                __asm__ volatile (
                    ".set\tnoreorder\n\t"
                    "bgez %0,1f\n\t"
                    "sw %2,236(%3)\n\t"
                    "addiu %0,%0,7\n"
                    "1:\n\t"
                    ".set\treorder"
                    : "=r"(finalX) : "0"(finalX), "r"(x), "r"(lines) : "memory");
                /* The signed reciprocal uses HI exclusively until the delayed read below. */
                __asm__ volatile ("li %0,0x2aaaaaab\n\tmult %1,%0"
                                  : "=&r"(mul) : "r"(h));
                finalX >>= 3;
                BIND(finalX);
                y = point[1];
                x = ((volatile uint16_t *)point)[0];
                __asm__ volatile ("mfhi %0" : "=r"(high) : "r"(x), "r"(y));
                finalY = high - hSign;
                BIND(finalY);
                lines[10].first = x | ((y - finalY) << 16);
            }
            WRITE_V(10, last, +, finalY, "$3", "$2");
            WRITE_H(11, first, -, finalX);
            WRITE_H(11, last, +, finalX);
            {
                register int32_t sort __asm__("$2") = point[2];
                BIND(sort);
                sort = (sort >> 3) + depthBias;
                BIND(sort);
                depth = sort - 18;
                BIND(depth);
                __asm__ (
                    ".set\tnoreorder\n\t"
                    "bgez %1,1f\n\t"
                    "move %0,%1\n\t"
                    "move %0,$0\n"
                    "1:\n\t"
                    ".set\treorder"
                    : "=r"(sort) : "r"(depth));
                depth = sort;
                BIND(depth);
            }
            __asm__ ("move %0,$0" : "=r"(i) : "r"(depth));
            __asm__ ("lui %0,0x4000" : "=r"(lineOpcode) : "r"(i));
            colorLine = lines;
            BIND(colorLine);
            do {
                uint32_t bright = cursorRand() & 31;
                uint32_t edge = bright + 16;
                uint32_t color = (edge << 16) | ((bright | 0xe0) << 8) | edge | lineOpcode;
                ++i;
                colorLine->color = color;
                colorLine->depth = depth;
                ++colorLine;
            } while (i < 12);
            return;
        }
    }

hidePrimary:
    {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4");
        i = 0;
        BIND(i);
        __asm__ ("li %0,0x04000400" : "=r"(blank) : "r"(i));
        p = lines;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            ++i;
            ++p;
        } while (i < 12);
    }
#undef WRITE_CORNER
#undef WRITE_V
#undef WRITE_H
#undef BIND
}

void iDrawCrossbowCursor(uint8_t *iface, int32_t *scr, int32_t unused, int32_t size)
{

    auto inline int32_t sfDcMax(int32_t a, int32_t b);
    inline int32_t sfDcMax(int32_t a, int32_t b)
    {
        return a > b ? a : b;
    }

    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1; } SfDcF;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col0; uint32_t xy0; uint32_t col1; uint32_t xy1; } SfDcG;
    extern int32_t gInfraredMode;
    SfDcF *t = (SfDcF *)(iface + HUD_OFFSET(3272));
    SfDcG *p = (SfDcG *)(iface + HUD_OFFSET(5192));
    int32_t i;
    int32_t d;
    int32_t r;
    int32_t a;
    int32_t x;
    int32_t y;
    uint32_t xy;
    int32_t sz;
    uint8_t b;

    for (i = 11; i >= 4; i--) {
        t[i].xy0 = t[i - 4].xy0;
        t[i].xy1 = t[i - 4].xy1;
        t[i].col = ((t[i - 4].col >> 1) & 0x7F7F7F) | 0x40000000;
        t[i].size = t[i - 4].size + 4;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    for (i = 3; i >= 0; i--) {
        t[i].xy0 = p[i].xy0;
        t[i].xy1 = p[i].xy1;
        t[i].size = p[i].size + 4;
        t[i].col = (p[i].col1 & 0xFFFFFF) | 0x40000000;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    if (scr[2] > 0 && *(int32_t *)(iface + 84) >= 0) {
        d = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 224) + 4);
        if (scr[2] <= d)
            r = 12;
        else if (scr[2] >= d * 2)
            r = 8;
        else {
            r = d * 12 / scr[2];
            r = sfDcMax(r, 8);
        }
        sz = (scr[2] >> 3) + size - 18;
        xy = *(uint16_t *)&scr[0] | (*(uint16_t *)&scr[1] << 16);
        sz = sz < 0 ? 0 : sz;
        for (i = 0; i < 4; i++) {
            a = rand() & 0xFFF;
            x = rcos(a) * r / 16384;
            y = rsin(a) * r / 20480;
            p[i].xy0 = xy;
            p[i].xy1 = (uint16_t)(scr[0] + x) | ((scr[1] + y) << 16);
            a = rand() & 31;
            if (gInfraredMode == 0) {
                p[i].col0 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0xE0) | 0x50000000;
                p[i].col1 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0x80);
            } else {
                b = a + 16;
                p[i].col0 = (b << 16) | (((a + 0xE0) & 0xFF) << 8) | b | 0x50000000;
                p[i].col1 = (b << 16) | (((a + 0x80) & 0xFF) << 8) | b;
            }
            p[i].size = sz;
            ((uint8_t *)&p[i].col0)[3] |= 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            p[i].xy1 = 0x04000400;
            p[i].xy0 = 0x04000400;
        }
    }
}

void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, int32_t *dir, int32_t unused, int32_t size)
{
    typedef struct { int32_t x, y, z, pad; } SfGcVec;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1, xy2; } SfGcPoly;
    extern SfGcVec D_8010A5D4;
    extern SfGcVec D_8010A5E4;
    extern uint32_t sfGcTick __asm__("gSystemTick");
    extern void sfSetupW2S(int32_t *m) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfW2S(int32_t *in, SfGcVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfOuter12(int32_t *a, SfGcVec *b, SfGcVec *out) __asm__("OuterProduct12");
    uint8_t *p = iface + HUD_OFFSET(4968);
    uint8_t *q;
    SfGcVec pt;
    SfGcVec u;
    SfGcVec v;
    int32_t c;
    int32_t i;
    int32_t a;
    int32_t r;
    uint32_t xy;

    sfSetupW2S(**(int32_t ***)(*(uint8_t **)(iface + 32) + 224));
    sfW2S(pos, &pt);
    if (pt.z > 0) {
        size = (pt.z >> 3) + size - 18;
        size = size < 0 ? 0 : size;
        r = rand() & 31;
        xy = (uint16_t)pt.x | (-pt.y << 16);
        for (i = 0; i < 4; i++) {
            q = p + i * 28;
            {
            uint32_t a0 = *(uint32_t *)(q + 16);
            uint32_t a1 = *(uint32_t *)(q + 20);
            uint32_t a2 = *(uint32_t *)(q + 24);
            uint16_t a3 = *(uint16_t *)(q + 4);

            *(uint32_t *)(q + 16) = xy;
            *(uint32_t *)(q + 12) = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x20000000;
            *(uint16_t *)(q + 4) = size;
            *(uint32_t *)(q + 128) = a0;
            *(uint32_t *)(q + 132) = a1;
            *(uint32_t *)(q + 136) = a2;
            *(uint16_t *)(q + 116) = a3;
            }
        }
        if (__builtin_abs(dir[0]) >= 2909)
            sfOuter12(dir, &D_8010A5D4, &u);
        else
            sfOuter12(dir, &D_8010A5E4, &u);
        sfOuter12(dir, &u, &v);
        u.x = EGSMathFIXMul(u.x, 64);
        u.y = EGSMathFIXMul(u.y, 64);
        u.z = EGSMathFIXMul(u.z, 64);
        v.x = EGSMathFIXMul(v.x, 64);
        v.y = EGSMathFIXMul(v.y, 64);
        v.z = EGSMathFIXMul(v.z, 64);
        a = (sfGcTick << 6) & 0xfff;
        for (i = 0; i < 4; i++) {
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy1 = (uint16_t)pt.x | (-pt.y << 16);
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy2 = (uint16_t)pt.x | (-pt.y << 16);
        }
    } else {
        for (i = 0; i < 12; i++) {
            q = p + i * 28;
            *(uint32_t *)(q + 24) = 0x04000400;
            *(uint32_t *)(q + 20) = 0x04000400;
            *(uint32_t *)(q + 16) = 0x04000400;
        }
    }
}

void iDrawGrenadeArc(uint8_t *iface, int32_t *origin, int32_t *target, int32_t *vel)
{
    extern void EGSDisplayTransformWorldToScreen(int32_t *in, int32_t *out);
    uint8_t *prim = iface + HUD_OFFSET(3272);
    int32_t cur[3];
    int32_t pt[3];
    int32_t scr[3];
    int32_t m[3];
    int32_t d[3];
    int32_t phase;
    int32_t z;
    int16_t depth;

    if (origin != 0 && target != 0 && vel != 0) {
        cur[0] = origin[0] << 12;
        cur[1] = origin[1] << 12;
        cur[2] = origin[2] << 12;
        phase = gSystemTick[0] & 3;
        while ((vel[1] > 0 || pt[1] > target[1]) && prim < iface + HUD_OFFSET(4112)) {
            d[0] = vel[0] / 4;
            d[1] = vel[1] / 4;
            d[2] = vel[2] / 4;
            m[0] = d[0] * phase;
            m[1] = d[1] * phase;
            m[2] = d[2] * phase;
            pt[0] = (cur[0] + m[0]) / 4096;
            pt[1] = (cur[1] + m[1]) / 4096;
            pt[2] = (cur[2] + m[2]) / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 16) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = scr[2];
            pt[0] += d[0] / 4096;
            pt[1] += d[1] / 4096;
            pt[2] += d[2] / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 20) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = ((z + scr[2]) / 2 >> 3) - 18;
            depth = z;
            if (z < 0)
                depth = 0;
            *(int16_t *)(prim + 4) = depth;
            cur[0] += vel[0];
            cur[1] += vel[1];
            cur[2] += vel[2];
            prim += 24;
            vel[1] -= 10518;
        }
    }
    for (; prim < iface + HUD_OFFSET(4136); prim += 24) {
        *(uint32_t *)(prim + 20) = 0x04000400;
        *(uint32_t *)(prim + 16) = 0x04000400;
    }
}

void iConstrainTargetPos(uint8_t *player, int32_t *pos)
{
    extern int32_t SquareRoot0(int32_t value);
    int32_t dx = pos[0] - *(int32_t *)(player + HUD_OFFSET(5304));
    int32_t dy = pos[1] - *(int32_t *)(player + HUD_OFFSET(5308));
    int32_t dz = pos[2] - *(int32_t *)(player + HUD_OFFSET(5312));
    int32_t len = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (len > 320) {
        dx = (dx * 320) / len;
        dy = (dy * 320) / len;
        dz = (dz * 320) / len;
        pos[0] = *(int32_t *)(player + HUD_OFFSET(5304)) + dx;
        pos[1] = *(int32_t *)(player + HUD_OFFSET(5308)) + dy;
        pos[2] = *(int32_t *)(player + HUD_OFFSET(5312)) + dz;
    }
}

void iPlaceTargetCursor(uint8_t *iface)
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
    extern void iConstrainTargetPos(uint8_t *iface, int32_t *pos);
    extern void iDeleteTargetCursor(uint8_t *iface);
    extern int iAddTargetCursor(uint8_t *iface, int type);
    extern int iModifyTargetAnimateFactor(uint8_t *iface, int delta);
    extern void iGetTargetCursorPosition(uint8_t *gobj, int32_t *pos);
    extern int32_t *SniperGetTarget(uint8_t *player, int32_t *index);
    extern void EGSDisplayTransformWorldPointToScreen(int32_t *in, uint8_t *camera, int32_t *out);
    extern void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int locked);
    extern void iDrawSniperCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawCrossbowCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, uint8_t *model, int locked, int sort);
    extern void PlayerDetermineGrenadeInitialConditions(uint8_t *player, int32_t *vel, int32_t *start);
    extern void iDrawGrenadeArc(uint8_t *iface, int32_t *vel, int32_t *pos, int32_t *start);
    uint8_t *gobj = *(uint8_t **)(iface + 32);
    uint8_t *player = *(uint8_t **)gobj;
    uint8_t *camera = **(uint8_t ***)(gobj + 224);
    int32_t pos[3];
    int32_t target;
    int scoped;
    int type;
    int locked;
    int cur;
    int sort;

    scoped = 0;
    if (*(*(uint8_t **)(player + 32) + 1352) != 0) {
        int16_t *model = *(int16_t **)(player + 20);
        if (*model >= 0 && (!gMultiPlayerFlag || (*(uint32_t *)model & 0x800000)))
            scoped = 1;
    }
    type = 0;
    if ((uint8_t)SniperModeHasCursor((const SfSniperOwner *)player)) {
        uint8_t *obj = *(uint8_t **)(player + 16);
        if (obj[12] != 8 || (BIT_ARRAY_TEST(obj, 21) && (uint32_t)(*(int32_t *)(*(uint8_t **)(player + 32) + 204) - 22) >= 2))
            type = 1;
    }
    locked = 0;
    cur = *(int32_t *)(iface + HUD_OFFSET(5316));
    target = -1;
    if ((scoped || type) && *(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0) {
        if (scoped) {
            type = 1;
        } else {
            switch (*(uint32_t *)(*(uint8_t **)(player + 32) + 204)) {
            case 17:
                type = 3;
                break;
            case 22:
            case 23:
                type = 4;
                break;
            default:
                type = 2;
                break;
            }
        }
        if (cur != type) {
            if (cur != 0)
                iDeleteTargetCursor(iface);
            if (!iAddTargetCursor(iface, type))
                type = 0;
            cur = type;
        }
        if (cur != 0) {
            iModifyTargetAnimateFactor(iface, 1);
            if (scoped) {
                iGetTargetCursorPosition(*(uint8_t **)(iface + 32), pos);
            } else {
                int32_t *p = SniperGetTarget(player, &target);
                pos[0] = p[0];
                pos[1] = p[1];
                pos[2] = p[2];
            }
            if (scoped && *(int32_t *)(iface + 84) > 0)
                iConstrainTargetPos(iface, pos);
            if ((uint32_t)(pos[0] - *(int32_t *)(iface + HUD_OFFSET(5304)) + 16) < 33 &&
                (uint32_t)(pos[1] - *(int32_t *)(iface + HUD_OFFSET(5308)) + 16) < 33 &&
                (uint32_t)(pos[2] - *(int32_t *)(iface + HUD_OFFSET(5312)) + 16) < 33) {
                if (*(int32_t *)(iface + 84) < 4)
                    locked = 1;
            } else {
                *(int32_t *)(iface + HUD_OFFSET(5304)) = pos[0];
                *(int32_t *)(iface + HUD_OFFSET(5308)) = pos[1];
                *(int32_t *)(iface + HUD_OFFSET(5312)) = pos[2];
                locked = 1;
            }
        }
    } else {
        if (iModifyTargetAnimateFactor(iface, -1) < 0)
            return;
        pos[0] = *(int32_t *)(iface + HUD_OFFSET(5304));
        pos[1] = *(int32_t *)(iface + HUD_OFFSET(5308));
        pos[2] = *(int32_t *)(iface + HUD_OFFSET(5312));
        locked = 1;
    }
    if (cur != 4) {
        EGSDisplayTransformWorldPointToScreen(pos, camera, pos);
        pos[1] = -pos[1];
    }
    if (cur == 0)
        return;
    if (cur == 1) {
        iDrawTargetCursor(iface, pos, locked);
        return;
    }
    if (target >= 0)
        sort = (int16_t)EGSDisplayHMDSortOffset(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 224), *(uint8_t **)((uint8_t *)gGobjArray[target] + 8));
    else
        sort = 0;
    switch (cur) {
    case 0:
    case 1:
        break;
    case 2:
        iDrawSniperCursor(iface, pos, locked, sort);
        break;
    case 3:
        iDrawCrossbowCursor(iface, pos, locked, sort);
        break;
    case 4:
        iDrawGrenadeCursor(iface, pos, *(uint8_t **)(player + 20) + 108, locked, sort);
        if (!(*(uint32_t *)(*(uint8_t **)(iface + 32) + 52) & 1)) {
            int32_t vel[4];
            int32_t start[4];

            PlayerDetermineGrenadeInitialConditions(player, vel, start);
            iDrawGrenadeArc(iface, vel, pos, start);
        } else {
            iDrawGrenadeArc(iface, 0, 0, 0);
        }
        break;
    }
#undef BIT_ARRAY_TEST
}

void InterfaceUpdate(void)
{
    extern uint8_t *gInterface[];
    extern void iPlaceTargetCursor(uint8_t *iface);
    extern void iInterfaceUpdateRadar(uint8_t *iface);
    extern void WeaponUpdate(uint8_t *gobj);
    extern void iInterfaceCountdownUpdate_l(uint8_t *iface) __asm__("iInterfaceCountdownUpdate");
    extern void iInterfaceUpdateMarkers(uint8_t *iface);
    extern void InterfaceAnimate(uint8_t *iface);
    extern void iInterfaceDoScope(uint8_t *iface);
    extern void InterfaceSetSniperDoodads_l(uint8_t *iface) __asm__("InterfaceSetSniperDoodads");
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t i;

    for (i = 0; i < 2; i++) {
        uint8_t *iface = gInterface[i];
        uint8_t *owner;

        if (iface == 0)
            continue;
        owner = **(uint8_t ***)(iface + 32);
        if (*(int32_t *)(iface + 100) == 1)
            iPlaceTargetCursor(iface);
        if (*(int32_t *)(iface + HUD_OFFSET(2316)) != 0)
            iInterfaceUpdateRadar(iface);
        if (*(int32_t *)(iface + 32) != 0 && owner != 0)
            WeaponUpdate(owner);
        if (*(int32_t *)(iface + HUD_OFFSET(3156)) != 0)
            iInterfaceCountdownUpdate_l(iface);
        if (*(int32_t *)(iface + HUD_OFFSET(736)) != 0)
            iInterfaceUpdateMarkers(iface);
        if (*(int32_t *)(iface + 104) != 0) {
            InterfaceAnimate(iface);
            continue;
        }
        switch (*(int32_t *)(iface + 100)) {
        case 0:
        case 13:
            break;
        case 4:
            iInterfaceDoScope(iface);
            InterfaceSetSniperDoodads_l(iface);
            break;
        case 5:
            break;
        case 6:
            InterfaceSetSniperDoodads_l(iface);
            break;
        }
        if (*(int32_t *)(iface + 32) != 0)
            iInterfaceUpdateBars(iface);
    }
}

void iInterfaceCountdownDisplay(uint8_t *iface)
{
    extern void iInterfaceCountdownGenerateString(uint8_t *iface, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, uint8_t *owner, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, uint8_t r, uint8_t g, uint8_t b);
    extern uint8_t sf_interface_ir_color_8011f12c[3];
    char text[16];
    uint8_t *cd;

    iInterfaceCountdownGenerateString(iface, text);
    cd = iface + HUD_OFFSET(2948);
    if (*(int32_t *)(iface + HUD_OFFSET(3140)) != -1) {
        *(int32_t *)(iface + HUD_OFFSET(3140)) = TextReplaceString(*(int32_t *)(iface + HUD_OFFSET(3140)), text);
    } else {
        *(int32_t *)(iface + HUD_OFFSET(3140)) = TextAddPersistentString(text, cd, 400, 400);
        TextSetStringJustification(*(int32_t *)(iface + HUD_OFFSET(3140)), 0);
    }
    if (*(uint32_t *)(cd + 196) >= 1200) {
        if (*(int32_t *)(cd + 212) != 2) {
            *(int32_t *)(cd + 212) = 2;
            if (*(int32_t *)(iface + 96) == 1)
                TextSetStringIntensity(*(int32_t *)(cd + 192), sf_interface_ir_color_8011f12c[0] + 20,
                                       sf_interface_ir_color_8011f12c[1] + 30, sf_interface_ir_color_8011f12c[2] + 40);
            else
                TextSetStringIntensity(*(int32_t *)(cd + 192), iface[HUD_OFFSET(3172)], iface[HUD_OFFSET(3173)], iface[HUD_OFFSET(3174)]);
        }
    } else if (*(int32_t *)(cd + 212) != 0) {
        *(int32_t *)(cd + 212) = 0;
        TextSetStringIntensity(*(int32_t *)(cd + 192), 192, 80, 96);
    }
}

void iInterfaceCountdownPlace(uint8_t *iface)
{
    auto inline int32_t scale(int32_t a, int32_t b);
    inline int32_t scale(int32_t a, int32_t b)
    {
        /* Register hint: retail keeps the scaled slide in v1. */
        register int32_t p __asm__("$3") = a * b;
        return p / 12 - 30;
    }
    int32_t pos = *(int32_t *)(iface + HUD_OFFSET(0x2E4));
    int32_t x = (pos & 0xFFFF) + *(int32_t *)(iface + 4);
    TextMoveString(*(int32_t *)(iface + HUD_OFFSET(0xC44)), x,
                   (pos >> 16) + scale(12 - *(int32_t *)(iface + 0x28), 68) + *(int32_t *)(iface + 8));
}

void iInterfaceCountdownUpdate(uint8_t *iface)
{
    extern void iInterfaceCountdownDisplay(uint8_t *iface);
    extern void iInterfaceCountdownPlace(uint8_t *iface);
    uint8_t *cd = iface + HUD_OFFSET(2948);
    int created = *(int32_t *)(iface + HUD_OFFSET(3140)) != -1;

    if (*(uint32_t *)(iface + HUD_OFFSET(3148)) >= *(uint32_t *)(iface + HUD_OFFSET(3144))) {
        if (*(SfAddress *)(iface + HUD_OFFSET(3152)) != 0) {
            EGSDisplayQueueInterrupt(*(SfAddress *)(iface + HUD_OFFSET(3152)), 1, 0);
            *(SfAddress *)(iface + HUD_OFFSET(3152)) = 0;
        }
        *(int32_t *)(iface + HUD_OFFSET(3156)) = 0;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1B0000, 0, 0, 0);
    } else if (!((0xF81 >> *(int32_t *)(iface + 96)) & 1)) {
        *(int32_t *)(iface + HUD_OFFSET(3144)) = *(int32_t *)(iface + HUD_OFFSET(3144)) - 1;
        iInterfaceCountdownDisplay(iface);
    }
    if (!created && *(int32_t *)(cd + 192) != -1 && *(int32_t *)(iface + 40) >= 0)
        iInterfaceCountdownPlace(iface);
}

void iInterfaceCountdownGenerateString(uint8_t *iface, char *buf)
{
    extern char *gStringTable[];
    extern int rand(void);
    extern int sprintf(char *, const char *, ...);
    int min, sec, hund;

    if (*(int32_t *)(iface + HUD_OFFSET(3144)) > 0) {
        min = *(int32_t *)(iface + HUD_OFFSET(3144)) / 1200;
        hund = *(int32_t *)(iface + HUD_OFFSET(3144)) - min * 1200;
        sec = hund / 20;
        hund = (hund - sec * 20) * 5 + rand() % 5;
    } else {
        min = 0;
        sec = 0;
        hund = 0;
    }
    sprintf(buf, gStringTable[13], min, sec, hund);
}

void InterfaceStartCountdown(uint8_t *iface, int16_t x, int16_t y, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void iInterfaceCountdownUpdate(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceStartCountdown(gInterface[i], x, y, time);
            }
        }
    } else {
        *(int32_t *)(iface + HUD_OFFSET(3144)) = x * 20 + 1;
        *(int32_t *)(iface + HUD_OFFSET(3148)) = y * 20;
        *(int32_t *)(iface + HUD_OFFSET(3160)) = 3;
        *(int32_t *)(iface + HUD_OFFSET(3152)) = time;
        *(int32_t *)(iface + HUD_OFFSET(3156)) = 1;
        iInterfaceCountdownUpdate(iface);
    }
}

void InterfaceCountdownAbort(char *iface)
{
    extern char *gInterface[];
    extern int TextIsStringShowing(int);
    extern void TextRemoveString(int);
    int i;
    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceCountdownAbort(gInterface[i]);
        }
        return;
    }
    if (TextIsStringShowing(*(int *)(iface + HUD_OFFSET(0xc44))))
        TextRemoveString(*(int *)(iface + HUD_OFFSET(0xc44)));
    *(int *)(iface + HUD_OFFSET(0xc44)) = -1;
    *(int *)(iface + HUD_OFFSET(0xc48)) = -1;
    *(int *)(iface + HUD_OFFSET(0xc4c)) = -1;
    *(int *)(iface + HUD_OFFSET(0xc50)) = 0;
    *(int *)(iface + HUD_OFFSET(0xc54)) = 0;
}

void InterfaceCountdownReset(uint8_t *iface, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void InterfaceCountdownAbort(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                InterfaceCountdownReset(gInterface[i], time);
        }
    } else if (time < 0) {
        InterfaceCountdownAbort(iface);
    } else {
        *(int32_t *)(iface + HUD_OFFSET(3144)) = time;
    }
}

int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + HUD_OFFSET(3144));
    *seconds = *(int32_t *)(iface + HUD_OFFSET(3148));
    return *(int32_t *)(iface + HUD_OFFSET(3156));
}

void iInterfaceWeaponPlace(uint8_t *iface)
{
    extern uint8_t gWeaponInfo[];
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t n = *(uint16_t *)(gWeaponInfo + *(int32_t *)(iface + HUD_OFFSET(2600)) * 36 + 8);
    int32_t k = *(int32_t *)(iface + 40);
    int32_t x = 400;
    int32_t y;
    int32_t ox, oy;

    if (n > 0 && k > 0) {
        struct { int32_t pad; int16_t x; int16_t y; uint16_t w; uint8_t rest[34]; } *spr = (void *)(iface + HUD_OFFSET(2604));
        int32_t width;
        k = 12 - k;
        width = spr[n - 1].w + (spr[n - 1].x - spr[0].x);
        if (k != 0) {
            x = ((width + 22) * k) / 12;
            x += *(int32_t *)(iface + 20) - width / 2;
        } else {
            x = *(int32_t *)(iface + 20) - width / 2;
        }
    }
    y = *(int32_t *)(iface + 24);
    y -= 10;
    SpriteSetMultiXY((SfSpriteMulti *)(iface + HUD_OFFSET(2736)), x, y);
    ox = *(int32_t *)(iface + 4) - 18;
    oy = *(int32_t *)(iface + 8) + 3;
    TextMoveString_l(*(int32_t *)(iface + HUD_OFFSET(2844)), x + ox, y + oy);
}

void InterfaceWeaponDisplayUpdate(uint8_t *iface)
{
    extern void WeaponMakeRoundsString(int32_t owner, int32_t weapon, char *buf);
    extern int32_t TextReplaceString(int32_t handle, char *text);
    char buf[16];
    uint8_t *info = *(uint8_t **)(iface + 32);
    int32_t handle = *(int32_t *)(iface + HUD_OFFSET(2844));

    WeaponMakeRoundsString(*(int32_t *)info, *(int32_t *)(info + 204), buf);
    handle = TextReplaceString(handle, buf);
    *(int32_t *)(iface + HUD_OFFSET(2844)) = handle;
}

void InterfaceWeaponChange(char *iface)
{
    extern void SpriteHideMulti(int, char *);
    extern struct { char pad[8]; unsigned short count; unsigned short sprite; char pad2[24]; } gWeaponInfo[];
    extern void SpriteGetMulti(int, int, char *);
    extern void SpriteRecenterMulti(char *);
    extern void SpriteShowMulti(int, char *);
    extern void InterfaceWeaponDisplayUpdate(char *);
    extern void iInterfaceWeaponPlace(char *);
    char *multi = iface + HUD_OFFSET(0xab0);
    int weapon;
    unsigned short count;
    SpriteHideMulti(*(int *)(iface + 0x1c), multi);
    weapon = *(int *)(*(char **)(iface + 0x20) + 0xcc);
    *(int *)(iface + HUD_OFFSET(0xa28)) = weapon;
    count = gWeaponInfo[weapon].count;
    SpriteGetMulti(gWeaponInfo[weapon].sprite, count, iface + HUD_OFFSET(0xa2c));
    *(int *)(iface + HUD_OFFSET(0xab4)) = count;
    SpriteRecenterMulti(multi);
    SpriteShowMulti(*(int *)(iface + 0x1c), multi);
    InterfaceWeaponDisplayUpdate(iface);
    iInterfaceWeaponPlace(iface);
}

void iMakeWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[36]; int32_t a; int32_t b; } SpriteTemp;
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    typedef struct { uint16_t count; uint16_t id; uint8_t pad[32]; } WeaponSpriteInfo;
    extern WeaponSpriteInfo gWeaponSpriteInfo[];
    extern int WeaponGetPreviousID(int owner, int weapon);
    extern int WeaponGetNextID(int owner, int weapon);
    extern SpriteTemp *SpriteGetTemporary_l(int count) __asm__("SpriteGetTemporary");
    extern void SpriteGetMulti_l(int id, int count, SpriteTemp *sprites) __asm__("SpriteGetMulti");
    extern void SpriteCreateMulti_l(MenuSprite *sprite, int count, SpriteTemp *sprites) __asm__("SpriteCreateMulti");
    extern void SpriteShowMulti_l(void *display, MenuSprite *sprite) __asm__("SpriteShowMulti");
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + HUD_OFFSET(2600));
    uint8_t *info = *(uint8_t **)(iface + 32);
    int owner = *(int32_t *)info;
    int weapon = *(int32_t *)(info + 204);
    int i;
    int x;

    for (i = 2; i != -1; i--)
        weapon = WeaponGetPreviousID(owner, weapon);
    for (i = 0, x = -288; i < 7; i++, x += 96) {
        int count = gWeaponSpriteInfo[weapon].count;
        SpriteTemp *sprites = SpriteGetTemporary_l(count);
        int j;
        SpriteGetMulti_l(gWeaponSpriteInfo[weapon].id, count, sprites);
        for (j = 0; j < count; j++) {
            sprites[j].a = 0;
            sprites[j].b = 0;
        }
        SpriteCreateMulti_l(&menu->items[i], j, sprites);
        SpriteShowMulti_l(*(void **)(iface + 28), &menu->items[i]);
        SpriteSetMultiXY_l(&menu->items[i], x, *(int32_t *)(iface + 16) + 20);
        weapon = WeaponGetNextID(owner, weapon);
    }
}

void iDestroyWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void SpriteHideMulti(void *display, MenuSprite *sprite);
    extern void SpriteDisposeTemporary(void *temp);
    extern void SpriteDestroyMulti_l(MenuSprite *sprite) __asm__("SpriteDestroyMulti");
    WeaponMenu *menu = (WeaponMenu *)(iface + HUD_OFFSET(2600));
    int i;

    for (i = 0; i < 7; i++) {
        MenuSprite *s = &menu->items[i];
        SpriteHideMulti(*(void **)(iface + 28), s);
        SpriteDisposeTemporary(s->temp);
        SpriteDestroyMulti_l(s);
    }
}

void iRotateWeaponMenu(uint8_t *iface, int rot)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + HUD_OFFSET(2600));
    int i;

    iDestroyWeaponMenuSprites(iface);
    iMakeWeaponMenuSprites(iface);
    for (i = 0; i < 7; i++) {
        int slot = i - 3;
        SpriteSetMultiXY_l(&menu->items[i], (slot + rot) * 96, *(int32_t *)(iface + 16) + 20);
    }
}

void InterfaceWeaponSelect(uint8_t *iface, int32_t open, int32_t dir)
{
    typedef struct { int16_t x; uint8_t rest[10]; } Spr;
    extern uint8_t D_8011F144[4];
    extern int32_t JoystickSetMode(uint8_t *joy, int32_t mode);
    extern void WeaponSelect(uint8_t *gobj, int32_t mode, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(uint8_t *iface);
    extern void SpriteHideMulti(uint8_t *display, uint8_t *multi);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iRotateWeaponMenu(uint8_t *iface, int32_t dir);
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iDeleteDoodads(uint8_t *iface);
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void InterfaceWeaponChange(uint8_t *iface);
    uint8_t *gobj = **(uint8_t ***)(iface + 0x20);
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC);
    uint8_t *m = iface + HUD_OFFSET(0xA28);
    int32_t state;
    int32_t d;
    int32_t n;
    int32_t weapon;
    int32_t ok;

    if ((int32_t)WeaponNumAvailable(gobj) < 2)
        return;
    if ((uint8_t)open && (*(int32_t *)(iface + HUD_OFFSET(0xB20)) == -5 ||
                          *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC) + 8) != 6))
        *(int32_t *)(iface + HUD_OFFSET(0xB78)) = JoystickSetMode(joy, 6);
    if (*(int32_t *)(m + 0xF8) <= 0) {
        if (*(int32_t *)(iface + HUD_OFFSET(0xCC8))) {
            ok = 1;
            goto have;
        }
        if (*(int32_t *)(iface + HUD_OFFSET(0x1028))) {
            ok = 1;
            goto have;
        }
    }
    ok = *(int32_t *)(iface + 0x64) != 1;
have:
    if (ok) {
        state = *(int32_t *)(m + 0xF8);
        if (state <= 0) {
            if (!(uint8_t)open) {
            if (state < -4)
                return;
            WeaponSelect(gobj, 35, 0);
            *(int32_t *)m = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            InterfaceWeaponDisplayUpdate(iface);
            *(int32_t *)(m + 0xF8) = -5;
            if (*(int32_t *)(m + 0x150) != 6)
                *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
            return;
            }
            if (state < 0)
                *(int32_t *)(m + 0xF8) = state + 1;
            return;
        }
        open = 0;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state >= 0) {
        if ((uint8_t)open) {
            if (state == 0) {
                EGSDisplayBuildLineF(iface + HUD_OFFSET(0xCC8), 0x808080, ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xC8);
                EGSDisplayBuildLineF(iface + HUD_OFFSET(0xCE0), 0x808080, ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + HUD_OFFSET(0xCC8));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + HUD_OFFSET(0xCE0));
                EGSDisplayBuildPoly4F(iface + HUD_OFFSET(0x1028), 0x503028, ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xC8,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xC8);
                EGSDisplayBuildPoly4F(iface + HUD_OFFSET(0x1048), 0x503028, ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0x30,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0x30);
                iface[HUD_OFFSET(0x1037)] |= 2;
                iface[HUD_OFFSET(0x1057)] |= 2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + HUD_OFFSET(0x1028));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + HUD_OFFSET(0x1048));
                SpriteHideMulti(*(uint8_t **)(iface + 0x1C), iface + HUD_OFFSET(0xAB0));
                iMakeWeaponMenuSprites(iface);
                *(int32_t *)(m + 0xF4) = TextReplaceString(*(int32_t *)(m + 0xF4), D_8011F144);
            }
            if (*(int16_t *)(m + 0x120) != 0) {
                d = *(int16_t *)(m + 0x120);
                if ((uint32_t)(d + 32) > 64)
                    d >>= 2;
                else
                    d >>= 1;
                if (d == 0) {
                    d = -1;
                    if (*(int16_t *)(m + 0x120) > 0)
                        d = 1;
                }
                for (n = 0; n < 7; n++)
                    SpriteSetMultiXY((SfSpriteMulti *)(m + 0xFC + n * 12), ((Spr *)(m + 0xFC))[n].x - d,
                                     *(int32_t *)(iface + 0x10) + 20);
            }
            if (dir != 0) {
                for (n = dir; n > 0; n--)
                    WeaponSelect(gobj, 35, 1);
                for (; n < 0; n++)
                    WeaponSelect(gobj, 36, 1);
                iRotateWeaponMenu(iface, dir);
            }
        } else if (state > 0) {
            iDestroyWeaponMenuSprites(iface);
            iDeleteDoodads(iface);
        }
    }
    if ((uint8_t)open) {
        *(int32_t *)(m + 0xF8) += 1;
        return;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state < -4)
        return;
    if (state < 2) {
        WeaponSelect(gobj, 35, 0);
    } else {
        weapon = *(int32_t *)(*(uint8_t **)(iface + 0x20) + 0xCC);
        if (weapon != *(int32_t *)m) {
            WeaponReload(gobj, weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 38);
        }
    }
    *(int32_t *)(m + 0xF8) = -5;
    InterfaceWeaponChange(iface);
    if (*(int32_t *)(m + 0x150) != 6)
        *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
}

typedef struct SfRgBox { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy[4]; } SfRgBox; typedef struct SfRgTri { int32_t link; int32_t unk04; uint32_t tag; uint32_t rgb0; uint32_t xy0; uint32_t rgb1; uint32_t xy1; uint32_t rgb2; uint32_t xy2; } SfRgTri; typedef struct SfRgLine { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy0, xy1; } SfRgLine; static inline uint32_t AddXY(uint32_t a, uint32_t b) { /* FORCED: address_taken_param_view - halfword adds through (int16_t *) views of the by-value words (a struct view gives 19 differing lines) */ ((int16_t *)&a)[0] += ((int16_t *)&b)[0]; ((int16_t *)&a)[1] += ((int16_t *)&b)[1]; return a; } int32_t iAnimateRegular(uint8_t *iface, uint8_t show)
{
    /* FORCED: the delete loop is a goto loop (a for/while loop lets loop.c reduce the offset to a pointer giv; retail keeps n and offset bivs with addu a1,s4,s0), and the zero clamp of length is spelled as a block-local t/mask/and (every if/?:/MAX form folds to MAX and branches; retail has slt/negu/and) */
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define UWORD(p, n) (*(uint32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    extern void iDeleteTargetCursor(uint8_t *iface);
    extern int32_t iModifyAnimateFactor(uint8_t show, int32_t *factor);
    extern void InterfaceWeaponSelect(uint8_t *iface, int32_t a, int32_t b);
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern uint8_t *iCreateLines(uint8_t *lines, int32_t count, uint32_t color, int32_t flag, uint8_t *display);
    extern void iInterfaceWeaponPlace(uint8_t *iface);
    extern void iInterfaceCountdownPlace(uint8_t *iface);
    uint32_t center;
    int32_t step, w, h, length, n;
    uint8_t *lines;
    SfRgBox *box;
    SfRgTri *tri;
    SfRgLine *line;

    if (!((3969 >> WORD(iface, 96)) & 1) && !show) {
        iDeleteTargetCursor(iface);
        show = 1;
    }
    if (WORD(iface, 40) < 0 && (WORD(iface, 80) > 0 || WORD(iface, 76) > 0))
        return WORD(iface, 96) == 1;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 40)))
        return 0;
    step = WORD(iface, 40);
    lines = iface + HUD_OFFSET(3164);
    if (!show) {
        InterfaceWeaponSelect(iface, 0, 0);
        if (step < 0) {
            if (!gMultiPlayerFlag)
                iInterfaceRadarDeactivate(iface);
            {
                int32_t offset;
                uint8_t *p;

                /* FORCED: goto loop (see above) */
                n = 0;
                offset = 12;
            next:
                p = lines + offset;
                if (WORD(p, 0))
                    EGSDisplayDeletePoly(UWORD(iface, 28), p);
                n++;
                offset += 24;
                if (n < 4)
                    goto next;
            }
            return 0;
        }
        iDeleteTargetCursor(iface);
    } else if (step == 0) {
        uint32_t x, y, temp, p0, p1, p2, p3, p4, p5, c0, c1, c2, c3, c4;

        if (!gMultiPlayerFlag)
            iInterfaceRadarActivate(iface);
        iCreateLines(iface + HUD_OFFSET(3176), 4, UWORD(iface, HUD_OFFSET(3164)), 1, *(uint8_t **)(iface + 28));
        x = UWORD(iface, 12);
        y = UWORD(iface, 16);
        temp = y + 6;
        p0 = temp << 16;
        temp = y + 10;
        p1 = temp << 16;
        temp = y + 21;
        p2 = temp << 16;
        temp = y + 25;
        p3 = temp << 16;
        temp = y + 36;
        p4 = temp << 16;
        temp = y + 40;
        x += 7;
        x = (uint16_t)x;
        c0 = x | p0;
        c1 = x | p1;
        c2 = x | p2;
        c3 = x | p3;
        c4 = x | p4;
        p5 = x | (temp << 16);
        UWORD(iface, 164) = c0;
        UWORD(iface, 160) = c0;
        UWORD(iface, 132) = c0;
        UWORD(iface, 128) = c0;
        UWORD(iface, 172) = c1;
        UWORD(iface, 168) = c1;
        UWORD(iface, 140) = c1;
        UWORD(iface, 136) = c1;
        UWORD(iface, 196) = c2;
        UWORD(iface, 192) = c2;
        UWORD(iface, 204) = c3;
        UWORD(iface, 200) = c3;
        UWORD(iface, 228) = c4;
        UWORD(iface, 224) = c4;
        UWORD(iface, 236) = p5;
        UWORD(iface, 232) = p5;
    }
    center = UWORD(iface, HUD_OFFSET(740));
    box = (SfRgBox *)(iface + HUD_OFFSET(2316));
    tri = (SfRgTri *)(iface + HUD_OFFSET(2380));
    w = step * 2;
    h = step * 20 / 12;
    box[0].xy[0] = AddXY(center, XY(-w, -h));
    box[0].xy[1] = AddXY(center, XY(w, -h));
    box[0].xy[2] = AddXY(center, XY(-w, h));
    box[0].xy[3] = AddXY(center, XY(w, h));
    tri->xy1 = AddXY(center, XY(-w, -h));
    tri->xy2 = AddXY(center, XY(w, -h));
    line = (SfRgLine *)(iface + HUD_OFFSET(2416));
    line->xy0 = AddXY(center, XY(-w, 0));
    line->xy1 = AddXY(center, XY(w - 1, 0));

    w = step * 18 / 12 * step / 12;
    h = step * 15 / 12 * step / 12;
    box[1].xy[0] = AddXY(center, XY(-w, -h));
    box[1].xy[1] = AddXY(center, XY(w, -h));
    box[1].xy[2] = AddXY(center, XY(-w, h));
    box[1].xy[3] = AddXY(center, XY(w, h));

    /* FORCED: clamp spelled as t/mask/and (see above) */
    {
        int32_t t = h - 7;
        int32_t mask = -(t > 0);

        length = t & mask;
    }
    w = length ? 9 : 0;
    for (n = 1; n < 5; n++) {
        line[n].xy0 = AddXY(center, XY((n & 1) ? w : -w, (n & 1) ? length : -length));
        line[n].xy1 = AddXY(center, XY((n & 2) ? w : -w, (n & 2) ? -length : length));
    }
    if (!gMultiPlayerFlag) {
        uint32_t x, y;
        int32_t len;

        x = UWORD(iface, 12);
        y = UWORD(iface, 16) + 6;
        UWORD(lines, 28) = XY(x, y);
        len = (step << 2) / 12 * 4 - 12;
        UWORD(lines, 32) = XY(x, y + step * 30 / 12);
        line = (SfRgLine *)(lines + 12);
        for (n = 1; n < 4; n++) {
            if (len > 0) {
                line[n].xy0 = XY(x + 1, y);
                line[n].xy1 = XY(x + len, y);
            } else {
                line[n].xy1 = 0x04000400;
                line[n].xy0 = 0x04000400;
            }
            y += 15;
        }
    }
    iInterfaceWeaponPlace(iface);
    if (WORD(iface, HUD_OFFSET(3140)) != -1)
        iInterfaceCountdownPlace(iface);
    return 1;
#undef WORD
#undef UWORD
#undef XY
}

int32_t iAnimateScopeNoZoom(uint8_t *obj, uint8_t arg1)
{
    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfLineG(uint8_t *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayBuildLineG");
    extern int32_t sfInterp(int32_t, int32_t, int32_t, int32_t) __asm__("iInterpColor");
    extern void sfDelDoodads(uint8_t *) __asm__("iDeleteDoodads");
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t a;
    int32_t d;
    int32_t x;
    int32_t color;

    base = obj + HUD_OFFSET(0xC5C);
    if (*(int32_t *)(obj + 0x2C) < 0) {
        for (i = 0; i < 2; i++) {
            if (*(int32_t *)(base + i * 0x1C + 0x7EC) != 0) {
                return *(int32_t *)(obj + 0x60) == 2;
            }
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x2C)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x2C);
    if (arg1 != 0) {
        if (level == 0) {
            color = 0x5000FF00;
            for (i = 0; i < 4; i++) {
                p = base + 0x7EC + i * 0x1C;
                sfLineG(p, color, 0x04000400, 0x04000400, 0);
                *(uint8_t *)(p + 0xF) |= 2;
                if (i == 0) {
                    *(int16_t *)(p + 6) = 1;
                }
                if (*(int32_t *)p == 0) {
                    sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
        }
    } else if (level < 0) {
        sfDelDoodads(obj);
        return 0;
    }
    if (level < 9) {
        a = *(int32_t *)(obj + 0x14) + 0x18;
        *(int32_t *)(base + 0x804) = a & 0xFFFF;
        *(int32_t *)(base + 0x820) = -a & 0xFFFF;
        d = (*(int32_t *)(obj + 0x14) + 0x1D) * level / 8;
        x = (a - d) & 0xFFFF;
        d -= a;
        d &= 0xFFFF;
        *(int32_t *)(base + 0x7FC) = x;
        *(int32_t *)(base + 0x818) = d;
        a = *(int32_t *)(obj + 0x18) + 0x14;
        *(int32_t *)(base + 0x83C) = a << 16;
        *(int32_t *)(base + 0x858) = -a << 16;
        d = (*(int32_t *)(obj + 0x18) + 0x18) * level / 8;
        x = (a - d) << 16;
        d -= a;
        d <<= 16;
        *(int32_t *)(base + 0x834) = x;
        *(int32_t *)(base + 0x850) = d;
    }
    if (level >= 8) {
        color = sfInterp(0xFF00, 0x106010, 4, level - 8);
        color |= 0x50000000;
        for (i = 0; i < 4; i++) {
            p = base + 0x7EC + i * 0x1C;
            *(int32_t *)(p + 0xC) = color;
            *(uint8_t *)(p + 0xF) |= 2;
        }
    }
    return 1;
}

int32_t iAnimateIR(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) do { if (!WORD(p, 0)) EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern int InterfaceIRView(char *, int);
    extern int32_t gInfraredMode;
    extern void iDeleteDoodads(uint8_t *);
    uint32_t shade, color;
    uint8_t *base = iface + HUD_OFFSET(3164);
    uint8_t *p;
    int32_t i, level, angle, sine, cosine, x, y, ox, oy;

    if (WORD(iface, 48) < 0) {
        for (i = 0; i < 24; ++i)
            if (WORD(base + i * 32, 972))
                return WORD(iface, 96) == 3;
        for (i = 0; i < 8; ++i)
            if (WORD(base + i * 28, 1804))
                return WORD(iface, 96) == 3;
        for (i = 0; i < 4; ++i)
            if (WORD(base + i * 28, 2028))
                return WORD(iface, 96) == 3;
    }
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 48)))
        return 0;
    level = WORD(iface, 48);
    if (show) {
        if (!level) {
            int32_t left, right, top, bottom;
            uint8_t *tri;
            for (i = 0; i < 24; ++i) {
                p = base + (972 + i * 32);
                if (i == 20)
                    HALF(p, 6) = 2;
                else if (!i)
                    HALF(p, 6) = 0;
                if (i < 20) {
                    WORD(p, 12) = 0x2840ff40;
                    HALF(p, 4) = 2;
                } else {
                    WORD(p, 12) = 0x28000000;
                    HALF(p, 4) = 7;
                }
                base[i * 32 + 987] |= 2;
                ADD(p);
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
                HALF(p, 4) = 7;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 2;
                ADD(p);
            }
            for (i = 0; i < 4; ++i) {
                p = base + (2028 + i * 28);
                WORD(p, 12) = 0x5040ff40;
                WORD(p, 20) = WORD(p, 24) = 0;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 1;
                ADD(p);
            }
            WORD(iface, 84) = gInfraredMode;
            InterfaceIRView((char *)iface, 1);
            WORD(iface, HUD_OFFSET(3160)) = 3;
            left = WORD(iface, 12) - 50;
            right = WORD(iface, 20) + 50;
            top = WORD(iface, 16) - 50;
            bottom = WORD(iface, 24) + 50;
            WORD(base, 1628) = XY(left, top);
            WORD(base, 1632) = XY(right, top);
            WORD(base, 1636) = XY(left, -70);
            WORD(base, 1640) = XY(right, -70);
            WORD(base, 1660) = XY(left, 70);
            WORD(base, 1664) = XY(right, 70);
            WORD(base, 1668) = XY(left, bottom);
            WORD(base, 1672) = XY(right, bottom);
            WORD(base, 1692) = XY(left, -70);
            WORD(base, 1696) = XY(left, 70);
            WORD(base, 1700) = XY(-120, -70);
            WORD(base, 1704) = XY(-120, 70);
            WORD(base, 1724) = XY(120, -70);
            WORD(base, 1728) = XY(120, 70);
            WORD(base, 1732) = XY(right, -70);
            WORD(base, 1736) = XY(right, 70);
            angle = 0;
            tri = base + 1804;
            ox = 120;
            oy = 60;
            for (i = 0; i < 3; ++i) {
                if (i) {
                    angle += 512;
                    sine = rsin(angle);
                    cosine = rcos(angle);
                    ox = cosine * 12 / 4096;
                    ox += 108;
                    oy = sine * 10 / 4096;
                    oy += 60;
                    WORD(tri, 24) = XY(-ox, -oy);
                    WORD(tri, 52) = XY(-ox, oy);
                    WORD(tri, 80) = XY(ox, -oy);
                    WORD(tri, 108) = XY(ox, oy);
                    tri += 112;
                }
                if (i < 2) {
                    WORD(tri, 20) = XY(-ox, -oy);
                    WORD(tri, 48) = XY(-ox, oy);
                    WORD(tri, 76) = XY(ox, -oy);
                    WORD(tri, 104) = XY(ox, oy);
                    ox = 120;
                    oy = 70;
                    WORD(tri, 16) = XY(-ox, -oy);
                    WORD(tri, 44) = XY(-ox, oy);
                    WORD(tri, 72) = XY(ox, -oy);
                    WORD(tri, 100) = XY(ox, oy);
                }
            }
        } else if (level == 12) {
            for (i = 20; i < 24; ++i) {
                p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
        InterfaceIRView((char *)iface, WORD(iface, 84));
        WORD(iface, 84) = 0;
        WORD(iface, HUD_OFFSET(3160)) = 3;
        return 0;
    }
    if (level < 12) {
        union PrimitiveColor {
            uint32_t rgb;
            uint8_t bytes[4];
        };
        color = level * 255 / 12 * level / 12;
        shade = (uint8_t)color;
        color = (shade << 16) | (shade << 8) | shade | 0x28000000;
        {
            struct Quad {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[4];
            } *prim = (struct Quad *)(base + 1612);
            for (i = 0; i < 4; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
        color = (color & 0xffffff) | 0x20000000;
        {
            struct Triangle {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[3];
            } *prim = (struct Triangle *)(base + 1804);
            for (i = 0; i < 8; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
    }
    {
        p = base + 972;
        level = level * -1024 / 12;
        sine = 0;
        cosine = 4096;
        x = 30;
        ox = 34;
        y = 0;
        oy = 0;
        for (i = 0; i <= 10; i++) {
            if (i) {
                angle = i * level / 10;
                sine = rsin(angle);
                cosine = rcos(angle);
                x = cosine * 30 / 4096;
                ox = cosine * 34 / 4096;
                y = sine * 25 / 4096;
                oy = sine * 28 / 4096;
                WORD(p, 24) = XY(x, y);
                WORD(p, 56) = XY(-x, -y);
                WORD(p, 28) = XY(ox, oy);
                WORD(p, 60) = XY(-ox, -oy);
                p += 64;
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2044) = XY(dx, dy);
                WORD(base, 2072) = XY(-dx, -dy);
            }
            if (i < 10) {
                WORD(p, 16) = XY(x, y);
                WORD(p, 48) = XY(-x, -y);
                WORD(p, 20) = XY(ox, oy);
                WORD(p, 52) = XY(-ox, -oy);
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2100) = XY(dx, dy);
                WORD(base, 2128) = XY(-dx, -dy);
            }
        }
    }
    return 1;
#undef ADD
#undef HALF
#undef WORD
#undef XY
}

int32_t iAnimateScope(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ARC(n, a)                                                                                            \
    do {                                                                                                     \
        int32_t cosine;                                                                                      \
        int32_t angle;                                                                                       \
        angle = (a);                                                                                         \
        sine = rsin(angle);                                                                                  \
        cosine = rcos(angle);                                                                                \
        WORD(poly, n) = XY((cosine * width / 4096), (sine * height / 4096));                                 \
        WORD(poly, n + 4) = XY((cosine * 350 / 4096), (sine * 200 / 4096));                                  \
    } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t scopeWindows[];
    extern const char *scopeMessages[];
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern uint8_t *iCreateLines(uint8_t *, int, unsigned int, int, uint8_t *);
    uint8_t *base = iface + HUD_OFFSET(3164);
    int32_t sx, sy;
    int32_t i, level, width, height, angle, sine, cosine, x, y, rx, ry;
    uint32_t dark, light, text;
    uint8_t *lines;

    if (WORD(iface, 52) < 0 && WORD(iface, HUD_OFFSET(4136)))
        return WORD(iface, 96) == 4;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 52)))
        return 0;
    level = WORD(iface, 52);
    sx = WORD(iface, 20) - WORD(iface, 12);
    width = sx < 240 ? sx / 2 : 120;
    sy = WORD(iface, 24) - WORD(iface, 16);
    height = sy < 180 ? sy / 2 : 90;
    if (show) {
        int32_t *slot = &scopeWindows[WORD(iface, 0)];
        if (*slot == -1) {
            int32_t window;
            int32_t left;
            int32_t top;
            left = WORD(iface, 4) + 4;
            top = WORD(iface, 8);
            window = TextAddWindow(left - width, top - 5, 100, 50);
            *slot = window;
            TextSetWindowMini(window, 1);
            TextSetWindowColor(window, 255, 174, 77);
            TextAddString(window, scopeMessages[6], 30, 0);
            TextAddString(window, scopeMessages[7], 20, 0);
            TextAddString(window, scopeMessages[8], 20, 0);
            TextAddString(window, scopeMessages[9], 25, 0);
        }
        if (!level) {
            register int priority __asm__("$23");
            uint32_t fill;
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; ++i) {
                uint8_t *p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
                *(int16_t *)(p + 4) = 7;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
            }
            i = 0;
            fill = 0x204daeff;
            priority = 7;
            for (; i < 1; ++i) {
                uint8_t *p = base + (1804 + i * 28);
                WORD(p, 12) = fill;
                *(int16_t *)(p + 4) = priority;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
                WORD(p, 16) = WORD(p, 20) = WORD(p, 24) = 0x04000400;
            }
            iCreateLines(base + 108, 21, 0x4daeff, 1, *(uint8_t **)(iface + 28));
        }
    } else {
        int32_t *slot = &scopeWindows[WORD(iface, 0)];
        if (*slot != -1) {
            TextRemoveWindowNow(*slot);
            *slot = -1;
        }
        WORD(iface, HUD_OFFSET(4984)) = WORD(iface, HUD_OFFSET(4988)) = WORD(iface, HUD_OFFSET(4992)) = 0x04000400;
        if (level < 0)
            iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x1e5080, 12, level);
    light = iInterpColor(0xe77e6b, 0x4daeff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x20d0d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);
    for (i = 0; i < 26; i++) {
        uint8_t *poly = base + (972 + i * 32);
        int32_t start = i * 12;
        if (show) {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = i * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 16) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 20) = packed;
            angle = (start + level) * 4096 / 312;
            phase = angle;
            ARC(24, phase);
        } else {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = (i + 1) * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 24) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 28) = packed;
            phase = start + 12;
            start = phase - level;
            angle = start * 4096 / 312;
            phase = angle;
            ARC(16, phase);
        }
    }
    {
        int32_t sine, cosine, angle;
        lines = base + 108;
        if (level > 4) {
            int32_t duration = 8;
            angle = level - 4 < duration ? (level - 4) * 512 / duration : 512;
        } else {
            angle = 0;
        }
        sine = rsin(angle);
        cosine = rcos(angle);
        rx = level < 4 ? level * 7 / 4 : 7;
        ry = level < 4 ? level * 6 / 4 : 6;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 16) = XY(x, y);
        WORD(lines, 40) = XY(x, -y);
        WORD(lines, 64) = XY(-x, y);
        WORD(lines, 88) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 112) = XY(x, y);
        WORD(lines, 136) = XY(x, -y);
        WORD(lines, 160) = XY(-x, y);
        WORD(lines, 184) = XY(-x, -y);
        rx = level < 4 ? level * 20 / 4 : 20;
        ry = level < 4 ? level * 20 / 4 : 20;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 20) = XY(x, y);
        WORD(lines, 44) = XY(x, -y);
        WORD(lines, 68) = XY(-x, y);
        WORD(lines, 92) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 116) = XY(x, y);
        WORD(lines, 140) = XY(x, -y);
        WORD(lines, 164) = XY(-x, y);
        WORD(lines, 188) = XY(-x, -y);
    }
    {
        uint8_t *segment = base + 300, *tick = base + 444;
        int32_t delta = level * -398 / 12;
        for (i = 0; i < 7; ++i) {
            int32_t x, y, sine;
            angle = i * delta / 6 - 170;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = (width - 10) * cosine / 4096;
            y = (height - 9) * sine / 4096;
            WORD(tick, 16) = XY(x, y);
            x = (width - 5) * cosine / 4096;
            y = (height - 4) * sine / 4096;
            angle = XY(x, y);
            WORD(tick, 20) = angle;
            tick += 24;
            if (i > 0) {
                WORD(segment, 20) = angle;
                segment += 24;
            }
            if (i < 6)
                WORD(segment, 16) = angle;
        }
    }
    return 1;
#undef ARC
#undef XY
#undef WORD
}

int32_t iAnimateBinoculars(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void TextMoveString(uint32_t, int32_t, int32_t);
    uint8_t *base = iface + HUD_OFFSET(3164);
    uint8_t *poly;
    int32_t i, rx, ry, angle;
    int32_t level, sine, cosine, x, y, outer_x, outer_y;
    uint32_t dark, light, text;

    if (WORD(iface, 60) < 0 && WORD(iface, HUD_OFFSET(4136)))
        return WORD(iface, 96) == 6;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 60)))
        return 0;
    level = WORD(iface, 60);
    if (show) {
        if (!level) {
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; i++) {
                uint8_t *poly = base + (972 + i * 32);
                WORD(poly, 12) = 0x28000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
            for (i = 0; i < 7; i++) {
                uint8_t *poly = base + (1804 + i * 28);
                WORD(poly, 12) = 0x20000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x3c3c80, 12, level);
    light = iInterpColor(0xe77e6b, 0x8080ff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x2020d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);

    /* Each arc segment has a quad and its mirror across the screen centre. */
    poly = base + 972;
    for (i = 0; i <= 13; i++) {
        angle = i * 2048 / 13 - 1024;
        rx = 150;
        ry = 165;
        rx = 230 - level * rx / 12;
        ry = 230 - level * ry / 12;
        sine = rsin(angle);
        cosine = rcos(angle);
        x = cosine * rx / 4096 + 60;
        y = sine * ry / 4096;
        angle = -2048;
        angle = -1024 - i * angle / 13;
        sine = rsin(angle);
        cosine = rcos(angle);
        outer_x = cosine * 230 / 4096;
        outer_y = sine * 230 / 4096;
        if (i) {
            WORD(poly, 24) = XY(x, y);
            WORD(poly, 28) = XY(outer_x, outer_y);
            WORD(poly, 56) = XY(-x, y);
            WORD(poly, 60) = XY(-outer_x, outer_y);
            poly += 64;
        } else {
            WORD(base, 1988) = XY(outer_x, outer_y);
            WORD(base, 1992) = XY(x, y);
            WORD(base, 1996) = XY(-x, y);
            if (WORD(iface, 84) != -1) {
                int32_t top = WORD(iface, 8) + 2;
                TextMoveString(WORD(iface, 84), WORD(iface, 4), y + top);
            }
        }
        if (i < 13) {
            WORD(poly, 16) = XY(x, y);
            WORD(poly, 20) = XY(outer_x, outer_y);
            WORD(poly, 48) = XY(-x, y);
            WORD(poly, 52) = XY(-outer_x, outer_y);
        }
    }
    {
        uint8_t *poly = base + 1804;
        int32_t x, y, angle, rx, ry, sine, cosine;

        for (i = 0; i <= 3; i++) {
            angle = 553;
            rx = 150;
            ry = 165;
            angle = i * angle / 3 + 1024;
            rx = 230 - level * rx / 12;
            ry = 230 - level * ry / 12;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = cosine * rx / 4096 + 60;
            y = sine * ry / 4096;
            if (x < 0) {
                y -= x;
                x = 0;
            }
            if (i) {
                WORD(poly, 20) = XY(x, y);
                WORD(poly, 48) = XY(-x, y);
                poly += 56;
            }
            if (i < 3) {
                WORD(poly, 16) = XY(x, y);
                WORD(poly, 44) = XY(-x, y);
                WORD(poly, 24) = 230 << 16;
                WORD(poly, 52) = 230 << 16;
            }
        }
    }
    return 1;
#undef WORD
#undef XY
}

int32_t iAnimateMenu(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) EGSDisplayAddPoly((uint8_t *)gTextCamera, (p))
#define ACTIVE(p) WORD((p), 0)
#define ENABLE(n) do { if (!ACTIVE(base + (n))) ADD(base + (n)); } while (0)
#define DISABLE(n) do { if (ACTIVE(base + (n))) EGSDisplayDeletePoly(gTextCamera, base + (n)); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void InterfaceSetupBorder(int32_t, const uint8_t *, uint8_t *, uint8_t *, const uint8_t *);
    extern void InterfaceSetupGrid(uint8_t *, int, int, int, int, int, int, int, int);
    extern void InterfaceAnimateGrid(int, int, int, uint32_t *);
    extern void InterfaceAnimateBorder(int, int, uint32_t *, uint32_t *);
    extern void iInterfaceUpdateRadar(uint8_t *);
    extern uint8_t *MenuGlobal_80114920;
    extern const uint8_t D_8010A4D0[];
    uint8_t *base = iface + HUD_OFFSET(3164);
    uint8_t *menu, *line;
    int32_t i, step, phase, old_count, count;

    if (!MenuGlobal_80114920)
        return show;
    if (WORD(iface, 64) < 0) {
        uint8_t active = WORD(iface, 96) == 7;
        for (i = 0; i < 6; i++) {
            if (WORD(base + i * 24, 108))
                return active;
        }
    }
    step = WORD(iface, 64);
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 64)))
        return 0;
    old_count = step > 0 ? step * 2 : 0;
    step = WORD(iface, 64);
    phase = step * 30 / 12;
    count = step * 2;
    menu = MenuGlobal_80114920;
    if (step <= 0) {
        if (show) {
            InterfaceSetupBorder(30, D_8010A4D0, menu + MAP_OFFSET(22776), menu + MAP_OFFSET(24216), menu + MAP_OFFSET(0x1e578));
            WORD(menu, MAP_OFFSET(22792)) = XY(40, -80);
            WORD(menu, MAP_OFFSET(22808)) = XY(44, -86);
            InterfaceSetupGrid(menu + MAP_OFFSET(25656), 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + MAP_OFFSET(26472), 10, 8, 39, 160, -89, -3, 5, 8);
            EGSDisplayBuildLineF(base + 108, 0xf060f0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; i++)
                EGSDisplayBuildLineF(base + (108 + i * 24), 0xb4645a, 0x04000400, 0x04000400);
            ENABLE(108);
            return 1;
        }
        if (step < 0)
            return 0;
    }
    if (WORD(iface, HUD_OFFSET(2316)))
        iInterfaceUpdateRadar(iface);
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + MAP_OFFSET(22776)), (uint32_t *)(menu + MAP_OFFSET(24216)));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + MAP_OFFSET(25656)));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + MAP_OFFSET(26472)));
    line = menu + MAP_OFFSET(24888);
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + MAP_OFFSET(25008);
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    if (show) {
        /* Each new phase also extends the lines started in the earlier phases. */
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            ENABLE(132);
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + (phase - 26) * -56 / 4, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            ENABLE(180);
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + (phase - 10) * -115 / 20, 97);
            /* fall through */
        case 8: case 9:
            ENABLE(204);
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + (phase - 8) * 8 / 22);
            /* fall through */
        case 6: case 7:
            ENABLE(228);
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + (phase - 6) * -81 / 24);
        }
        ENABLE(156);
        WORD(base, 172) = XY(35, -95);
        WORD(base, 176) = XY(35 + phase * 78 / 30, -95);
        line = menu + MAP_OFFSET(26904);
        for (i = old_count; i < count; i++)
            ADD(line + i * 24);
        if (i < 12) {
            WORD(base, 124) = WORD(line + i * 24, 16);
            WORD(base, 128) = WORD(line + i * 24, 20);
        } else {
            EGSDisplayDeletePoly(gTextCamera, base + 108);
        }
    } else {
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            i = (phase - 25) * -56 / 5;
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + i, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            i = (phase - 9) * -115 / 21;
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + i, 97);
            /* fall through */
        case 8: case 9:
            i = (phase - 8) * 8 / 22;
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + i);
            /* fall through */
        case 6: case 7:
            i = (phase - 5) * -81 / 25;
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + i);
            break;
        default:
            DISABLE(132);
            DISABLE(180);
            DISABLE(204);
            DISABLE(228);
        }
        if (step <= 0) {
            DISABLE(156);
        } else {
            i = phase * 78 / 30;
            WORD(base, 172) = XY(35, -95);
            WORD(base, 176) = XY(35 + i, -95);
        }
        {
            uint8_t *lines = menu + MAP_OFFSET(26904);
            for (i = count; i < old_count; i++)
                EGSDisplayDeletePoly(gTextCamera, lines + i * 24);
        }
        DISABLE(108);
    }
    return 1;
#undef DISABLE
#undef ENABLE
#undef ACTIVE
#undef ADD
#undef XY
#undef WORD
}

int32_t iAnimateLetterbox(uint8_t *obj, uint8_t arg1)
{
    static inline int32_t sfLbAdd(int32_t a, int32_t b)
{
    ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
    ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
    return a;
}

typedef struct SfLbPoly { int32_t link; int16_t f4, f6; int32_t tag; int32_t code; int32_t xy0, xy1, xy2, xy3; } SfLbPoly;

    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfDelPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayDeletePoly");
    uint8_t *base;
    uint8_t *p;
    SfLbPoly *q;
    int32_t i;
    int32_t level;
    int32_t mode;
    int32_t h;

    base = obj + HUD_OFFSET(0xC5C);
    mode = *(int32_t *)(obj + 0x60);
    if (mode == 11) {
        return 0;
    }
    if (*(int32_t *)(obj + 0x4C) < 0) {
        uint8_t busy = mode == 10;
        for (i = 0; i < 16; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                return busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            return busy;
        }
    }
    if (*(int32_t *)(obj + 0x50) >= 10) {
        level = *(int32_t *)(obj + 0x4C);
        if (arg1 != 0) {
            if (level < 11) {
                *(int32_t *)(obj + 0x4C) = 11;
            }
        } else if (level > 0) {
            *(int32_t *)(obj + 0x4C) = 0;
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x4C)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x4C);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x3CC) == 0) {
            int32_t x0, y0, x1, y1;
            int32_t c00, c10, c01, c11;
            x0 = *(int32_t *)(obj + 0xC) - 22;
            y0 = *(int32_t *)(obj + 0x10) - 18;
            x1 = *(int32_t *)(obj + 0x14) + 22;
            y1 = *(int32_t *)(obj + 0x18) + 18;
            c00 = (x0 & 0xFFFF) | (y0 << 16);
            c10 = (x1 & 0xFFFF) | (y0 << 16);
            c01 = (x0 & 0xFFFF) | (y1 << 16);
            c11 = (x1 & 0xFFFF) | (y1 << 16);
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 4) = 0;
                *(int32_t *)(p + 0x10) = c00;
                *(int32_t *)(p + 0x14) = c10;
                *(int32_t *)(p + 0x18) = c01;
                *(int32_t *)(p + 0x1C) = c11;
                *(int32_t *)(p + 0xC) = 0x28202020;
                *(int16_t *)(p + 6) = 2;
                *(uint8_t *)(p + 0xF) |= 2;
                sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
        if (level == 12) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int32_t *)(p + 0xC) = 0x28000000;
                *(uint8_t *)(p + 0xF) &= ~2;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int32_t *)(p + 0xC) = 0x28202020;
            *(uint8_t *)(p + 0xF) |= 2;
        }
        if (level < 0) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 4;
                if (*(int32_t *)p != 0) {
                    sfDelPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
            return 0;
        }
    }
    h = 50;
    q = (SfLbPoly *)(base + 0x3CC);
    for (i = 0; i < 8; i++) {
        h = h * level / 12;
        q->xy2 = sfLbAdd(q->xy0, h << 16);
        q->xy3 = sfLbAdd(q->xy1, h << 16);
        q++;
        q->xy0 = sfLbAdd(q->xy2, -h << 16);
        q->xy1 = sfLbAdd(q->xy3, -h << 16);
        q++;
    }
    return 1;
}

int32_t sf_func_80060798(uint8_t *obj, uint8_t arg1) {
    int32_t iModifyAnimateFactor(int32_t, int32_t *);
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t shade;

    base = obj + HUD_OFFSET(0xC5C);
    if (*(int32_t *)(obj + 0x50) < 0) {
        for (i = 16; i < 17; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                goto busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            goto busy;
        }
    }
    if ((uint8_t)iModifyAnimateFactor(arg1, (int32_t *)(obj + 0x50)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x50);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x5CC) == 0) {
            for (i = 16; i < 17; i++) {
                int32_t x0, y0, x1, y1;
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 2;
                *(int16_t *)(p + 4) = 0;
                x0 = *(int32_t *)(obj + 0xC) - 22;
                y0 = *(int32_t *)(obj + 0x10) - 18;
                x1 = *(int32_t *)(obj + 0x14) + 22;
                y1 = *(int32_t *)(obj + 0x18) + 18;
                *(int32_t *)(p + 0x10) = (x0 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x14) = (x1 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x18) = (x0 & 0xFFFF) | (y1 << 16);
                *(int32_t *)(p + 0x1C) = (x1 & 0xFFFF) | (y1 << 16);
                EGSDisplayAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
    } else if (level < 0) {
        for (i = 16; i < 17; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int16_t *)(p + 6) = 4;
            if (*(int32_t *)p != 0) {
                EGSDisplayDeletePoly(*(SfAddress *)(obj + 0x1C), p);
            }
        }
        return 0;
    }
    shade = (level << 8) / 12;
    if (shade >= 256) {
        goto opaque;
    }
    {
        uint8_t c = shade;
        *(int32_t *)(base + 0x5D8) = (c << 16) | (c << 8) | c | 0x28000000;
    }
    *(uint8_t *)(base + 0x5DB) |= 2;
    goto done;
busy:
    return *(int32_t *)(obj + 0x60) == 11;
opaque:
    *(int32_t *)(base + 0x5D8) = 0x28000000;
done:
    return 1;
}

uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode)
{
    extern uint32_t gInterface[];
    uint32_t old;
    int i;

    if (iface == 0) {
        old = *(uint32_t *)(gInterface[0] + 96);
        for (i = 0; i < 2; i++) {
            if (gInterface[i]) {
                if (i == 0 || mode < 2 || mode - 10 < 2)
                    InterfaceSetMode(gInterface[i], mode);
                else
                    InterfaceSetMode(gInterface[i], 0);
            }
        }
    } else {
        if (mode != *(uint32_t *)(iface + 96)) {
            old = *(uint32_t *)(iface + 96);
            *(int32_t *)(iface + 104) = 1;
            *(int32_t *)(iface + 100) = 13;
            *(uint32_t *)(iface + 96) = mode;
            *(int32_t *)(iface + HUD_OFFSET(700)) = -1;
        } else {
            old = mode;
        }
    }
    return old;
}

void iInterfaceSetScopeDoodads(uint8_t *iface, int zoom)
{
    extern void CameraGetMoveValue(uint8_t *a, uint8_t *b, int c, uint8_t *out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 224);
    uint8_t *mv;
    int w;
    int h;
    int angle = -398;
    int rx;
    int ry;
    int lo;
    int hi;
    int s;
    int c;
    int t;
    int rx2;
    int ry2;

    w = *(int *)(iface + 20) - *(int *)(iface + 12);
    if (w < 240) {
        rx = w / 2;
    } else {
        rx = 120;
    }
    h = *(int *)(iface + 24) - *(int *)(iface + 16);
    if (h < 180) {
        ry = h / 2;
    } else {
        ry = 90;
    }
    CameraGetMoveValue(*(uint8_t **)(cam + 164) + 156, *(uint8_t **)(cam + 164) + 188, *(int *)(*(uint8_t **)(cam + 164) + 4), cam + 168);
    mv = *(uint8_t **)(cam + 164);
    lo = *(int *)(cam + 176);
    CameraGetMoveValue(mv + 172, mv + 204, *(int *)(mv + 4), cam + 168);
    hi = *(int *)(cam + 176);
    angle = angle * (hi - zoom) / (hi - lo);

    t = angle - 170;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + HUD_OFFSET(4984)) = (uint16_t)((rx - 5) * c / 4096) | ((ry - 4) * s / 4096) << 16;
    t = angle - 181;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + HUD_OFFSET(4988)) = (uint16_t)((rx2 = rx - 10) * c / 4096) | ((ry2 = ry - 9) * s / 4096) << 16;
    t = angle - 159;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + HUD_OFFSET(4992)) = (uint16_t)(rx2 * c / 4096) | (ry2 * s / 4096) << 16;
}

void iInterfaceDoScope(uint8_t *input)
{
    typedef struct {
        uint8_t pad000[524];
        uint32_t buttons;
        uint8_t pad210[8];
        int16_t objectIndex;
    } Player;
    typedef struct {
        uint8_t pad000[340];
        int32_t text;
        uint8_t hint;
    } Scope;
    extern uint8_t **objects __asm__("gGobjArray");
    extern uint8_t multiplayer __asm__("gMultiPlayerFlag");
    extern const char *scopeMessages[];
    extern int32_t scopeWindows[];
    extern int32_t sprintf(char *, const char *, ...);
    extern int32_t TextIsStringShowing(int32_t);
    extern int32_t TextReplaceString(int32_t, const char *);
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t iModifyTargetAnimateFactor(uint8_t *, int32_t);
    extern int32_t rsin(int32_t);
    extern int32_t rcos(int32_t);
    register uint8_t *hud __asm__("$16") = input;
    register Scope *scope __asm__("$17");
    register uint32_t buttons __asm__("$18");
    register int32_t direction __asm__("$19");
    register Player *player __asm__("$5");
    register uint8_t *object __asm__("$2");
    int32_t index;
    const char *message;
    char label[64];
    register int32_t factor __asm__("$18");

#define WORD_AT(base, off) (*(uint32_t *)((base) + (off)))
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
/* The next projection starts while the prior corners are being packed. */
#define START_PRODUCT(a, b) \
    __asm__ volatile ("mult %0,%1" : : "r"(a), "r"(b) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
#define STEP_NONE() ((void)0)
#define WRITE_CORNER(base, off, value) (WORD_AT(base, off) = (value))
#define HOLD_CORNER(base, off, value) do { deferredCorner = (value); BIND1(deferredCorner); } while (0)
#define CORNERS(base, off, xCoord, yCoord, beginEarly, beginNext, finalCorner) do { \
        register int32_t px __asm__("$8") = (xCoord);         \
        register int32_t py __asm__("$7") = (yCoord);         \
        register uint32_t left __asm__("$3");                \
        register uint32_t right __asm__("$2");               \
        register uint32_t top __asm__("$5");                 \
        register uint32_t bottom __asm__("$4");              \
        register uint32_t topLeft __asm__("$2");             \
        register uint32_t topRight __asm__("$5");            \
        register uint32_t bottomRight __asm__("$2");         \
        beginEarly();                                        \
        left = (uint16_t)px;                                 \
        BIND1(left);                                         \
        top = (uint32_t)py << 16;                            \
        BIND1(top);                                          \
        topLeft = left | top;                                \
        BIND1(topLeft);                                      \
        beginNext();                                         \
        bottom = -py;                                        \
        BIND1(bottom);                                       \
        bottom <<= 16;                                       \
        left |= bottom;                                      \
        BIND1(left);                                         \
        WORD_AT((base), (off)) = topLeft;                    \
        right = (uint16_t)-px;                               \
        BIND1(right);                                        \
        topRight = right | top;                              \
        bottomRight = right | bottom;                        \
        BIND2(topRight, bottomRight);                       \
        WORD_AT((base), (off) + 24) = left;                   \
        WORD_AT((base), (off) + 48) = topRight;               \
        finalCorner((base), (off) + 72, bottomRight);         \
    } while (0)
/* The final corner is stored on both sides of the signed rounding branch. */
#define BIAS_AND_STORE(product, word)                        \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tsw %2,%1\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=m"(word)           \
                      : "r"(deferredCorner), "0"(product) : "memory")
#define BIAS_AND_COPY(product, source)                       \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tmove %1,%3\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=r"(heightCopy)     \
                      : "0"(product), "r"(source))
#define PROJECT(yLeft, yRight, prepare, arg) do {             \
        register int32_t xProduct __asm__("$6");              \
        register int32_t yProduct __asm__("$2");              \
        FINISH_PRODUCT(xProduct);                             \
        prepare(xProduct, arg);                               \
        START_PRODUCT(yLeft, yRight);                         \
        FINISH_PRODUCT(yProduct);                             \
        x = xProduct >> 12;                                   \
        if (yProduct < 0)                                     \
            yProduct += 4095;                                 \
        y = yProduct >> 12;                                   \
        BIND2(x, y);                                          \
    } while (0)

    __asm__ ("" : "=r"(hud) : "0"(hud));
    message = 0;
    __asm__ ("" : "=r"(message) : "0"(message) : "$17");
    player = *(Player **)(hud + 32);
    index = player->objectIndex;
    buttons = player->buttons;
    object = objects[index];
    __asm__ ("" : "=r"(hud), "=r"(object), "=r"(buttons)
                : "0"(hud), "1"(object), "2"(buttons));
    scope = (Scope *)(hud + HUD_OFFSET(2600));
    if (index >= 0 && (object[38] == 2 || multiplayer)) {
        if (buttons & 1) {
            if (hud[HUD_OFFSET(2944)] != 1) {
                hud[HUD_OFFSET(2944)] = 1;
                message = scopeMessages[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[HUD_OFFSET(2944)] != 5) {
                hud[HUD_OFFSET(2944)] = 5;
                message = scopeMessages[5];
            }
        } else if (buttons & 0x104) {
            if (hud[HUD_OFFSET(2944)] != 3) {
                hud[HUD_OFFSET(2944)] = 3;
                message = scopeMessages[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[HUD_OFFSET(2944)] != 2) {
                hud[HUD_OFFSET(2944)] = 2;
                message = scopeMessages[2];
            }
        } else if (hud[HUD_OFFSET(2944)] != 4) {
            hud[HUD_OFFSET(2944)] = 4;
            message = scopeMessages[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }

    __asm__ ("" : "=r"(scope) : "0"(scope));
    if (message) {
        sprintf(label, scopeMessages[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(scopeWindows[WORD_AT(hud, 0)], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }

    factor = WORD_AT(hud, 84);
    __asm__ ("" : "=r"(factor), "=r"(direction) : "0"(factor), "1"(direction));
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = WORD_AT(hud, 84);
        __asm__ ("" : "=r"(factor) : "0"(factor));
        if (factor >= 0) {
            register int32_t sine __asm__("$17") = rsin(512);
            register int32_t cosine __asm__("$9") = rcos(512);
            register int32_t angle __asm__("$19");
            register int32_t width __asm__("$4") = 7;
            register int32_t height __asm__("$10");
            register int32_t x __asm__("$8"), y __asm__("$7");
            register int32_t outerX __asm__("$8"), outerY __asm__("$7");
            register int32_t step __asm__("$8");
            register int32_t mode __asm__("$2");
            register int32_t divisor __asm__("$7");
            register int32_t numerator __asm__("$2");
            register uint8_t *corners __asm__("$20");
            register int32_t widthScale __asm__("$2"), heightScale __asm__("$3");
            register int32_t scaleTen __asm__("$7"), outerBase __asm__("$4");
            register int32_t widthCopy __asm__("$3"), heightCopy __asm__("$10");
            register uint32_t deferredCorner __asm__("$2");

            __asm__ ("" : "=r"(sine), "=r"(cosine), "=r"(width)
                        : "0"(sine), "1"(cosine), "2"(width));
            START_PRODUCT(cosine, width);
            angle = 512;
            corners = hud + HUD_OFFSET(3272);
            BIND2(angle, corners);
            {
                register int32_t xProduct __asm__("$2");
                register int32_t yProduct __asm__("$3");
                FINISH_PRODUCT(xProduct);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\taddiu %1,$0,6\n\t"
                                  "addiu %0,%0,4095\n1:\n\t.set\treorder"
                                  : "=r"(xProduct), "=r"(height) : "0"(xProduct));
                START_PRODUCT(sine, height);
                FINISH_PRODUCT(yProduct);
                x = xProduct >> 12;
                if (yProduct < 0)
                    yProduct += 4095;
                y = yProduct >> 12;
                BIND2(x, y);
            }
#define STEP_INNER() START_PRODUCT(sine, width)
            CORNERS(hud, HUD_OFFSET(3288), x, y, STEP_NONE, STEP_INNER, HOLD_CORNER);
#undef STEP_INNER
            PROJECT(cosine, height, BIAS_AND_STORE, WORD_AT(hud, HUD_OFFSET(3360)));
            {
                register uint32_t left __asm__("$6") = (uint16_t)x;
                register uint32_t right __asm__("$5") = -x;
                register uint32_t top __asm__("$3"), bottom __asm__("$4");
                register uint32_t topLeft __asm__("$2");
                BIND2(left, right);
                __asm__ ("addiu %0,$0,4" : "=r"(mode));
                step = mode - factor;
                BIND1(step);
                top = (uint32_t)y << 16;
                bottom = -y;
                BIND2(top, bottom);
                __asm__ ("addiu %0,$0,4" : "=r"(divisor));
                topLeft = left | top;
                BIND1(topLeft);
                bottom <<= 16;
                left |= bottom;
                BIND1(left);
                right &= 65535;
                BIND1(right);
                top = right | top;
                right |= bottom;
                BIND2(top, right);
                WORD_AT(hud, HUD_OFFSET(3384)) = topLeft;
                WORD_AT(hud, HUD_OFFSET(3408)) = left;
                WORD_AT(hud, HUD_OFFSET(3432)) = top;
                WORD_AT(hud, HUD_OFFSET(3456)) = right;
                if (step < 4) {
                    numerator = (uint32_t)step << 9;
                    BIND1(numerator);
                    angle = numerator / divisor;
                }
            }
            sine = rsin(angle);
            cosine = rcos(angle);
            __asm__ ("" : "=r"(sine), "=r"(cosine) : "0"(sine), "1"(cosine));
            widthScale = factor << 3;
            BIND1(widthScale);
            if (widthScale < 0)
                widthScale += 3;
            scaleTen = 10;
            BIND1(scaleTen);
            START_PRODUCT(factor, scaleTen);
            widthScale >>= 2;
            outerBase = 20;
            BIND1(outerBase);
            FINISH_PRODUCT(heightScale);
            outerX = outerBase - widthScale;
            if (heightScale < 0)
                heightScale += 3;
            START_PRODUCT(cosine, outerX);
            widthScale = heightScale >> 2;
            BIND1(widthScale);
            outerY = outerBase - widthScale;
            __asm__ volatile ("move %0,%1" : "=r"(widthCopy) : "r"(outerX), "r"(outerY));
            PROJECT(sine, outerY, BIAS_AND_COPY, outerY);
#define STEP_OUTER() \
    __asm__ volatile ("mult %1,%2" : "=r"(px) : "r"(sine), "r"(widthCopy), "0"(px) : "memory")
            CORNERS(hud, HUD_OFFSET(3292), x, y, STEP_OUTER, STEP_NONE, HOLD_CORNER);
#undef STEP_OUTER
            PROJECT(cosine, heightCopy, BIAS_AND_STORE, WORD_AT(hud, HUD_OFFSET(3364)));
            CORNERS(corners, 116, x, y, STEP_NONE, STEP_NONE, WRITE_CORNER);
        }
    }
#undef CORNERS
#undef PROJECT
#undef BIAS_AND_COPY
#undef BIAS_AND_STORE
#undef HOLD_CORNER
#undef WRITE_CORNER
#undef STEP_NONE
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef BIND2
#undef BIND1
#undef WORD_AT
}

int32_t iInterfaceAddMessageWindow(char *iface)
{
    int32_t left, right, center, leftOfWindow, top, y, window;

    right = *(int32_t *)(iface + 20);
    left = *(int32_t *)(iface + 12);
    center = (right + left - 210) / 2;
    leftOfWindow = center < left;
    top = *(int32_t *)(iface + 8) - 8;
    y = *(int32_t *)(iface + 24) + top;
    if (leftOfWindow)
        y -= 20;
    center += *(int32_t *)(iface + 4);
    window = TextAddWindow(center, y, 210, 60);
    TextSetWindowBackground(window, (uint8_t *)iface + HUD_OFFSET(704));
    *(int32_t *)(iface + HUD_OFFSET(700)) = window;
    return window;
}

int InterfaceMessage(char *iface, char *text, int width)
{
    extern char *gInterface;
    extern int iInterfaceAddMessageWindow(char *);
    extern int strlen();
    extern int TextAddString(int, char *, int, int);
    int window;
    if (iface == 0)
        iface = gInterface;
    window = *(int *)(iface + HUD_OFFSET(0x2bc));
    if (window == -1)
        window = iInterfaceAddMessageWindow(iface);
    if (width == 0)
        width = strlen(text) * 2 + 24;
    return TextAddString(window, text, width, 0);
}

int32_t InterfaceAddMarker(uint8_t *iface, int32_t type, int32_t str, int32_t dur) {
    typedef struct { int32_t str; int32_t type; uint8_t lines[48]; } Mk;
    extern uint8_t gInterface[];
    extern int32_t D_8011F14C;
    extern int32_t TextIsStringShowing();
    extern int32_t TextReplaceString();
    extern void TextChangeStringDuration();
    extern int32_t TextAddMovableString();
    extern void iCreateLines();
    extern void iInterfaceUpdateMarkers();
#define MK ((Mk *)(gInterface + 0x220))
#define IF ((uint8_t **)gInterface)
    Mk *m;
    int32_t i;
    int32_t start;

    if (iface == 0) {
        iface = IF[0];
    }
    {
    int32_t k;
    for (k = 0; k < 6; k++) {
        Mk *p = &MK[k];
        if (type == p->type && EGSListFind(iface + HUD_OFFSET(0x2E0), 0, (uint32_t)p) != 0) {
            if (TextIsStringShowing(p->str) != 0) {
                str = TextReplaceString(p->str, str);
                TextChangeStringDuration(str, dur);
                p->str = str;
                return str;
            }
        }
    }
    }
    str = TextAddMovableString(str, dur);
    if (str != -1) {
        start = D_8011F14C;
        m = &MK[start];
        while (m->type != 0) {
            if (TextIsStringShowing(m->str) == 0) {
                break;
            }
            if (++D_8011F14C >= 6) {
                D_8011F14C = 0;
            }
            m = &MK[D_8011F14C];
            if (D_8011F14C == start) {
                TextChangeStringDuration(m->str, 0);
                for (i = 0; i < 2; i++) {
                    if (IF[i] != 0) {
                        iInterfaceUpdateMarkers(IF[i]);
                    }
                }
                break;
            }
        }
        m->str = str;
        m->type = type;
        EGSListAdd((SfAddress *)(iface + HUD_OFFSET(0x2E0)), (uint32_t)m);
        iCreateLines(m->lines, 2, *(int32_t *)(iface + HUD_OFFSET(0xC64)), 0, 0);
        if (++D_8011F14C >= 6) {
            D_8011F14C = 0;
        }
    }
    return str;
#undef MK
#undef IF
}

void iInterfaceMoveMarker(uint8_t *hud, uint8_t *marker)
{
    typedef struct {
        int32_t x, y, z, pad;
    } V;
    typedef struct {
        int16_t rotation[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        void *first;
        uint8_t pad[8];
        Mat *frame;
        V *box;
        int32_t pad2;
        Mat **bones;
    } Anim;
    typedef struct {
        int16_t pad, id;
        int32_t ref;
        Anim *anim;
        uint8_t pad2[16];
        int32_t *flags;
        uint8_t pad3[6];
        uint8_t type;
    } Obj;
    typedef struct {
        int32_t id;
        Obj *object;
        uint32_t lines[12];
    } Marker;
    typedef struct {
        int32_t pad, x, y, left, top, right, bottom;
        void *display;
        uint8_t *player;
        uint8_t data[HUD_OFFSET(3136)];
        uint8_t r, g, b;
    } Hud;
    extern Obj *firstPlayer __asm__("gPlayerInfo"), *secondPlayer __asm__("sf_gPlayer2Info");
    extern uint8_t *models __asm__("gameObjectsModelInfo"), *infos __asm__("gameObjectsInfo");
    extern void intensity(int32_t, int32_t, int32_t, int32_t) __asm__("TextSetStringIntensity");
    extern int16_t *rect(int32_t, int32_t) __asm__("TextStringRect");
    extern void duration(int32_t, int32_t) __asm__("TextChangeStringDuration");
    extern void transform(V *, Mat *, int32_t, V *) __asm__("EGSFrameTransformVector");
    extern void setup(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void project(V *, V *) __asm__("EGSDisplayTransformWorldToScreen");
    extern void position(int32_t, V *) __asm__("ObjectIDGetPosition");
    extern void justify(int32_t, int32_t) __asm__("TextSetStringJustification");
    extern void add(void *, void *) __asm__("EGSDisplayAddPoly");
    extern void del(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void moveText(int32_t, int32_t, int32_t) __asm__("TextMoveString");
#define h ((Hud *)hud)
#define m ((Marker *)marker)
#define PACK(x, y) (((x) & 65535) | ((uint32_t)(-(y)) << 16))
    V a, b, c, label;
    Obj *obj = m->object;
    int32_t human = 0;
    int16_t *r;
    int32_t w, height;
    int32_t line, offset;
    uint32_t *p, *q;
    intensity(m->id, h->r, h->g, h->b);
    r = rect(m->id, 0);
    w = r[2];
    height = r[3];
    /* Keep the comparisons on one line for the GCC 2.7 branch layout. */
    {
        int isPlayer;
#define PLAYER_MATCH() { isPlayer = 1; __asm__("" : "=r"(isPlayer) : "0"(isPlayer)); }
        if (obj == firstPlayer) PLAYER_MATCH() else { if (obj == secondPlayer) PLAYER_MATCH() else { isPlayer = 0; } }
#undef PLAYER_MATCH
        if (isPlayer)
            goto actor;
    }
    if (**(uint8_t **)(models + 20 * *(int32_t *)(infos + obj->id * 76) + 4)) {
        if (obj->type == 2) {
            if (!(*obj->flags & 128)) {
                duration(m->id, 0);
                return;
            }
        actor:
            {
                Mat *frame = obj->anim->bones[14];
                b.x = frame->x;
                b.y = frame->y;
                b.z = frame->z;
                b.y = -b.y;
                frame = obj->anim->bones[0];
                a.x = frame->x;
                a.y = frame->y;
                a.z = frame->z;
                a.y = -a.y;
                a.x -= frame->rotation[1] / 128;
                a.y += frame->rotation[4] / 128;
                a.z -= frame->rotation[7] / 128;
                human = 1;
            }
        } else {
            Anim *anim = obj->anim;
            void *camera = **(void ***)(h->player + 224);
            V *box;
            Mat *frame;
            if (!anim->first) {
                m->lines[4] = m->lines[5] = 0x04000400;
                m->lines[10] = m->lines[11] = 0x04000400;
                return;
            }
            box = anim->box;
            a.x = b.x = (box[0].x + box[1].x) / 2;
            a.y = -box[0].y;
            b.y = -box[1].y;
            a.z = b.z = (box[0].z + box[1].z) / 2;
            transform(&a, obj->anim->frame, 0, &a);
            transform(&b, obj->anim->frame, 0, &b);
            setup(camera);
            frame = obj->anim->frame;
            c.x = frame->x;
            c.y = frame->y;
            c.z = frame->z;
            c.y = -c.y;
            a.x = c.x + a.x;
            a.y = c.y + a.y;
            a.z = c.z + a.z;
            b.x = c.x + b.x;
            b.y = c.y + b.y;
            b.z = c.z + b.z;
        }
        project(&a, &a);
        project(&b, &b);
    } else {
        position(obj->id, &a);
        project(&a, &a);
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
    }
    /* Model the incoming stack word without initializing it. */
    __asm__("" : "=m"(label.x));
    if (a.z > 0 || b.z > 0) {
        int32_t depth = b.z;
        if (depth < a.z)
            depth = a.z;
        a.z = b.z = depth;
        if (human) {
            c.x = a.x;
            c.y = a.y;
            c.z = a.z;
        } else {
            c.x = a.x + b.x;
            c.y = a.y + b.y;
            c.z = a.z + b.z;
            c.x /= 2;
            c.y /= 2;
            c.z /= 2;
        }
        label.y = c.y + 8;
        label.y = label.y > h->top ? label.y : h->top;
        label.y = label.y < h->bottom ? label.y : h->bottom;
        {
            register int32_t span __asm__("$2") = w + 8;
            if (h->right < c.x + span) {
                register int32_t space __asm__("$16");
                register int32_t start __asm__("$2") = c.x - 8;
                label.x = h->right;
                space = h->right - start;
                offset = 6 * space / (w + 16);
                if (offset < 0)
                    offset = 0;
                line = w * space / (w + 16);
                if (line < 0)
                    line = 0;
                line = h->right - line;
                justify(m->id, 1);
            } else {
                justify(m->id, -1);
                if (c.x + 8 < h->left)
                    label.x = h->left;
                else
                    label.x = c.x + 8;
                line = label.x;
                offset = 6;
            }
        }
        m->lines[3] = m->lines[9] = ((uint32_t)h->b << 16) | (h->g << 8) | h->r | 0x40000000;
        m->lines[4] = PACK(c.x, c.y);
        m->lines[5] = PACK(line, label.y);
        m->lines[10] = PACK(line + offset, label.y);
        {
            int32_t endX = line - 6;
            m->lines[11] = PACK(endX + offset, label.y);
        }
        p = m->lines;
        q = p + 6;
        if (!*p) {
            add(h->display, p);
            add(h->display, q);
        }
        label.y += height;
    } else {
        /* Retail leaves the horizontal coordinate in its stack slot
         * when moving the caption below the screen. */
        label.y = 300;
        p = m->lines;
        if (*p) {
            del(h->display, p);
            del(h->display, p + 6);
        }
    }
    moveText(m->id, (uint32_t)label.x + h->x, -label.y + h->y);
#undef PACK
#undef m
#undef h
}

void iInterfaceUpdateMarkers(uint8_t *hud)
{
    typedef union {
        int32_t packed;
        uint8_t component[4];
    } Color;
    typedef struct {
        int32_t text, playerId;
        uint32_t firstPoly[6], secondPoly[6];
    } Marker;
    typedef struct Link {
        Marker *marker;
        struct Link *previous, *next;
    } Link;
    typedef struct {
        int32_t id;
        uint8_t pad004[220];
        void **camera;
        uint8_t pad0e4[692];
        uint8_t hidden;
    } Player;
    typedef struct {
        uint8_t pad000[28];
        void *display;
        Player *player;
        uint8_t pad024[4];
        int32_t active;
        uint8_t pad02c[HUD_OFFSET(692)];
        Link *markers;
        uint8_t pad2c4[2424];
        Color palette[3];
    } Interface;
    struct {
        Color flash, normal, spare[2], blend, unused1;
        Color savedSecondary, unused2, savedMain, unused3, savedAccent, unused4;
    } colors;
    extern void setupCamera(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void deletePoly(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void setHUDColor(Interface *, int32_t, int32_t, int32_t) __asm__("iInterfaceHUDColor");
    extern void removeMarker(Link **, Link *) __asm__("EGSListRemove");
    extern void positionMarker(Interface *, Marker *) __asm__("iInterfaceMoveMarker");
    extern int32_t markerTicks[] __asm__("gSystemTick");
    extern int32_t rcos(int32_t);
    register Interface *interface __asm__("$17") = (Interface *)hud;
    register Link *link __asm__("$19");
    Link *next;
    register Marker *marker __asm__("$18");
    register int32_t visible __asm__("$23");
    register int32_t currentPlayer __asm__("$22");
    int32_t first;
    register int32_t second __asm__("$16");
    register uint8_t *colorOut __asm__("$21");
    register Color *palette __asm__("$20");
    int32_t weight;

#define BLEND_COLOR(last) do {                                \
        register int32_t full __asm__("$10") = 256;            \
        register int32_t otherWeight __asm__("$9");           \
        register uint8_t *out __asm__("$3");                  \
        register uint8_t *base __asm__("$4");                 \
        register uint8_t *from __asm__("$5");                 \
        register uint8_t *end __asm__("$8");                  \
        __asm__ ("" : "=r"(full) : "0"(full));                 \
        otherWeight = full - weight;                          \
        __asm__ ("" : "=r"(otherWeight) : "0"(otherWeight));   \
        out = colorOut;                                       \
        from = colors.normal.component;                       \
        base = colors.flash.component;                        \
        if (last)                                             \
            __asm__ ("" : "=r"(out) : "0"(out));              \
        end = (last ? out : colorOut) + 3;                    \
        __asm__ ("" : "=r"(out), "=r"(base), "=r"(from), "=r"(end), "=r"(otherWeight) \
                    : "0"(out), "1"(base), "2"(from), "3"(end), "4"(otherWeight)); \
        colors.blend.component[3] = 0;                         \
        do {                                                  \
            register int32_t component __asm__("$2") = *base; \
            register int32_t bright __asm__("$6");            \
            register int32_t ordinary __asm__("$11");          \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            bright = weight * component;                      \
            __asm__ ("" : "=r"(bright) : "0"(bright));         \
            component = *from;                                \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            ordinary = otherWeight * component;              \
            __asm__ ("" : "=r"(ordinary) : "0"(ordinary));    \
            ++base;                                           \
            component = (bright + ordinary) >> 8;             \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            *out++ = component;                               \
            if ((int32_t)out >= (int32_t)end)                  \
                break;                                        \
            ++from;                                           \
        } while (1);                                          \
    } while (0)

    __asm__ ("" : "=r"(interface) : "0"(interface));
    link = interface->markers;
    if (interface->player)
        setupCamera(*interface->player->camera);
    if (!link)
        return;
    colorOut = colors.blend.component;
    __asm__ ("" : "=r"(colorOut) : "0"(colorOut));
    while (link) {
        register int32_t markerOwner __asm__("$4");
        register int32_t showing __asm__("$2");
        marker = link->marker;
        __asm__ ("" : "=r"(marker) : "0"(marker));
        showing = TextIsStringShowing(marker->text);
        markerOwner = marker->playerId;
        __asm__ ("" : "=r"(markerOwner) : "0"(markerOwner));
        currentPlayer = markerOwner == interface->player->id;
        __asm__ ("" : "=r"(currentPlayer), "=r"(showing) : "0"(currentPlayer), "1"(showing));
        visible = showing;
        if (currentPlayer) {
            register int32_t color __asm__("$10");
            register int32_t phase __asm__("$4");
            if (!visible)
                goto fade;
            palette = interface->palette;
            __asm__ ("" : "=r"(palette) : "0"(palette));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = interface->palette[1].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            colors.savedSecondary.packed = color;
            colors.normal.packed = color;
            color = interface->palette[0].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedMain.packed = color;
            color = interface->palette[2].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedAccent.packed = color;
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            first = colors.blend.packed;
            __asm__ ("" : "=r"(first) : "0"(first));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            second = colors.blend.packed;
            __asm__ ("" : "=r"(second) : "0"(second));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(1);
            setHUDColor(interface, first, second, colors.blend.packed);
            color = colors.savedSecondary.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[1].packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[0].packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[2].packed = color;
        }
        if (visible && interface->active >= 0) {
            if (!currentPlayer || interface->player->hidden)
                goto show;
        }
fade:
        TextSetStringIntensity(marker->text, 0, 0, 0);
        if (marker->firstPoly[0]) {
            register uint32_t *poly __asm__("$16") = marker->firstPoly;
            __asm__ ("" : "=r"(poly) : "0"(poly));
            deletePoly(interface->display, poly);
            deletePoly(interface->display, marker->secondPoly);
        }
        next = link->next;
        if (!visible) {
            __asm__ ("" : "=r"(visible) : "0"(visible));
            if (currentPlayer) {
                setHUDColor(interface, interface->palette[1].packed,
                            interface->palette[0].packed, interface->palette[2].packed);
            }
            marker->playerId = 0;
            marker->text = -1;
            removeMarker(&interface->markers, link);
        }
        link = next;
        continue;
show:
        TextSetStringIntensity(marker->text, 128, 128, 128);
        positionMarker(interface, marker);
        link = link->next;
    }
#undef BLEND_COLOR
}

uint8_t *init_0CD00(int32_t arg)
{
    extern uint8_t *gInterface[2];
    extern int32_t D_8010A490[4];
    extern uint8_t D_80114918[];
    extern uint8_t D_80158BC8[];
    extern uint8_t D_80158C74[];
    extern uint8_t D_80168944[];
    extern void func_801651E8(void);
    extern void SpriteCreateMulti(uint8_t *, int32_t, uint8_t *);
    extern int32_t TextAddPersistentString(uint8_t *, uint8_t *, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, uint8_t *);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void LoadImage(uint8_t *, uint8_t *);
    uint8_t *iface;
    uint8_t *b1;
    uint8_t *b2;
    uint8_t *b3;
    uint8_t *b4;
    uint8_t *p;
    int32_t i;
    int32_t j;
    uint8_t *q;
    uint8_t *r;
    int32_t c;
    int32_t s;

    iface = (uint8_t *)EGSMemMalloc(HUD_OFFSET(0x14C8));
    for (i = 0; i < 2; i++) {
        if (gInterface[i] == 0) {
            iface = (uint8_t *)EGSMemMalloc(HUD_OFFSET(0x14C8));
            gInterface[i] = iface;
            break;
        }
        if (*(int32_t *)(gInterface[i] + 0x20) == 0) {
            iface = gInterface[i];
            *(int32_t *)iface = i;
            *(int32_t *)(iface + 0x20) = arg;
            return iface;
        }
    }
    if (i == 1) {
        func_801651E8();
    }
    *(int32_t *)iface = i;
    EGSCameraCreate(0, (const SfOffset4 *)D_80168944, 1, 0, 3, 3, 300, (SfAddress *)(iface + 0x1C));
    *(uint16_t *)(*(uint8_t **)(iface + 0x1C) + 6) &= 0xFFFE;
    *(int32_t *)(iface + 0x20) = arg;
    for (i = 0; i < 12; i++) {
        ((int32_t *)(iface + 0x24))[i] = -1;
    }
    *(int32_t *)(iface + 0x54) = -1;
    *(int32_t *)(iface + 0x5C) = 0x1000;
    *(int32_t *)(iface + 0x64) = 13;
    *(int32_t *)(iface + 0x60) = 0;
    *(int32_t *)(iface + 0x68) = 1;
    *(int32_t *)(iface + 0x6C) = 0;
    b1 = iface + 0x70;
    for (i = 0; i < 4; i++) {
        c = D_8010A490[i];
        p = b1 + i * 32;
        EGSDisplayBuildPoly4F(p, c, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
        *(int16_t *)(p + 4) = 1;
        *(int32_t *)p = 0;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
        if (i < 3) {
            for (j = 0; j < 2; j++) {
                q = b1 + 0x80 + (i * 2 + j) * 24;
                EGSDisplayBuildLineF(q, 0xE77E6B, 0x04000400, 0x04000400);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), q);
                *(int16_t *)(q + 4) = 0;
                *(int32_t *)q = 0;
                q[15] |= 2;
            }
        }
    }
    *(int32_t *)(b1 + 0x110) = -1;
    *(int32_t *)(b1 + 0x114) = -1;
    *(int32_t *)(b1 + 0x118) = -1;
    TextSpriteInitialize(b1 + 0x11C, (HUD_OFFSET(304) / 16));
    *(int32_t *)(b1 + HUD_OFFSET(0x24C)) = -1;
    *(int32_t *)(b1 + HUD_OFFSET(0x250)) = 0;
    *(int32_t *)(b1 + HUD_OFFSET(0x270)) = 0;
    b2 = iface + HUD_OFFSET(0x2E4);
    *(int32_t *)b2 = 0x04000400;
    for (i = 0; i < 12; i++) {
        p = b2 + 4 + i * 128;
        *(int32_t *)p = 0;
        *(int32_t *)(p + 4) = 0;
        EGSDisplayBuildPoly4F(p + 8, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 12) = 0;
        *(int32_t *)(p + 8) = 0;
        EGSDisplayBuildPoly4G(p + 40, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 44) = 3;
        *(int16_t *)(p + 46) = 1;
        *(int32_t *)(p + 40) = 0;
        p[55] |= 2;
        EGSDisplayBuildPoly4G(p + 84, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 88) = 1;
        *(int32_t *)(p + 84) = 0;
        p[99] |= 2;
    }
    EGSDisplayBuildPoly3G(b2 + 0x604, 0xFEC4C4, 0x04000400, 0x04000400, 0x04000400, 0x75583E, 0x75583E);
    *(int32_t *)(b2 + 0x604) = 0;
    for (i = 0; i < 2; i++) {
        p = b2 + 0x628 + i * 32;
        EGSDisplayBuildPoly4F(p, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 3;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildPoly3G(b2 + 0x668, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
    *(int16_t *)(b2 + 0x66C) = 4;
    *(int32_t *)(b2 + 0x668) = 0;
    b2[0x677] |= 2;
    for (i = 0; i < 5; i++) {
        p = b2 + 0x68C + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildLineG(b2 + 0x704, 0, 0x04000400, 0x04000400, 0);
    *(int32_t *)(b2 + 0x704) = 0;
    EGSDisplayBuildPoly3G(b2 + 0x720, 0, 0x04000400, 0x04000400, 0x04000400, 0, 0);
    *(int32_t *)(b2 + 0x720) = 0;
    b3 = iface + HUD_OFFSET(0xA28);
    *(int32_t *)b3 = 0;
    SpriteInit(iface + HUD_OFFSET(0xA2C), 3);
    for (i = 0; i < 3; i++) {
        r = b3 + 4 + i * 44;
        *(int16_t *)(r + 4) = i << 5;
        *(int16_t *)(r + 6) = 400;
    }
    SpriteCreateMulti(b3 + 0x88, 3, b3 + 4);
    TextSpriteInitialize(b3 + 0x94, 6);
    s = TextReplaceString(TextAddPersistentString(D_80158C74, b3 + 0x94, 400, 400), D_80158BC8);
    TextSetStringIntensity(s, 208, 208, 208);
    *(int32_t *)(b3 + 0xF4) = s;
    *(int32_t *)(b3 + 0xF8) = -5;
    for (i = 0; i < 7; i++) {
        *(int32_t *)(b3 + 0x100 + i * 12) = 0;
    }
    *(int32_t *)(b3 + 0x150) = 6;
    *(int32_t *)(b3 + 0x154) = -1;
    b3[0x158] = 0;
    TextSpriteInitialize(iface + HUD_OFFSET(0xB84), 12);
    *(int32_t *)(iface + HUD_OFFSET(0xC44)) = -1;
    *(int32_t *)(iface + HUD_OFFSET(0xC48)) = -1;
    *(int32_t *)(iface + HUD_OFFSET(0xC4C)) = -1;
    *(int32_t *)(iface + HUD_OFFSET(0xC54)) = 0;
    b4 = iface + HUD_OFFSET(0xC5C);
    for (i = 0; i < 4; i++) {
        p = b4 + 12 + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
    }
    for (i = 0; i < 36; i++) {
        p = b4 + 108 + i * 24;
        EGSDisplayBuildLineF(p, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 26; i++) {
        p = b4 + 972 + i * 32;
        EGSDisplayBuildPoly4F(p, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 8; i++) {
        p = b4 + 1804 + i * 28;
        EGSDisplayBuildPoly3F(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 4; i++) {
        p = b4 + 2028 + i * 28;
        EGSDisplayBuildLineG(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    iInterfaceHUDColor(iface, 0x503028, 0xE77E6B, 0xD0D0D0);
    *(int32_t *)(iface + HUD_OFFSET(0x14B8)) = 0;
    *(int32_t *)(iface + HUD_OFFSET(0x14BC)) = 0;
    *(int32_t *)(iface + HUD_OFFSET(0x14C0)) = 0;
    *(int32_t *)(iface + HUD_OFFSET(0x14C4)) = 0;
    LoadImage(D_80114918, D_80114918 - 0x200);
    return iface;
}

void iDrawInstructions(int32_t which, int32_t detail)
{
    extern int32_t MenuGlobal_8014B0D8[];
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014AC38;
    extern uint8_t *MenuGlobal_80114920;
    extern char *D_8014B5CC[];
    extern char D_801423F0[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, void *font);
    extern void TextStringMakeNoise(int32_t string, int32_t noise);
    extern int32_t TextStringLength(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    int32_t *last = MenuGlobal_8014B0D8;
    char text[40];
    int32_t string;
    void *font;
    char *name;

    if (*last == which && MenuGlobal_8014B0DC == detail)
        return;
    *last = which;
    MenuGlobal_8014B0DC = detail;
    if (MenuGlobal_8014AC38 != -1) {
        register int32_t none __asm__("$3") = 10;
        if (which == none)
            TextRemoveWindow(MenuGlobal_8014AC38);
        else
            TextRemoveWindowNow(MenuGlobal_8014AC38);
    }
    if (which == 10)
        return;
    name = D_8014B5CC[which];
    if (detail != 10)
        sprintf(text, D_801423F0, name, D_8014B5CC[detail]);
    else
        strcpy(text, name);
    font = MenuGlobal_80114920 + FONT_OFFSET(0x5768);
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    TextSetWindowColor(MenuGlobal_8014AC38, 130, 160, 200);
    string = TextAddString(MenuGlobal_8014AC38, text, -1, font);
    TextStringMakeNoise(string, 1);
    TextStringLength(string, 1);
    if (which == 9)
        TextMoveString(string, 0x60, 0x58);
    else {
        extern int32_t TextStringRect(uint32_t, void *);
        int16_t *rect = (int16_t *)TextStringRect(string, 0);
        if (rect[3] > 12)
            TextMoveString(string, rect[0] + rect[2] / 2, rect[1] - 8);
    }
}

void MenuFunction_03AB4(void)
{
    extern void MenuCallee_8008D7A0(int32_t mode);
    extern void MenuCallee_8008E0A0(int32_t mode);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008D4B8(int32_t a, int32_t b);
    extern int8_t menuFlag_8011F608;
    extern void MenuCallee_8008DBE4(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    int32_t choice;
    MenuCallee_8008D7A0(0);
    MenuCallee_8008E0A0(2);
    if (MenuCallee_8008D804() == 0) {
        MenuCallee_8008D4B8(1, 0x17);
        choice = INSTRUCTION_ID;
        if (menuFlag_8011F608 == 0) {
            choice = ALT_INSTRUCTION_ID;
        }
        MenuCallee_8008DBE4(choice, 0, 0, 0, 0x50);
    }
}

void iPreinitializeMap(void)
{
    typedef struct {
        int32_t count;
        const uint32_t *markers;
        void (*position)(const int32_t *, int16_t *);
        int32_t (*selectMap)(void);
    } MenuMap;
    typedef struct {
        uint8_t pad_00[8];
        int16_t x, y;
        uint8_t pad_0c[32];
    } MapSprite;
    typedef struct {
        uint32_t link;
        int16_t priority;
        uint8_t pad_06[10];
        uint32_t points[4];
    } MapQuad;
    typedef struct {
        int32_t word[4];
    } MapPosition;
    extern int32_t mapTextLines[];
    extern int16_t mapLevel;
    extern const MenuMap mapTable[];
    extern uint8_t *mapPacketBase;
    extern uint32_t mapFlags, mapStreamingFlags, playerMapLocation;
    extern uint8_t *mapPlayer[];
    extern char mapPictureFormat[];
    extern int8_t mapPointerOffsets[][6];
    extern void menu_05598(int32_t);
    extern void loadMapPicture(int32_t) __asm__("MenuFunction_05500");
    extern void flushMapStream(int32_t) __asm__("FlushAllStreamRequests");
    extern uint32_t sf_func_801425F0(int32_t);
    extern void iDrawInstructions(int32_t, int32_t);
    extern void InterfacePlaceQuad(uint8_t *, uint8_t *, uint32_t, int32_t, int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    struct {
        char name[16];
        int16_t center[2];
        uint32_t pad_14;
        MapPosition position;
        int32_t pointer[6];
        uint8_t pad_40[8];
    } scratch;
    register uint8_t *camera __asm__("$21") = (uint8_t *)gTextCamera;
    register uint8_t *base __asm__("$19");
    register const MenuMap *map __asm__("$20");
    register int32_t i __asm__("$17");
    register int32_t selected __asm__("$16");
    register MapQuad *pointer __asm__("$18");
    register int32_t angle __asm__("$2");
    const int8_t *offsets;
    register int32_t *positionArg __asm__("$4");
    register int32_t drawArgument __asm__("$4");
    register int32_t instructionMode __asm__("$4");
    register int32_t pointerCount __asm__("$5");

    {
        register int32_t *line __asm__("$16");
        __asm__("" : "=r"(camera) : "0"(camera));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        line = mapTextLines;
        do {
            register int32_t lineId __asm__("$4") = *line;
            register int32_t red __asm__("$5");
            register int32_t green __asm__("$6");
            register int32_t blue __asm__("$7");
            red = 0;
            green = 0;
            blue = 0;
            __asm__("" : "=r"(lineId), "=r"(red), "=r"(green), "=r"(blue)
                    : "0"(lineId), "1"(red), "2"(green), "3"(blue));
            line++;
            i++;
            TextSetStringIntensity(lineId, red, green, blue);
        } while ((uint32_t)i < 6);
    }
    {
        register int32_t a __asm__("$4") = 0;
        register int32_t b __asm__("$5") = 0;
        InterfaceSetMode(a, b);
    }
    {
        register int32_t level __asm__("$2") = mapLevel;
        register const MenuMap *table __asm__("$3");
        register int32_t offset __asm__("$2");
        __asm__("" : "=r"(level) : "0"(level));
        table = mapTable;
        __asm__("" : "=r"(level), "=r"(table) : "0"(level), "1"(table));
        offset = level * sizeof(*map);
        map = (const MenuMap *)(offset + (uintptr_t)table);
    }
    if (map->position) {
        if (map->selectMap)
            selected = map->selectMap();
        else
            selected = 1;
    } else {
        selected = 0;
    }

    base = mapPacketBase;
    drawArgument = -1;
    if (mapFlags & 0x80)
        goto draw_loaded_map;
    {
        register uint32_t spriteOffset __asm__("$2") = MAP_OFFSET(0x1dbbc);
        register MapSprite *sprite __asm__("$3");
        __asm__("" : "=r"(spriteOffset) : "0"(spriteOffset));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        sprite = (MapSprite *)(base + spriteOffset);
        __asm__("" : "=r"(sprite), "=r"(i) : "0"(sprite), "1"(i));
        do {
            sprite->y = 0;
            sprite->x = 0;
            sprite++;
        } while (++i < 2);
        flushMapStream(drawArgument);
        sprintf(scratch.name, mapPictureFormat, selected);
        {
            register int32_t result __asm__("$2") =
                StreamHogBlock(scratch.name, (SfAddress)(uintptr_t)(base + MAP_OFFSET(0x6bbc)),
                               0x17000, 0, (SfAddress)(uintptr_t)menu_05598);
            drawArgument = 0;
            if (result)
                goto draw_loaded_map;
            mapStreamingFlags |= 0x80;
            positionArg = scratch.position.word;
            goto draw_pointer;
        }
    }
draw_loaded_map:
    loadMapPicture(drawArgument);
    positionArg = scratch.position.word;

draw_pointer:
    {
        register uint8_t *player __asm__("$16");
        register MapPosition *position __asm__("$2");
        register void (*transform)(const int32_t *, int16_t *) __asm__("$3");
        register uint32_t mask __asm__("$4");
        register volatile uint32_t *playerLocation __asm__("$5");
        register int32_t x __asm__("$7"), y __asm__("$6");
        register int32_t first __asm__("$6"), second __asm__("$7");
        register int32_t third __asm__("$8"), fourth __asm__("$9");
        __asm__("" : "=r"(positionArg) : "0"(positionArg), "m"(scratch.pad_40[7]));
        player = mapPlayer[0];
        position = *(MapPosition *volatile *)(player + 12);
        transform = ((const volatile MenuMap *)map)->position;
        __asm__("" : "=r"(position), "=r"(transform) : "0"(position), "1"(transform), "r"(player));
        first = position->word[0];
        second = position->word[1];
        third = position->word[2];
        fourth = position->word[3];
        __asm__("" : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                : "0"(first), "1"(second), "2"(third), "3"(fourth));
        scratch.position.word[0] = first;
        scratch.position.word[1] = second;
        scratch.position.word[2] = third;
        scratch.position.word[3] = fourth;
        __asm__("" : : "m"(scratch.position) : "$5");
        transform(positionArg, scratch.center);
        mask = ~0x00c00000u;
        playerLocation = &playerMapLocation;
        __asm__("" : "=r"(mask), "=r"(playerLocation) : "0"(mask), "1"(playerLocation));
        {
            register uint32_t location __asm__("$2") = *playerLocation;
            x = scratch.center[0];
            __asm__("" : "=r"(location), "=r"(x) : "0"(location), "1"(x));
            location &= mask;
            *(uint32_t *)playerLocation = location;
            if (x > 0) {
                __asm__("" : "=r"(location) : "0"(location));
                *playerLocation = (location & mask) | 0x00800000;
            }
        }
        y = scratch.center[1];
        if (y < 0) {
            register uint32_t location __asm__("$2") = *playerLocation;
            register uint32_t flags __asm__("$3");
            register uint32_t encoded __asm__("$2");
            __asm__("" : "=r"(location) : "0"(location));
            flags = location & mask;
            __asm__("" : "=r"(flags) : "0"(flags));
            encoded = location << 8;
            __asm__("" : "=r"(encoded) : "0"(encoded));
            encoded >>= 30;
            *playerLocation = flags | ((encoded | 1) << 22);
        }
        {
            register uint32_t location __asm__("$3") = *playerLocation;
            register uint32_t verticalMask __asm__("$4") = ~0x003fc000u;
            register uint32_t field __asm__("$2");
            __asm__("" : "=r"(location), "=r"(verticalMask) : "0"(location), "1"(verticalMask));
            location &= ~0x00003ff0u;
            __asm__("" : "=r"(location) : "0"(location));
            field = (x & 1023) << 4;
            location |= field;
            location &= verticalMask;
            __asm__("" : "=r"(location) : "0"(location));
            field = (y & 255) << 14;
            location |= field;
            *playerLocation = location;
        }
        {
            uint8_t *frame = *(uint8_t **)(*(uint8_t **)(player + 8) + 12);
            register int32_t horizontal __asm__("$5") = *(int16_t *)(frame + 4);
            register int32_t vertical __asm__("$4");
            __asm__("" : "=r"(horizontal) : "0"(horizontal));
            scratch.position.word[0] = horizontal;
            vertical = -*(int16_t *)(frame + 16);
            __asm__("" : "=r"(vertical) : "0"(vertical));
            scratch.position.word[1] = vertical;
            angle = ratan2(vertical, horizontal);
            __asm__("" : "=r"(angle) : "0"(angle));
            angle += 256;
        }
    }
    pointerCount = 0;
    if (angle < 0) {
        angle += 4096;
        if (angle < 0)
            angle += 511;
    }
    {
        register const int8_t (*table)[6] __asm__("$4");
        register int32_t index __asm__("$2");
        register int32_t tableOffset __asm__("$3");
        __asm__("" : "=r"(angle) : "0"(angle));
        index = angle >> 9;
        __asm__("" : "=r"(index) : "0"(index));
        table = mapPointerOffsets;
        __asm__("" : "=r"(table) : "0"(table));
        tableOffset = index * sizeof(*table);
        tableOffset += (uintptr_t)table;
        offsets = (const int8_t *)(uintptr_t)tableOffset;
    }
    {
        typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
        register const int8_t *offset __asm__("$3") = offsets;
        register uint8_t *xy __asm__("$4") = (uint8_t *)&scratch;
        __asm__("" : "=r"(offset), "=r"(xy), "=r"(pointerCount)
                : "0"(offset), "1"(xy), "2"(pointerCount));
        do {
            ((PointerField *)xy)->xy = *offset++;
            xy += 4;
        } while (++pointerCount < 6);
    }

    {
        register uint32_t quadOffset __asm__("$2") = MAP_OFFSET(0x1ded4);
        __asm__("" : "=r"(quadOffset) : "0"(quadOffset));
        pointer = (MapQuad *)(base + quadOffset);
    }
    EGSDisplayBuildPoly4F((uint8_t *)pointer, 0x005cffff, 0, 0, 0, 0);
    EGSDisplayBuildPoly4F((uint8_t *)(pointer + 1), 0, 0, 0, 0, 0);
    ((MapQuad *)(base + MAP_OFFSET(0x1ded4)))->priority = 1;
    ((MapQuad *)(base + MAP_OFFSET(0x1def4)))->priority = 2;
    {
        register uint8_t *view __asm__("$17") = (uint8_t *)&scratch;
        register MapQuad *quad __asm__("$16");
        __asm__("" : "=r"(view) : "0"(view));
        quad = pointer;
        __asm__("" : "=r"(view), "=r"(quad) : "0"(view), "1"(quad));
        do {
            typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
            register int32_t j __asm__("$6") = 0;
            register uint8_t *field __asm__("$5") = view;
#define MAP_XY(x, y) (((uint32_t)(x) & 0xffff) | ((uint32_t)(y) << 16))
            quad->points[0] = MAP_XY(scratch.center[0] + scratch.pointer[2],
                                    scratch.center[1] + scratch.pointer[3]);
            quad->points[1] = MAP_XY(scratch.center[0] + scratch.pointer[0],
                                    scratch.center[1] + scratch.pointer[1]);
            quad->points[2] = MAP_XY((uint16_t)scratch.center[0], (uint16_t)scratch.center[1]);
            quad->points[3] = MAP_XY(scratch.center[0] + scratch.pointer[4],
                                    scratch.center[1] + scratch.pointer[5]);
            __asm__("" : "=r"(field), "=r"(j) : "0"(field), "1"(j));
            do {
                register int32_t val __asm__("$2") = ((PointerField *)field)->xy;
                __asm__("" : "=r"(val) : "0"(val));
                if (val > 0)
                    ((PointerField *)field)->xy = val + 1;
                else if (val < 0)
                    ((PointerField *)field)->xy = val - 1;
                field += 4;
            } while (++j < 6);
            if (!quad->link)
                EGSDisplayAddPoly(camera, (uint8_t *)quad);
        } while ((int32_t)(uintptr_t)++quad < (int32_t)(uintptr_t)(pointer + 2));
    }

    {
        register int32_t group __asm__("$22");
        register uint32_t lineOffset __asm__("$18");
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        group = 3;
        __asm__("" : "=r"(group) : "0"(group));
        lineOffset = MAP_OFFSET(0x6b88);
        __asm__("" : "=r"(group), "=r"(lineOffset) : "0"(group), "1"(lineOffset));
        do {
            register uint8_t *line __asm__("$16") = base + lineOffset;
            EGSDisplayBuildLineF(line, 0x00f0b4b4, 0x04000400, 0x04000400);
            EGSDisplayAddPoly(camera, line);
            *(int16_t *)(line + 4) = group;
            lineOffset += 24;
        } while (++i < 2);
    }

    {
        register uint32_t visible __asm__("$23");
        register uint32_t visibilityResult __asm__("$2");
        register int32_t outline __asm__("$22");
        register int32_t count __asm__("$16") = map->count;
        instructionMode = 9;
        if (count <= 0)
            goto draw_instructions;
        i = 0;
        visibilityResult = sf_func_801425F0(instructionMode);
        __asm__("" : "=r"(count) : "0"(count), "r"(visibilityResult));
        visible = visibilityResult;
        if (count > 0) {
            outline = 2;
            __asm__("" : "=r"(outline), "=r"(visible), "=r"(i)
                    : "0"(outline), "1"(visible), "2"(i));
            do {
                register const uint32_t *markers __asm__("$2") = map->markers;
                register uint32_t markerOffset __asm__("$3");
                register uint32_t marker __asm__("$16"), packed __asm__("$16");
                register uint32_t quadIndex __asm__("$2");
                register uint32_t quadBase __asm__("$3");
                MapQuad *quad;
                __asm__("" : "=r"(markers) : "0"(markers));
                markerOffset = i * 4;
                marker = *(const uint32_t *)((const uint8_t *)markers + markerOffset);
                if (!(((int32_t)visible >> (marker & 15)) & 1))
                    goto next_marker;
                quadBase = MAP_OFFSET(0x1df14);
                __asm__("" : "=r"(quadBase) : "0"(quadBase));
                quadIndex = (i << 6) + quadBase;
                quad = (MapQuad *)(base + quadIndex);
                EGSDisplayBuildPoly4F((uint8_t *)quad, 0x00c08000, 0, 0, 0, 0);
                EGSDisplayBuildPoly4F((uint8_t *)(quad + 1), 0, 0, 0, 0, 0);
                quad[1].priority = outline;
                if ((marker & 0x003ffff0) == 0x001509c0)
                    goto default_pos;
                {
                    register int32_t x __asm__("$3"), y __asm__("$2");
                    x = (int32_t)(marker << 18) >> 22;
                    x &= 65535;
                    __asm__("" : "=r"(x) : "0"(x));
                    y = (int32_t)(marker << 10) >> 24;
                    y = (uint32_t)y << 16;
                    packed = (uint32_t)x | (uint32_t)y;
                }
                goto draw_marker;
default_pos:
                packed = 0x04000400;
draw_marker:
                InterfacePlaceQuad((uint8_t *)quad, camera, packed, 1, 1);
                InterfacePlaceQuad((uint8_t *)(quad + 1), camera, packed, 2, outline);
next_marker:
                i++;
            } while (i < map->count);
        }
        __asm__ volatile("" : : "r"(visible));
        instructionMode = 9;
    }
#undef MAP_XY
draw_instructions:
    __asm__("" : "=r"(instructionMode) : "0"(instructionMode));
    iDrawInstructions(instructionMode, 10);
}

void iFlashMapMarkers(void)
{
    struct MapList { int32_t count; uint32_t *items; int32_t pad[2]; };
    extern struct MapList MenuMapLists_80142280[];
    extern uint8_t *MenuGlobal_80114920;
    extern int16_t MenuShort_8012B02C;
    extern int32_t mCurItem;
    extern volatile uint32_t MapMarkerTick_8011F668;
    extern void MenuCallee_80057A98(uint8_t *, int32_t, uint32_t, int32_t, int32_t);
    struct {
        uint32_t colorA;
        uint32_t colorB;
        uint32_t unused[2];
        uint32_t color;
        uint32_t padding;
    } scratch;
    uint8_t *quad = MenuGlobal_80114920 + MAP_OFFSET(0x1ded4);
    uint32_t *entry;

#define BLEND_MAP_COLOR(sine) do { \
    register int32_t weight __asm__("$7") = ((sine) + 0x1000) >> 5; \
    register int32_t scale __asm__("$2") = 0x100; \
    register int32_t other __asm__("$9"); \
    register uint8_t *colorPtr __asm__("$2"); \
    register uint8_t *out __asm__("$3"); \
    register const uint8_t *right __asm__("$6"); \
    register const uint8_t *left __asm__("$5"); \
    register uint8_t *end __asm__("$8"); \
    __asm__ ("" : "=r"(scale) : "0"(scale)); \
    other = scale - weight; \
    __asm__ ("" : "=r"(weight), "=r"(other) : "0"(weight), "1"(other)); \
    colorPtr = (uint8_t *)&scratch.color; \
    __asm__ ("" : "=r"(colorPtr) : "0"(colorPtr)); \
    out = colorPtr; \
    __asm__ ("" : "=r"(out) : "0"(out)); \
    right = (const uint8_t *)&scratch.colorB; \
    left = (const uint8_t *)&scratch.colorA; \
    end = (uint8_t *)&scratch.color + 3; \
    __asm__ ("" : "=r"(out), "=r"(right), "=r"(left), "=r"(end) \
                : "0"(out), "1"(right), "2"(left), "3"(end)); \
    *((volatile uint8_t *)&scratch.color + 3) = 0; \
    do { \
        register int32_t channel __asm__("$2") = *(const volatile uint8_t *)left; \
        register int32_t product __asm__("$4"); \
        register int32_t otherProduct __asm__("$11"); \
        register int32_t blended __asm__("$2"); \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        product = weight * channel; \
        __asm__ ("" : "=r"(product), "=r"(right) : "0"(product), "1"(right) : "memory"); \
        channel = *(const volatile uint8_t *)right; \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        otherProduct = other * channel; \
        ++left; \
        blended = (product + otherProduct) >> 8; \
        __asm__ ("" : "=r"(blended) : "0"(blended), "r"(product)); \
        *out++ = (uint8_t)blended; \
        __asm__ ("" : "=r"(right) : "0"(right) : "memory"); \
        ++right; \
    } while ((int32_t)out < (int32_t)end); \
} while (0)

    if (mCurItem >= 0) {
        register uint32_t tick __asm__("$4");
        register int32_t item __asm__("$6");
        register uint32_t opcode __asm__("$3");
        register uint32_t entryMask __asm__("$5");
        scratch.colorA = 0x00a4a45c;
        tick = MapMarkerTick_8011F668;
        scratch.colorB = 0x00c05c00;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        entryMask = 0x3ffff0;
        __asm__ ("" : "=r"(entryMask) : "0"(entryMask));
        opcode = 0x28000000;
        __asm__ ("" : "=r"(opcode) : "0"(opcode) : "memory");
        *(uint32_t *)(quad + 12) = scratch.color | opcode;
        item = mCurItem;
        entry = &MenuMapLists_80142280[MenuShort_8012B02C].items[item];
        if ((*entry & entryMask) != 0x1509c0) {
            register int32_t markerBase __asm__("$5") = MAP_OFFSET(0x1df14);
            register int32_t quadOffset __asm__("$2");
            register uint32_t angle __asm__("$4");
            register uint8_t *heap __asm__("$3");
            register uint32_t rgb __asm__("$2");
            __asm__ ("" : "=r"(markerBase) : "0"(markerBase));
            rgb = 0x005c5cff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb));
            scratch.colorA = rgb;
            rgb = 0x0000ffff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb) : "memory");
            scratch.colorB = rgb;
            __asm__ ("" : "=r"(item) : "0"(item) : "memory");
            quadOffset = item * 64 + markerBase;
            __asm__ ("" : "=r"(quadOffset) : "0"(quadOffset));
            angle = MapMarkerTick_8011F668;
            heap = MenuGlobal_80114920;
            angle <<= 8;
            __asm__ ("" : "=r"(angle), "=r"(heap) : "0"(angle), "1"(heap));
            quad = heap + quadOffset;
            BLEND_MAP_COLOR(rsin((int32_t)angle));
            *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
            if (*(uint32_t *)quad != 0) {
                register uint32_t ticks __asm__("$3") = MapMarkerTick_8011F668;
                register uint32_t encoded __asm__("$2") = *(volatile uint32_t *)entry;
                register int32_t frame __asm__("$7") = (ticks >> 1) & 3;
                register uint32_t x __asm__("$3");
                register uint32_t position __asm__("$6");
                __asm__ ("" : "=r"(encoded), "=r"(frame) : "0"(encoded), "1"(frame));
                x = (uint16_t)((int32_t)(encoded << 18) >> 22);
                __asm__ ("" : "=r"(x) : "0"(x));
                position = x | ((uint32_t)((int32_t)(encoded << 10) >> 24) << 16);
                __asm__ ("" : "=r"(position) : "0"(position));
                if (frame >= 2) {
                    frame = 5 - frame;
                } else {
                    ++frame;
                }
                __asm__ ("" : "=r"(frame) : "0"(frame));
                MenuCallee_80057A98(quad, 0, position, frame, frame);
            }
        }
    } else {
        register uint32_t tick __asm__("$4") = MapMarkerTick_8011F668;
        scratch.colorA = 0x005cffff;
        scratch.colorB = 0x00005cff;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
    }
#undef BLEND_MAP_COLOR
}
