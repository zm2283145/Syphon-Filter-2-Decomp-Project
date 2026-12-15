#include "sf/recovered.h"

struct SfDamagePacketView *iDamagePacketAlloc(void)
{
    extern struct SfDamagePacketView {
        uint8_t pad_00[0x1c];
        uint8_t used_1c;
        uint8_t next_1d;
        uint8_t pad_1e[2];
    } damagePacketList[];
    extern uint8_t damagePacketListStart;
    extern uint8_t damagePacketListAllocIndex;
    int32_t index = damagePacketListAllocIndex;
    struct SfDamagePacketView *packet = 0;
    int32_t i;
    if (damagePacketListStart == 16) {
        packet = &damagePacketList[0];
        damagePacketList[0].next_1d = 16;
        damagePacketListStart = 0;
        damagePacketListAllocIndex = 1;
    } else {
        for (i = 0; i < 16; i++) {
            index++;
            if (index >= 16) {
                index = 0;
            }
            if (damagePacketList[index].used_1c == 0) {
                packet = &damagePacketList[index];
                damagePacketListAllocIndex = index;
                packet->next_1d = damagePacketListStart;
                damagePacketListStart = index;
                break;
            }
        }
    }
    return packet;
}

void iDamagePacketFree(unsigned char *packet, int index)
{
    extern struct { unsigned char pad[0x1d]; unsigned char next; unsigned char pad2[2]; } damagePacketList[];
    extern unsigned char damagePacketListStart;
    if (index != 16)
        damagePacketList[index].next = packet[0x1d];
    else
        damagePacketListStart = packet[0x1d];
}

/* DamagePacketUpdate: SYPHON.MAP name (ported from the SF3 main-a match; after iDamagePacketFree, same size 560, same call sequence iDamageShowParticle / DamageGobjCAS2 / iDamagePacketFree). Walks the 32-byte damage packet list (16 = end), fires each packet when its timer reaches zero (particle when no target, else DamageGobjCAS2 for live/player targets), repeats up to 15 times via a 4-bit counter at bit 17 of the word at +0x1C. */
void DamagePacketUpdate(void)
{
    typedef struct SfDamagePacket {
        int32_t x_00;
        int32_t z_04;
        int16_t y_08;
        int16_t dir_0a[3];
        int16_t target_10;
        int16_t part_12;
        int16_t owner_14;
        int16_t type_16;
        int32_t damage_18;
        uint8_t timer_1c;
        uint8_t next_1d;
        uint16_t flag_1e : 1;
        uint32_t repeat : 4;
    } SfDamagePacket;

    typedef struct SfDamageVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDamageVec;
    extern SfDamagePacket damagePacketList[];
    extern uint8_t damagePacketListStart;
    extern uint8_t *gPlayerInfo;
    extern void iDamageShowParticle(int32_t owner, int32_t a, int32_t damage, SfDamageVec *pos, SfDamageVec *dir);
    extern void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag,
                               SfDamageVec *pos, SfDamageVec *dir);
    extern void iDamagePacketFree(SfDamagePacket *packet, int32_t index);
    extern uint8_t *sf_gPlayer2Info;
    SfDamageVec pos;
    SfDamageVec dir;
    int32_t prev = 16;
    int32_t index = damagePacketListStart;

    while (index != 16) {
        SfDamagePacket *packet = &damagePacketList[index];

        if (--packet->timer_1c == 0) {
            int32_t target;

            pos.x = packet->x_00;
            pos.y = packet->y_08;
            pos.z = packet->z_04;
            dir.x = packet->dir_0a[0];
            dir.y = packet->dir_0a[1];
            dir.z = packet->dir_0a[2];
            target = packet->target_10;
            if (target < 0) {
                iDamageShowParticle(packet->owner_14, 0, packet->damage_18, &pos, &dir);
            } else {
                uint8_t *gobj = (uint8_t *)gGobjArray[target];

                if (**(int32_t **)(gobj + 8) != 0 || target == *(int16_t *)(gPlayerInfo + 2)
                    || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info + 2))) {
                    if (gobj[38] != 2 || (**(uint32_t **)(gobj + 28) & 0x80)) {
                        DamageGobjCAS2(packet->target_10, packet->owner_14, packet->type_16, packet->part_12,
                                       packet->damage_18, packet->flag_1e, &pos, &dir);
                    }
                }
            }
            if (packet->repeat > 0) {
                packet->timer_1c = 3;
                packet->repeat--;
            } else {
                iDamagePacketFree(packet, prev);
            }
        } else {
            prev = index;
        }
        index = packet->next_1d;
    }
}

/* Partial views of the observed damage source and position fields. */
void iDamageGetDir(const int32_t *source, const uint8_t *object, int32_t *output)
{
    const uint8_t *part = (const uint8_t *)(uintptr_t)*(const uint32_t *)(object + 8);
    const uint8_t *position = (const uint8_t *)(uintptr_t)*(const uint32_t *)(part + 12);
    int32_t point[3];
    point[0] = *(const int32_t *)(position + 20);
    point[1] = *(const int32_t *)(position + 24);
    point[2] = *(const int32_t *)(position + 28);
    point[1] = -point[1];
    output[0] = source[0] - point[0];
    output[1] = source[1] - point[1];
    output[2] = source[2] - point[2];
}

/* WhichBoneIsHit (SYPHON.MAP name by position, SF2 prototype 0x80083D38 with the same size and references)
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfBoneVector; extern int32_t rightHitMinCos; extern int32_t leftHitMinCos; extern int32_t frontHitMinCos; extern int32_t backHitMinCos; extern uint8_t mWhichBoneIsHitInit; extern int8_t mBoneHitTorso[]; extern int8_t mBoneHitRight[]; extern int8_t mBoneHitLeft[]; extern int8_t mBoneHitFrontBack[]; extern int32_t rand(void); int32_t WhichBoneIsHit(uint8_t *gobj, SfBoneVector *hitDir, int8_t **bones, int32_t *part)
{
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = (a).vx * (b).vx + (a).vy * (b).vy + (a).vz * (b).vz; *d_ /= 4096; })
    SfBoneVector dir;
    SfBoneVector side;
    SfBoneVector facing;
    int32_t dot;
    int32_t pick;
    uint32_t flags;
    int16_t *m;

    pick = rand();
    m = *(int16_t **)(gobj + 0xC);
    flags = 0;
    facing.vx = m[2];
    facing.vy = m[5];
    facing.vz = m[8];
    facing.vy = -facing.vy;
    pick &= 3;
    if (mWhichBoneIsHitInit) {
        rightHitMinCos = rcos(455);
        leftHitMinCos = rcos(455);
        frontHitMinCos = rcos(739);
        backHitMinCos = rcos(739);
        mWhichBoneIsHitInit = 0;
    }
    dir = *hitDir;
    dir.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    facing.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&facing, (uint32_t *)&facing);
    side.vx = facing.vz;
    side.vy = 0;
    side.vz = -facing.vx;
    *part = 4;
    VECTOR_DOT(dir, side, &dot);
    if (dot >= leftHitMinCos) {
        flags = 2;
    } else if (dot <= -rightHitMinCos) {
        flags = 1;
    }
    VECTOR_DOT(dir, facing, &dot);
    if (dot >= backHitMinCos) {
        flags |= 8;
    } else if (dot <= -frontHitMinCos) {
        flags |= 4;
    }
    if (flags & 2) {
        *bones = mBoneHitRight;
        return (pick & 1) ? 5 : 6;
    }
    if (flags & 1) {
        *bones = mBoneHitLeft;
        return (pick & 1) ? 11 : 12;
    }
    if (flags & 0xC) {
        *bones = mBoneHitFrontBack;
        *part = 2;
        return (pick & 1) ? 14 : 13;
    }
    *bones = mBoneHitTorso;
    return mBoneHitTorso[pick];
#undef VECTOR_DOT
}

void iDamageShowParticleGlassSpark(SfAddress gobj, uint32_t a, uint32_t b, uint32_t c)
{
    extern void NPCSoundGobj(uint32_t sound, SfAddress gobj, uint32_t position, uint32_t volume);
    extern void ParticleHitWall(uint32_t a, uint32_t b, uint32_t c, uint32_t color);
    NPCSoundGobj(1, gobj, b, 0x1E0);
    ParticleHitWall(a, b, c, 0xC0FFFF);
}

/* Claude MAIN matcher B round 3: MAIN routines reconstructed from the US retail executable (SCUS_944.51).
 * Each is compiled with its manifest compiler and checked against its retail address and SHA-256. */

