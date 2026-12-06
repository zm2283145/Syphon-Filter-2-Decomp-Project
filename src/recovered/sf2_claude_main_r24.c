#include "sf/recovered.h"

/* Claude MAIN matcher round 24: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iTargetGobjGetRandomNearbyPoint: counts the gobj's face-node list (+0x08 -> +0x28, next at +4), starts at a random node and, when a reference position is given, walks the ring (wrapping to the head) until it finds an active face (tagged pointer +0x0C: untagged, flag byte at -1 for quads (count 4) or -12 otherwise without bit 0x40, and a nonzero word at -4) whose first vertex is not in front of the position along the face normal; otherwise the start node is used. On success writes a random point inside the face (vertex 0 plus each further vertex offset scaled by rand() & 0xFFF, y negated) and the face normal (y negated); returns the found flag. Fresh C */
int32_t iTargetGobjGetRandomNearbyPoint(uint8_t *gobj, int32_t *pos, int32_t *out, int32_t *normal)
{
    typedef struct { int32_t x, y, z, pad; } SfRnVec;
    typedef struct { uint8_t pad_0[4]; uint8_t *tag; int16_t *normal; uint8_t pad_c[8]; int32_t count; int16_t *verts[1]; } SfRnFace;
    typedef struct SfRnNode { uint8_t pad_0[4]; struct SfRnNode *next; SfRnFace face; } SfRnNode;
    SfRnVec r;
    SfRnVec d;
    SfRnNode *p;
    SfRnNode *best;
    SfRnFace *f;
    int32_t i;
    int32_t k;
    int32_t s;
    uint8_t found;

    i = 0;
    for (p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40); p != 0; p = p->next)
        i++;
    if (i == 0)
        return 0;
    k = rand() % i;
    p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
    for (i = 0; i < k; p = p->next)
        i++;
    best = p;
    if (pos != 0) {
        found = 0;
        do {
            uint8_t *t = p->face.tag;
            int32_t active;

            SfRnFace *ff = &p->face;
            if (((uint32_t)t & 3) != 0 || (*(ff->count == 4 ? t - 1 : t - 12) & 0x40))
                active = 0;
            else
                active = *(uint32_t *)(t - 4) & 0x7fffffff;
            if (active) {
                int16_t *v = ff->verts[0];
                int16_t *nm = ff->normal;

                d.x = v[0] - pos[0];
                d.y = -v[1] - pos[1];
                d.z = v[2] - pos[2];
                if (nm[0] * d.x - nm[1] * d.y + nm[2] * d.z <= 0) {
                    found = 1;
                    best = p;
                }
            }
            p = p->next;
            if (p == 0)
                p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
        } while (!found && p != 0 && p != best);
    } else {
        found = 1;
    }
    if (found == 1) {
        out[0] = best->face.verts[0][0];
        out[1] = best->face.verts[0][1];
        out[2] = best->face.verts[0][2];
        f = &best->face;
        for (i = 1; i < f->count; i++) {
            r.x = f->verts[i][0] - out[0];
            r.y = f->verts[i][1] - out[1];
            r.z = f->verts[i][2] - out[2];
            s = rand() & 0xfff;
            r.x = EGSMathFIXMul(r.x, s);
            r.y = EGSMathFIXMul(r.y, s);
            r.z = EGSMathFIXMul(r.z, s);
            out[0] += r.x;
            out[1] += r.y;
            out[2] += r.z;
        }
        out[1] = -out[1];
        normal[0] = f->normal[0];
        normal[1] = -f->normal[1];
        normal[2] = f->normal[2];
    }
    return found;
}

/* iJoystickHandleLongJump: long-jump request for a player at a grab edge: clears jump flag 8 (+0x18 of the jump record at +0x20 -> +0xDC); when type bit 35 is set, control flag 0x40000 (+0x154) is set, the jump vector (+0x2C4) is nonzero and the forward edge test passes, it takes the stick vector (when strafing and nonzero) or the frame facing (y negated) as the direction, aligns it with the stored jump direction (+0x260, flipped when the XZ dot product is negative) or tests it against the grab edge normal, and when the dot product reaches 0x800 flattens and normalises it, stores it at +0x258, sets flag 8, releases the taser pause for weapon 18 and requests action 109. Fresh C; the direction and its dot product share one stack record (retail keeps the dot product in memory right after the vector) */
void iJoystickHandleLongJump(uint8_t *gobj)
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
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec dir; int32_t dot; } SfLjDir;
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void sfNormal(SfLjVec *in, SfLjVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern int16_t particleTaserState;
    uint8_t *jmp = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    SfLjVec stick;
    SfLjDir jd;
    SfLjVec v;
    int32_t *edge;
    int16_t *f;
    uint8_t ok;

    *(uint32_t *)(jmp + 24) &= ~8;
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 35) && (*(uint32_t *)(*(uint8_t **)(gobj + 12) + 340) & 0x40000)
        && (*(int16_t *)(jmp + 708) != 0 || *(int16_t *)(jmp + 710) != 0 || *(int16_t *)(jmp + 712) != 0)
        && sfEdge(gobj, 3, 0)) {
        ok = 0;
        stick = *(SfLjVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 8);
        sfEdge(gobj, 3, 1);
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        if ((uint8_t)JoystickGobjIsStrafeKeyPressedAndInPureStrafe(gobj) && (stick.x != 0 || stick.y != 0 || stick.z != 0)) {
            jd.dir = stick;
        } else {
            f = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
            jd.dir.x = f[2];
            jd.dir.y = f[5];
            jd.dir.z = f[8];
            jd.dir.y = -jd.dir.y;
        }
        if (*(int16_t *)(jmp + 608) != 0 || *(int16_t *)(jmp + 610) != 0 || *(int16_t *)(jmp + 612) != 0) {
            v.x = *(int16_t *)(jmp + 608);
            v.y = *(int16_t *)(jmp + 610);
            v.z = *(int16_t *)(jmp + 612);
            
jd.dot = EGSMathFIXMul(jd.dir.x, v.x) + EGSMathFIXMul(jd.dir.z, v.z);

            jd.dir = v;
            if (jd.dot < 0) {
                jd.dot = -jd.dot;
                jd.dir.x = -jd.dir.x;
                jd.dir.y = -jd.dir.y;
                jd.dir.z = -jd.dir.z;
            }
            if (jd.dot >= 2048)
                goto edgetest;
        } else {
        edgetest:
            
jd.dot = EGSMathFIXMul(jd.dir.x, edge[8]) + EGSMathFIXMul(jd.dir.z, edge[10]);

            ok = jd.dot >= 2048;
        }
        if (ok) {
            if (jd.dir.y != 0) {
                jd.dir.y = 0;
                sfNormal(&jd.dir, &jd.dir);
            }
            *(uint32_t *)(jmp + 24) |= 8;
            *(int16_t *)(jmp + 600) = jd.dir.x;
            *(int16_t *)(jmp + 602) = jd.dir.y;
            *(int16_t *)(jmp + 604) = jd.dir.z;
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 204) == 18 && particleTaserState != 0)
                sf2_pause_object_mode((SfAddress)gobj, 0);
            sfAction(*(int16_t *)(gobj + 2), 109);
        }
    }
