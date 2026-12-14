#include "sf/recovered.h"

/* ParticleTracer (SF2 0x8006EFE0, 2192 bytes; SYPHON.MAP name): muzzle effects for one shot. An NPC shooter gets a
 * tracer line from the weapon tip towards the target every 'rate'-th shot; a player shooter ejects a shell from
 * bone 8 with a randomised velocity, shaded by the sector light.
 * SfTrPos / SfTrAxis are the two bone helpers (translation with y flipped; second column of the y-flipped bone
 * matrix). They take the vector by pointer: inlined with a constant argument their stores use the constant
 * address directly, while the caller's own accesses to the same globals go through an address register - which
 * is why retail reloads tip.y / dir through s5 / s1 right after those stores. Struct and field names are local
 * guesses (offset-named where unknown). */

/* ParticleTracer: tracer line for NPC shots, ejected shell for player shots */
typedef struct SfTrVec { int32_t x, y, z, pad; } SfTrVec; typedef struct SfTrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTrMat; static inline void SfTrPos(SfTrMat *f, SfTrVec *v) { v->x = f->t[0]; v->y = f->t[1]; v->z = f->t[2]; v->y = -v->y; } static inline void SfTrAxis(SfTrMat *m, SfTrVec *v) { SfTrMat mt; mt.m[0][0] = m->m[0][0]; mt.m[0][1] = -m->m[0][1]; mt.m[0][2] = m->m[0][2]; mt.m[1][0] = -m->m[1][0]; mt.m[1][1] = m->m[1][1]; mt.m[1][2] = -m->m[1][2]; mt.m[2][0] = m->m[2][0]; mt.m[2][1] = -m->m[2][1]; mt.m[2][2] = m->m[2][2]; v->x = mt.m[0][1]; v->y = mt.m[1][1]; v->z = mt.m[2][1]; } void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused)
{
    /* FORCED: one empty asm statement in the shell arm (scheduler barrier before light9 = light * 9); marked at the site. Typed extern aliases retain the local particle layouts */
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
        bits_[word_] & mask_; })
    typedef struct SfTrAnim {
        int32_t active;
        uint8_t pad_04[8];
        SfTrMat *frame;
        uint8_t pad_10[8];
        SfTrMat **frames;
        int16_t *light;
    } SfTrAnim;
    typedef struct SfTrNpcInfo { uint8_t pad_00[58]; uint8_t shots; } SfTrNpcInfo;
    typedef struct SfTrNpc { uint32_t flags; uint8_t pad_04[4]; SfTrNpcInfo *info; } SfTrNpc;
    typedef struct SfTrGobj {
        uint8_t type;
        uint8_t pad_01;
        int16_t id;
        uint8_t pad_04[4];
        SfTrAnim *anim;
        uint8_t pad_0c[4];
        void *bits;
        uint8_t pad_14[8];
        SfTrNpc *npc;
        uint8_t *player;
        uint8_t pad_24[2];
        uint8_t state;
    } SfTrGobj;
    typedef struct SfTrParticle {
        int32_t x, y, z;
        uint8_t pad_0c[4];
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color : 24;
        uint32_t code : 8;
        int16_t seed;
        int16_t life;
        int8_t flag;
        uint8_t pad_29;
        int16_t wy;
        int16_t wz;
        uint8_t pad_2e[2];
        uint32_t prim[10];
        int16_t wx;
        uint8_t pad_5a[10];
        int16_t frames;
    } SfTrParticle;
    typedef struct SfTrGroup {
        SfTrParticle *head;
        uint8_t pad_04[4];
        int32_t unk08;
        uint8_t pad_0c[24];
        int16_t wind;
        int16_t floor;
        uint8_t pad_28[6];
        uint8_t fade;
        uint8_t pad_2f[5];
        int32_t update;
        int32_t draw;
    } SfTrGroup;
    typedef struct SfTrWpn { uint8_t pad_00[16]; uint32_t pad_bits : 3; uint32_t rate : 3; uint32_t rest : 26; uint8_t pad_14[16]; } SfTrWpn;
    extern SfTrGobj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfTrGobj *sf_gPlayer2Info_ __asm__("sf_gPlayer2Info");
    extern uint8_t *gameObjectsInfo;
    extern SfTrWpn gWeaponInfo_[] __asm__("gWeaponInfo");
    extern SfTrVec D_8012FBDC;
    extern SfTrVec D_8012FBEC;
    extern struct SfTrMenu { uint16_t flags; } MenuGlobal_80120906;
    extern int16_t numActiveParticles;
    extern int16_t particleFloorY;
    extern SfTrGroup *tracerGroup;
    extern SfTrGroup *shellGroup;
    extern void WeaponGetTip_(SfTrGobj *gobj, SfTrVec *tip) __asm__("WeaponGetTip");
    extern void GTEMath_VectorNormal_(SfTrVec *in, SfTrVec *out) __asm__("GTEMath_VectorNormal");
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(SfTrVec *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern SfTrGroup *ParticlePoolAllocate_(int32_t count, SfTrGroup *group, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void EGSDisplayBuildLineG_(uint32_t *prim, int32_t a, int32_t w, int32_t h, uint32_t color) __asm__("EGSDisplayBuildLineG");
    extern void EGSDisplayBuildLineF_(uint32_t *prim, uint32_t color, int32_t w, int32_t h) __asm__("EGSDisplayBuildLineF");
    extern void particleAddPoly_(SfTrParticle *p, int32_t flags) __asm__("particleAddPoly");
    extern int rand(void);
#define g ((SfTrGobj *)gobj)
    int32_t id = g->id;
    int32_t weapon;
    int32_t dist;
    int32_t steps;
    int32_t rate;
    int32_t shots;
    SfTrGroup *grp;
    SfTrParticle *p;
    SfTrNpc *npc;
    uint32_t *prim;

    if (g == gPlayerInfo_ || g == sf_gPlayer2Info_)
        weapon = *(int32_t *)(g->player + 204);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + id * 76 + 36) & 0x3f;
    if ((uint32_t)(weapon - 18) < 2 || weapon == 17 || weapon == 20)
        return;
    if (g != gPlayerInfo_ && g != sf_gPlayer2Info_) {
        if (weapon == 8)
            return;
        if ((uint32_t)(g->state - 1) < 2 && g->anim->active != 0 && (g->npc->flags & 0x80)) {
            WeaponGetTip_(g, &D_8012FBEC);
        } else if (gameObjectsInfo[id * 76 + 42] == 24) {
            SfTrPos(g->anim->frame, &D_8012FBEC);
            weapon = g->type;
        } else {
            return;
        }
        D_8012FBDC.x = D_8012FBEC.x - target[0];
        D_8012FBDC.y = D_8012FBEC.y - target[1];
        D_8012FBDC.z = D_8012FBEC.z - target[2];
        GTEMath_VectorNormal_(&D_8012FBDC, &D_8012FBDC);
        EGSGeometry_GetFuzzyDistancePoint2Point_(&D_8012FBEC, target, &dist);
        D_8012FBDC.x = -D_8012FBDC.x >> 3;
        D_8012FBDC.y = -D_8012FBDC.y >> 3;
        D_8012FBDC.z = -D_8012FBDC.z >> 3;
        steps = (dist - 512) >> 9;
        if (g->npc != 0 && (g->npc->flags & 0x80)) {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = g->npc->info->shots;
        } else {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = rate;
        }
        if (steps >= 0 && g != gPlayerInfo_ && g != sf_gPlayer2Info_ && rate > 0 && shots % rate == 0) {
            grp = ParticlePoolAllocate_(1, tracerGroup, 0);
            if (grp != 0) {
                grp->update = 3;
                p = grp->head;
                grp->draw = 5;
                p->vx = D_8012FBDC.x;
                p->vy = D_8012FBDC.y << 12;
                tracerGroup = grp;
                p->vz = D_8012FBDC.z;
                grp->fade = 0;
                D_8012FBEC.x = target[0] - steps * D_8012FBDC.x;
                D_8012FBEC.y = target[1] - steps * D_8012FBDC.y;
                D_8012FBEC.z = target[2] - steps * D_8012FBDC.z;
                p->wx = D_8012FBEC.x - D_8012FBDC.x;
                p->wy = D_8012FBEC.y - D_8012FBDC.y;
                p->wz = D_8012FBEC.z - D_8012FBDC.z;
                p->life = steps + 2;
                p->x = D_8012FBEC.x;
                p->y = D_8012FBEC.y;
                p->z = D_8012FBEC.z;
                p->color = 0x96C8;
                prim = p->prim;
                if (MenuGlobal_80120906.flags & 0x10)
                    p->color = 0x9600;
                EGSDisplayBuildLineG_(prim, 0, 400, 400, p->color);
                particleAddPoly_(p, 0);
            }
        }
    } else if (numActiveParticles < 90 && *(int32_t *)(g->player + 516) == 0 && !BIT_ARRAY_TEST(g->bits, 0x24)
               && !(MenuGlobal_80120906.flags & 0x10) && weapon != 13) {
        int32_t light;
        int32_t light9;
        int32_t tmp;
        int32_t c;
        int16_t *l = g->anim->light;

        light = (l[2] + l[3] + l[4]) >> 1;
        if (light > 4096)
            light = 4096;
        SfTrPos(g->anim->frames[8], &D_8012FBEC);
        D_8012FBEC.y += 8;
        SfTrAxis(g->anim->frames[8], &D_8012FBDC);
        D_8012FBDC.x = -D_8012FBDC.x;
        D_8012FBDC.z = -D_8012FBDC.z;
        tmp = D_8012FBDC.z << 3;
        D_8012FBDC.y = -D_8012FBDC.y;
        /* FORCED: empty asm statement = scheduler barrier (no instruction). Without it sched1 floats the light
         * shift (priority 1) above both rand() calls into the matrix copy; retail keeps 'light * 9' right before
         * the first rand() and 'light9 >> 8' right after the second. */
        __asm__("");
        light9 = light * 9;
        D_8012FBDC.y = (rand() & 0x1FFF) | 0x8000;
        D_8012FBDC.z = (rand() & 0x1FFF) - (D_8012FBDC.x << 3);
        light = light9 >> 8;
        D_8012FBDC.x = tmp + (rand() & 0x1FFF);
        grp = ParticlePoolAllocate_(1, shellGroup, 0);
        if (grp != 0) {
            SfTrVec hand;
            int32_t floor = particleFloorY;

            p = grp->head;
            SfTrPos(g->anim->frames[7], &hand);
            shellGroup = grp;
            if (hand.y + 32 < floor)
                floor = hand.y + 32;
            grp->wind = -0x2916;
            grp->floor = floor;
            grp->unk08 = 0;
            grp->update = 5;
            grp->draw = 5;
            p->x = D_8012FBEC.x;
            p->y = D_8012FBEC.y;
            p->z = D_8012FBEC.z;
            p->life = 60;
            p->vx = D_8012FBDC.x >> 12;
            p->vy = D_8012FBDC.y;
            p->vz = D_8012FBDC.z >> 12;
            p->seed = rand() & 0x7FF;
            p->flag = -1;
            p->frames = 7;
            c = light9 >> 10;
            EGSDisplayBuildLineF_(p->prim, (c << 16) + ((light - c) << 8) + light, 400, 400);
            particleAddPoly_(p, 0);
        }
    }
#undef g
#undef BIT_ARRAY_TEST
}
