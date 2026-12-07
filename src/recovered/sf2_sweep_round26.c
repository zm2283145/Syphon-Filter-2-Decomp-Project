#include "sf/recovered.h"

/* Bulk sweep round 26: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* CameraPrepareForDisplay: Saves each active camera's frame matrix and projection, then rescales both cameras for display. */
void CameraPrepareForDisplay(void)
{
    extern uint32_t gCameraList[2];
    extern uint32_t gCameraOriginalMatrices[];
    extern int32_t gCameraOriginalProjections[];
    extern void iCameraScale(uint32_t *camera);
    int32_t i;
    SfFrame *frame;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            frame = **(SfFrame ***)gCameraList[i];
            EGSFrameGetMatrix(frame, 0, (SfMatrixTranslation32View *)&gCameraOriginalMatrices[i * 8]);
            gCameraOriginalProjections[i] = *(uint16_t *)(*(uint8_t **)gCameraList[i] + 4);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            iCameraScale((uint32_t *)gCameraList[i]);
    }
}

/* iJoystickUpdateRetreatState: Updates the joystick retreat state from the stick position, the camera block and the player's action flags. */
void iJoystickUpdateRetreatState(uint8_t *gobj)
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
    struct v4 { int32_t a, b, c, d; };
    uint8_t *info = *(uint8_t **)(gobj + 32);
    register uint8_t *joy asm("$6") = *(uint8_t **)(info + 220);
    uint8_t *cam = *(uint8_t **)(info + 224);
    uint32_t old = *(uint32_t *)(joy + 492);
    struct v4 s = *(struct v4 *)(joy + 296);
    uint8_t *sub = joy + 280;
    uint32_t state;
    register int32_t lo asm("$4");
    int32_t hi;

    if (joy[529] != 1 && BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 1))
        state = 0;
    lo = -2633;
    hi = 2633;
    do {
        if (*(uint32_t *)(joy + 492) >= 2 && *(int32_t *)(joy + 504) == 3) {
            state = 4;
            if (old == 5)
                state = 5;
        } else {
            state = 0;
            if ((uint32_t)((*(uint8_t **)(gobj + 16))[12] - 1) < 2 && *(int32_t *)(cam + 308) == 0 && joy[26] == 0) {
                if (s.a || s.b || s.c) {
                    if (old < 2) {
                        if (s.c >= lo) {
                            state = 0;
                            break;
                        }
                    } else {
                        if (s.c > hi) {
                            state = 0;
                            break;
                        }
                    }
                    if (old == 1) {
                        *(int32_t *)(sub + 52) = -1;
                        state = 2;
                    } else if (old == 2) {
                        if (*(int32_t *)(sub + 52) < -2) {
                            state = 4;
                        } else {
                            *(int32_t *)(sub + 52) = *(int32_t *)(sub + 52) - 1;
                            state = 2;
                        }
                    } else {
                        state = 5;
                        if (old == 4)
                            state = 4;
                    }
                } else {
                    state = 1;
                    if (old == 2)
                        state = 3;
                }
            }
        }
    } while (0);
    *(uint32_t *)(joy + 488) = old;
    *(uint32_t *)(joy + 492) = state;
#undef BIT_ARRAY_TEST
}