/* iDamageShowParticle: name from SYPHON.MAP disc8_1 prototype 0x80086AC0; Damage family order iDamageShowParticleGlassSpark / iDamageShowParticle / DamageGobjCAS2 / DamageGobjCAS / DamageRadius. Impact effects and sounds of a hit by surface kind (switch 1..24, jump table 0x8010A9A4): character hits (sniper-rifle head/hand bone cycle through the 4-byte bone table 0x8011F19C and counter 0x8011F8EC; player sniper-mode bone bits; WhichBoneIsHit / all bones for weapons 8 and 9), flak jacket, sparks, wall, wood, snow, dirt, splash (level 19 variant), glass ceiling / wall / point breaks and glass sparks, chopper. Fresh C written from the US retail code with the SF1 counterpart (SF1 claude_main_r1.c iDamageShowParticle) as a guide. */
void iDamageShowParticle(int32_t id, uint8_t *gobjp, int32_t kind, int32_t *pos, int32_t *normalp)
{
    /* FORCED: 'from' duplicates 'shooter' (same gGobjArray[id] pointer) and the sniper branch re-reads gGobjArray[id] while 'shooter' holds it; the plain rewrites build 4436 and 4432 of 4456 bytes */
    typedef struct SfIdsVec { int32_t x, y, z, pad; } SfIdsVec;
    typedef struct SfIdsSeg { SfIdsVec p0, p1; } SfIdsSeg;
    typedef struct SfIdsBox { SfIdsVec origin; SfIdsVec axis[3]; } SfIdsBox;
    typedef struct SfIdsBones { uint8_t b[4]; } SfIdsBones;
    typedef struct SfIdsFrame { uint8_t pad00[20]; int32_t x, y, z; } SfIdsFrame;
    typedef struct SfIdsAnim { uint8_t pad00[12]; SfIdsFrame *frame; uint8_t pad10[8]; SfIdsFrame **frames; } SfIdsAnim;
    typedef struct SfIdsHealth { uint8_t pad00[6]; int16_t armor; int16_t hp; int16_t pad0a; int16_t pending; } SfIdsHealth;
    typedef struct SfIdsBrain { int32_t pad00; int32_t flags; } SfIdsBrain;
    typedef struct SfIdsJoy { uint8_t pad00[204]; int32_t weapon; uint8_t pad0d0[308]; int32_t sniper; uint8_t pad208[4]; int32_t bones; } SfIdsJoy;
    typedef struct SfIdsGobj {
        uint8_t pad00;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfIdsAnim *anim;
        uint8_t pad0c[12];
        SfIdsHealth *health;
        SfIdsBrain *brain;
        SfIdsJoy *joy;
        uint8_t pad24[2];
        uint8_t type;
    } SfIdsGobj;
    typedef struct SfIdsInfo { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[33]; } SfIdsInfo;
    extern SfIdsGobj **sfIdsGobjs __asm__("gGobjArray");
    extern SfIdsInfo *sfIdsInfo __asm__("gameObjectsInfo");
    extern SfIdsGobj *sfIdsP1 __asm__("gPlayerInfo");
    extern SfIdsGobj *sf_gPlayer2Info;
    extern uint8_t D_8011F68C;
    extern int16_t sfIdsLevel __asm__("gSysInfo");
    extern SfIdsBones D_8011F19C;
    extern SfIdsVec D_8010A964;
    extern uint8_t D_8011F8EC;
    extern int rand(void);
    extern void sf_func_8006F870(int32_t id, int32_t target, int32_t *pos, int32_t *normal);
    extern void sf_func_800162A8(SfIdsAnim *anim, int32_t bone, SfIdsVec *dir, void *pos, int32_t mode);
    extern int32_t WhichBoneIsHit(SfIdsAnim *anim, SfIdsVec *dir, int8_t **bones, int32_t *count);
    extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t *pos, int32_t volume);
    extern void SysPlaySong(int32_t type, int32_t song, void *gobj, int32_t *pos);
    extern void ParticleHitFlakJacket(int32_t id, int32_t target, int32_t *pos, int32_t *normal);
    extern void ObjectGetTransformedBoundingBox(SfIdsGobj *gobj, SfIdsSeg *bb);
    extern int32_t particleMakeMask(int32_t v);
    extern void ParticleSparkShowerTime(int32_t id, int32_t *pos, SfIdsVec *color, int32_t mask, int32_t time);
    extern void ParticleHitWall(int32_t id, int32_t *pos, int32_t *normal, int32_t color);
    extern void ParticleWood(int32_t *pos, int32_t *normal, int32_t color);
    extern void ParticleHitSnow(int32_t *pos, int32_t color);
    extern void ParticleHitDirt(int32_t *pos, int32_t color);
    extern void ParticleSparkSphere(int32_t *pos, int32_t color);
    extern void ParticleSplash(int32_t *pos, int32_t color);
    extern void EGSCollideGetTransformedBox(SfIdsAnim *anim, int32_t index, SfIdsBox *box);
    extern void EGSGeometry_GetBoundingBox(SfIdsVec *points, int32_t count, SfIdsSeg *bb);
    extern void ParticleGlassPaneCeiling(int32_t id, int32_t target, SfIdsVec *lo, SfIdsVec *hi);
    extern void ParticleGlassPaneWall(int32_t id, SfIdsGobj *gobj, SfIdsVec *lo, SfIdsVec *hi, int32_t *normal);
    extern void ParticleGlassPoint(int32_t target, SfIdsVec *point);
    extern void iDamageShowParticleGlassSpark(int32_t id, int32_t target, int32_t *pos, int32_t *normal);
#define gobj ((SfIdsGobj *)gobjp)
#define normal ((SfIdsVec *)normalp)
#define SF_IDS_POS(v, fr) { SfIdsFrame *f_ = (fr); (v).x = f_->x; (v).y = f_->y; (v).z = f_->z; }
#define SF_IDS_WEAPON(s) ({ int32_t w_ = (s) == sfIdsP1 || (s) == sf_gPlayer2Info ? (s)->joy->weapon : sfIdsInfo[(s)->id].flags & 0x3f; w_; })
    SfIdsVec back;
    SfIdsVec hit;
    SfIdsBones tbl;
    SfIdsVec bonePt;
    SfIdsVec aim;
    SfIdsVec line;
    SfIdsVec bonePos;
    SfIdsSeg seg;
    SfIdsVec dir;
    int8_t bone;
    int8_t *bones;
    int32_t count;
    SfIdsGobj *shooter;
    SfIdsGobj *from;
    int16_t weapon;
    int32_t gid;
    int32_t i;
    int32_t bits;
    int32_t t;
    int32_t k;
    int32_t k6;
    uint8_t brk;
    gid = -1;
    if (gobj != 0) {
        gid = gobj->id;
    }
    switch (kind) {
    case 1:
        if (gobj == 0 || (gobj->type != 1 && gobj->type != 2)) {
            back.x = -normal->x;
            back.y = -normal->y;
            back.z = -normal->z;
            sf_func_8006F870(id, -1, pos, &back.x);
            if (sfIdsInfo[gobj->id].kind == 111 && gobj->health->pending >= gobj->health->hp) {
                ParticleWood(pos, normalp, 128);
            }
            break;
        }
        if (id < 0) {
            break;
        }
        shooter = sfIdsGobjs[id];
        if (SF_IDS_WEAPON(shooter) == 20) {
            if (gobj->health->hp == 0x7FFF) {
                break;
            }
            SF_IDS_POS(hit, gobj->anim->frames[0]);
            hit.y = -hit.y + 8;
            tbl = D_8011F19C;
            aim = D_8010A964;
            SF_IDS_POS(bonePt, gobj->anim->frames[tbl.b[D_8011F8EC & 3]]);
            bonePt.y = -bonePt.y;
            sf_func_800162A8(gobj->anim, tbl.b[D_8011F8EC & 3], &aim, &bonePt, 0);
            D_8011F8EC++;
            sf_func_8006F870(id, gobj->id, &hit.x, normalp);
            break;
        }
        if ((id == sfIdsP1->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id)) && shooter->joy->sniper != 0) {
            /* FORCED: re-reads gGobjArray[id] although shooter holds it. */
            bits = sfIdsGobjs[id]->joy->bones;
            SF_IDS_POS(aim, sfIdsGobjs[id]->anim->frame);
            aim.y = -aim.y;
            SF_IDS_POS(bonePt, gobj->anim->frame);
            bonePt.y = -bonePt.y;
            line.x = bonePt.x - aim.x;
            line.y = bonePt.y - aim.y;
            line.z = bonePt.z - aim.z;
            for (i = 0; i < 15; i++) {
                if (bits & 1) {
                    sf_func_800162A8(gobj->anim, i, &line, pos, 1);
                }
                bits >>= 1;
            }
            sf_func_8006F870(id, gobj->id, pos, normalp);
            break;
        }
        /* FORCED: duplicate alias of shooter. */
        from = sfIdsGobjs[id];
        weapon = SF_IDS_WEAPON(from);
        SF_IDS_POS(seg.p1, from->anim->frame);
        seg.p1.y = -seg.p1.y;
        SF_IDS_POS(seg.p0, gobj->anim->frame);
        seg.p0.y = -seg.p0.y;
        dir.x = seg.p0.x - seg.p1.x;
        dir.y = seg.p0.y - seg.p1.y;
        dir.z = seg.p0.z - seg.p1.z;
        if ((from->type == 2 && (from->brain->flags & 1)) || weapon == 20) {
            SF_IDS_POS(bonePos, gobj->anim->frames[0]);
            bones = &bone;
            count = 1;
            bone = 0;
            bonePos.y = -bonePos.y + 8;
        } else {
            bone = WhichBoneIsHit(gobj->anim, &dir, &bones, &count);
            SF_IDS_POS(bonePos, gobj->anim->frames[bone]);
            bonePos.y = -bonePos.y;
        }
        if (weapon == 8 || weapon == 9) {
            for (i = 0; i < count; i++) {
                sf_func_800162A8(gobj->anim, bones[i], &dir, &bonePos, 0);
            }
        } else {
            sf_func_800162A8(gobj->anim, bone, &dir, &bonePos, 0);
        }
        sf_func_8006F870(id, gobj->id, &bonePos.x, normalp);
        break;
    case 23:
        NPCSoundGobj(1, id, pos, 0x640);
        if (gobj == 0) {
            break;
        }
        if ((gobj != sfIdsP1 && gobj != sf_gPlayer2Info) || !D_8011F68C) {
            SysPlaySong(2, rand() % 4 + 19, 0, pos);
        }
        if (!gMultiPlayerFlag) {
            ParticleHitFlakJacket(id, gobj->id, pos, normalp);
        } else {
            sf_func_8006F870(id, gobj->id, pos, normalp);
        }
        break;
    case 4:
        if (id == -1) {
            break;
        }
        if (gobj == 0 || gobj->health->hp > 0) {
            NPCSoundGobj(1, id, pos, 0x1E0);
            if (gobj != 0 && gobj->type == 4) {
                SfIdsSeg bb;

                ObjectGetTransformedBoundingBox(gobj, &bb);
                line.x = particleMakeMask(bb.p0.x - bb.p1.x);
                line.y = particleMakeMask(bb.p0.y - bb.p1.y);
                line.z = particleMakeMask(bb.p0.z - bb.p1.z);
                t = 8;
                ParticleSparkShowerTime(gid, pos, &line, 0xFFFFFF, t);
            } else {
                line.x = line.y = line.z = 63;
                t = (rand() & 7) + 4;
            }
            ParticleSparkShowerTime(gid, pos, &line, 0xFFFF, t);
            SysPlaySong(2, rand() % 4, 0, pos);
            break;
        }
        /* fallthrough */
    case 2:
    case 7:
    case 8:
    case 15:
    default:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitWall(gid, pos, normalp, 0xC0FFFF);
        SysPlaySong(2, rand() % 4, 0, pos);
        break;
    case 11:
    case 14:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(pos, normalp, 0x3C3232);
        if (id == sfIdsP1->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id) || (rand() & 1)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 13:
    case 20:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(pos, normalp, 0x20303C);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 3:
    case 22:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitSnow(pos, 0xA08282);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 19:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitDirt(pos, 0x80);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 12:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitDirt(pos, 0x20303C);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 16:
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        ParticleSparkSphere(pos, 0x3214);
        break;
    case 18:
        if (sfIdsLevel != 19) {
            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x1E0);
            }
            ParticleSplash(pos, 0xFF8080);
            break;
        }
        /* fallthrough */
    case 24:
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        ParticleSplash(pos, 0x20303C);
        break;
    case 17:
        if (gobj == 0) {
            break;
        }
        /* fallthrough */
    case 5:
        if (gobj == 0) {
            break;
        }
        if (gobj->health->armor == 0x7FFF) {
            ParticleHitWall(gid, pos, normalp, 0xC0FFFF);
            SysPlaySong(1, 13, 0, pos);
            break;
        }
        if (gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor) {
            SfIdsSeg bb;
            SfIdsVec corners[4];
            SfIdsBox box;

            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0xC80);
            } else {
                NPCSoundGobj(1, sfIdsP1->id, pos, 0xC80);
            }
            EGSCollideGetTransformedBox(gobj->anim, 0, &box);
            corners[0] = box.origin;
            corners[1].x = box.origin.x + box.axis[0].x;
            corners[1].y = box.origin.y + box.axis[0].y;
            corners[1].z = box.origin.z + box.axis[0].z;
            corners[2].x = box.origin.x + box.axis[2].x;
            corners[2].y = box.origin.y + box.axis[2].y;
            corners[2].z = box.origin.z + box.axis[2].z;
            corners[3].x = box.axis[0].x + corners[2].x;
            corners[3].y = box.axis[0].y + corners[2].y;
            corners[3].z = box.axis[0].z + corners[2].z;
            EGSGeometry_GetBoundingBox(corners, 4, &bb);
            ParticleGlassPaneCeiling(id, gobj->id, &bb.p0, &bb.p1);
            SysPlaySong(0, kind == 5 ? 17 : 19, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
        {
            int32_t k5 = sfIdsInfo[gobj->id].kind;

            if (k5 == 60 || k5 == 53 || k5 == 37) {
                SysPlaySong(0, 17, gobj, 0);
                iDamageShowParticleGlassSpark(id, gid, pos, normalp);
            }
        }
        break;
    case 6:
        if (gobj == 0) {
            break;
        }
        k6 = sfIdsInfo[gobj->id].kind;
        if (id == -1) {
            id = sfIdsP1->id;
        }
        brk = gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor;
        if ((brk && k6 != 97 && k6 != 125) || k6 == 41) {
            SfIdsSeg bounds;

            NPCSoundGobj(1, id, pos, 0xC80);
            ObjectGetTransformedBoundingBox(gobj, &bounds);
            ParticleGlassPaneWall(id, gobj, &bounds.p0, &bounds.p1, normalp);
            SysPlaySong(0, 19, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
        if (k6 == 60 || k6 == 53 || k6 == 44) {
            SysPlaySong(0, 17, gobj, 0);
            iDamageShowParticleGlassSpark(id, gid, pos, normalp);
            break;
        }
        if (k6 != 97) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        if (brk) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        break;
    case 10:
        if (gobj == 0) {
            break;
        }
        if (gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor) {
            SF_IDS_POS(hit, gobj->anim->frame);
            hit.y = -hit.y;
            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x280);
            }
            ParticleGlassPoint(gobj->id, &hit);
            SysPlaySong(0, 17, gobj, 0);
            gobj->flags1 |= 0x80;
        }
        break;
    case 21:
        if (id == -1) {
            break;
        }
        k = sfIdsInfo[gobj->id].kind;
        iDamageShowParticleGlassSpark(id, gid, pos, normalp);
        if (gobj != 0) {
            SysPlaySong(0, k != 41 && k != 42 ? 17 : 63, gobj, 0);
        }
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        break;
    case 9:
        if (id == -1) {
            break;
        }
        if (gobj != 0 && gobj->type == 17) {
            ParticleHitWall(gid, pos, normalp, 0x50B4FF);
            NPCSoundGobj(1, id, pos, 0x1900);
            SysPlaySong(2, rand() % 4 + 12, 0, pos);
        }
        break;
    }
