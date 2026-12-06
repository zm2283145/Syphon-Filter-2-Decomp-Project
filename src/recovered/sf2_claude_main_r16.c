#include "sf/recovered.h"

/* Claude MAIN matcher round 16: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraFixUpLastPathPointOfScriptedCamera: for a scripted camera on obj: frame position (y negated), default frame offset and the lead offset (+0x144) transformed by the gobj frame, rotation from the camera angles (+0x154 plus the gobj yaw) applied to (0,0,-distance), collision of the resulting eye/target segment (GameCameraCollide), then the hit point is written into the last point of the start path (type 0x4C) and the target point into the last point of the end path (type 0x4D). The SVECTOR/RotMatrixYXZ step is a file-scope static inline helper written on the function's header line (keeps retail's frame); the path info pointer is copied to a local before the stores. Fresh C */
static inline void sfRot(int32_t *rr, int16_t *mm) { struct { int16_t x, y, z, pad; } sv, t; extern void RotMatrixYXZ(); memset(&t, 0, 8); t.x = rr[0]; t.y = rr[1]; t.z = rr[2]; sv = t; RotMatrixYXZ(&sv, mm); } void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *obj, int16_t *start, int16_t *end)
{
    typedef struct SfCamVec { int32_t x, y, z, pad; } SfCamVec;
    typedef struct SfCamSVec { int16_t x, y, z, pad; } SfCamSVec;
    typedef struct SfCamMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCamMatrix;
    typedef struct SfCamPathInfo { int32_t count; int16_t (*points)[4]; } SfCamPathInfo;
    extern SfCamVec D_801094A0;
    extern void GameCameraGobjGetDefaultFrameOffset(uint8_t *cam, uint8_t *obj, SfCamVec *out);
    extern void sfTransform(SfCamVec *in, uint8_t *frame, int32_t flag, SfCamVec *out) __asm__("EGSFrameTransformVector");
    extern void RotMatrixYXZ(SfCamSVec *r, SfCamMatrix *m);
    extern void sfApply(SfCamMatrix *m, SfCamVec *in, SfCamVec *out) __asm__("ApplyMatrixLV");
    extern void sfNormal(SfCamVec *in, SfCamVec *out) __asm__("GTEMath_VectorNormal");
    extern void GameCameraCollide(uint8_t *cam, SfCamVec *a, SfCamVec *b, SfCamVec *dir, SfCamVec *hit, int32_t *out) __asm__("func_800B4BE4");
    extern void LevelGetPathInfo(int16_t id, int32_t *which, SfCamPathInfo **out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(obj + 0x20) + 0xe0);
    SfCamVec hit;
    SfCamVec tgt;
    SfCamVec pos;
    SfCamVec off;
    SfCamVec q;
    SfCamVec r;
    SfCamVec unused[2];
    SfCamVec a;
    SfCamMatrix m;
    SfCamVec off2;
    SfCamVec b;
    uint8_t *frame;


    if (obj != 0) {
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0xc);
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
        GameCameraGobjGetDefaultFrameOffset(cam, obj, &off);
        off2.x = off.x + *(int32_t *)(cam + 0x144);
        off2.y = off.y + *(int32_t *)(cam + 0x148);
        off2.z = off.z + *(int32_t *)(cam + 0x14c);
        sfTransform(&off, frame, 0, &off);
        sfTransform(&off2, frame, 0, &off2);
        q = *(SfCamVec *)(*(uint8_t **)(obj + 0xc) + 0x80);
        r = *(SfCamVec *)(cam + 0x154);
        r.y += q.y;
        sfRot(&r.x, &m.m[0][0]);
        {
        SfCamVec v;
        SfCamVec dir;
        int32_t out;
        int32_t which;
        SfCamPathInfo *info;
        SfCamPathInfo *pi;
        int32_t n;
        v = D_801094A0;
        v.z = -*(int32_t *)(cam + 0x164);
        sfApply(&m, &v, &v);
        a.x = pos.x + off.x;
        a.y = pos.y + off.y;
        a.z = pos.z + off.z;
        b.x = pos.x + off2.x;
        b.y = pos.y + off2.y;
        b.z = pos.z + off2.z;
        hit.x = b.x + v.x;
        hit.y = b.y + v.y;
        hit.z = b.z + v.z;
        tgt = b;
        b.x = hit.x - a.x;
        b.y = hit.y - a.y;
        b.z = hit.z - a.z;
        dir.x = tgt.x - hit.x;
        dir.y = tgt.y - hit.y;
        dir.z = tgt.z - hit.z;
        sfNormal(&dir, &dir);
        GameCameraCollide(cam, &a, &b, &dir, &hit, &out);
        info = 0;
        if (start != 0) {
            if (gameObjectsInfo[start[1] * 76 + 0x2a] == 0x4c) {
                LevelGetPathInfo(start[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = hit.x;
                        pi->points[n][1] = hit.y;
                        pi->points[n][2] = hit.z;
                    }
                }
            }
        }
        if (end != 0) {
            if (gameObjectsInfo[end[1] * 76 + 0x2a] == 0x4d) {
                LevelGetPathInfo(end[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = tgt.x;
                        pi->points[n][1] = tgt.y;
                        pi->points[n][2] = tgt.z;
                    }
                }
            }
        }
        }
    }
}

