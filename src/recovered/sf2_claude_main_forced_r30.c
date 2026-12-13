#include "sf/recovered.h"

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
