#include "sf/recovered.h"

/* Bulk sweep round 29: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraUpdateTargetBasePosition: Rotates the camera target offset by the target object orientation and updates the camera target base position. */
static inline void sfRot(int32_t *rr, int16_t *mm) { struct { int16_t x, y, z, pad; } sv, t; extern void RotMatrixYXZ(); memset(&t, 0, 8); t.x = rr[0]; t.y = rr[1]; t.z = rr[2]; sv = t; RotMatrixYXZ(&sv, mm); } static inline void sfAxis(int32_t *rr, int32_t *out) { struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } m; sfRot(rr, &m.m[0][0]); out[0] = m.m[0][2]; out[1] = m.m[1][2]; out[2] = m.m[2][2]; } void iGameCameraUpdateTargetBasePosition(uint8_t *cam)
{
    typedef struct SfGcVec { int32_t x, y, z, pad; } SfGcVec;
    typedef struct SfGcMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcMatrix;
    extern SfGcVec D_8010940C;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSMath_VectorModulus(SfGcVec *v, int32_t *len);
    extern void sfNormal(SfGcVec *in, SfGcVec *out) __asm__("GTEMath_VectorNormal");
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    SfGcVec base;
    SfGcVec rot;
    SfGcVec axis;
    SfGcVec off;
    SfGcVec res;
    SfGcVec up = D_8010940C;
    uint8_t *gobj;
    int32_t zoom;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.x = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(SfGcVec *)(gobj + 2280);
    }
    sfAxis(&rot.x, &axis.x);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 1948) == 0) {
        zoom = *(int32_t *)(gobj + 1956);
    } else {
        *(SfGcVec *)&zoom = *(SfGcVec *)(gobj + 1956);
    }
    off.x = EGSMathFIXMul(axis.x, zoom);
    off.y = EGSMathFIXMul(axis.y, zoom);
    off.z = EGSMathFIXMul(axis.z, zoom);
    base = *(SfGcVec *)(*(uint8_t **)(cam + 156) + 4);
    base.x += *(int32_t *)(cam + 0x129c);
    base.y += *(int32_t *)(cam + 0x12a0);
    base.z += *(int32_t *)(cam + 0x12a4);
    res.x = base.x - off.x;
    res.y = base.y - off.y;
    res.z = base.z - off.z;
    if (*(int32_t *)(cam + 0x134) == 1) {
        SfGcVec tgt;
        SfGcVec diff;
        int32_t len;
        gobj = *(uint8_t **)(cam + 164);
        if (*(int32_t *)(gobj + 328) == 0) {
            tgt.x = *(int32_t *)(gobj + 384);
        } else {
            tgt = *(SfGcVec *)(gobj + 384);
        }
        diff.x = tgt.x - res.x;
        diff.y = tgt.y - res.y;
        diff.z = tgt.z - res.z;
        EGSMath_VectorModulus(&diff, &len);
        if (len > 16) {
            sfNormal(&diff, &diff);
            diff.x = EGSMathFIXMul(diff.x, 16);
            diff.y = EGSMathFIXMul(diff.y, 16);
            diff.z = EGSMathFIXMul(diff.z, 16);
            res.x += diff.x;
            res.y += diff.y;
            res.z += diff.z;
        } else {
            res = tgt;
        }
    }
    up.x = 1;
    up.y = 1;
    up.z = 1;
    *(SfGcVec *)(cam + 176) = res;
    *(SfGcVec *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 324, cam + 168);
}

/* iAnimateLetterbox: Steps the letterbox bars toward their target heights for the current interface mode and reports whether the animation is still running. */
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

    base = obj + 0xC5C;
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