/* snd_StartVoiceAllocation: 989snd voice allocator: the first free voice of gChannelStatus (24 records of 72 bytes) is taken; otherwise the lowest-priority voice (oldest tick on ties) is stolen when the new priority is at least its priority and it is not locked (127), calling its owner proc with event 1. The voice is marked 2, stamped with snd_GetTick() and given priority, owner and owner proc; returns the voice or -1. The free-voice path is a goto target after the steal path (retail block order). Fresh C */
int32_t snd_StartVoiceAllocation(int32_t priority, uint32_t owner, SfAddress proc)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint8_t opaque_08[0x20];
        int32_t priority_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 alloc_channels[] __asm__("gChannelStatus");
    extern uint32_t snd_GetTick(void);
    int32_t voice;
    int32_t best;

    for (voice = 0; voice < 24; voice++) {
        if (alloc_channels[voice].status_00 == 0)
            goto found;
    }
    best = 0;
    for (voice = 1; voice < 24; voice++) {
        if (alloc_channels[voice].priority_28 < alloc_channels[best].priority_28 ||
            (alloc_channels[voice].priority_28 == alloc_channels[best].priority_28 &&
             alloc_channels[voice].tick_04 < alloc_channels[best].tick_04))
            best = voice;
    }
    if (priority < alloc_channels[best].priority_28 || alloc_channels[best].priority_28 == 127)
        return -1;
    if (alloc_channels[best].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)alloc_channels[best].owner_proc_44)(best, alloc_channels[best].owner_40, 1);
    alloc_channels[best].status_00 = 2;
    alloc_channels[best].tick_04 = snd_GetTick();
    alloc_channels[best].priority_28 = priority;
    alloc_channels[best].owner_40 = owner;
    alloc_channels[best].owner_proc_44 = proc;
    return best;
found:
    alloc_channels[voice].status_00 = 2;
    alloc_channels[voice].tick_04 = snd_GetTick();
    alloc_channels[voice].priority_28 = priority;
    alloc_channels[voice].owner_40 = owner;
    alloc_channels[voice].owner_proc_44 = proc;
    return voice;
}

