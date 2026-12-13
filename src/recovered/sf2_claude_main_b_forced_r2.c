#include "sf/recovered.h"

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
