#include "sf/recovered.h"

/* Claude MAIN matcher round 10: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iInterfaceThreatAdd: adds threat marker i (128-byte record at interface +744 + i*128) to the interface display list and offsets its four packed screen corners by (-3,+3), (-3,-3), (+3,+3), (+3,-3) as a white POLY_F4. The corner adds go through a nested inline helper that adds the packed 16-bit halves through memory, which is what gives retail its stack round trip */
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
    Threat *t = (Threat *)(iface + ((i << 7) + 0x2E8));
    EGSDisplayAddPoly(*(int32_t *)(iface + 0x1C), t->prim);
    t->code = 0x28FFFFFF;
    t->xy[0] = XYAdd(t->xy[0], 0x0003FFFD);
    t->xy[1] = XYAdd(t->xy[1], 0xFFFDFFFD);
    t->xy[2] = XYAdd(t->xy[2], 0x00030003);
    t->xy[3] = XYAdd(t->xy[3], 0xFFFD0003);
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

/* iGameCameraUpdateShake: offsets the camera frame position by the current shake displacement (camera +5260..+5268; the frame stores y negated) - written straight into a root frame (+32 == NULL), else through EGSFrameSetPosition. The position is passed through a pointer local, which gives the retail argument order and register choice */
void iGameCameraUpdateShake(uint8_t *camera)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    SfVector pos;
    uint8_t *frame = **(uint8_t ***)camera;
    SfVector *pp = &pos;

    pos.vx = *(int32_t *)(frame + 20);
    pos.vy = *(int32_t *)(frame + 24);
    pos.vz = *(int32_t *)(frame + 28);
    pos.vy = -pos.vy;
    pos.vx += *(int32_t *)(camera + 5260);
    pos.vy += *(int32_t *)(camera + 5264);
    pos.vz += *(int32_t *)(camera + 5268);
    {
        uint8_t *f = **(uint8_t ***)camera;
        if (*(int32_t *)(f + 32) == 0) {
            *(int32_t *)(f + 20) = pos.vx;
            *(int32_t *)(f + 24) = -pos.vy;
            *(int32_t *)(f + 28) = pos.vz;
        } else {
            EGSFrameSetPosition(f, 0, pp);
        }
    }
}