/* ParticleFree: unlinks particle p from its group, deletes its poly, marks it dead, resets an emptied group (particleGroupDelete) and releases the particle's pool record. Port of the SF3 twin (SF3 claude/sf3-match-main dec71e6) with SF2's next pointer at +0x0C and SF2 data addresses */
void ParticleFree(struct SfParticleGroup {
    uint8_t *first;
    uint8_t pad04[4];
    uint32_t flags;
    uint8_t pad0c[0x20 - 0x0C];
    int16_t count;
    uint8_t pad22[6];
    int16_t light;
    uint8_t pad2a[2];
    uint8_t limit;
    uint8_t player2;
    uint8_t bias;
    uint8_t b2f;
    uint8_t pad30[4];
    int32_t mode;
    int32_t type;
} *group, uint8_t *p, uint8_t *prev)
{
    /* SF2 MAIN 0x8006CB4C (720 bytes), SYPHON.MAP prototype name. Ported from the SF3 twin (SF3 0x8006EFBC,
     * claude/sf3-match-main dec71e6); SF2 keeps the particle's next pointer at +0x0C (SF3: +0x1C). Unlinks particle p from
     * its group, deletes its poly, marks it dead, resets an emptied group and releases the particle's pool record
     * (2-bit camera field of the 116-byte record at D_8012FC9C[index]; free-slot hint D_8011F800). */
    typedef struct SfParticleGroup SfParticleGroup;
    typedef struct {
        uint8_t pad00[0x20];
        uint32_t rgb : 24;
        uint32_t active : 1;
        uint32_t cameras : 2;
        uint32_t rest : 5;
        int16_t angle;
        int16_t life;
        uint8_t pad28[116 - 0x28];
    } SfParticle;
    extern uint16_t numActiveParticles;
    extern SfParticleGroup *particleGroupPool;
    extern int16_t D_8011F7C0;
    extern uint8_t *fireLightGroup;
    extern int16_t D_8011F800;
    extern SfParticle D_8012FC9C[];
    extern void particleDeletePoly(uint8_t *p, int32_t both);
    extern void particleGroupDelete(uint8_t *group);
    uint8_t *next;
    uint32_t flags;
    int32_t i;

    if (group->mode != 6) {
        if (group->type != 4)
            particleDeletePoly(p, 0);
        else if (group->player2 || gMultiPlayerFlag)
            particleDeletePoly(p, 1);
    }
    *(int16_t *)(p + 0x26) = -0x8000;
    next = group->first;
    numActiveParticles--;
    if (p == next) {
        if ((group->first = *(uint8_t **)(p + 0x0C)) == 0) {
            group->count = 0;
            D_8011F7C0 = (group - particleGroupPool) / sizeof(SfParticleGroup);
            group->b2f = 0;
            group->player2 = 0;
            group->bias = 0;
            group->type = 5;
            if (fireLightGroup == (uint8_t *)group)
                fireLightGroup = 0;
            group->light = -1;
            group->limit = 0xFF;
            group->flags = 0;
            particleGroupDelete((uint8_t *)group);
        }
    } else {
        *(uint8_t **)(prev + 0x0C) = *(uint8_t **)(p + 0x0C);
    }
    flags = *(uint32_t *)(p + 0x20);
    i = p[0x29];
    *(uint8_t **)(p + 0x0C) = 0;
    if (flags & 0x1000000) {
        if ((flags & 0x6000000) == 0x2000000) {
            D_8012FC9C[i].cameras &= 2;
        } else {
            D_8012FC9C[i].cameras &= 1;
            numActiveParticles++;
        }
        if (D_8012FC9C[i].cameras == 0) {
            if (i < D_8011F800 && D_8012FC9C[i].life == -0x8000)
                D_8011F800 = i;
            D_8012FC9C[i + 1].life = -0x8000;
        }
    } else if (i < D_8011F800 && !(flags & 0x6000000)) {
        D_8011F800 = i;
    }
}

