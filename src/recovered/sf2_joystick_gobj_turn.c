#include <stdint.h>

/* JoystickGobjTurn: SF2 prototype SYPHON.MAP name (SF2 entry after iJoystickHandleDirectionalInput, same
 * 0x524-byte size; SF2's iMovementGobjTurn calls it with the controller's direction vector). Fresh C.
 * Copies the pad's direction into *dir and, unless it is zero, accumulates a yaw velocity into the
 * object's +0xF0 vector: direct ratan2 steering when object flag 0x24 is set, otherwise the eased
 * turn toward the stick angle relative to the (optionally lock-on-offset) facing, with the 1/32,
 * 1/20 or 1/26 blends selected by controller mode. Field names are guesses.
 * Frame notes: the unused 24-byte array reproduces retail's empty slot at sp+0x10, and the 8-byte
 * yaw array is retail's sp+0x48 slot; wrap() is the same nested auto inline helper used by
 * i_joystick_update_target_angle.c, which is why the wrapped angles live in memory. */

void JoystickGobjTurn(uint8_t *gobj, void *dir0)
{
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t vx, vy, vz, pad; } Vec;
typedef struct { int16_t vx, vy, vz, pad; } SVec;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;

extern int32_t ratan2(int32_t y, int32_t x);
extern void *memset(void *p, int32_t c, uint32_t n);
extern Mat *RotMatrixYXZ(SVec *r, Mat *m);
extern Vec D_8010A3D0;

    Vec *dir = (Vec *)dir0;

    uint8_t *js = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    int32_t unused[6];
    Vec turn;
    Vec cur;
    int32_t yaw[2];
    uint8_t *pad;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0)
        return;
    pad = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    if (pad == 0)
        return;
    *dir = *(Vec *)(pad + 0x18);
    if (dir->vx == 0 && dir->vy == 0 && dir->vz == 0)
        return;
    turn = D_8010A3D0;
    if (OBJ_FLAG(gobj, 0x24)) {
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        yaw[0] = ratan2(dir->vx, dir->vz);
        turn.vy = (yaw[0] - cur.vy) << 12;
    } else {
        uint8_t lock;
        Vec pos;
        Vec fwd;
        Mat m;
        SVec rot;
        SVec tmp;
        int32_t ang;
        int32_t d;
        int32_t amt;
        int32_t ad;
        int32_t py;
        uint8_t near;

        lock = 0;
        if (*(int32_t *)(js + 0x24C) == 5 || *(int32_t *)(js + 0x24C) == 3)
            lock = 1;
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0xA0);
        pos = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        if (lock) {
            pos.vy = -*(int32_t *)(js + 0x218) + pos.vy;
            wrap(&pos.vy);
            cur.vy -= *(int32_t *)(js + 0x214) << 12;
        }
        memset(&tmp, 0, 8);
        tmp.vx = pos.vx;
        tmp.vy = pos.vy;
        tmp.vz = pos.vz;
        rot = tmp;
        RotMatrixYXZ(&rot, &m);
        fwd.vx = m.m[0][2];
        fwd.vy = m.m[1][2];
        fwd.vz = m.m[2][2];
        py = pos.vy;
        ang = ratan2(dir->vx, dir->vz);
        if (lock) {
            ang -= *(int32_t *)(js + 0x220);
            wrap(&ang);
        }
        d = ang - py;
        wrap(&d);
        amt = d << 12;
        if ((d < 0 ? -d : d) >= 0x78F) {
            if (*(uint8_t *)(*(uint8_t **)(gobj + 0x10) + 0xC) == 9)
                amt = 0;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2
                     && ((*(uint8_t *)(js + 0x1A) == 1 && d < 0) || (*(uint8_t *)(js + 0x1A) == 2 && d > 0)))
                amt = -amt;
        }
        if (*(uint8_t *)(js + 0x211) != 1) {
            near = 0;
            if (*(int32_t *)(js + 0x88) == 0 || *(int32_t *)(js + 0x88) == 2
                || *(int32_t *)(js + 0x8C) == 0 || *(int32_t *)(js + 0x8C) == 2)
                near = 1;
            ad = (d >= 0) ? d : -d;
            if (*(int32_t *)(js + 0x24C) == 1 && ad < 0x438 && !near)
                turn.vy = (cur.vy * 8 + amt * 3) / 32;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2 || (*(int32_t *)(js + 0x1F4) != 0 && ad >= 0x3C8))
                turn.vy = (cur.vy * 8 + amt * 3) / 20;
            else
                turn.vy = (cur.vy * 5 + amt * 10) / 26;
        } else
            turn.vy = (cur.vy * 5 + amt * 10) / 26;
        if (lock)
            turn.vy += *(int32_t *)(js + 0x21C) << 12;
    }
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF0) += turn.vx;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF4) += turn.vy;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF8) += turn.vz;
}