#undef BIT_ARRAY_TEST
}

/* MovementLongJumpCASAnimCB: long-jump animation callback for gobj id: takes the jump direction (players: the stored +0x258 vector; others: iMovementGobjGetIntendedXZMoveDir), computes a launch velocity with func_80040098 from the zero vector to (0, 0, 512) or, for non-players, from the movement position (+0x108) to the grab-edge end point (+0x158 -> +0x44 / +0x54) that lies ahead along the direction, at speed 1228 and angle 307; players scale the direction by the horizontal speed and add the vertical one. Resets both movement records and adds the velocity to +0x70..+0x78. Fresh C; the edge end points, their difference and the dot product form one stack record */
void MovementLongJumpCASAnimCB(int16_t id)
{
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec p0, p1, d; int32_t dot; } SfLjSeg;
    extern uint8_t **sfLjGobjs __asm__("gGobjArray");
    extern uint8_t *sfLjPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfLjPlayer2 __asm__("sf_gPlayer2Info");
    extern const SfLjVec D_8010A7BC;
    extern const SfLjVec D_8010A7CC;
    extern void sfIntendedDir(uint8_t *gobj, uint8_t *ctl, SfLjVec *dir) __asm__("iMovementGobjGetIntendedXZMoveDir");
    extern void sfTrajectory(SfLjVec *from, SfLjVec *to, int32_t speed, int32_t angle, SfLjVec *out) __asm__("func_80040098");
    extern void sfReset(uint8_t *mi, int32_t init) __asm__("MovementBasicInfoReset");
    uint8_t *gobj = sfLjGobjs[id];
    uint8_t *ctl = *(uint8_t **)(gobj + 12);
    SfLjVec vel;
    SfLjVec dir;
    SfLjVec res;
    SfLjVec from;
    SfLjVec to;
    SfLjSeg seg;
    int32_t angle;
    uint8_t player;

    if (ctl != 0 && *(uint8_t **)(ctl + 344) != 0) {
        player = gobj == sfLjPlayer1 ? 1 : gobj == sfLjPlayer2;
        if (!player) {
            sfIntendedDir(gobj, ctl, &dir);
        } else {
            dir.x = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 600);
            dir.y = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 602);
            dir.z = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 604);
        }
        from = D_8010A7BC;
        to = D_8010A7CC;
        angle = 0;
        if (!player) {
            uint8_t *mi = *(uint8_t **)(gobj + 12);

            from.x = *(int16_t *)(mi + 264);
            from.y = *(int16_t *)(mi + 266);
            from.z = *(int16_t *)(mi + 268);
            {
                uint8_t *src = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
                seg.p0 = *(SfLjVec *)(src + 68);
                seg.p1 = *(SfLjVec *)(src + 84);
            }
            seg.d.x = seg.p1.x - seg.p0.x;
            seg.d.y = seg.p1.y - seg.p0.y;
            seg.d.z = seg.p1.z - seg.p0.z;
            seg.dot = dir.x * seg.d.x + dir.z * seg.d.z;
            if (seg.dot >= 0) {
                to = seg.p1;
                angle = 307;
            } else {
                to = seg.p0;
                angle = 307;
            }
        }
        sfTrajectory(&from, &to, 1228, angle, &vel);
        if (!player) {
            res = vel;
        } else {
            res.x = EGSMathFIXMul(dir.x, vel.z);
            res.y = EGSMathFIXMul(dir.y, vel.z);
            res.z = EGSMathFIXMul(dir.z, vel.z);
            res.y += vel.y;
        }
        sfReset(*(uint8_t **)(gobj + 12), 0);
        sfReset(*(uint8_t **)(gobj + 12) + 128, 0);
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += res.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += res.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += res.z;
    }
}