/* ParticleUpdateMovement: per-particle life count, colour fade, owner-frame drag, velocity integration, wind (D_801332FC/D_80133304 >> 5), gravity, spin, damping and floor handling (die / shatter, bounce with random spread, or stop). Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2 wind addresses */
int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p)
{
    extern uint8_t player2UpdateFlag;
    extern int32_t D_801332FC;
    extern int32_t D_80133304;
    extern void ParticleShatter(uint8_t *group, uint8_t *p);
    int32_t alive = 1;
    uint32_t flags = *(uint32_t *)(group + 8);
    int32_t life;
    int32_t shift;
    uint8_t *obj;
    int32_t r, half, quarter, v;
    uint32_t c;

    if (player2UpdateFlag)
        return 1;
    if (!(flags & 0x100))
        (*(int16_t *)(p + 0x26))--;
    life = *(int16_t *)(p + 0x26);
    if (life == 0) {
        alive = 0;
    } else {
        if (life < group[0x2A]) {
            c = *(uint32_t *)(p + 0x20);
            *(uint32_t *)(p + 0x20) = (c & 0xFF000000) | (((c & 0xFFFFFF) - *(int32_t *)(group + 4)) & 0xFFFFFF);
        }
        if (*(uint32_t *)(group + 8) & 0x60000) {
            shift = 13;
            if (*(uint32_t *)(group + 8) & 0x40000)
                shift = 12;
            obj = *(uint8_t **)(gGobjArray[*(int16_t *)(group + 0x1E)] + 0xC);
            *(int32_t *)(p + 0) += *(int32_t *)(obj + 0x10) >> shift;
            *(int32_t *)(p + 4) += *(int32_t *)(obj + 0x14) >> shift;
            *(int32_t *)(p + 8) += *(int32_t *)(obj + 0x18) >> shift;
        }
        *(int32_t *)(p + 4) += *(int32_t *)(p + 0x14) / 4096;
        *(int32_t *)(p + 0) += *(int32_t *)(p + 0x10);
        *(int32_t *)(p + 8) += *(int32_t *)(p + 0x18);
        if (*(uint32_t *)(group + 8) & 0x8000) {
            *(int32_t *)(p + 0) += D_801332FC >> 5;
            *(int32_t *)(p + 8) += D_80133304 >> 5;
        }
        *(int32_t *)(p + 0x14) += *(int16_t *)(group + 0x24);
        *(int16_t *)(p + 0x24) += *(int8_t *)(p + 0x28);
        if (flags & 0x10) {
            *(int32_t *)(p + 0x10) -= (*(int32_t *)(p + 0x10) + 1) >> 4;
            *(int32_t *)(p + 0x18) -= (*(int32_t *)(p + 0x18) + 1) >> 4;
        }
        if (flags & 0x20)
            return alive;
        if (*(int32_t *)(p + 4) < *(int16_t *)(group + 0x26)) {
            if (flags & 0x100) {
                alive = 0;
                if (flags & 0x80)
                    ParticleShatter(group, p);
            } else if ((flags & 0x40) && *(int32_t *)(p + 0x14) > 32) {
                r = *(int16_t *)(p + 0x26);
                *(int32_t *)(p + 0x10) = (*(int32_t *)(p + 0x10) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x18) = (*(int32_t *)(p + 0x18) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x14) = __builtin_abs(*(int32_t *)(p + 0x14) >> ((rand() & 1) + 1)) + (rand() & (r >> 1)) - (r >> 2);
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
            } else {
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
                *(int32_t *)(p + 0x10) = 0;
                *(int32_t *)(p + 0x14) = 0;
                *(int32_t *)(p + 0x18) = 0;
            }
        }
    }
    return alive;
}

/* ParticleDisplayLine: updates (ParticleUpdateMovement, ParticleFree on death) and draws each particle of a line group as a two-colour line from its previous to its current screen position; second-player copy in multiplayer. Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2's next pointer at +0x0C */
void ParticleDisplayLine(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfLineVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb0; int32_t xy0; uint32_t rgb1; int32_t xy1; } SfLinePoly;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern void ParticleTransformWorldToScreen(void *world, SfLineVec *screen);
    extern int32_t sfParticleMove(uint8_t *group, uint8_t *p) __asm__("ParticleUpdateMovement");
    extern void sfParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev) __asm__("ParticleFree");
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfLineVec s;
    SfLineVec tail;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *next;
    uint8_t *q;
    SfLinePoly *poly;
    int32_t depth;
    int32_t bias;
    uint32_t color;
    uint32_t flags;
    int32_t c2;
    int32_t xy;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x0C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !sfParticleMove(group, p)) {
            sfParticleFree(group, p, prev);
            continue;
        }
        poly = (SfLinePoly *)(q + 0x30);
        if (player2UpdateFlag) {
            poly = (SfLinePoly *)(camera2Particle + q[0x29] * 96 + 4);
            tail.x = *(int16_t *)(q + 0x5C);
            tail.y = *(int16_t *)(q + 0x60);
            tail.z = *(int16_t *)(q + 0x64);
            ParticleTransformWorldToScreen(&tail, &s);
        } else {
            if (gMultiPlayerFlag) {
                *(int16_t *)(q + 0x5C) = *(int32_t *)(q + 0);
                *(int16_t *)(q + 0x60) = *(int32_t *)(q + 4);
                *(int16_t *)(q + 0x64) = *(int32_t *)(q + 8);
            }
            ParticleTransformWorldToScreen(q, &s);
        }
        if (s.z > 0) {
            poly->xy0 = -(s.y << 16) + (uint16_t)s.x;
            depth = (s.z >> 2) - (s.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            if (depth < 0)
                depth = 0;
            poly->depth = depth;
            tail.x = *(int32_t *)(q + 0) - *(int32_t *)(q + 0x10);
            tail.y = *(int32_t *)(q + 4) - (*(int32_t *)(q + 0x14) >> 12);
            tail.z = *(int32_t *)(q + 8) - *(int32_t *)(q + 0x18);
            ParticleTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                color = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                flags = *(uint32_t *)(group + 8);
                if (flags & 1) {
                    if (flags & 2) {
                        if (*(int16_t *)(q + 0x24) == 0) {
                            color = 0xFFFFFF;
                            poly->pad06 = 0;
                        } else {
                            poly->pad06 = 3;
                        }
                        (*(int16_t *)(q + 0x24))--;
                    } else if (!((gSystemTick[0] + q[0x29]) & 0xF)) {
                        color = 0xFFFFFF;
                    }
                }
                xy = -(s.y << 16) + (uint16_t)s.x;
                poly->rgb0 = color | 0x50000000;
                poly->xy1 = xy;
                if (*(uint32_t *)(group + 8) & 0x800) {
                    c2 = *(int32_t *)(q + 0x20) & 0xFFFFFF;
                    c2 &= 0xFEFEFE;
                    poly->rgb1 = c2 >> 1;
                } else
                    poly->rgb1 = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                if (*(uint32_t *)(group + 8) & 0x400)
                    ((uint8_t *)poly)[0xF] |= 2;
                prev = p;
            }
        }
        if (s.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                sfParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = 0x4000400;
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
}

