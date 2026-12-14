#include "sf/recovered.h"

/* CollisionGobjBasicUpdate_LOS (SF2 0x80093CB4, 3952 bytes; SYPHON.MAP name): per-frame collision update for gobjs that use a
 * line-of-sight ray instead of the face lists - integrates velocity, casts _LOSPoint2Point from the position to the predicted
 * end point, handles the train roof / special floor cases and the flat (wall) case, damages a hit gobj, applies push/velocity
 * correction with friction and restitution, sets the floor flags and the shadow projection, then updates position.
 * Fresh C from the US retail code. Type and field names SfCbl* are guesses.
 * FORCED MATCH (constructs marked FORCED below and listed in forced_match): a union used as one shared 56-byte frame slot,
 * a struct grouping the hit byte and four results in memory, the dot sum reused as its own sign, and a single-use block
 * temporary for the hit gobj index. Each written the plain way breaks the match (3,888 / 3,900 / 3,948 / 3,944 B). */

/* CollisionGobjBasicUpdate_LOS: LOS-ray collision update */
typedef struct SfCblVec { int32_t x, y, z, pad; } SfCblVec; typedef struct SfCblObj { SfCblVec pos; uint8_t pad10[64]; SfCblVec vel; SfCblVec base; SfCblVec push; uint8_t pad80[130]; uint8_t b102; uint8_t pad103[3]; int16_t floorY; uint8_t pad108[16]; int16_t restitution; int16_t friction; uint8_t pad11c[56]; uint32_t flags; uint8_t *shadow; } SfCblObj; typedef struct SfCblGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfCblObj *obj; uint8_t pad10[21]; uint8_t slot; uint8_t type; } SfCblGobj; typedef struct SfCblOther { uint8_t pad00[32]; SfCblVec vel; } SfCblOther; typedef struct SfCblRay { SfCblVec *from; SfCblVec *to; uint8_t *gobj; int32_t w0c; uint8_t pad10[12]; uint8_t *hit; SfCblVec *hitPos; SfCblVec *hitNormal; int32_t w28; int32_t w2c; int32_t w30; } SfCblRay; typedef struct SfCblHitRec { uint8_t pad00[8]; int32_t type; uint8_t pad0c[60]; uint8_t *face; } SfCblHitRec; typedef struct SfCblShadow { uint8_t pad00[64]; uint32_t flags; uint8_t pad44[52]; SfCblVec pos; SfCblVec normal; } SfCblShadow; extern void EGSMath_VectorModulus(SfCblVec *v, int32_t *out); /* FORCED: steering_inline_helper - SfCblMod only stops cse from keeping sp+208 in a register across both calls (12 lines without it). */ static inline int32_t SfCblMod(SfCblVec *v, int32_t *out) { EGSMath_VectorModulus(v, out); return *out; } static inline int32_t SfCblMin(int32_t a, int32_t b) { if (b < a) { a = b; } return a; } void CollisionGobjBasicUpdate_LOS(uint8_t *gobj)
{
    /* FORCED: see the FORCED comments at the tmp union, the res struct, the sign and the gobj index */
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *D_8012A58C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t npcGrenadeThrowerID[];
    extern int16_t gSysInfo;
    extern int32_t gTrainSpeed;
    extern SfCblHitRec *losHitsSorted;
    extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    extern void _LOSPoint2Point(SfCblRay *ray);
    extern void EGSMath_VectorModulus(SfCblVec *v, int32_t *out);
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t target, int32_t amount, int32_t kind);
    extern uint8_t ShadowCalculateProjectionMatrix(SfCblVec *normal, uint8_t *out);
    extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
    extern void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t in_air);
    extern void iCollisionGobjUpdateRotation(uint8_t *gobj);