/* VIRTUALObjDispatch: VIRTUAL object message dispatcher: teleports the player, switches the camtroller to a fixed position or requests get-behind, and handles the virtual-mission triggers. */
typedef struct { int32_t vx, vy, vz, pad; } VirtPos; typedef struct { uint16_t type; uint16_t pad2; int32_t sender; int32_t id; int32_t data; } VirtMsg; void VIRTUALObjDispatch(VirtMsg *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint32_t gExeTick;
    extern void func_80043F24(int16_t id, VirtPos *out);
    extern void func_8005633C(uint8_t *joy, int32_t mode, VirtPos *pos, int32_t a, int32_t b);
    extern void func_80055EB8(uint8_t *joy);
    extern void func_80047E3C(uint8_t *gobj, int32_t id, int32_t a, int32_t b);
    extern uint8_t func_8002D6D8(int32_t a);
    extern void func_801621C0(uint8_t *info);
    int16_t sid = msg->id;
    uint8_t *info = gameObjectsInfo + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = gameObjectsInfo[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (cls == 0x5B) {
            if (!(info[36] & 0x20)) {
                int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
                uint8_t *g;

                info[36] |= 0x20;
                g = (uint8_t *)gGobjArray[link];
                if (g != 0 && g[38] == 12) {
                    int32_t ok = *(uint32_t *)(g + 4) >= gExeTick;

                    if (ok) {
                        info[36] &= 0xDF;
                        func_80047E3C((uint8_t *)gGobjArray[msg->sender], id, -1, 0);
                    }
                }
            }
        } else if (cls == 0x1E) {
            int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
            uint8_t *joy = (uint8_t *)gGobjArray[msg->data];
            VirtPos pos;

            func_80043F24(sid, &pos);
            func_8005633C(joy, 1, &pos, 0, 1);
            if (link != -1) {
                if (gameObjectsInfo[link * 76 + 42] == 0x5B) {
                    int32_t next = *(int32_t *)&gameObjectsInfo[link * 76 + 48];
                    uint8_t ok = 1;

                    if (next != -1) {
                        uint8_t *g = (uint8_t *)gGobjArray[next];

                        if (g[38] == 12)
                            ok = *(uint32_t *)(g + 4) >= gExeTick;
                    }
                    if (ok)
                        func_80047E3C(joy, link, -1, 0);
                }
            }
        } else if (cls == 0x17) {
            if (!(info[36] & 0x20) && func_8002D6D8(0))
                info[36] |= 0x20;
        }
    } else if (msg->type == 17) {
        if (cls == 0x1E) {
            uint8_t *player = gPlayerInfo;
            VirtPos pos;

            func_80043F24(sid, &pos);
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 32) + 224) + 308) == 6)
                func_80055EB8(player);
            func_8005633C(player, 0, &pos, 0, 1);
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        info[36] = *(int32_t *)msg->data;
    } else if (msg->type == 2) {
        func_801621C0(obj);
    }
}

/* WeaponDetermineGrenadeInitialVelocity: Computes a thrown grenade's initial velocity: from the facing direction when there is no target, otherwise from the target position with random spread, through the trajectory solver. */
typedef struct { int32_t x, y, z, pad; } SfGrnVec; typedef struct { int16_t x, y, z, pad; } SfGrnSVec; static inline void sfAngleToVectorYX(SfGrnVec *angles, SfGrnVec *vector) { extern void RotMatrixYXZ(SfGrnSVec *r, int16_t *m); int16_t matrix[16]; SfGrnSVec copy; SfGrnSVec rotation;  memset(&rotation, 0, 8); rotation.x = angles->x; rotation.y = angles->y; rotation.z = angles->z; copy = rotation; RotMatrixYXZ(&copy, matrix); vector->x = matrix[2]; vector->y = matrix[5]; vector->z = matrix[8]; } void WeaponDetermineGrenadeInitialVelocity(uint8_t *gobj, uint8_t *target, int32_t speed, int32_t spread,
                                           SfGrnVec *targetPos, SfGrnVec *from, SfGrnVec *out)
{
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    extern int32_t ratan2(int32_t y, int32_t x);
    extern void func_80040518(uint8_t *target, SfGrnVec *out);
    extern int rand(void);
    extern void sfTrajectory(SfGrnVec *from, SfGrnVec *to, int32_t speed, int32_t angle, SfGrnVec *out) __asm__("func_80040098");
    SfGrnVec dir;
    SfGrnVec ang;
    SfGrnVec tpos;
    SfGrnVec base;

    if (target == 0 && targetPos == 0) {
        int16_t *m;
        int32_t scale;

        if (OBJ_FLAG(gobj, 25)) {
            m = ***(int16_t ****)(*(uint8_t **)(gobj + 0x20) + 0xE0);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        } else {
            m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        }
        if (dir.y != 0) {
            dir.y = 0;
            GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        }
        ang.y = ratan2(dir.x, dir.z);
        speed /= 4;
        ang.x = -speed;
        ang.z = 0;
        sfAngleToVectorYX(&ang, &dir);
        scale = speed * 96 + 0x38000;
        out->x = EGSMathFIXMul(dir.x, scale);
        out->y = EGSMathFIXMul(dir.y, scale);
        out->z = EGSMathFIXMul(dir.z, scale);
        base = *(SfGrnVec *)(*(uint8_t **)(gobj + 0xC) + 0x20);
        out->x += base.x;
        out->y += base.y;
        out->z += base.z;
    } else {
        if (targetPos != 0) {
            tpos.x = targetPos->x;
            tpos.y = targetPos->y;
            tpos.z = targetPos->z;
        } else {
            func_80040518(target, &tpos);
            if (spread != 0) {
                tpos.x += rand() % spread - (spread >> 1);
                tpos.z += rand() % spread - (spread >> 1);
            }
        }
        sfTrajectory(from, &tpos, speed, -0x400, out);
    }
#undef OBJ_FLAG
}