#undef gobj
#undef normal
#undef SF_IDS_WEAPON
#undef SF_IDS_POS
}

extern uint32_t sf_damage_damaged_callback_word;
extern uint32_t sf_damage_destroyed_callback_word;
uint32_t DamageSetDamagedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_damaged_callback_word;
    sf_damage_damaged_callback_word = callback_word;
    return previous;
}

uint32_t DamageSetDestroyedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_destroyed_callback_word;
    sf_damage_destroyed_callback_word = callback_word;
    return previous;
}

extern uint8_t sf_damage_zero_byte;
extern uint8_t sf_damage_sixteen_byte;
void DamageInit(void)
{
    sf_damage_damaged_callback_word = 0;
    sf_damage_destroyed_callback_word = 0;
    sf_damage_zero_byte = 0;
    sf_damage_sixteen_byte = 16;
}

void DamageShowFlakJacketMsg(int32_t index)
{
    extern uint8_t gPlayerInfo[];
    extern SfAddress gUseMsgs[];
    extern void InterfaceAddMarker(SfAddress a, SfAddress b, SfAddress c, uint32_t d);
    if (!gMultiPlayerFlag) {
        InterfaceAddMarker(*(SfAddress *)(gPlayerInfo + 0xD8), gGobjArray[index], gUseMsgs[0x78], 40);
    }
}

/* iDamageDestroyedGobjChecks: SYPHON.MAP name; sneak-fail message, destroyed callback, objective and death-parameter checks (SF2 player record stride 0x55C). Ported from SF3 main-b. gcc-2.7.2-psx. */
void iDamageDestroyedGobjChecks(uint8_t *gobj, int16_t attacker)
{
    extern int16_t gSneakFailObjID_far[] __asm__("gSneakFailObjID");
    extern uint8_t *gameObjectsInfo_far[] __asm__("gameObjectsInfo");
    extern void (*mDamageDestroyedCallback)(int32_t id, int32_t attacker);
    extern uint8_t *gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern void LevelCheckObjectives(uint8_t *gobj, uint32_t kind, int32_t destroyed);
    extern void LevelCheckParametersForDeath(uint8_t *gobj, uint32_t kind, int32_t byPlayer);
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t kind = gameObjectsInfo_far[0][id * 76 + 0x2A];
    int32_t byPlayer;

    if (gSneakFailObjID_far[0] != -1)
        SysPostMessage(12, 5, attacker, gSneakFailObjID_far[0], id, 0, 0, 0);
    if (mDamageDestroyedCallback)
        mDamageDestroyedCallback(*(int16_t *)(gobj + 2), attacker);
    LevelCheckObjectives(gobj, kind, 1);
    if (attacker != *(int16_t *)(gPlayerInfo[0] + 2))
        byPlayer = gMultiPlayerFlag_far[0] && attacker == *(int16_t *)(gPlayerInfo[0x55C / 4] + 2);
    else
        byPlayer = 1;
    LevelCheckParametersForDeath(gobj, kind, byPlayer);
}

void iDamageHandleCrossbowEffect(uint8_t *gobj, int32_t type, int32_t *effect)
{
    if ((gobj == 0 || (gobj[0x26] != 4 && gobj[0x26] != 0xE)) && type == 0x11) {
        int32_t e = *effect;
        if (e != 0xC && e != 0x10 && e != 3 && e != 0x13)
            *effect = 0xF;
    }
}

/* Claude MAIN matcher B round 3: MAIN routines reconstructed from the US retail executable (SCUS_944.51).
 * Each is compiled with its manifest compiler and checked against its retail address and SHA-256. */

