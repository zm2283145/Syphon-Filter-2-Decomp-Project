#include "sf/recovered.h"

/* Claude MAIN matcher round 19: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSDisplayBuildPoly4FT: builds a textured POLY_FT4 packet (length 9 in the tag word, code 0x2C with the semi-transparency bit unless abr is 4) from four packed xy words, a colour and an image record: tpage through GetTPage, u/v from the image position within its page scaled by the colour mode, CLUT word and the far texture corner. Fresh C; the v-wrap as a copied y with if/else and the CLUT store before v1/tpage follow the SF1 claude/sf1-match-main round-4 form */
void EGSDisplayBuildPoly4FT(struct EGSPolyFT4 {
    int32_t next; int16_t pad; int16_t len; int32_t tag; uint32_t color;
    int32_t xy0; uint8_t u0, v0; uint16_t clut;
    int32_t xy1; uint8_t u1, v1; uint16_t tpage;
    int32_t xy2; uint8_t u2, v2; uint16_t pad2;
    int32_t xy3; uint8_t u3, v3; uint16_t pad3;
} *p, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3, int32_t color, struct EGSImage { int32_t pad[3]; int32_t mode; int16_t x, y; uint16_t w, h; int32_t pad18; uint16_t cx, cy; } *img, int32_t abr)
{
    int32_t shift;
    int32_t mode;
    int32_t tpage;
    int32_t u, v, y, w, h, u1, v1;
    p->tag = 0x09000000;
    p->pad = 0;
    p->len = 4;
    p->color = color | 0x2C000000;
    shift = 0;
    if (abr != 4)
        ((uint8_t *)&p->color)[3] |= 2;
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->xy3 = xy3;
    mode = img->mode & 3;
    if (mode == 0)
        shift = 2;
    else if (mode == 1)
        shift = 1;
    tpage = (uint16_t)GetTPage(mode, abr, img->x, img->y);
    if (tpage < 16)
        u = (img->x - (tpage << 6)) << shift;
    else
        u = (img->x - ((tpage - 16) << 6)) << shift;
    y = img->y;
    if (y < 256)
        v = y;
    else
        v = y - 256;
    w = (img->w << shift) - 1;
    h = img->h - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (img->cy << 6) | ((img->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    u1 = u + w;
    v1 = v + h;
    p->u1 = u1;
    p->v2 = v1;
    p->u3 = u1;
    p->v3 = v1;
}

/* EGSDisplayRegisterDamage: registers a bullet-hole decal: takes the next of 60 damage polys (wrapping gDamagePolyPtr), initialises the pool on first use (D_8011ED40), stores owner, CLUT/tpage/uv words from the texture record, and builds the four corners from the hit position and two normalised cross-product axes (OuterProduct12 + GTEMath_VectorNormal) scaled by >>9 (>>8 for owner 666), y negated. Port of the SF1 claude/sf1-match-main round-4 body with the SF2 init flag */
void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfRdVec;
    typedef struct SfRdSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfRdSVec;
    typedef struct SfRdPoly {
        SfRdSVec v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_8011ED40;
#define pos ((SfRdVec *)posPtr)
#define dir ((SfRdVec *)dirPtr)
#define normal ((SfRdVec *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfRdVec a;
    SfRdVec b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_8011ED40) {
        InitDamagePolys();
        D_8011ED40 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((uint32_t)&a, (uint32_t)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((uint32_t)&b, (uint32_t)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}

/* particleGlassTexture: sets the three uv pairs (and CLUT / tpage words) of a glass-shard triangle by mapping its screen points into the glass texture rectangle: u = gtVRamX + (x - D_8011F7B2) * gtVRamW / D_8011F7B6 made page-relative and doubled, v = gtVRamY + gtVRamH - (y - D_8011F7B4) * gtVRamH / D_8011F7B8. Statement form of the SF1 claude/sf1-match-main round-4 body (offsets added in the same expression as the division) on the SF2 symbols */
void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern uint16_t gtVRamTP;
    extern int16_t gtCLUT;
    extern int16_t gtVRamX;
    extern int16_t gtVRamY;
    extern int16_t gtVRamW;
    extern int16_t gtVRamH;
    extern int16_t D_8011F7B2;
    extern int16_t D_8011F7B4;
    extern int16_t D_8011F7B6;
    extern int16_t D_8011F7B8;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = gtVRamX + (x0 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y0 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv0;
    page = gtVRamTP & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtCLUT;
    u = gtVRamX + (x1 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y1 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtVRamTP;
    u = gtVRamX + (x2 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y2 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}

/* ParticleUpdateShell: ejected shell casings: counts down each particle's life (not on the second-player pass) and frees it at zero; projects the particle and a tail point offset along its spin angle (cosTable) into the line poly (camera2Particle copy when player2UpdateFlag is set) with a depth from the group bias; off-screen particles are freed in single player or parked at 0x4000400 in multiplayer; otherwise spins, moves, applies gravity and frees the particle (remembered in D_8011F768) below the group floor; clears shellGroup when the group empties. Port of SF3 claude/sf3-match-main ParticleUpdateShell with the SF2 particle layout (next +0x0C, velocity +0x10, poly +0x30) */
void ParticleUpdateShell(struct SfShellGroup { uint8_t *first; uint8_t pad04[0x24 - 0x04]; int16_t gravity; int16_t floor; uint8_t pad28[6]; int8_t bias; } *group)
{
    typedef struct { int32_t x, y, z, pad; } SfShellVec;
    typedef struct SfShellParticle {
        int32_t x, y, z;
        struct SfShellParticle *next;
        int32_t vx, vy, vz;
        uint32_t colour;
        uint32_t pad20;
        int16_t angle;
        int16_t life;
        int8_t spin;
        uint8_t index;
        uint8_t pad2a[6];
        uint8_t poly[0x44];
    } SfShellParticle;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern SfShellParticle *D_8011F768;
    extern int32_t shellGroup;
    extern void EGSDisplayTransformWorldToScreen(void *world, SfShellVec *screen);
    extern void sfParticleFree(struct SfShellGroup *group, SfShellParticle *p, SfShellParticle *prev) __asm__("ParticleFree");
    extern void sfUpdatePolyCamera2(SfShellParticle *p) __asm__("particleUpdatePolyCamera2");
    SfShellVec s;
    SfShellVec tail;
    SfShellParticle *p;
    SfShellParticle *prev = 0;
    SfShellParticle *next;
    SfShellParticle *q;
    uint8_t *poly;
    int32_t depth;
    int32_t bias;

    for (p = (SfShellParticle *)group->first; p != 0; p = next) {
        next = p->next;
        q = p;
        if (!player2UpdateFlag)
            p->life--;
        poly = p->poly;
        if (p->life == 0) {
            sfParticleFree(group, p, prev);
            continue;
        }
        tail.x = p->x + (cosTable[(p->angle >> 7) & 31] >> 10);
        tail.y = p->y;
        tail.z = p->z + (-cosTable[((p->angle + 1024) >> 7) & 31] >> 10);
        if (player2UpdateFlag)
            poly = camera2Particle + p->index * 96 + 4;
        EGSDisplayTransformWorldToScreen(p, &s);
        if (s.z > 0) {
            *(int32_t *)(poly + 0x14) = -(s.y << 16) + (uint16_t)s.x;
            EGSDisplayTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                *(int32_t *)(poly + 0x10) = -(s.y << 16) + (uint16_t)s.x;
                depth = (s.z >> 2) - (s.z >> 4) + (bias = group->bias - 16);
                if (depth < 0)
                    depth = 0;
                *(int16_t *)(poly + 4) = depth;
            }
        }
        if (s.z <= 0) {
            if (!gMultiPlayerFlag) {
                sfParticleFree(group, q, prev);
            } else {
                *(int32_t *)(poly + 0x10) = *(int32_t *)(poly + 0x14) = 0x4000400;
                prev = p;
            }
        } else if (!player2UpdateFlag) {
            p->angle += p->spin;
            p->x += p->vx;
            p->vy += group->gravity;
            p->y += p->vy >> 12;
            p->z += p->vz;
            if (p->y < group->floor) {
                sfParticleFree(group, p, prev);
                D_8011F768 = p;
            } else {
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            sfUpdatePolyCamera2(q);
    }
    if (group->first == 0)
        shellGroup = 0;
}

/* FriendlyGobjGetReferenceY: reference height of a friendly gobj: for type-8 objects in states 1-2 with an active animation whose target record has bone index 8 or 2, that bone's negated y minus 209, otherwise the larger of two reads of bone 8's negated y minus 209; for other types the sub-object point y minus 6 unless the flag/type/floor tests send it to the floor value. Port of SF3 claude/sf3-match-main FriendlyGobjGetReferenceY; SF2 tests the animation flag byte before the sub-object pointer and has no bone-table null test */
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfRefVec;
    #define BIT_TEST(ptr, idx) ({ \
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
    SfRefVec a;
    SfRefVec b;
    SfRefVec c;
    uint8_t *info;
    uint8_t *st;
    uint8_t *anim;
    uint8_t *bone;
    uint8_t *q;
    int32_t idx;
    int32_t type;
    int32_t floor;
    uint8_t *t;
    uint8_t *bone2;
    uint8_t *bone3;

    info = (gobj != 0 && *(uint8_t **)(gobj + 0xC) != 0 && *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) != 0) ? *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) : 0;
    type = (*(uint8_t **)(gobj + 0x10))[0xC];
    if (type == 8) {
        if ((uint8_t)(gobj[0x26] - 1) < 2) {
            anim = *(uint8_t **)(gobj + 8);
            if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x400000) && !(anim[8] & 0x10) &&
                *(uint8_t **)(gobj + 0xC) != 0 && info != 0 && info[0] == 1 &&
                (q = *(uint8_t **)(info + 0x118)) != 0) {
                idx = (int8_t)q[0x31];
                if (idx == type || idx == 2) {
                    bone = (*(uint8_t ***)(anim + 0x18))[idx];
                    a.x = *(int32_t *)(bone + 0x14);
                    a.y = *(int32_t *)(bone + 0x18);
                    a.z = *(int32_t *)(bone + 0x1C);
                    a.y = -a.y;
                    return a.y - 209;
                }
            }
        }
        bone2 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        b.x = *(int32_t *)(bone2 + 0x14);
        b.y = *(int32_t *)(bone2 + 0x18);
        b.z = *(int32_t *)(bone2 + 0x1C);
        b.y = -b.y;
        bone3 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        c.x = *(int32_t *)(bone3 + 0x14);
        c.y = *(int32_t *)(bone3 + 0x18);
        c.z = *(int32_t *)(bone3 + 0x1C);
        c.y = -c.y;
        return (b.y >= c.y ? b.y : c.y) - 209;
    }
    t = *(uint8_t **)(gobj + 0xC);
    floor = *(int16_t *)(t + 0x106);
    a.x = *(int16_t *)(t + 0x108);
    a.y = *(int16_t *)(t + 0x10A);
    a.z = *(int16_t *)(t + 0x10C);
    a.y -= 6;
    st = *(uint8_t **)(gobj + 0x10);
    if (BIT_TEST(st, 12) || BIT_TEST(st, 15) || st[0xC] == 4 || st[0xC] == 10 || BIT_TEST(st, 23) ||
        (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x80) || floor < -0x7FFE || a.y - floor > 0x40 ||
        (info != 0 && info[0] == 1)) {
        if (flag)
            return a.y;
        b = **(SfRefVec **)(gobj + 0xC);
        return b.y - 105;
    }
    return floor;
    #undef BIT_TEST
}

/* sf_func_800FAF08: 989snd pan-sweep starter (no SYPHON.MAP name; the SF2 prototype lacks this routine; descriptive name only, a guess: snd pan sweep start). Starts or retargets a pan sweep of a playing sound: delta from the tone pan, wrapped by direction (0 = shortest way); mode 4 scales the time by |delta|/180, mode 3 rescales against an existing sweep event; a zero time sets the pan at once, otherwise a type-2 event running snd_PanSweepEventProc is filled and started. Port of SF3 claude/sf3-match-main sf_func_800FD278 (fb15a71), unchanged */
void sf_func_800FAF08(uint8_t *bank, int16_t sound, int16_t pan, int16_t dir, int16_t time, int16_t mode)
{
    typedef struct SfSndEvent {
        uint8_t opaque_00[8];
        uint8_t *bank_08;
        int32_t sound_0c;
        uint8_t opaque_10[4];
        int16_t type_14;
        int16_t count_16;
        int16_t step_18;
        int16_t reload_1a;
        int16_t slow_1c;
        int16_t target_1e;
        SfAddress proc_20;
    } SfSndEvent;
    
    int abs(int);
    extern int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
    extern void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t volume, int32_t pan);
    extern SfSndEvent *snd_FindMatchingEvent(uint8_t *bank, int32_t sound, int32_t type);
    extern void snd_RemoveEvent(SfSndEvent *ev);
    extern void snd_UnlockEventProcessing(void);
    extern SfSndEvent *snd_GetFreeEvent(void);
    extern void snd_StartEvent(SfSndEvent *ev);
    extern int32_t snd_PanSweepEventProc(SfSndEvent *ev);
    uint8_t *tone;
    int32_t delta;
    int32_t shortest;
    int32_t d2;
    int16_t steps;
    SfSndEvent *ev;

    shortest = 0;
    if (bank == 0)
        return;
    if (sound >= *(int16_t *)(bank + 0x18))
        return;
    if (sound < 0)
        return;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(int32_t *)tone == 14)
        return;
    if (!snd_IsSoundPlaying(bank, sound)) {
        *(int16_t *)(tone + 0x14) = pan;
        return;
    }
    delta = pan - *(int16_t *)(tone + 0x14);
    if (dir == 0) {
        shortest = 1;
        dir = 1;
    }
    if (dir > 0 && delta < 0)
        delta += 360;
    if (dir < 0 && delta > 0)
        delta -= 360;
    if (shortest && abs(delta) > 180) {
        dir = -dir;
        delta -= 360;
    }
    if (mode == 4)
        time = (time * abs(delta)) / 180;
    ev = snd_FindMatchingEvent(bank, sound, 2);
    if (time == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        snd_SetSoundVolPan(bank, sound, -2, pan);
        return;
    }
    if (delta == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        return;
    }
    if (mode == 3 && ev) {
        d2 = pan - ev->target_1e;
        if (dir > 0 && d2 < 0)
            d2 += 360;
        if (dir < 0 && d2 > 0)
            d2 -= 360;
        if (d2 == 0) {
            snd_RemoveEvent(ev);
            snd_SetSoundVolPan(bank, sound, -2, pan);
            return;
        }
        time = abs((delta * time) / d2);
        if (time <= 0)
            time = 1;
    }
    if (ev == 0) {
        ev = snd_GetFreeEvent();
        if (ev == 0) {
            snd_SetSoundVolPan(bank, sound, -2, pan);
            return;
        }
    }
    if (time > abs(delta)) {
        ev->slow_1c = 1;
        steps = abs(time / delta);
        ev->count_16 = steps;
        ev->reload_1a = steps;
        if (delta < 0)
            ev->step_18 = -1;
        else
            ev->step_18 = 1;
    } else {
        ev->slow_1c = 0;
        ev->reload_1a = 0;
        ev->step_18 = (delta * 100) / time;
    }
    ev->sound_0c = sound;
    ev->proc_20 = (SfAddress)(uintptr_t)snd_PanSweepEventProc;
    ev->target_1e = pan;
    ev->bank_08 = bank;
    ev->type_14 = 2;
    snd_StartEvent(ev);
}