/* iGameCameraScriptedCamGetPathFromGobj: copies the path of script object gobj into out (8-byte points, *count set): a plain path is a count plus a point table (point flag -1); a linked path (linked != 0) is walked as 12-byte nodes (x, y, z, flags & 15, next index at +8, -1 ends). The register-asm hint on next ($3) emits no instruction; it keeps the next node index in v1 as retail does */
void iGameCameraScriptedCamGetPathFromGobj(int16_t *gobj, uint8_t linked, struct { int16_t x, y, z, flags; } *out, int32_t *count, int32_t which)
{
    typedef struct { int16_t x, y, z, flags; } SfPathPoint;
    typedef struct { int16_t x, y, z; uint16_t flags; int8_t next; uint8_t pad[3]; } SfPathNode;
    typedef struct { int32_t count; SfPathPoint *points; } SfPathInfo;
    extern void LevelGetPathInfo(int16_t id, int32_t which, void *out);
    void *path;
    int32_t i;

    LevelGetPathInfo(gobj[1], which, &path);
    if (!linked) {
        *count = ((SfPathInfo *)path)->count;
        for (i = 0; i < *count; i++) {
            out[i].x = ((SfPathInfo *)path)->points[i].x;
            out[i].y = ((SfPathInfo *)path)->points[i].y;
            out[i].z = ((SfPathInfo *)path)->points[i].z;
            out[i].flags = -1;
        }
    } else {
        SfPathNode *node;
        /* Register hint (SF1-derived technique): retail keeps the next node index in v1. */
        register int32_t next __asm__("$3") = 0;
        uint8_t *base = (uint8_t *)path;

        *count = 0;
        do {
            node = (SfPathNode *)(next * 12 + (uintptr_t)base);
            out[*count].x = node->x;
            out[*count].y = node->y;
            out[*count].z = node->z;
            out[*count].flags = node->flags & 0xf;
            (*count)++;
            next = node->next;
        } while (next != -1);
    }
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

/* iInterfaceCountdownPlace: moves the countdown string (interface +0xC44) to the packed countdown anchor (+0x2E4: x in the low half, y in the high half) relative to the interface origin (+4/+8), sliding it down by (12 - scroll) * 68 / 12 - 30 while the interface scrolls in (+40). The scale is a nested inline helper; the register-asm hint inside it ($3) emits no instruction and keeps the scaled slide in v1 as retail does */
void iInterfaceCountdownPlace(uint8_t *iface)
{
    auto inline int32_t scale(int32_t a, int32_t b);
    inline int32_t scale(int32_t a, int32_t b)
    {
        /* Register hint: retail keeps the scaled slide in v1. */
        register int32_t p __asm__("$3") = a * b;
        return p / 12 - 30;
    }
    int32_t pos = *(int32_t *)(iface + 0x2E4);
    int32_t x = (pos & 0xFFFF) + *(int32_t *)(iface + 4);
    TextMoveString(*(int32_t *)(iface + 0xC44), x,
                   (pos >> 16) + scale(12 - *(int32_t *)(iface + 0x28), 68) + *(int32_t *)(iface + 8));
}

/* iJoystickUpdateStrafeState: records the previous strafe state (+0x1F0) and picks the new one (+0x1F4): unless the controller type (+12 of the pad block) is 8, scans the first three of four 28-byte stick records for a non-zero direction (bit 7 of each word cleared on a stack copy through the tagged bit-array macro) with a non-zero vector, then sets 1 (found, or mode 3/4), the mode itself (2) or 3 when the strafe mode byte (+0x1A) is set; otherwise keeps a 2/3 state for pad types 1/2 when nothing was found, else clears it. The register-asm hint on st ($9) emits no instruction; it keeps the state block in t1 as retail does */
void iJoystickUpdateStrafeState(uint8_t *joy)
{
    #define BIT_CLEAR(ptr, idx) { \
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
            bits_[word_] &= ~mask_; \
        }
    /* Register hint: retail keeps the strafe state block in t1. */
    register uint8_t *st __asm__("$9") = *(uint8_t **)(*(uint8_t **)(joy + 0x20) + 0xDC);
    uint8_t found;
    int32_t i;
    int32_t *base;
    uint8_t mode;

    *(int32_t *)(st + 0x1F0) = *(int32_t *)(st + 0x1F4);
    found = 0;
    base = *(int32_t **)(st + 0x60);
    if ((*(uint8_t **)(joy + 0x10))[0xC] != 8) {
        for (i = 0; i < 4; i++) {
            int32_t *e = &base[i * 7];
            int32_t a = e[0], b = e[1];
            BIT_CLEAR(&a, 7);
            BIT_CLEAR(&b, 7);
            if (i != 3 && (a != 0 || b != 0) && (e[2] != 0 || e[3] != 0 || e[4] != 0)) {
                found = 1;
                break;
            }
        }
        mode = st[0x1A];
        if (mode != 0) {
            if (found || mode == 3 || mode == 4)
                *(int32_t *)(st + 0x1F4) = 1;
            else if (mode == 2)
                *(int32_t *)(st + 0x1F4) = mode;
            else
                *(int32_t *)(st + 0x1F4) = 3;
            return;
        }
        if (!found) {
            uint8_t c = (*(uint8_t **)(joy + 0x10))[0xC];
            if ((c == 1 || c == 2) && (*(int32_t *)(st + 0x1F4) == 2 || *(int32_t *)(st + 0x1F4) == 3))
                return;
        }
    }
    *(int32_t *)(st + 0x1F4) = 0;
}