/* DamageGobjCAS2: name from SYPHON.MAP disc8_1 prototype 0x80087DF0 (Damage family order iDamageShowParticle / DamageGobjCAS2 / DamageGobjCAS / DamageRadius); main rows already link DamageGobjCAS2 = 0x800894A4. Applies one hit: works out the attacker's weapon, shows the bullet hole, switches the hit to flak-jacket damage (kind 23) when armour absorbs it (multiplayer armour, armoured objects, sniper-mode and launcher exceptions), posts the hit message or hands crossbow hits on, handles the -2 incapacitate request (NPCIncapacitate / NPCKill push), shows the impact particle, finishes -2 objects, subtracts armour (multiplayer armour divisor from gGameOptionFlags) and health, and on a kill stops XA, posts the death messages, requests the death CAS action (random 101..106 variant), DamageDeathCAS and the kill push; otherwise plays the player hit song, requests the hit/electrocute animation and calls the damaged callback; finally posts message 12. Fresh C written from the US retail code with the SF1 counterpart (counterpart_matches.c DamageGobjCAS2) as a guide. */
static inline int32_t SfDg2BitTest(uint32_t *bits, int32_t index) { uint32_t tag = (uint32_t)bits & 3; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = index >> 5; uint32_t mask = 1 << (index & 0x1f); return bits[word] & mask; } } static inline uint8_t SfDg2Armored(void *g) { typedef struct { uint8_t pad00[2]; int16_t id; } SfDg2HGobj; typedef struct { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[33]; } SfDg2HInfo; extern SfDg2HGobj *sfDg2HP1 __asm__("gPlayerInfo"); extern SfDg2HGobj *sfDg2HP2 __asm__("sf_gPlayer2Info"); extern SfDg2HInfo *sfDg2HInfo __asm__("gameObjectsInfo"); SfDg2HGobj *o = (SfDg2HGobj *)g; int32_t r = 0; if (o == sfDg2HP1 || o == sfDg2HP2 || (sfDg2HInfo[o->id].kind != 65 && (sfDg2HInfo[o->id].flags & 0x4000))) { r = 1; } return r; } void DamageGobjCAS2(int16_t id, int16_t from, int16_t by, int32_t amount, int32_t kind, int32_t aimed, int32_t *pos, int32_t *normal)
{
    /* FORCED: the 'health' local and gobj->health are mixed for the same record, and isPlayer is spelled '? 1 :' instead of '||'; the plain rewrites build 4424 / 4344 and 4436 of 4440 bytes */
    typedef struct SfDg2Vec { int32_t x, y, z, pad; } SfDg2Vec;
    typedef struct SfDg2Health { uint8_t pad00[6]; int16_t armor; int16_t hp; uint8_t pad0a[2]; int16_t pending; int16_t type; } SfDg2Health;
    typedef struct SfDg2Move { uint8_t pad00[96]; SfDg2Vec velocity; SfDg2Vec impulse; uint8_t pad80[130]; uint8_t mode; } SfDg2Move;
    typedef struct SfDg2Brain { int32_t flags0; int32_t flags4; } SfDg2Brain;
    typedef struct SfDg2Joy { uint8_t pad00[204]; int32_t weapon; uint8_t pad0d0[1144]; uint8_t onFire; } SfDg2Joy;
    typedef struct SfDg2Gobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[8];
        SfDg2Move *move;
        uint32_t *cas;
        uint8_t pad14[4];
        SfDg2Health *health;
        SfDg2Brain *brain;
        SfDg2Joy *joy;
        uint8_t pad24[2];
        uint8_t state;
    } SfDg2Gobj;
    typedef struct SfDg2Info { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[33]; } SfDg2Info;
    typedef struct SfDg2Opts { unsigned int pad0 : 12; unsigned int hitSong : 1; unsigned int pad13 : 3; uint8_t armorDiv; uint8_t pad03; int32_t pad[16]; } SfDg2Opts;
    typedef void (*SfDg2Callback)(int32_t id, int32_t by);
    extern SfDg2Gobj **sfDg2Gobjs __asm__("gGobjArray");
    extern SfDg2Info *sfDg2Info __asm__("gameObjectsInfo");
    extern SfDg2Gobj *sfDg2P1 __asm__("gPlayerInfo");
    extern SfDg2Gobj *sf_gPlayer2Info;
    extern int32_t D_8012A778;
    extern SfDg2Opts sfDg2Opts[] __asm__("gGameOptionFlags");
    extern uint8_t gSuperAmmo;
    extern uint8_t D_8011F68C;
    extern int16_t sfDg2Level __asm__("gSysInfo");
    extern SfDg2Callback sfDg2DamagedCb __asm__("sf_damage_damaged_callback_word");
    extern SfDg2Vec D_8011FA4C;
    extern SfDg2Vec D_8010A974;
    extern int rand(void);
    extern void NPCDamagedByPC(int32_t id);
    extern void DamageShowObjectBulletHole(int32_t id, int32_t *pos, int32_t *normal);
    extern void iDamageHandleCrossbowEffect(SfDg2Gobj *gobj, int32_t weapon, int32_t *kind);
    extern void SysStopGobjXA(int32_t id);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void NPCIncapacitate(int32_t id);
    extern int32_t NPCKill(int32_t id, int32_t from, SfDg2Vec *dir);
    extern void DamageShowFlakJacketMsg(int32_t id);
    extern void iDamageShowParticle(int32_t id, SfDg2Gobj *gobj, int32_t kind, int32_t *pos, int32_t *normal);
    extern void NPCRadarRemove(int32_t id);
    extern void iDamageDestroyedGobjChecks(SfDg2Gobj *gobj, int32_t by);
    extern void DamageDeathCAS(int32_t id, int32_t type);
    extern void SysPlaySong(int32_t type, int32_t song, SfDg2Gobj *gobj, int32_t *pos);
    extern void AnimateGobjRequestHit(SfDg2Gobj *gobj, SfDg2Vec *dir, int32_t mode);
    extern void AnimateGobjElectrocute(SfDg2Gobj *gobj);
#define SF_DG2_IS_PLAYER_ID(i) ((i) == sfDg2P1->id || (gMultiPlayerFlag && (i) == sf_gPlayer2Info->id))
#define SF_DG2_OPTS(g) sfDg2Opts[(g) == sfDg2P1 ? 0 : (g) == sf_gPlayer2Info ? 1 : -1]
    SfDg2Vec dir;
    SfDg2Vec push;
    SfDg2Vec hitDir;
    SfDg2Gobj *gobj;
    SfDg2Health *health;
    int32_t type;
    uint8_t hurt;
    uint8_t isPlayer;
    int32_t weapon;
    int32_t armor;
    int32_t killed;
    int32_t action;
    int16_t hp;
    uint8_t live;
    SfDg2Callback cb;
    gobj = sfDg2Gobjs[id];
    /* FORCED: alias of gobj->health, used beside it. */
    health = gobj->health;
    type = health->type;
    hurt = 1;
    /* FORCED: spelled-out boolean (plain || is not exact). */
    isPlayer = gobj == sfDg2P1 ? 1 : gobj == sf_gPlayer2Info;
    if (SF_DG2_IS_PLAYER_ID(from) && gobj->state == 2) {
        NPCDamagedByPC(id);
    }
    if (from != -1 && (uint8_t)(sfDg2Gobjs[from]->state - 1) < 2) {
        SfDg2Gobj *s = sfDg2Gobjs[from];

        if (s == sfDg2P1 || s == sf_gPlayer2Info) {
            weapon = s->joy->weapon;
        } else {
            weapon = sfDg2Info[s->id].flags & 0x3f;
        }
    } else {
        weapon = 0;
    }
    if (aimed != 0 && weapon != 21 && weapon != 28 && weapon != 17) {
        DamageShowObjectBulletHole(id, pos, normal);
    }
    if ((gMultiPlayerFlag && isPlayer && gobj->health->armor != 0 && amount != 0x7FFF)
        || (((gobj->health->hp == 0x7FFF && gobj->state == 2 && type != 19)
             || (weapon != 12 && weapon != 19 && weapon != 17 && gobj->health->armor != 0
                 && (SfDg2Armored(gobj) || isPlayer)
                 && (amount < 0 || !(SF_DG2_IS_PLAYER_ID(from) && D_8012A778 != 0))))
            && (from != -1 || type == 77) && (uint32_t)(weapon - 21) >= 2 && amount != 0x7FFF)) {
        kind = 23;
    } else if (gobj->state == 2 && SfDg2Armored(gobj) && type == 18) {
        gobj->health->armor = 0;
    }
    if ((uint8_t)(gobj->state - 1) >= 2) {
        iDamageHandleCrossbowEffect(gobj, weapon, &kind);
    } else {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x1F0000, 0, 0, 0);
    }
    if (amount == -2 && gobj->health->hp != amount) {
        if ((uint8_t)(gobj->state - 1) < 2 && gobj->health->hp > 0 && kind != 23) {
            SysStopGobjXA(gobj->id);
            gobj->health->hp = -2;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x110000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            CASRequestAction(id, type);
            NPCIncapacitate(id);
            if (!isPlayer && NPCKill(id, from, &dir)) {
                push = dir;
                gobj->move->velocity.x = 0;
                gobj->move->velocity.y = 0;
                gobj->move->velocity.z = 0;
                gobj->move->impulse.x += push.x;
                gobj->move->impulse.y += push.y;
                gobj->move->impulse.z += push.z;
            }
        } else if (kind == 23) {
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
        }
        return;
    }
    if (type != 77 && type != 19 && type != 82) {
        iDamageShowParticle(from, gobj, kind, pos, normal);
    }
    if (gobj->health->hp == -2 && amount != -2) {
        health->hp = -1;
        SysStopGobjXA(gobj->id);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
        NPCRadarRemove(gobj->id);
        iDamageDestroyedGobjChecks(gobj, by);
    }
    hp = gobj->health->hp;
    if (hp == -1 || hp == 0) {
        return;
    }
    if (hp == -2) {
        return;
    }
    live = hp != 0x7FFF;
    if (live) {
        if (amount < 0) {
            amount = -amount;
        }
        if (kind == 23) {
            armor = gobj->health->armor;
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
            if (!SF_DG2_IS_PLAYER_ID(from) || !gSuperAmmo) {
                hurt = 0;
                if (gMultiPlayerFlag) {
                    armor -= amount * 100 / SF_DG2_OPTS(gobj).armorDiv;
                } else {
                    armor -= amount;
                }
            }
            if (armor <= 0) {
                armor = 0;
                if (gobj->state == 2) {
                    sfDg2Info[gobj->id].flags &= ~0x4000;
                }
            }
            gobj->health->armor = armor;
        }
        if (hurt) {
            if (amount < gobj->health->hp && gobj->health->hp != 0x7FFF) {
                health->hp -= amount;
            } else if (NPCDebugGetNoDamageFlag() && isPlayer) {
                gobj->health->hp = 150;
            } else {
                health->hp = 0;
            }
        }
        if (gobj->health->hp == 0) {
            if (gobj->brain == 0 || gobj->brain->flags4 >= 0) {
                SysStopGobjXA(gobj->id);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            if (gobj->cas != 0) {
                killed = 0;
                if (!isPlayer) {
                    action = NPCKill(id, from, &dir);
                    if (action) {
                        type = action;
                        killed = 1;
                    }
                } else {
                    CASRequestAction(id, 14);
                    gobj->joy->onFire = 0;
                }
                if (!isPlayer && !killed && SfDg2BitTest(gobj->cas, 1)
                    && ((uint32_t)(type - 16) < 2 || type == 19) && rand() % 100 > 40) {
                    CASRequestAction(id, rand() % 6 + 101);
                } else {
                    CASRequestAction(id, type);
                }
                DamageDeathCAS(id, type);
                if ((killed || type == 18) && (uint8_t)(gobj->state - 1) < 2) {
                    if (killed) {
                        push = dir;
                        gobj->move->velocity.x = 0;
                        gobj->move->velocity.y = 0;
                        gobj->move->velocity.z = 0;
                    } else {
                        if (!isPlayer) {
                            gobj->move->mode = 5;
                        }
                        if (from != -1) {
                            iDamageGetDir(pos, (uint8_t *)sfDg2Gobjs[from], &dir.x);
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                            dir.y = 0;
                            GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x1C000;
                        } else {
                            iDamageGetDir(&D_8011FA4C.x, (uint8_t *)gobj, &dir.x);
                            dir.y = 0;
                            GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x20000;
                        }
                    }
                    gobj->move->impulse.x += push.x;
                    gobj->move->impulse.y += push.y;
                    gobj->move->impulse.z += push.z;
                }
            } else {
                DamageDeathCAS(id, type);
            }
            iDamageDestroyedGobjChecks(gobj, by);
        } else {
            if ((uint8_t)(gobj->state - 1) < 2) {
                hitDir = D_8010A974;
                if (from != -1) {
                    iDamageGetDir(pos, (uint8_t *)sfDg2Gobjs[from], &hitDir.x);
                }
                if (isPlayer) {
                    if (!D_8011F68C) {
                        if (gMultiPlayerFlag && SF_DG2_OPTS(gobj).hitSong) {
                            SysPlaySong(2, rand() % 5 + 37, gobj, 0);
                        } else {
                            SysPlaySong(1, rand() % 5 + 23, gobj, 0);
                        }
                        if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                            AnimateGobjRequestHit(gobj, &hitDir, 0);
                        } else {
                            AnimateGobjElectrocute(gobj);
                        }
                    }
                } else if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                    AnimateGobjRequestHit(gobj, &hitDir, 1);
                }
            }
            cb = sfDg2DamagedCb;
            if (cb != 0) {
                cb(id, by);
            }
        }
    } else {
        gobj->health->pending = 0;
    }
    if (live || gobj->state == 13 || sfDg2Level == 20) {
        SysPostMessage(12, 4, by, id, 0, 0, 0, 0);
    }
