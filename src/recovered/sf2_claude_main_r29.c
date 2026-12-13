#include "sf/recovered.h"

/* Claude MAIN matcher round 29: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SniperCheckLOS: SniperCheckLOS (SYPHON.MAP; masked similarity 0.707 to the January prototype 0x80049428, also the SF1 name). Casts the per-player sniper line of sight: outside the scope modes it builds the direction from the camera parameter vectors (weapons 7-9 use the gobj LOS test point, weapon 8 raises it by 160 and takes the Y of the move vector) and runs _LOSPointAlongAngleDirectionYXZ; with a scope it casts along the camera forward axis. It records the no-hit bit, requests the aim, runs SniperCheckHits, drops the player's three marker strings when they are gone or no longer hit, records the blocker (position, normal, whole hit, material) and copies up to seven LOS windows into the player's sniper block. Field and helper names are authored. */
typedef struct SfSlVec { int32_t x, y, z, pad; } SfSlVec; typedef struct SfSlHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSlVec normal; SfSlVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSlHit; static inline uint8_t SlIsObj(SfSlHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; } static inline int32_t SlId(SfSlHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; } void SniperCheckLOS(uint8_t *gobj)
{
    typedef struct SfSlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSlMatrix;
    typedef struct SfSlRequest {
        SfSlVec *from;
        SfSlVec *to;
        uint8_t *ignore;
        int32_t ignore_target;
        SfSlVec *dir;
        SfSlVec *angles;
        int32_t length;
        uint8_t *no_hit;
        SfSlVec *hit_pos;
        SfSlVec *hit_normal;
        int32_t hit_info;
        int32_t *window_hit;
        void *window_info;
    } SfSlRequest;
    typedef struct SfSlWindow { SfSlVec normal; SfSlVec pos; uint8_t *owner; } SfSlWindow;
    typedef struct SfSlSniper {
        uint8_t pad_00[12];
        int32_t bones_hit;
        uint8_t pad_10[8];
        int16_t gobj_hit;
        uint8_t pad_1a[74];
        int32_t window_hit[1];
        int32_t window_info[1];
        uint8_t pad_6c[16];
        int32_t windows[7];
        SfSlWindow records[7];
        int32_t window_count;
    } SfSlSniper;
    typedef struct SfSlAim {
        uint32_t flags;
        uint8_t pad_04[68];
        int16_t material;
        int16_t pad_4a;
        SfSlVec hit_pos;
        uint8_t pad_5c[16];
        SfSlVec hit_normal;
        uint8_t pad_7c[16];
        SfSlHit last;
    } SfSlAim;
    extern uint8_t sfSlHasScope(uint8_t *gobj) __asm__("SniperModeHasScope");
    extern uint8_t gMultiPlayerFlag;
    extern SfSlHit *losBlocker;
    extern int32_t losWindowCount;
    extern int32_t losWindowArray[];
    extern SfSlHit *losWindowHits[];
    extern void sfSlTestPoint(uint8_t *gobj, SfSlVec *point) __asm__("LOSGetGobjLOSTestPoint");
    extern void sfSlGetPoint(uint8_t *gobj, uint8_t *camera, SfSlVec *out) __asm__("iSniperGetLOSPoint_800497A8");
    extern int32_t sfSlAngle(SfSlRequest *req) __asm__("_LOSPointAlongAngleDirectionYXZ");
    extern int32_t sfSlDir(SfSlRequest *req) __asm__("_LOSPointAlongDirection");
    extern void sfSlAim(uint8_t *gobj, SfSlVec *point, uint32_t target, uint8_t use_gobj, uint8_t kind, uint8_t request, int32_t data) __asm__("AnimateGobjRequestAim");
    extern void sfSlHits(uint8_t *gobj, int32_t weapon) __asm__("SniperCheckHits");
    extern int32_t sfSlShowing(int32_t id) __asm__("TextIsStringShowing");
    extern void sfSlRemove(int32_t id) __asm__("TextRemoveString");
#define SL_PLAYER(g) (*(uint8_t **)((g) + 32))
#define SL_PARAM(p, flag, src, dst) \
    if (*(int32_t *)((p) + (flag)) == 0) { \
        (dst).x = ((SfSlVec *)((p) + (src)))->x; \
    } else { \
        (dst) = *(SfSlVec *)((p) + (src)); \
    }
    uint8_t *pi = SL_PLAYER(gobj);
    SfSlAim *ai = *(SfSlAim **)(gobj + 20);
    uint8_t *cam = *(uint8_t **)(pi + 224);
    int32_t weapon = *(int32_t *)(pi + 516);
    int32_t hits = *(int32_t *)(pi + 204);
    int32_t text1 = *(int32_t *)(pi + 1360);
    int32_t text3 = *(int32_t *)(pi + 1368);
    SfSlSniper *sn = (SfSlSniper *)(pi + 512);
    SfSlVec dir;
    SfSlVec pos;
    SfSlVec a;
    SfSlVec b;
    SfSlRequest req;
    uint8_t nohit;
    SfSlHit *blocker;
    int32_t t;
    int32_t n;
    int32_t i;

    if (!sfSlHasScope(gobj)) {
        if (weapon == 7 || (weapon == 8 || weapon == 9)) {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, dir)
            sfSlTestPoint(gobj, &pos);
            if (weapon == 8) {
                a = *(SfSlVec *)(*(uint8_t **)(gobj + 12) + 128);
                dir.y = a.y;
                pos.y += 160;
            }
        } else {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, a)
            SL_PARAM(*(uint8_t **)(cam + 164), 2596, 2652, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            sfSlGetPoint(gobj, cam, &pos);
        }
        req.from = &pos;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.angles = &dir;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = sn->window_hit;
        req.window_info = sn->window_info;
        sfSlAngle(&req);
    } else {
        SfSlMatrix *m;

        sfSlGetPoint(gobj, cam, &a);
        m = ***(SfSlMatrix ****)(SL_PLAYER(gobj) + 224);
        b.x = m->m[0][2];
        b.y = m->m[1][2];
        b.z = m->m[2][2];
        b.y = -b.y;
        req.from = &a;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.dir = &b;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = (int32_t *)(pi + 612);
        req.window_info = pi + 616;
        sfSlDir(&req);
    }
    ai->flags = (ai->flags & ~0x20000) | ((nohit & 1) << 17);
    sfSlAim(gobj, &ai->hit_pos, 0, 0, 0, 0, 7);
    sfSlHits(gobj, hits);
    if (text1 != -1) {
        if (!sfSlShowing(text1)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
        } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
            sfSlRemove(text1);
            *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
        }
    }
    if (gMultiPlayerFlag) {
        t = *(int32_t *)(SL_PLAYER(gobj) + 1364);
        if (t != -1) {
            if (!sfSlShowing(t)) {
                *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
            } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
                sfSlRemove(t);
                *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
            }
        }
    }
    if (text3 != -1) {
        if (!sfSlShowing(text3)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
        } else if (sn->gobj_hit == -1 || !sn->bones_hit) {
            sfSlRemove(text3);
            *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
        }
    }
    ai->material = 25;
    if (losBlocker != 0) {
        blocker = losBlocker;
        ai->hit_pos = blocker->pos;
        ai->hit_normal = blocker->normal;
        if (SlIsObj(&ai->last) && SlId(blocker) != SlId(&ai->last)) {
            if (text1 != -1) {
                sfSlRemove(text1);
                *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
            }
            if (gMultiPlayerFlag) {
                int32_t u = *(int32_t *)(SL_PLAYER(gobj) + 1364);
                if (u != -1) {
                    sfSlRemove(u);
                    *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
                }
            }
            if (text3 != -1) {
                sfSlRemove(text3);
                *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
            }
        }
        ai->last = *blocker;
        {
            int32_t mat = losBlocker->poly[1];

            ai->material = mat & 0x1F;
        }
    } else {
        nohit = 1;
    }
    n = losWindowCount;
    if ((uint32_t)n > 7)
        n = 7;
    for (i = 0; i < n; i++) {
        SfSlHit *h;
        SfSlWindow *r;

        r = &sn->records[i];
        h = losWindowHits[i];
        sn->windows[i] = losWindowArray[i];
        r->normal = h->normal;
        r->pos = h->pos;
        r->owner = h->owner;
    }
    sn->window_count = n;
#undef SL_PLAYER
#undef SL_PARAM
}