#define G ((SfCblGobj *)gobj)
#define O (G->obj)
    SfCblVec pos;
    SfCblVec hitPos;
    SfCblVec hitNormal;
    SfCblVec vel;
    SfCblVec dir;
    SfCblVec next;
    SfCblVec end;
    SfCblVec push;
    SfCblVec rel;
    SfCblVec tang;
    SfCblVec nrm;
    /* FORCED: stack_shaping_union - retail keeps the LOS ray, the flat-case vector and its length, the normal and other-velocity
     * copies, the modulus outputs and the final floor pos/normal pair in ONE 56-byte frame slot (sp+208); separate locals give
     * 3,888 B. */
    union {
        SfCblRay ray;
        struct {
            SfCblVec v;
            int32_t len;
        } seg;
        SfCblVec v[2];
        int32_t len;
    } tmp;
    /* FORCED: stack_shaping_struct - the hit byte and dot/proj/along/ratio live in memory right after the scratch slot
     * (sp+264..280) in retail; plain scalars give 3,900 B. */
    struct {
        uint8_t hit;
        int32_t dot;
        int32_t proj;
        int32_t along;
        int32_t ratio;
    } res;
    uint8_t big;
    uint8_t human;
    uint8_t special;
    uint8_t moving;
    SfCblShadow *shadow;
    int32_t id;
    int32_t len;
    int32_t gap;
    uint8_t flat;
    uint8_t onTrain;
    uint8_t *other;
    int32_t floorY;

    big = G->type == 9;
    human = G->type == 1 || G->type == 2;
    if (human) {
        shadow = (SfCblShadow *)O->shadow;
    } else {
        shadow = 0;
    }
    special = 0;
    if (big) {
        special = O->b102 == 2;
    }
    O->flags &= ~0x100000;
    O->flags &= ~0x40000;
    O->flags &= ~0x1000000;
    O->flags &= ~2;
    O->flags &= ~1;
    if (big) {
        O->flags &= ~0x400;
    }
    pos = O->pos;
    if (big) {
        if (gMultiPlayerFlag) {
            if (gobj != D_8012A58C) {
                id = *(int16_t *)(sf_gPlayer2Info + 2);
            } else {
                id = *(int16_t *)(gPlayerInfo + 2);
            }
        } else if (gobj == D_8012A58C) {
            id = *(int16_t *)(gPlayerInfo + 2);
        } else {
            id = npcGrenadeThrowerID[G->slot];
        }
    } else {
        id = G->id;
    }
    MovementGobjUpdateVelocity(gobj, 1, 0);
    other = 0;
    len = 32;
    if (human) {
        len = 192;
    }
    gap = 16;
    flat = 0;
    vel = O->vel;
    next.x = pos.x + vel.x / 4096;
    next.y = pos.y + vel.y / 4096;
    next.z = pos.z + vel.z / 4096;
    GTEMath_VectorNormal((uint32_t *)&vel, (uint32_t *)&dir);
    end.x = next.x + dir.x * len / 4096;
    end.y = next.y + dir.y * len / 4096;
    end.z = next.z + dir.z * len / 4096;
    if (pos.x != end.x || pos.y != end.y || pos.z != end.z) {
        if (!special) {
            tmp.ray.from = &pos;
            tmp.ray.to = &end;
            tmp.ray.gobj = gobj;
            tmp.ray.w0c = 0;
            tmp.ray.hit = &res.hit;
            tmp.ray.hitPos = &hitPos;
            tmp.ray.hitNormal = &hitNormal;
            tmp.ray.w28 = 0;
            tmp.ray.w2c = 0;
            tmp.ray.w30 = 0;
            _LOSPoint2Point(&tmp.ray);
        }
        onTrain = 0;
        if ((gSysInfo == 5 || gSysInfo == 6) && res.hit) {
            onTrain = next.y <= -352 + gap;
        }
        if (special || onTrain) {
            int32_t floor;

            if (onTrain) {
                floor = -352;
            } else {
                floor = O->floorY;
            }
            if (floor + gap >= next.y && next.y < pos.y) {
                hitPos.y = floor;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            } else {
                res.hit = 1;
            }
        } else {
            if (!res.hit) {
                int32_t s;

                flat = 0;
                if (human) {
                    flat = __builtin_abs(hitNormal.y) < 2896;
                }
                tmp.seg.v.x = hitPos.x - next.x;
                tmp.seg.v.y = hitPos.y - next.y;
                tmp.seg.v.z = hitPos.z - next.z;
                s = EGSMathFIXMul(tmp.seg.v.x, hitNormal.x) + EGSMathFIXMul(tmp.seg.v.y, hitNormal.y) + EGSMathFIXMul(tmp.seg.v.z, hitNormal.z);
                res.dot = s;
                if (flat) {
                    gap = 96;
                    tmp.seg.v.y = 0;
                    /* FORCED: shared_steering_variable - the dot sum is turned into its sign in place (a separate sign
                     * value if-converts into another register: 3,948 B). */
                    if (s <= 0) {
                        s = s >> 31;
                    } else {
                        s = 1;
                    }
                    EGSMath_VectorModulus(&tmp.seg.v, &tmp.seg.len);
                    res.dot = s * tmp.seg.len;
                }
                res.dot = -res.dot - gap;
                if (res.dot > 0) {
                    res.hit = 1;
                }
            }
            if (pos.y >= -31807 && next.y >= -31807 && end.y >= -31807) {
                int32_t gidx;
                int32_t index;
                SfCblHitRec *hits;
                SfCblGobj *g;

                if (res.hit) {
                    goto done;
                }
                hits = losHitsSorted;
                if (hits != 0) {
                    if (hits->type == 1 || hits->type == 2) {
                        index = *(uint16_t *)(hits->face + 20) & 0x3ff;
                    } else {
                        index = -1;
                    }
                } else {
                    index = -1;
                }
                /* FORCED: single_use_temporary - block-local 'index' copied into gidx gives retail's 'move a2,v0' at the
                 * join (computing gidx directly: 3,944 B). */
                gidx = index;
                if (gidx >= 0) {
                    g = (SfCblGobj *)gGobjArray[gidx];
                } else {
                    g = 0;
                }
                res.hit = 1;
                if (hits->type == 2 && g != 0 && g->type != 15) {
                    DamageGOBJ(id, id, gidx, 100, 2194);
                } else if (g == 0 || (g->type != 1 && g->type != 2)) {
                    res.hit = 0;
                    other = (uint8_t *)g;
                }
            } else {
                hitPos.y = -31807;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            }
        }
        if (!res.hit) {
            moving = 0;
            if (flat) {
                push.x = -vel.x;
                push.y = -vel.y;
                push.z = -vel.z;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            } else {
                push.x = hitPos.x - next.x;
                push.y = hitPos.y - next.y;
                push.z = hitPos.z - next.z;
                push.x <<= 12;
                push.y <<= 12;
                push.z <<= 12;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
                tmp.v[0] = hitNormal;
                push.x = tmp.v[0].x * gap;
                push.y = tmp.v[0].y * gap;
                push.z = tmp.v[0].z * gap;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            }
            rel.x = O->base.x + O->push.x;
            rel.y = O->base.y + O->push.y;
            rel.z = O->base.z + O->push.z;
            if (other != 0) {
                SfCblOther *oo = *(SfCblOther **)(other + 12);

                if (oo != 0) {
                    tmp.v[0] = oo->vel;
                    rel.x -= tmp.v[0].x;
                    rel.y -= tmp.v[0].y;
                    rel.z -= tmp.v[0].z;
                    if (gameObjectsInfo[((SfCblGobj *)other)->id * 76 + 42] == 113) {
                        moving = 1;
                    }
                }
            } else if (onTrain) {
                moving = 1;
                rel.x -= gTrainSpeed << 12;
            }
            res.proj = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            nrm.x = EGSMathFIXMul(hitNormal.x, res.proj);
            nrm.y = EGSMathFIXMul(hitNormal.y, res.proj);
            nrm.z = EGSMathFIXMul(hitNormal.z, res.proj);
            tang.x = rel.x - nrm.x;
            tang.y = rel.y - nrm.y;
            tang.z = rel.z - nrm.z;
            res.along = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            if (res.along <= 0) {
                int32_t fr = O->friction;
                int32_t a;
                int32_t b;

                a = SfCblMod(&nrm, &tmp.len);
                b = SfCblMod(&rel, &tmp.len);
                if (b != 0) {
                    res.ratio = EGSMathFIXDiv(a, b);
                } else {
                    res.ratio = 0;
                }
                res.ratio = SfCblMin(4096, res.ratio);
                if (big && id >= 0) {
                    uint8_t *gg = (uint8_t *)gGobjArray[id];

                    if (gg != gPlayerInfo && gg != sf_gPlayer2Info && !onTrain && (gSysInfo == 5 || gSysInfo == 6)) {
                        res.ratio = iCollisionMax(3686, res.ratio);
                    }
                }
                {
                    int32_t k = -(fr * res.ratio / 4096);

                    tang.x = EGSMathFIXMul(tang.x, k);
                    tang.y = EGSMathFIXMul(tang.y, k);
                    tang.z = EGSMathFIXMul(tang.z, k);
                }
                O->push.x += tang.x;
                O->push.y += tang.y;
                O->push.z += tang.z;
                {
                    int32_t k = -O->restitution - 4096;

                    nrm.x = EGSMathFIXMul(nrm.x, k);
                    nrm.y = EGSMathFIXMul(nrm.y, k);
                    nrm.z = EGSMathFIXMul(nrm.z, k);
                }
                O->push.x += nrm.x;
                O->push.y += nrm.y;
                O->push.z += nrm.z;
            }
            if (big && ((uint32_t)(nrm.x + 0xccc0) > 0x19980 || (uint32_t)(nrm.y + 0xccc0) > 0x19980 || (uint32_t)(nrm.z + 0xccc0) > 0x19980)) {
                O->flags |= 0x400;
            }
            O->flags |= 0x100000;
            if (hitNormal.y >= 2048) {
                O->flags |= 2;
                if (hitNormal.y >= 2896) {
                    O->flags |= 0x40000;
                } else {
                    O->flags |= 0x1000000;
                }
            } else {
                O->flags |= 1;
            }
            if (!big && (O->flags & 0x40000) && !moving) {
                SysPostMessage(24, 4, G->id, G->id, 666, 0, 0, 0);
            }
        }
    }