#undef SF_DG2_IS_PLAYER_ID
#undef SF_DG2_OPTS
}

/* Round 30 (claude-match-main round 14): DamageGobjCAS - FORCED match (duplicate extern alias). */

/* DamageGobjCAS: Applies a pending CAS damage hit to a game object: drops hits on invisible objects from a player unless the target is a player with status bit 0x24 or a type-0x5D object, clears the hit part for unlimited-health objects outside states 1-2, fills the global hit point/direction (type-0x892 objects use their frame and target direction; an aimed attacker in state 1-2 uses its sniper target, its primary or secondary aim record, or the hit object's frame with iDamageGetDir; otherwise a random or current frame of the target and the attacker's direction or the camera vector), then unless a player taser hit is pending queues a damage packet (delay from ParticleDamageDelay, or 3 with a random repeat count) or calls DamageGobjCAS2 directly, fires a tracer for a real attacker and clears the health record's from/by. Fresh C (matcher B round 1-2 a5fc_n.c; round 14 moved 'aimed = 0' after the iDamageGetDir call in the frame arm, which gives retail's sched1 order: the spilled aimed pseudo set then has the highest LUID and fills the hit.y load stall). */
void DamageGobjCAS(int16_t id, int32_t action)
{
    /* FORCED: the iDamageGetDir argument in the aimed-frame arm is a second extern name (hitArg) for D_80134AC0, so CSE does not reuse the argument register for the hit.x store; retail stores hit.x through the symbol and loads &hit into a0 separately. Best natural 570/572 words (2288 B, same source with &D_80134AC0 as the argument: the hit.x store goes through a0). The aimed/sched part is natural. */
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
    typedef struct SfDgcVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDgcVec;
    typedef struct SfDgcFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDgcFrame;
    typedef struct SfDgcAnim {
        int32_t visible;
        uint8_t pad04[8];
        SfDgcFrame *frame;
        uint8_t pad10[8];
        SfDgcFrame **frames;
    } SfDgcAnim;
    typedef struct SfDgcHealth {
        uint8_t pad00[2];
        int16_t damage;
        int16_t from;
        uint8_t pad06[2];
        int16_t limit;
        int16_t by;
        int16_t part;
        int16_t type;
    } SfDgcHealth;
    typedef struct SfDgcTarget {
        int16_t id;
        uint8_t pad02[64];
        int16_t id2;
        uint8_t pad44[8];
        SfDgcVec pos;
        SfDgcVec aim_pos;
        SfDgcVec dir;
        SfDgcVec aim_dir;
    } SfDgcTarget;
    typedef struct SfDgcWeapon {
        uint8_t pad00[204];
        int32_t type;
        uint8_t pad0d0[308];
        int32_t sniper;
    } SfDgcWeapon;
    typedef struct SfDgcObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfDgcAnim *anim;
        uint8_t pad0c[4];
        void *bits;
        SfDgcTarget *target;
        SfDgcHealth *health;
        uint8_t pad1c[4];
        SfDgcWeapon *weapon;
        uint8_t pad24[2];
        uint8_t state;
    } SfDgcObj;
    typedef struct SfDgcPacket {
        int32_t x;
        int32_t z;
        int16_t y;
        int16_t nx;
        int16_t ny;
        int16_t nz;
        int16_t target;
        int16_t part;
        int16_t from;
        int16_t by;
        int32_t damage;
        uint32_t delay : 8;
        uint32_t next : 8;
        uint32_t aimed : 1;
        uint32_t repeat : 4;
    } SfDgcPacket;
    extern SfDgcObj **gGobjArray_ __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfDgcObj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfDgcObj *sf_gPlayer2Info;
    extern SfDgcVec D_80134AC0;
    extern SfDgcVec hitArg __asm__("D_80134AC0");
#define HITARG &D_80134AC0
    extern int16_t particleTaserState;
    extern SfDgcVec *SniperGetTarget(SfDgcObj *gobj, int32_t b);
    extern SfDgcVec *SniperGetTargetHighVelocity(SfDgcObj *gobj, int32_t id);
    extern void iDamageGetDir_(SfDgcVec *point, SfDgcObj *gobj, SfDgcVec *out) __asm__("iDamageGetDir");
    extern int rand(void);
    extern int32_t ParticleDamageDelay(int32_t index, SfDgcVec *pos);
    extern SfDgcPacket *iDamagePacketAlloc_(void) __asm__("iDamagePacketAlloc");
    extern void ParticleTracer(SfDgcObj *gobj, SfDgcVec *target, int32_t unused);
    extern void DamageGobjCAS2_(int32_t target, int32_t from, int32_t by, int32_t part, int32_t damage, int32_t aimed,
                                SfDgcVec *pos, SfDgcVec *dir) __asm__("DamageGobjCAS2");
    SfDgcVec dir;
    int32_t from;
    uint8_t aimed = 0;
    SfDgcPacket *packet = 0;
    SfDgcObj *gobj = gGobjArray_[id];
    SfDgcHealth *health = gobj->health;
    int32_t by = health->by;
    SfDgcObj *attacker;
    SfDgcTarget *target;
    SfDgcFrame *frame;
    int32_t delay;
    int32_t damage;
    int32_t repeat;
    int32_t w;

    from = health->from;
    if (by != -1) {
        attacker = gGobjArray_[by];
    } else {
        attacker = 0;
    }
    if (gobj->anim->visible == 0 && (attacker == gPlayerInfo_ || attacker == sf_gPlayer2Info)) {
        if ((gobj == gPlayerInfo_ || gobj == sf_gPlayer2Info) && BIT_ARRAY_TEST(gobj->bits, 0x24)) {
        } else if (gameObjectsInfo_[id * 76 + 42] != 0x5d) {
            return;
        }
    }
    if (gobj->health->limit == 0x7fff && !((uint32_t)(gobj->state - 1) < 2)) {
        gobj->health->part = 0;
    }
    if (gobj->health->type == 0x892 && gobj->state != 15) {
        SfDgcFrame *f = gobj->anim->frame;
        D_80134AC0.x = f->x;
        D_80134AC0.y = f->y;
        D_80134AC0.z = f->z;
        D_80134AC0.y = -D_80134AC0.y;
        dir = gobj->target->dir;
    } else if (from != -1 && (uint32_t)(attacker->state - 1) < 2) {
        aimed = 1;
        target = attacker->target;
        if ((attacker == gPlayerInfo_ || attacker == sf_gPlayer2Info) && attacker->weapon->sniper != 0) {
            if (attacker->weapon->type != 14) {
                D_80134AC0 = *SniperGetTarget(attacker, 0);
            } else {
                D_80134AC0 = *SniperGetTargetHighVelocity(attacker, id);
            }
            dir = target->dir;
        } else if (id == target->id) {
            D_80134AC0 = target->pos;
            dir = target->dir;
        } else if (id == target->id2) {
            D_80134AC0 = target->aim_pos;
            dir = target->aim_dir;
        } else {
            SfDgcFrame *f;
            f = gobj->anim->frame;
            D_80134AC0.x = f->x;
            D_80134AC0.y = f->y;
            D_80134AC0.z = f->z;
            D_80134AC0.y = -D_80134AC0.y;
            iDamageGetDir_(&hitArg, attacker, &dir);
            aimed = 0;
        }
    } else {
        if ((uint32_t)(gobj->state - 1) < 2) {
            frame = gobj->anim->frames[rand() % 15];
            D_80134AC0.x = frame->x;
            D_80134AC0.y = frame->y;
            D_80134AC0.z = frame->z;
            D_80134AC0.y = -D_80134AC0.y;
        } else {
            frame = gobj->anim->frame;
            D_80134AC0.x = frame->x;
            D_80134AC0.y = frame->y;
            D_80134AC0.z = frame->z;
            D_80134AC0.y = -D_80134AC0.y;
        }
        {
        if (by != -1) {
            iDamageGetDir_(HITARG, gGobjArray_[by], &dir);
        } else {
            SfDgcFrame *c = **(SfDgcFrame ***)(*(uint8_t **)((uint8_t *)gPlayerInfo_->weapon + 0xe0));
            dir.x = c->x;
            dir.y = c->y;
            dir.z = c->z;
            dir.y = -dir.y;
            dir.x -= D_80134AC0.x;
            dir.y -= D_80134AC0.y;
            dir.z -= D_80134AC0.z;
        }
        }
    }
    if ((by == gPlayerInfo_->id || (gMultiPlayerFlag && by == sf_gPlayer2Info->id)) && attacker->weapon->type == 18
        && particleTaserState == 0) {
    } else {
        damage = gobj->health->damage;
        if (from < 0) {
            DamageGobjCAS2_(id, from, by, health->part, damage, aimed, &D_80134AC0, &dir);
        } else {
            repeat = 0;
            if (from != -1) {
                if (attacker == gPlayerInfo_ || attacker == sf_gPlayer2Info) {
                    w = attacker->weapon->type;
                } else {
                    w = *(uint16_t *)(gameObjectsInfo_ + attacker->id * 76 + 36) & 0x3f;
                }
                if (w != 20) {
                    delay = ParticleDamageDelay(by, &D_80134AC0);
                    goto have_delay;
                }
            }
            delay = 3;
            if (gobj->health->limit != 0x7fff) {
                repeat = (rand() & 3) + 7;
            }
        have_delay:
            if (delay > 0) {
                packet = iDamagePacketAlloc_();
            }
            if (packet != 0) {
                packet->damage = damage;
                packet->target = id;
                packet->repeat = repeat;
                packet->delay = delay + 1;
                packet->from = from;
                packet->by = by;
                packet->part = health->part;
                packet->aimed = aimed;
                packet->x = D_80134AC0.x;
                packet->y = D_80134AC0.y;
                packet->z = D_80134AC0.z;
                packet->nx = dir.x;
                packet->ny = dir.y;
                packet->nz = dir.z;
            } else {
                DamageGobjCAS2_(id, from, by, health->part, damage, aimed, &D_80134AC0, &dir);
            }
            if (by != -1) {
                ParticleTracer(attacker, &D_80134AC0, 0);
            }
        }
    }
    if ((by == gPlayerInfo_->id || (gMultiPlayerFlag && by == sf_gPlayer2Info->id)) && attacker->weapon->type == 18) {
        return;
    }
    health->by = -1;
    health->from = -1;
}