/* ParticleDisplayPolyFlat: updates and draws each particle of a flat group as a flat triangle around its screen position (size shift D_8011F74C = Lzc(size) - 19, 32-entry cosine table corners, blink colour 0xFF00 under flag 0x10 of MenuGlobal_80120906); second-player copy in multiplayer. Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2's next pointer at +0x0C and SF2 data addresses */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfFlatVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    extern int32_t D_8011F74C;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern uint16_t MenuGlobal_80120906;
    extern int32_t Lzc(int32_t v);
    extern void ParticleTransformWorldToScreen(void *world, SfFlatVec *screen);
    extern int32_t sfParticleMove(uint8_t *group, uint8_t *p) __asm__("ParticleUpdateMovement");
    extern void sfParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev) __asm__("ParticleFree");
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    uint8_t *p = *(uint8_t **)group;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *q;
    SfFlatPoly *poly;
    int32_t size = group[0x2B];
    int32_t angle;
    int32_t depth;
    int32_t bias;
    int32_t x, y;
    uint32_t color;

    ParticleTransformWorldToScreen(p, &screen);
    top.x = *(int32_t *)(p + 0);
    prev = 0;
    top.y = *(int32_t *)(p + 4) + size;
    size = screen.y;
    top.z = *(int32_t *)(p + 8);
    ParticleTransformWorldToScreen(&top, &screen);
    size = screen.y - size;
    if (group[0x2C] < size)
        size = group[0x2C];
    D_8011F74C = Lzc(size) - 19;
    while (p != 0) {
        angle = *(int16_t *)(p + 0x24);
        next = *(uint8_t **)(p + 0x0C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !sfParticleMove(group, p)) {
            sfParticleFree(group, p, prev);
            p = next;
            continue;
        }
        poly = (SfFlatPoly *)(q + 0x30);
        if (player2UpdateFlag)
            poly = (SfFlatPoly *)(camera2Particle + q[0x29] * 96 + 4);
        poly->rgb = (*(uint32_t *)(q + 0x20) & 0xFFFFFF) | 0x20000000;
        if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + q[0x29]) & 0xF)) {
            color = 0xFFFFFF;
            if (MenuGlobal_80120906 & 0x10)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        ParticleTransformWorldToScreen(q, &center);
        if (center.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                sfParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = poly->xy2 = 0x4000400;
                prev = p;
            }
        } else {
            if (!(*(uint32_t *)(group + 8) & 0x200)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
                if (depth < 0)
                    depth = 0;
                poly->depth = depth;
            }
            x = center.x + (cosTable[(angle >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2A)) >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2A) + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2C)) >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2C) + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 8) & 0x400)
                ((uint8_t *)poly)[0xF] |= 2;
            prev = p;
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
        p = next;
    }
}