/* ParticlePoolAllocate: Allocates a run of particle records from the free pool for a new particle group, linking them and initialising their flags. */
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size)
{
    typedef struct SfPpPart {
    uint8_t pad00[0x0C];
    struct SfPpPart *link;
    uint8_t pad10[0x20 - 0x10];
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[76 - 0x2A];
} SfPpPart;
    typedef struct {
    uint8_t pad00[0x0C];
    SfPpPart *link;
    uint8_t pad10[0x20 - 0x10];
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[116 - 0x2A];
} SfPpRec;
    typedef struct {
    SfPpPart *first;
    uint8_t pad04[60 - 4];
} SfPpGroup;

    extern int32_t D_8011F764;
    extern int16_t numActiveGroups;
    extern int16_t numGroups;
    extern int16_t D_8011F7C0;
    extern SfPpGroup *particleGroupPool;
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t particleInitLife;
    extern int16_t D_8011F800;
    extern SfPpRec D_8012FC9C[];
    extern void particleGroupAdd(uint8_t *group);
    SfPpGroup *found = 0;
    int32_t first = -1;
    SfPpPart *last = 0;
    SfPpPart *p;
    int32_t i;
    int32_t j;
    int32_t total;
    int32_t shift;
    uint32_t f;

    D_8011F764 = 0;
    if (flags == 0) {
        if (numActiveGroups < numGroups) {
            for (i = 0; i < numGroups; i++) {
                if (++D_8011F7C0 >= numGroups)
                    D_8011F7C0 = 0;
                if (particleGroupPool[D_8011F7C0].first == 0) {
                    found = &particleGroupPool[D_8011F7C0];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)flags;
    }
    if (found != 0) {
        if (!(particleInitFlag & 0x200000) && count >= 4) {
            total = numActiveParticles + count;
            if (total >= 91) {
                shift = 1;
                if (count >= 9 && total >= 97)
                    shift = 2;
                count >>= shift;
                particleInitLife = (particleInitLife >> shift) | 1;
            }
        }
        for (i = D_8011F800 & 0xFFFE; i < 119; i += 2) {
            if (D_8012FC9C[i].life != -0x8000 || D_8012FC9C[i].cameras != 0)
                continue;
            if (first < 0)
                first = i;
            else
                last->link = (SfPpPart *)&D_8012FC9C[i];
            if (size > 0 && count >= 3 && D_8012FC9C[i + 1].life == -0x8000) {
                p = (SfPpPart *)&D_8012FC9C[i];
                p->idx = i;
                p->active = 0;
                p->cameras = 3;
                for (j = 0; j < 2; j++) {
                    p->link = p + 1;
                    p = p + 1;
                    p->idx = i;
                    p->active = 1;
                    p->cameras = j + 1;
                }
                last = p;
                D_8011F764 += 2;
                count -= 3;
            } else {
                D_8012FC9C[i].active = 0;
                D_8012FC9C[i].cameras = 0;
                D_8012FC9C[i].idx = i;
                D_8011F764++;
                last = (SfPpPart *)&D_8012FC9C[i];
                if (--count <= 0)
                    break;
                if (D_8012FC9C[i + 1].life != -0x8000)
                    continue;
                last->link = (SfPpPart *)((uint8_t *)D_8012FC9C + (i + 1) * 116);
                last = last->link;
                count--;
                D_8012FC9C[i + 1].active = 0;
                D_8012FC9C[i + 1].cameras = 0;
                D_8012FC9C[i + 1].idx = i + 1;
                D_8011F764++;
            }
            if (count <= 0)
                break;
        }
        if (first < 0)
            return 0;
        if (flags == 0) {
            last->link = 0;
            particleGroupAdd((uint8_t *)found);
        } else {
            last->link = found->first;
        }
        found->first = (SfPpPart *)&D_8012FC9C[first];
        if (D_8011F800 < i)
            D_8011F800 = i;
    }
    numActiveParticles += D_8011F764;
    return (uint8_t *)found;
}

/* TextReplaceString: Replaces the text of an existing on-screen string, re-measuring and re-placing it in its window. */
int32_t TextReplaceString(int32_t id, char *text)
{
    typedef struct {
    int32_t used;
    uint8_t r, g, b, pad07;
    int16_t x, y;
    uint8_t pad0c[3];
    uint8_t h;
} SfTrsGlyph;
    typedef struct {
    SfTrsGlyph *glyphs;
    uint32_t pad04;
    uint32_t deadline;
    uint16_t count;
    int16_t anchor_x;
    uint8_t r, g, b, pad13;
    uint8_t flags;
    uint8_t sum;
} SfTrsString;

    extern SfTrsString *sfTrsGet(int32_t id) __asm__("iGetString");
    extern int32_t sfTrsLen(char *text) __asm__("Textstrlen");
    extern SfTrsGlyph *sfTrsAlloc(int32_t count) __asm__("iTextAllocateSpriteBlock");
    extern int32_t sfTrsDel(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayDeleteChar");
    extern int32_t sfTrsAdd(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayAddChar");
    extern int32_t strlen(const char *s);
    extern int32_t sfTrsButton(char *token, SfTrsGlyph *glyph) __asm__("iTextGetButton");
    extern uint8_t iTextConvertCharToSprite(int32_t c, void *glyph, int32_t mode);
    extern void sfTrsPlace(SfTrsString *s) __asm__("iPlaceString");
    extern uint32_t sfTrsTick[] __asm__("gSystemTick");
    extern uint32_t sfTrsCamera __asm__("gTextCamera");
    SfTrsString *s;
    SfTrsGlyph *g;
    int32_t count;
    int32_t x0;
    int32_t sum;
    int32_t c;
    int32_t x;
    int32_t y;
    int32_t n;
    int32_t i;

    s = sfTrsGet(id);
    count = 0;
    sum = 0;
    if (s == 0 || s->deadline <= sfTrsTick[0] || (g = s->glyphs) == 0)
        return -1;
    x0 = x = g->x;
    y = g->y;
    n = sfTrsLen(text);
    if (s->count < n) {
        for (g = &s->glyphs[s->count]; g < &s->glyphs[n]; g++) {
            if (g->used != 0) {
                g = s->glyphs;
                s->glyphs = sfTrsAlloc(n);
                for (i = 0; i < s->count; i++) {
                    s->glyphs[i].r = g[i].r;
                    s->glyphs[i].g = g[i].g;
                    s->glyphs[i].b = g[i].b;
                    sfTrsDel(sfTrsCamera, &g[i]);
                    sfTrsAdd(sfTrsCamera, &s->glyphs[i]);
                }
                break;
            }
        }
    }
    g = s->glyphs;
    n = strlen(text);
    for (i = 0; i < n; i++) {
        sum += text[i];
        switch (text[i]) {
        case ' ':
            x += 4;
            break;
        case '\t':
            x += 25;
            break;
        case '\n':
            x = x0;
            y += g->h;
            break;
        case '\r':
            break;
        default:
            c = text[i];
            g->x = x;
            g->y = y;
            if (c == '%') {
                i++;
                x += sfTrsButton(&text[i], g);
                if (text[i] == 'l' || text[i] == 'r' || text[i] == 's') {
                        i++;
                }
            } else {
                x += iTextConvertCharToSprite(c, g, s->flags >> 7);
            }
            count++;
            g++;
            break;
        }
    }
    while (count < s->count) {
        sfTrsDel(sfTrsCamera, g);
        g++;
        s->count--;
    }
    while (s->count < count) {
        g = &s->glyphs[s->count];
        if (g->used == 0)
            sfTrsAdd(sfTrsCamera, g);
        if (s->count != 0) {
            g->r = g[-1].r;
            g->g = g[-1].g;
            g->b = g[-1].b;
        } else {
            g->r = s->r;
            g->g = s->g;
            g->b = s->b;
        }
        s->count++;
    }
    sfTrsPlace(s);
    s->sum = sum;
    return ((uint8_t)sum << 8) | (id & 0xFF);
}

/* iJoystickAdjustCameraLag: Blends the joystick camera position and target toward their desired values, with lag reduced while the player is turning or aiming. */
void iJoystickAdjustCameraLag(uint8_t *joy)
{
    struct q { int32_t v[4]; };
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
    extern struct q sf_joystick_climb_dir_default_8010a3d0;
    extern uint8_t iJoystickIsThereAnyDirectionalInput(uint8_t *joy);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int, uint8_t *);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *cam, struct q *a, struct q *b, struct q *c, int32_t e);
    extern void gameCameraSetFollowSpringiness(uint8_t *cam, struct q *v, struct q *s, struct q *c, struct q *m, int32_t e);
    struct q accel;
    struct q accelMask;
    struct q spring;
    struct q springMask;
    struct q flags;
    struct q v;
    struct q w;
    uint8_t *p = *(uint8_t **)(joy + 32);
    uint8_t *st = *(uint8_t **)(p + 220);
    uint8_t *cam = *(uint8_t **)(p + 224);

    if (*(int32_t *)(st + 492) == 3)
        *(uint32_t *)(st + 24) |= 2;
    if ((*(uint32_t *)(st + 24) & 2) &&
        (iJoystickIsThereAnyDirectionalInput(joy) || *(int32_t *)(st + 484) != *(int32_t *)(st + 480) ||
         (uint8_t)((*(uint8_t **)(joy + 16))[12] - 1) >= 2))
        *(uint32_t *)(st + 24) &= ~2;
    if (*(uint32_t *)(st + 472) < 2) {
        accelMask = sf_joystick_climb_dir_default_8010a3d0;
        springMask = sf_joystick_climb_dir_default_8010a3d0;
        if ((*(uint32_t *)(st + 24) & 2) || BIT_ARRAY_TEST(*(uint8_t **)(joy + 16), 36)) {
            accel.v[0] = -1; accel.v[1] = -1; accel.v[2] = -1;
            accelMask.v[0] = 1; accelMask.v[1] = 1; accelMask.v[2] = 1;
            if (*(uint32_t *)(st + 24) & 2) { spring.v[0] = 0x600; spring.v[1] = 0x600; spring.v[2] = 0x600; } else { spring.v[0] = 0x8CC; spring.v[1] = 0x8CC; spring.v[2] = 0x8CC; }
            springMask.v[0] = 1; springMask.v[1] = 1; springMask.v[2] = 1;
            if (*(uint32_t *)(st + 24) & 2) { flags.v[0] = 1; flags.v[1] = 1; flags.v[2] = 0; } else { flags.v[0] = 0; flags.v[1] = 1; flags.v[2] = 0; }
            v.v[0] = 0x18E000; v.v[1] = 0x18E000;
            v.v[2] = 0;
            *(struct q *)(cam + 176) = v;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9B8, *(uint8_t **)(cam + 164) + 0x9E8, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
            v.v[0] = -1; v.v[1] = -1;
            v.v[2] = 0;
            *(struct q *)(cam + 176) = v;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9C8, *(uint8_t **)(cam + 164) + 0x9F8, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
            w.v[0] = 0x1000; w.v[1] = 0x1000;
            w.v[2] = 0;
            *(struct q *)(cam + 176) = w;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9D8, *(uint8_t **)(cam + 164) + 0xA08, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
        } else if (st[0x211] == 1) {
            spring.v[0] = 0x733;
            spring.v[1] = 0;
            spring.v[2] = 0x733;
            springMask.v[0] = 1;
            springMask.v[1] = 0;
            springMask.v[2] = 1;
        }
        if (accelMask.v[0] || accelMask.v[1] || accelMask.v[2])
            gameCameraSetFollowMaxAcceleration(cam, &accel, &accel, &accelMask, 0);
        if (springMask.v[0] || springMask.v[1] || springMask.v[2])
            gameCameraSetFollowSpringiness(cam, &spring, 0, &spring, &springMask, 0);
    }
#undef BIT_ARRAY_TEST
}

/* ValidateTarget: Checks whether a candidate object can be targeted by the player: range, facing angle, visibility and weapon limits, optionally rejecting the current target. */
uint8_t ValidateTarget(uint8_t *obj, int32_t idx, uint8_t flag)
{
    typedef struct { int32_t w[4]; } SfVtQuad;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void EGSGeometry_VectorGetXZAngleFromZAxis(int32_t *dir, int32_t *angle);
    extern uint8_t TargetViewConeCheck(int32_t id, SfVtQuad *from, int32_t *dir, int32_t range, int32_t cone, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *dist);
    extern uint32_t EGSDisplayGetFuzzyFoggedOutDistance(void);
    uint8_t *tgt = ((uint8_t **)gGobjArray)[idx];
    uint8_t result = 0;
    uint8_t isp;
    int32_t pos[3];
    SfVtQuad from;
    int32_t dir[3];
    int32_t v[3];
    struct { int16_t m[9]; int16_t pad; int32_t t[3]; } mat;
    int32_t angle;
    int32_t dist;
    int32_t cone;
    int32_t *pv;

    if (!(**(uint32_t **)(tgt + 20) & 0x10000))
        return 0;
    if (tgt[39] & 2)
        return 0;
    from = **(SfVtQuad **)(obj + 12);
    {
        uint8_t *vp = *(uint8_t **)(*(uint8_t **)(tgt + 8) + 12);
        pos[0] = *(int32_t *)(vp + 20);
        pos[1] = *(int32_t *)(vp + 24);
        pos[2] = *(int32_t *)(vp + 28);
        pos[1] = -pos[1];
    }
    if (**(int32_t **)(tgt + 8) == 0)
        return 0;
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        int16_t *src = ***(int16_t ****)(*(uint8_t **)(obj + 32) + 224);
        mat.m[0] = src[0];
        mat.m[1] = -src[1];
        mat.m[2] = src[2];
        mat.m[3] = -src[3];
        mat.m[4] = src[4];
        mat.m[5] = -src[5];
        mat.m[6] = src[6];
        mat.m[7] = -src[7];
        mat.m[8] = src[8];
        v[0] = mat.m[0];
        v[1] = mat.m[3];
        v[2] = mat.m[6];
        pv = v;
        if (v[1]) {
            v[1] = 0;
            GTEMath_VectorNormal((uint32_t *)pv, (uint32_t *)pv);
        }
        dir[0] = -v[2];
        dir[1] = 0;
        dir[2] = v[0];
    } else {
        uint32_t *bits = *(uint32_t **)(obj + 16);
        int32_t index = 20;
        int32_t word;
        uint32_t mask;
        if ((uint32_t)bits & 3) {
            index += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        if (bits[word] & mask) {
            int16_t *r = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
            dir[0] = r[2];
            dir[1] = r[5];
            dir[2] = r[8];
            dir[1] = -dir[1];
        } else {
            EGSFrameGetOrientation(*(const SfFrame **)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 24) + 56), 0, (SfVector3Words12 *)dir);
            dir[0] = -dir[0];
            dir[1] = -dir[1];
            dir[2] = -dir[2];
        }
    }
    dir[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(dir, &angle);
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        isp = (*(uint8_t **)(obj + 32))[0x548];
        if (*(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0 && !isp) {
            **(uint32_t **)(tgt + 20) &= ~0x10000;
            result = 0;
        } else if (isp || (**(uint32_t **)(tgt + 20) & 0x100000) || gMultiPlayerFlag) {
        cone = 625;
        if (isp)
            cone = 2048;
        if (!flag)
            cone = 4096;
        result = TargetViewConeCheck(*(int16_t *)(obj + 2), &from, dir, 32000, cone, pos);
        if (isp && !result)
            result = 3;
        } else
            result = 0;
    }
    if (gMultiPlayerFlag) {
        EGSGeometry_GetFuzzyXZDistancePoint2Point(*(void **)(gPlayerInfo + 12), *(void **)(sf_gPlayer2Info + 12), &dist);
        if (EGSDisplayGetFuzzyFoggedOutDistance() < dist || *(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0) {
            **(uint32_t **)(obj + 20) &= ~0x800000;
        } else if ((**(uint32_t **)(tgt + 20) & 0x400000) || (**(uint32_t **)(obj + 20) & 0x20000)) {
            **(uint32_t **)(obj + 20) |= 0x800000;
        } else if (**(uint32_t **)(obj + 20) & 0x800000) {
            if (dist > 1600)
                **(uint32_t **)(obj + 20) &= ~0x800000;
        }
    }
    return result;
}

/* TargetAcquire: Acquires or cycles the player target according to the request mode, keeping the current target while it stays valid and calling FindTarget otherwise. */
void TargetAcquire(uint8_t *obj, int32_t mode)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[][36];
    extern int16_t FindTarget(uint8_t *obj);
    extern int16_t TargetAcquireNext(uint8_t *obj);
    extern uint8_t func_8004C394(uint8_t *obj, int32_t idx, uint8_t flag);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void iTargetCameraUpdate(uint8_t *obj);
    extern void NPCChangingTarget(int32_t id, int32_t target, int32_t old);
    extern void func_8004B9FC(int32_t id);
#define SF_TA_BIT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
#define SF_TA_NOAIM(g) ({ \
        int32_t weapon_; \
        int32_t skip_; \
        if ((g) == gPlayerInfo || (g) == sf_gPlayer2Info) \
            weapon_ = *(int32_t *)(*(uint8_t **)((g) + 32) + 204); \
        else \
            weapon_ = *(uint16_t *)(gameObjectsInfo + *(int16_t *)((g) + 2) * 76 + 36) & 0x3F; \
        skip_ = 0; \
        if (weapon_ == 0 || (uint32_t)(weapon_ - 19) < 2 || gWeaponInfo[weapon_][12] == 0 || (uint32_t)(weapon_ - 22) < 2) \
            skip_ = 1; \
        skip_; \
    })
    int16_t *tgt = *(int16_t **)(obj + 20);
    int32_t old = *tgt;
    uint8_t locked;

    if (obj[38] == 2) {
        *tgt = FindTarget(obj);
    } else {
        locked = (*(uint8_t **)(obj + 32))[1352];
        if (mode == 0 || (old < 0 && mode != 2)) {
            if (locked && old >= 0) {
                if (!func_8004C394(obj, old, 0))
                    *tgt = -1;
            } else {
                *tgt = FindTarget(obj);
            }
        } else if (mode == 1) {
            *tgt = TargetAcquireNext(obj);
            *(uint32_t *)tgt |= 0x80000;
        } else if (mode == 2) {
            *tgt = -1;
            (*(uint8_t **)(obj + 32))[1352] = 0;
        }
        if (gMultiPlayerFlag
            && ((SF_TA_BIT(*(void **)(obj + 16), 25)
                 && !((*(uint8_t **)(obj + 32))[1352] && **(int16_t **)(obj + 20) >= 0 && (**(uint32_t **)(obj + 20) & 0x800000))
                 && (*(int32_t *)(*(uint8_t **)(obj + 32) + 16) & 7) == 4)
                || SF_TA_NOAIM(obj))) {
            CASRequestAction(*(int16_t *)(obj + 2), 44);
        } else if (SF_TA_NOAIM(obj)) {
            CASRequestAction(*(int16_t *)(obj + 2), 45);
        } else if (!SF_TA_BIT(*(void **)(obj + 16), 25)) {
            if (**(int16_t **)(obj + 20) >= 0 && func_8004C394(obj, *tgt, 0)) {
                if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 224) + 308) == 17) {
                    CASRequestAction(*(int16_t *)(obj + 2), 44);
                    *tgt = -1;
                    (*(uint8_t **)(obj + 32))[1352] = 0;
                } else if (!gMultiPlayerFlag || (**(uint32_t **)(obj + 20) & 0x20000)) {
                    CASRequestAction(*(int16_t *)(obj + 2), 43);
                } else {
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
                }
            } else {
                *tgt = -1;
                if (mode != 2)
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
            }
        }
        if (obj == gPlayerInfo || obj == sf_gPlayer2Info)
            iTargetCameraUpdate(obj);
    }
    if (*tgt != old) {
        ResetProbTimers(tgt);
        if (obj != gPlayerInfo && obj != sf_gPlayer2Info) {
            NPCChangingTarget(*(int16_t *)(obj + 2), *tgt, old);
        } else if (*tgt >= 0) {
            int16_t *other = *(int16_t **)(((uint8_t **)gGobjArray)[*tgt] + 20);
            if (*(int16_t *)(obj + 2) == *other) {
                *(uint32_t *)tgt = (*(uint32_t *)tgt & ~0x20000) | (*(uint32_t *)other & 0x20000);
                func_8004B9FC(*(int16_t *)(obj + 2));
            }
        }
    }
}