done:
    {
        floorY = -32767;
        if (O->flags & 2) {
            floorY = hitPos.y;
            tmp.v[0] = hitPos;
            tmp.v[1] = hitNormal;
            if (human) {
                shadow->flags = (shadow->flags & ~2) | ((ShadowCalculateProjectionMatrix(&hitNormal, (uint8_t *)shadow + 372) & 1) << 1);
            }
        } else {
            tmp.v[0].x = 0;
            tmp.v[0].y = 0;
            tmp.v[0].z = 0;
            tmp.v[1].x = 0;
            tmp.v[1].y = 0;
            tmp.v[1].z = 0;
            if (human) {
                shadow->flags &= ~2;
            }
        }
        if (!special) {
            O->floorY = floorY;
        }
        if (shadow != 0) {
            SfCblShadow *s = (SfCblShadow *)O->shadow;

            s->pos = tmp.v[0];
            s->normal = tmp.v[1];
        }
    }
    MovementGobjUpdatePosition(gobj, 1, 0);
    if (human) {
        iCollisionGobjUpdateFallState(gobj);
        iCollisionGobjBasicUpdateInAir(gobj, -((O->flags & 2) == 0) & 0x3fffffff);
    }
    iCollisionGobjUpdateRotation(gobj);
#undef O
#undef G
}