/* ParticleBuildGlass: Builds the shattered-glass particle polygons: random shard triangles over the pane, each oriented with ratan2 and sized with SquareRoot0. */
typedef struct { int32_t x, y, z; } GlassVec; void ParticleBuildGlass(uint8_t *shard, GlassVec *start, GlassVec *delta, GlassVec *end, int32_t kind,
                        int32_t textured)
{
    extern int rand(void);
    extern int32_t ratan2(int32_t y, int32_t x);
    extern int32_t SquareRoot0(int32_t a);
    extern void func_8007282C(uint8_t *poly, int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                     int32_t x2, int32_t y2);
    GlassVec *pos = (GlassVec *)shard;
    int32_t midX, midY, midZ;
    int32_t cx, cy, cz;
    int32_t ax, ay, az;
    int32_t bx, by, bz;
    int32_t tx, ty, tz;
    int32_t r, tmp;

    midX = (start->x + (delta->x >> 1) + end->x) >> 1;
    midY = (start->y + (delta->y >> 1) + end->y) >> 1;
    midZ = (start->z + (delta->z >> 1) + end->z) >> 1;
    pos->x = (start->x + (delta->x >> 1) + midX) >> 1;
    cx = pos->x;
    cy = (start->y + (delta->y >> 1) + midY) >> 1;
    pos->y = cy;
    cz = (start->z + (delta->z >> 1) + midZ) >> 1;
    pos->z = cz;
    ax = start->x - cx;
    az = start->z - cz;
    bx = ax + delta->x;
    bz = az + delta->z;
    ay = start->y - cy;
    by = ay + delta->y;
    r = (rand() & 0xF) + 8;
    tx = ((midX - cx) * r) >> 3;
    tz = ((midZ - cz) * r) >> 3;
    ty = ((midY - cy) * r) >> 3;
    if (kind == 6) {
        tmp = ax; ax = az; az = tmp;
        tmp = bx; bx = bz; bz = tmp;
        tmp = tx; tx = tz; tz = tmp;
        cx = cz;
    }
    if (textured)
        func_8007282C(shard + 0x30, cx + ax, cy + ay, cx + bx, cy + by, cx + tx, cy + ty);
    else
        *(int16_t *)(shard + 0x36) = 3;
    *(int16_t *)(shard + 0x58) = ratan2(ay, ax);
    *(int16_t *)(shard + 0x5A) = SquareRoot0(ay * ay + ax * ax);
    *(int16_t *)(shard + 0x5C) = az;
    *(int16_t *)(shard + 0x2A) = ratan2(by, bx);
    *(int16_t *)(shard + 0x5E) = SquareRoot0(by * by + bx * bx);
    *(int16_t *)(shard + 0x60) = bz;
    *(int16_t *)(shard + 0x2C) = ratan2(ty, tx);
    *(int16_t *)(shard + 0x62) = SquareRoot0(ty * ty + tx * tx);
    *(int16_t *)(shard + 0x64) = tz;
    *(int16_t *)(shard + 0x24) = 0;
}
