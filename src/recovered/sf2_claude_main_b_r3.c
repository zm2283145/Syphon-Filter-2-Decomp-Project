#include "sf/recovered.h"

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