void DamageDeathCAS(uint32_t index)
{
    extern SfAddress sf_gPlayerInfo_alias[] __asm__("gPlayerInfo");
    extern void SniperSetMode(uint8_t *gobj, uint32_t mode);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    uint8_t *anim;
    if (*(int16_t *)(*(uint8_t **)(object + 0x18) + 8) != -2) {
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    }
    if (object == (uint8_t *)(uintptr_t)sf_gPlayerInfo_alias[0] || object == (uint8_t *)(uintptr_t)sf_gPlayerInfo_alias[0x157]) {
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 6) = 0;
        if (*(int32_t *)(*(uint8_t **)(object + 0x20) + 0x204)) {
            SniperSetMode(object, 0);
        }
    }
    if ((uint32_t)(object[0x26] - 1) >= 2) {
        anim = *(uint8_t **)(object + 8);
        if (anim[10] & 8) {
            EGSAnimShowDetailDef(anim);
        }
    }
}

/* iDamageTerrain: SYPHON.MAP name by position (after DamageDeathCAS) with the SF2 callees ParticleGrenadeLauncher,
 * ParticleTearGasLauncher, ParticleTracer, iDamagePacketAlloc, ParticleDamageDelay and iDamageShowParticle (port of
 * the SF3 match without SF3's weapon-type-18 case; SF2's grenade/tear-gas launcher weapon types are 21 and 28). The packet view matches
 * damage_packet_alloc.c (byte +0x1C is the delay/used count). */
void iDamageTerrain(int32_t index, uint8_t *gobj, int32_t type, int32_t *point, int32_t unused, int32_t *dir, int32_t effect)
{
    extern short *ParticleGrenadeLauncher(int32_t index, int32_t *point);
    extern void ParticleTearGasLauncher(int32_t index, int32_t *point);
    extern void ParticleTracer(uint8_t *gobj, int32_t *point, int32_t c);
    extern SfDamageTerrainPacket *iDamagePacketAlloc(void);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *point);
    extern void iDamageShowParticle(int32_t index, int32_t b, int32_t effect, int32_t *point, int32_t *dir);
    SfDamageTerrainPacket *packet;

    if (type == 21) {
        ParticleGrenadeLauncher(index, point);
    } else if (type == 28) {
        ParticleTearGasLauncher(index, point);
    } else if (effect == 25) {
        ParticleTracer(gobj, point, 0);
    } else {
        packet = iDamagePacketAlloc();
        if (packet != 0 && index >= 0) {
            packet->delay_1c = ParticleDamageDelay(index, point) + 1;
            packet->pending = 0;
            packet->effect_18 = effect;
            packet->gobj_10 = -1;
            packet->index_14 = index;
            packet->x_00 = point[0];
            packet->y_08 = point[1];
            packet->z_04 = point[2];
            packet->dir_0a[0] = dir[0];
            packet->dir_0a[1] = dir[1];
            packet->dir_0a[2] = dir[2];
            ParticleTracer(gobj, point, 0);
        } else {
            iDamageShowParticle(index, 0, effect, point, dir);
        }
    }
}

void DamageTerrain(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    extern SfAddress gPlayerInfo[];
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    int32_t type;
    if (gobj == (uint8_t *)gPlayerInfo[0] || gobj == (uint8_t *)gPlayerInfo[0x157])
        type = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    else
        type = *(uint16_t *)(gameObjectsInfo_far[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    iDamageHandleCrossbowEffect(0, type, &effect);
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}

void DamageShowTerrainBulletHole(uint32_t a, uint32_t b, uint32_t c, uint32_t bullet)
{
    extern SfAddress BulletTextureGet(uint32_t bullet);
    extern void EGSDisplayRegisterDamage(uint32_t a, uint32_t b, uint32_t c, SfAddress texture, uint32_t d);
    SfAddress texture = BulletTextureGet(bullet);
    if (texture) {
        EGSDisplayRegisterDamage(a, b, c, texture, 0);
    }
}

void DamageTerrainWithBulletHole(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    extern SfAddress gPlayerInfo[];
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
    extern void DamageShowTerrainBulletHole(int32_t, int32_t, int32_t, int32_t);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    int32_t type;
    if (gobj == (uint8_t *)gPlayerInfo[0] || gobj == (uint8_t *)gPlayerInfo[0x157])
        type = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    else
        type = *(uint16_t *)(gameObjectsInfo_far[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    if (effect != 25) {
        if (type != 17)
            DamageShowTerrainBulletHole(a1, a2, a3, effect);
        else
            iDamageHandleCrossbowEffect(0, 17, &effect);
    }
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}

void DamageShowObjectBulletHole(uint32_t index, uint32_t a, uint32_t b)
{
    extern SfAddress sf_bulletTextureGet_alias(int32_t bullet) __asm__("BulletTextureGet");
    extern uint8_t xDir[];
    extern void sf_eGSDisplayRegisterDamage_alias(uint32_t a, uint32_t b, void *direction, SfAddress texture, uint8_t *gobj) __asm__("EGSDisplayRegisterDamage");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    SfAddress texture;
    if (object[0x24] & 0x80) {
        texture = sf_bulletTextureGet_alias(*(int16_t *)(*(uint8_t **)(object + 0x18) + 2));
        if (texture && object[0x26] != 2) {
            sf_eGSDisplayRegisterDamage_alias(a, b, xDir, texture, object);
        }
    }
}

/* Bulk sweep round 31: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* DamageGOBJ: Applies damage from one game object to another: honours multiplayer friendly-fire options, picks the attacker's weapon, scales or zeroes the amount for special weapons and super ammo, hands grenade/tear-gas launcher hits to their particle launchers, records the hit in the target's health block, and requests the hit-reaction CAS actions. */
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct { int32_t w0; int32_t w4; } SfDgTune;
    typedef struct { uint8_t pad[12]; uint8_t mode; } SfDgCas;
    typedef struct { int16_t targetId; int16_t pad[37]; int32_t targetPos[4]; int32_t aimPos[4]; } SfDgAim;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        SfDgCas *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune; uint8_t *info;
        uint8_t flags; uint8_t b37; uint8_t kind;
    } SfDgGobj;
    typedef struct { uint32_t flags; int32_t pad[16]; } SfDgOpts;
    typedef struct { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgGobj **sfDgGobjs __asm__("gGobjArray");
    extern uint8_t *sfDgInfos __asm__("gameObjectsInfo");
    extern SfDgGobj *sfDgP1 __asm__("gPlayerInfo");
    extern SfDgGobj *sfDgP2 __asm__("sf_gPlayer2Info");
    extern SfDgGobj *sfDgP1id __asm__("D_8012A574");
    extern SfDgOpts sfDgOpts[] __asm__("gGameOptionFlags");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gSuperAmmo;
    extern SfDgLos mLosOverride;
    extern void sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgTearGas(int32_t from, int32_t *pos) __asm__("ParticleTearGasLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgReact(SfDgGobj *target, SfDgGobj *attacker) __asm__("func_800877EC");
    SfDgGobj *target;
    SfDgGobj *attacker;
    int32_t weapon;
    int32_t *pos;
    int16_t scaled;

    target = sfDgGobjs[to];
    if (gMultiPlayerFlag && ((int32_t)target == sfDgP1id->id || (int32_t)target == sfDgP2->id)) {
        if (!((sfDgOpts[target == sfDgP1 ? 0 : target == sfDgP2 ? 1 : -1].flags >> 8) & 1))
            return;
    }
    if (from != -1) {
        attacker = sfDgGobjs[from];
        weapon = 0;
        if (attacker->kind == 1 || attacker->kind == 2) {
            if (attacker == sfDgP1 || attacker == sfDgP2)
                weapon = *(int32_t *)(attacker->info + 204);
            else
                weapon = *(uint16_t *)(sfDgInfos + attacker->id * 76 + 36) & 0x3f;
        }
    } else {
        attacker = 0;
        weapon = 0;
    }
    if (attacker != 0) {
        if (attacker != sfDgP1 && attacker != sfDgP2) {
            if (attacker->kind == 2 && (attacker->tune->w4 & 1) && (target->kind == 1 || target->kind == 2))
                amount = 32767;
        } else {
            if (!(target->kind == 1 || target->kind == 2)) {
                if (weapon == 17 || weapon == 18) {
                    if (target->kind != 4 && target->kind != 14) {
                        amount = 0;
                        if (sfDgInfos[target->id * 76 + 42] == 97)
                            return;
                    } else {
                        amount = target->health->health;
                    }
                } else if (amount == -2) {
                    amount = 0;
                }
            }
            if (gSuperAmmo && amount != -2) {
                if (target == sfDgP1 || target == sfDgP2)
                    return;
                scaled = amount * 10;
                if (amount < scaled)
                    amount = scaled;
                else
                    amount = 32767;
            }
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->w0 & 0x80)) {
        if (target->health->health < amount) {
            target->health->health = 0;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)target->id | 0xD0000, 0, 0, 0);
        }
        return;
    }
    if (type != 2194 && (weapon == 21 || weapon == 28)) {
        if (to == attacker->aim->targetId) {
            if ((to == sfDgP1->id || (gMultiPlayerFlag && to == sfDgP2->id)) && mLosOverride.active > 0)
                pos = mLosOverride.pos;
            else
                pos = attacker->aim->targetPos;
        } else {
            pos = attacker->aim->aimPos;
        }
        if (weapon == 21)
            sfDgGrenade(from, pos);
        else
            sfDgTearGas(from, pos);
        return;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->flags & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0) {
        if (to != sfDgP1->id && !(gMultiPlayerFlag && to == sfDgP2->id)) {
            if (target->cas->mode == 17)
                sfDgReact(target, attacker);
        }
        sfDgCasRequest(to, 15);
    }
    sfDgCas(to, 15);
}

void DamageDestroyImmediately(uint32_t attacker, int32_t index)
{
    extern void iDamageDestroyedGobjChecks(uint8_t *gobj, int32_t attacker);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    iDamageDestroyedGobjChecks(object, (int16_t)attacker);
    if (object[0x26] == 2 && *(SfAddress *)(object + 0x1C) == 0) {
        object[0x27] |= 2;
        return;
    }
    SysPostMessage(12, 5, attacker, index, 0, 0, 0, 0);
}

void DamageGOBJDestroy(gobj, attacker, cause) uint8_t *gobj; uint8_t *attacker; int16_t cause;
{
    typedef struct SfDamageHealthView {
        uint8_t pad_00[4];
        int16_t killer_04;
        uint16_t value_06;
        uint16_t value_08;
        int16_t attacker_0a;
        uint16_t total_0c;
        int16_t cause_0e;
    } SfDamageHealthView;
    typedef struct SfDamageGobjView {
        uint8_t pad_00[2];
        int16_t index_02;
        uint8_t pad_04[0x14];
        SfDamageHealthView *health_18;
    } SfDamageGobjView;
    void DamageGobjCAS();
    SfDamageGobjView *g = (SfDamageGobjView *)gobj;
    SfDamageHealthView *h;
    g->health_18->cause_0e = cause;
    g->health_18->killer_04 = -1;
    h = g->health_18;
    if (attacker) {
        h->attacker_0a = ((SfDamageGobjView *)attacker)->index_02;
    } else {
        h->attacker_0a = -1;
    }
    g->health_18->total_0c = g->health_18->value_06 + g->health_18->value_08;
    DamageGobjCAS(g->index_02, 15);
}

/* DamageKillAllPeople: SYPHON.MAP name; ported from SF3 main-b. gcc-2.7.2-psx. */
void DamageKillAllPeople(int32_t attacker, int16_t type)
{
    extern int32_t gLevelGameObjCount;
    extern uint8_t NPCEndActivationFlag;
    extern void DamageDestroyImmediately(int32_t attacker, int32_t index);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int16_t type);
    uint8_t *source = 0;
    int32_t i;
    uint8_t *object;
    uint8_t kind;
    if (attacker >= 0) source = (uint8_t *)(uintptr_t)gGobjArray[attacker];
    for (i = 0; i < gLevelGameObjCount; i++) {
        object = (uint8_t *)(uintptr_t)gGobjArray[i];
        if (object) {
            kind = object[0x26];
            if (kind == 1 || kind == 2) {
                if (kind == 2 && (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 12) & 0xF00) == 0xF00)
                    DamageDestroyImmediately(attacker, i);
                else
                    DamageGOBJDestroy(object, source, type);
            }
        }
    }
    NPCEndActivationFlag = 1;
}

/* Claude MAIN matcher B round 2: FORCED MAIN routines (owner rule 2026-12-13: forcing allowed as a last resort, flagged
 * forced_match). Each is compiled with its manifest compiler and checked against its retail address and SHA-256. */

/* DamageRadius: DamageRadius (SYPHON.MAP of both prototype discs (analysis disc4 0x80087814, disc8_1 0x8008A42C), same neighbour order iDamageShowParticle / DamageGobjCAS2 / DamageGobjCAS / DamageRadius; main rows already link DamageRadius = 0x8008BC60). Radius damage: walks the player bucket list (player 1 last), skips owner / dead / untargetable gobjs, measures the fuzzy distance to each, line-of-sight checks players against geometry and blocking gobjs, then applies full damage inside inner (or the -2 knock-back request), linear falloff to outer, and sets fire for type 18 explosions. Returns the hit count. */
typedef struct SfDrGobjFlags { uint8_t pad00[36]; uint32_t flags; } SfDrGobjFlags; static inline int SfDrBlocks(void *o) { return (((SfDrGobjFlags *)o)->flags & 0xff0010) == 0x80000; } int32_t DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer, int32_t type, uint8_t flags)
{
    /* FORCED: block-local off = id * 4 held in $2 (register hint) and passed to an empty volatile asm (keep-live / scheduling barrier) so the gGobjArray index shift and stop = 0 are emitted before the gGobjArray load as in retail (retail leaves the load delay unfilled). The natural form (no constructs) is 2068/2072 bytes, ratio 0.999: gcc schedules stop = 0 into that load delay slot; everything else matches. */
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        uint32_t *bits_ = p_; \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)p_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; })
    typedef struct SfDrVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDrVec;
    typedef struct SfDrFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDrFrame;
    typedef struct SfDrAnim {
        uint8_t pad00[12];
        SfDrFrame *frame;
        uint8_t pad10[4];
        uint16_t flags;
    } SfDrAnim;
    typedef struct SfDrNode {
        SfDrAnim *anim;
        uint8_t pad04[4];
        struct SfDrNode *next;
    } SfDrNode;
    typedef struct SfDrHealth {
        uint8_t pad00[8];
        int16_t hp;
    } SfDrHealth;
    typedef struct SfDrBrain {
        uint32_t flags0;
        uint32_t flags4;
    } SfDrBrain;
    typedef struct SfDrList {
        uint8_t pad00[0x8c];
        struct SfDrNode *head;
    } SfDrList;
    typedef struct SfDrWeapon {
        uint8_t pad00[0xe0];
        SfDrList **lists;
    } SfDrWeapon;
    typedef struct SfDrInfo {
        uint8_t pad00[74];
        int16_t kind;
    } SfDrInfo;
    typedef struct SfDrObj {
        uint8_t requested;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfDrAnim *anim;
        uint8_t pad0c[4];
        void *bits;
        void *target;
        SfDrHealth *health;
        SfDrBrain *brain;
        struct SfDrWeapon *weapon;
        uint8_t pad24[2];
        uint8_t state;

    } SfDrObj;
    typedef struct SfDrHit {
        uint32_t unused;
        uint32_t depth;
        uint32_t type;
        uint8_t pad0c[60];
        SfDrAnim *object;
    } SfDrHit;
    typedef struct SfDrQuery {
        SfDrVec *from;
        SfDrVec *to;
        int32_t a;
        int32_t b;
        int32_t pad10[3];
        uint8_t *result;
        int32_t c[5];
        int32_t pad34;
    } SfDrQuery;
    extern SfDrObj **gGobjArray_ __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfDrObj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfDrObj *sf_gPlayer2Info;
    extern SfDrVec D_8011FA4C;
    extern int32_t D_801348D8;
    extern SfDrVec mLosOverride;
    extern uint8_t D_8011F68C;
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern SfDrHit *losHitsSorted[];
    extern void _LOSPoint2Point(SfDrQuery *q);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point_(SfDrVec *a, SfDrVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void DamageGOBJ(int16_t a, int16_t owner, int16_t id, int16_t amount, int16_t type);
    extern void CASRequestAction_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void NPCPutFireOnNPCMove_(int32_t id) __asm__("NPCPutFireOnNPCMove");
    SfDrVec origin;
    SfDrVec pt;
    int32_t dist;
    int32_t hits = 0;
    uint8_t isPlayer = 0;
    SfDrNode *node;
    SfDrAnim *anim;
    SfDrObj *obj;
    SfDrVec *ppt;
    int32_t id;
    int32_t kind;
    uint8_t alive;
    uint8_t stop;
    int32_t keep;
    uint8_t blocked;
    int32_t amount;

    if (position == 0) {
        SfDrFrame *f;
        if (owner == -1) {
            return 0;
        }
        f = gGobjArray_[owner]->anim->frame;
        origin.x = f->x;
        origin.y = f->y;
        origin.z = f->z;
        origin.y = -origin.y;
    } else {
        origin = *(SfDrVec *)position;
    }
    D_8011FA4C.x = origin.x;
    D_8011FA4C.y = origin.y;
    D_8011FA4C.z = origin.z;
    node = (*gPlayerInfo_->weapon->lists)->head;
    while (node != 0 || !isPlayer) {
        if (node == 0) {
            anim = gPlayerInfo_->anim;
        } else {
            anim = node->anim;
        }
        keep = 0;
        if (anim->flags & 0x2000) {
            id = anim->flags & 0x3ff;
            { register int32_t off __asm__("$2") = id * 4; stop = 0; __asm__ volatile ("" : : "r"(off)); }
            obj = gGobjArray_[id];
            alive = (uint32_t)(obj->state - 1) < 2;
            isPlayer = id == gPlayerInfo_->id ? 1 : (gMultiPlayerFlag && id == sf_gPlayer2Info->id);
            if (obj->state == 2 && inner > 32) {
                uint32_t b = obj->brain->flags4;
                if (b & 0x400000) {
                    keep = 1;
                }
                if (b & 0x800000) {
                    stop = 1;
                }
            }
            if ((!flags && owner == id) || stop) {
                goto next;
            }
            if (obj->health->hp <= 0 || obj->target == 0 || (obj->health->hp == 0x7fff && !keep)) {
                goto next;
            }
            if (type == 19 && !alive) {
                goto next;
            }
            if (isPlayer && D_801348D8 > 0) {
                pt = mLosOverride;
            } else {
                SfDrFrame *f = anim->frame;
                pt.x = f->x;
                pt.y = f->y;
                pt.z = f->z;
                pt.y = -pt.y;
            }
            ppt = &pt;
            EGSGeometry_GetFuzzyDistancePoint2Point_(ppt, &origin, &dist);
            if (dist <= 0) {
                dist = 1;
            }
            if (outer < dist) {
                goto next;
            }
            blocked = 0;
            if (isPlayer) {
                SfDrQuery query;
                uint8_t result[8];
                uint32_t i;
                query.from = ppt;
                query.to = &origin;
                query.a = 0;
                query.b = 0;
                query.result = result;
                query.c[0] = 0;
                query.c[1] = 0;
                query.c[2] = 0;
                query.c[3] = 0;
                query.c[4] = 0;
                _LOSPoint2Point(&query);
                for (i = 0; i < losSortedCount; i++) {
                    SfDrHit *hit = losHitsSorted[i];
                    int32_t hid;
                    if (hit->depth > (uint32_t)losEndPointZ) {
                        break;
                    }
                    if (hit->type == 0) {
                        blocked = 1;
                        break;
                    }
                    hid = hit != 0 && (uint32_t)(hit->type - 1) < 2 ? hit->object->flags & 0x3ff : -1;
                    if (hid != -1 && SfDrBlocks(gGobjArray_[hid])) {
                        blocked = 1;
                        break;
                    }
                }
            }
            if (blocked) {
                goto next;
            }
            if (type == 19 && hits != 0) {
                type = 89;
            }
            if (dist <= inner || damage == -2) {
                kind = ((SfDrInfo *)gameObjectsInfo_)[id].kind;
                if (damage == -2) {
                    if (((kind == 13 || kind == 32) && obj->requested == 0)
                        || (isPlayer && !(BIT_ARRAY_TEST(obj->bits, 2) || BIT_ARRAY_TEST(obj->bits, 3)))) {
                        if (!isPlayer) {
                            obj->requested = 1;
                        }
                        CASRequestAction_(id, 0x8b);
                    } else if (!isPlayer && kind != 14 && kind != 32 && obj->requested == 0) {
                        DamageGOBJ(-1, owner, id, damage, type);
                        hits++;
                    }
                } else {
                    amount = obj->state == 2 ? damage : 0x7fff;
                    if (keep) {
                        obj->health->hp = amount;
                    }
                    DamageGOBJ(-1, owner, id, amount, type);
                    hits++;
                }
            } else {
                amount = damage * (outer - dist) / (outer - inner);
                {
                    int32_t hp = 1;
                    if (hp < amount) {
                        hp = amount;
                    }
                    DamageGOBJ(-1, owner, id, hp, type);
                }
            }
            if (inner >= 256 && dist < 320 && type == 18 && alive) {
                if (obj->state != 2 || (obj->brain->flags0 & 2)) {
                    if (isPlayer) {
                        D_8011F68C = 0;
                    }
                } else {
                    NPCPutFireOnNPCMove_(id);
                }
            }
        }
    next:
        if (node != 0) {
            node = node->next;
        }
    }
    return hits;
}

/* DamageExplosion (SYPHON.MAP; WeaponDoFiredCallback, SysPlaySong, MultiPlayerDamageRadius, DamageRadius,
 * NPCSoundGobj, ParticleExplosion, ParticleFire, GameCameraShakeStart, npcGrenadeLandedCheck). A grenade/explosive
 * goes off: fired callback and bang for thrown explosives (radius 320 unless the owner is a player), radius damage
 * (multiplayer: 1200 for type 3 else 32767; single player: the explosive weapon's damage field, 1022 = -2),
 * explosion and fire particles, a camera shake for each player and the player's grenade-landed flag cleared.
 * Local names are authored. */
void DamageExplosion(int32_t owner, int32_t *position, uint8_t type)
{
    extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xE0");
    extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x63C");
    extern uint32_t gExplosiveDamageBits[] __asm__("gWeaponInfo+0x330");
    extern uint8_t npcGrenadeLandedCheck;
    extern void WeaponDoFiredCallback(int32_t owner, int32_t event);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void MultiPlayerDamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                        int32_t type, int32_t flags);
    extern int32_t DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                int32_t type, int32_t flags);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void ParticleExplosion(int32_t owner, int32_t *position, int32_t *velocity, int32_t size, int32_t flags);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t size, int32_t color, int32_t a, int32_t b,
                             int32_t c);
    extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, int32_t *shake, int32_t d,
                                     int32_t *position);
    int32_t velocity[4] = {0, 0x1000, 0, 0};
    int32_t shake[4] = {3, 9, 3, 0};
    int32_t hits;
    int32_t inner;
    int32_t outer;
    int32_t damage;

    hits = 0;
    inner = 640;
    outer = 640;
    if (type) {
        WeaponDoFiredCallback(owner, 22);
        if (owner != -1) {
            if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
                (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1])) {
                outer = 640;
            } else {
                inner = 320;
                outer = 320;
            }
        }
        SysPlaySong(1, 15, 0, position);
    }
    if (gMultiPlayerFlag) {
        damage = 0x7FFF;
        if (type == 3) damage = 1200;
        MultiPlayerDamageRadius(owner, position, damage, inner, outer, 18, 1);
    } else {
        damage = (gExplosiveDamageBits[0] >> 6) & 0x3FF;
        if (damage == 1022) damage = -2;
        hits = DamageRadius(owner, position, damage, inner, outer, 18, 1);
    }
    NPCSoundGobj(1, owner, position, 32000);
    if (hits > 0 || !type)
        ParticleExplosion(666, position, velocity, 4096, 1);
    else
        ParticleExplosion(-1, position, velocity, 4096, 1);
    if (hits > 0) ParticleFire(-1, position, 4096, -1, 0, 0, 20);
    GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, shake, 0, position);
    if (gMultiPlayerFlag) GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, shake, 0, position);
    if (type) {
        uint8_t check = npcGrenadeLandedCheck;
        if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
            (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1])) {
            npcGrenadeLandedCheck = check & ~1;
        } else {
            npcGrenadeLandedCheck = check & ~2;
        }
    }
}

/* iDamageGasCloudCB: SYPHON.MAP name; gas cloud tick (radius damage shrinking with time, re-queued every 2-4 ticks), then clears the npcGrenadeLandedCheck bit for the owner. Ported from SF3 main-b. gcc-2.7.2-psx, --absolute-externs=npcGrenadeLandedCheck. */
void iDamageGasCloudCB(uint8_t *cloud_)
{
    typedef struct SfGasCloud {
        uint8_t opaque_00[0x10];
        int32_t owner_10;
        uint32_t time_14;
        int32_t damage_18;
        uint8_t opaque_1c[4];
        uint8_t landed_20;
    } SfGasCloud;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *gPlayerInfo2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern uint8_t npcGrenadeLandedCheck;
    extern void DamageRadius(int16_t owner, SfGasCloud *cloud, int32_t damage, int32_t inner, int32_t outer,
                             int32_t type, int32_t flags);
    extern int rand(void);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
#define cloud ((SfGasCloud *)cloud_)
    SfGasCloud *data = cloud;
    uint32_t ticks;
    int32_t radius;
    uint8_t flags;

    if (cloud->time_14) {
        radius = 384 - ((200 - cloud->time_14) * 3 >> 1);
        DamageRadius(cloud->owner_10, cloud, cloud->damage_18, radius, radius, 19, 1);
        ticks = rand() % 3 + 2;
        if (cloud->time_14 >= ticks) {
            cloud->time_14 -= ticks;
        } else {
            ticks = cloud->time_14;
            cloud->time_14 = 0;
        }
        SysExeTickQueueTimer(iDamageGasCloudCB, ticks, data);
    } else if (data->landed_20) {
        flags = npcGrenadeLandedCheck;
        if (data->owner_10 == *(int16_t *)(gPlayerInfo[0] + 2) ||
            (gMultiPlayerFlag_far[0] && data->owner_10 == *(int16_t *)(gPlayerInfo2[0] + 2)))
            npcGrenadeLandedCheck = flags & 0xFE;
        else
            npcGrenadeLandedCheck = flags & 0xFD;
    }
#undef cloud
}

/* DamageGasCloud (SYPHON.MAP): starts a gas-grenade cloud - initial radius damage, hiss sound,
 * smoke/fire particles - and queues iDamageGasCloudCB with the cloud state in mGasDamageInfo. */
void DamageGasCloud(int32_t owner, int32_t *position, uint8_t landed, int32_t poison)
{
    typedef struct SfGasCloudInfo {
        int32_t position_00[3];
        int32_t pad_0c;
        int32_t owner_10;
        uint32_t time_14;
        int32_t damage_18;
        int32_t poison_1c;
        uint8_t landed_20;
    } SfGasCloudInfo;
    extern SfGasCloudInfo mGasDamageInfo;
    extern int32_t gasCloudSoundID;
    extern void iDamageGasCloudCB(uint8_t *cloud);
    extern void DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                             int32_t type, int32_t flags);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void ParticleExplosion(int32_t owner, int32_t *position, int32_t *velocity, int32_t size, int32_t flags);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t size, uint32_t color, int32_t a, int32_t b,
                             int32_t c);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    int32_t velocity[4] = {0, 0x1000, 0, 0};
    uint32_t color;
    int32_t damage;

    if (poison == 0) {
        color = 0x203C5A14;
        damage = 0x7FFF;
    } else {
        color = 0x5EAAB0;
        damage = -2;
    }
    DamageRadius(owner, position, damage, 384, 384, 19, 1);
    SysPlaySong(1, gasCloudSoundID, 0, position);
    gasCloudSoundID++;
    if (gasCloudSoundID >= 44) {
        gasCloudSoundID = 41;
    }
    NPCSoundGobj(1, owner, position, 960);
    ParticleExplosion(-1, position, velocity, 1024, 0);
    ParticleFire(-1, position, 5120, color, 0, 200, 0);
    mGasDamageInfo.position_00[0] = position[0];
    mGasDamageInfo.position_00[1] = position[1];
    mGasDamageInfo.position_00[2] = position[2];
    mGasDamageInfo.owner_10 = owner;
    mGasDamageInfo.time_14 = 195;
    mGasDamageInfo.damage_18 = damage;
    mGasDamageInfo.poison_1c = poison;
    mGasDamageInfo.landed_20 = landed;
    SysExeTickQueueTimer(iDamageGasCloudCB, 5, &mGasDamageInfo);
}
