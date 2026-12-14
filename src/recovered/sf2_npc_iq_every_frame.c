#include "sf/recovered.h"

/* NPCIQEveryFrame (SF2 0x8007ED60, 5136 bytes; SYPHON.MAP name): per-frame NPC thinking - kneel/flinch timers, the
 * script step runner (ai+0x24 step/wait/kneel bitfields, doPointAction), the path walker (point reached -> SysPostMessage
 * 0x9xxxx, func_8007DC80 = SF1 initPointAction, NPCRethinkNextPoint, NPCPickNextPoint + npcMovementGobjSetPathEndPoints),
 * then the movement request (NPCFaceDirection / MovementGobjRegisterCharacterMovement toward the aim target, DamageGOBJ
 * self-kill), CASRequestAction(id, 5), the 'saw player' bit from the gobj flag array and the level message.
 * Fresh C from the US retail code, structured after SF1's NPCIQEveryFrame (SF1 packs these fields as separate members;
 * SF2 uses bitfield words at npc+0, npc+0x0C and ai+0x24, written through bitfield stores). Type and field names Nq* are
 * guesses; the bitfield words are unions of the word and its fields because retail also uses them with masks.
 * FORCED MATCH (constructs marked FORCED below and listed in forced_match): $4/$2 register hints plus an empty asm
 * barrier and a single-use word temporary in the step runner, a single-use int temporary for the move+0x106 store,
 * single-use temporaries in the bit-test helper, and __asm__ alias names for five externs that recovered.h types
 * differently. The plain forms give 5,136 bytes with 4 instructions scheduled/allocated differently. */

/* NPCIQEveryFrame: per-frame NPC AI update */
typedef struct { int32_t x, y, z; } NqV3; typedef struct { int32_t x, y, z, pad; } NqV4; typedef struct { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } NqPathPt; typedef struct { int16_t action; uint16_t time; int16_t randMask; uint16_t moveMode; int16_t flags; } NqStep; typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } NqMatrix; typedef struct { uint8_t pad00[12]; NqMatrix *matrix; } NqModel; typedef struct { uint8_t pad00[64]; int32_t pos[3]; int32_t pad4c; int32_t vel[3]; uint8_t pad5c[170]; int16_t h106; uint8_t pad108[76]; uint32_t w154; } NqMove; typedef union { uint32_t flags; struct { int16_t id; uint16_t hi; } s; } NqTarget0; typedef struct { NqTarget0 w0; uint8_t pad04[228]; uint32_t we8; } NqTarget; typedef struct { uint8_t pad00[6]; int16_t h6; int16_t health; int16_t attacker; } NqHealth; typedef struct { uint8_t pad00[204]; int32_t kind; } NqInfo; typedef struct { union { uint32_t w; struct { uint32_t pad0 : 13, shoot : 1, pad14 : 18; } b; } f0; uint32_t f1; } NqNpcFlags; typedef struct { int32_t pos[3]; int32_t pad0c; NqV4 dir; NqStep *script; union { uint32_t w; struct { uint32_t step : 4, pad4 : 4, wait : 5, pad13 : 3, kneel : 5, sawPlayer : 1, pad22 : 10; } b; } w24; int16_t timer; uint16_t pad2a; uint32_t pad2c; int32_t action; uint8_t b34, mode, b36, b37, b38; int8_t b39; uint8_t b3a, b3b, b3c; } NqAi; typedef struct { NqNpcFlags fl; NqAi *ai; union { uint32_t w; struct { uint32_t ptMode : 4, aware : 2, pad6 : 26; } b; } w0c; uint16_t pad10; uint8_t point, b13, b14, b15, b16, b17; } NqNpc; typedef struct NqObj { int16_t pad00, id; uint32_t pad04; NqModel *model; NqMove *move; uint8_t *bits; NqTarget *target; NqHealth *health; NqNpc *npc; NqInfo *info; } NqObj; typedef struct { uint8_t pad00[36]; uint16_t h24; uint8_t pad26[4]; uint8_t b2a; uint8_t pad2b[33]; } NqGameObjInfo; extern NqObj *gPlayerInfo, *sf_gPlayer2Info; /* FORCED (alias names): nq_gGobjArray, nq_gameObjectsInfo, nq_gExeTick, nq_SysPostMessage and nq_GTEMath_VectorNormal are * __asm__ aliases of the real symbols, used only to avoid recovered.h's declarations of different types. */ extern NqObj **nq_gGobjArray __asm__("gGobjArray"); extern NqGameObjInfo *nq_gameObjectsInfo __asm__("gameObjectsInfo"); extern uint8_t *gLevData2; extern uint8_t gMultiPlayerFlag; extern int32_t nq_gExeTick __asm__("gExeTick"); extern int16_t D_8011F846, pointActionMoveMode, aimID, D_8011F83C, D_8011F6B0; extern int32_t D_8011F804; extern NqPathPt *pathInfo; extern NqV4 D_801333C4; extern NqV3 npcPos; extern void (*sf_npc_hook_second)(NqObj *); extern int32_t npcGetThreatFromPC(NqObj *); extern void npcRequestKneel(NqObj *); extern void npcRequestKneelRelease(NqObj *); extern void CASRequestAction(int32_t, int32_t); extern void NPCSound(int32_t, NqMove *, int32_t, int32_t); extern void doPointAction(NqObj *, int32_t); extern int rand(void); extern void func_8007CAD0(NqObj *, NqV3 *); extern void func_8007DC80(NqPathPt *, NqObj *, int32_t); extern void NPCRethinkNextPoint(NqObj *, NqPathPt *); extern void nq_SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage"); extern int32_t NPCPickNextPoint(NqObj *, NqPathPt *, int32_t); extern void npcMovementGobjSetPathEndPoints(NqObj *, int32_t, int32_t, int32_t); extern void nq_GTEMath_VectorNormal(NqV4 *, NqV4 *) __asm__("GTEMath_VectorNormal"); extern void MovementGobjSetOrientationXZ(NqObj *, NqV4 *, int32_t); extern void NPCFaceDirection(NqObj *, NqV4 *); extern void MovementGobjRegisterCharacterMovement(NqObj *, NqV4 *, int32_t); extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t); extern void NPCRandomActions(NqObj *); static inline int32_t nqTestBit(uint8_t *p, int32_t n) { uint32_t *b = (uint32_t *)p; if ((uint32_t)b & 3) { n += ((uint32_t)b & 3) * 8; b = (uint32_t *)((uint32_t)b & ~3); } { /* FORCED: single-use temporaries w/s/m that only reorder (sra, andi, li 1 before the word address); the plain * 'return b[n >> 5] & (1 << (n & 31));' puts andi/li 1 after it. */ int32_t w = n >> 5; int32_t s = n & 31; int32_t m = 1 << s; return b[w] & m; } } void NPCIQEveryFrame(NqObj *obj)
{
    /* FORCED: see the FORCED comments in the step runner, the move+0x106 store, nqTestBit and the extern aliases */
    NqNpcFlags f;
    NqV3 cad;
    NqV3 target;
    NqV3 pos;
    NqV3 off;
    NqNpc *npc;
    NqAi *ai;
    NqStep *step;
    int32_t y, tid, cur, mode, action, index, point, kind, id, a, b;
    NqObj *tobj;
    NqTarget *tgt;

    npc = obj->npc;
    ai = npc->ai;
    mode = ai->mode;
    if (npc->b16 != 0 && npc->b16 < 255)
        npc->b16--;
    if (npc->b17 != 0 && npc->b17 < 255)
        npc->b17--;
    if (ai->b38 != 0)
        ai->b38--;
    if (ai->b39 > 0) {
        ai->b39--;
        if (ai->b39 == 0) {
            ai->b39--;
            npc->fl.f1 |= 0x200000;
        }
    }
    if (ai->action == 62) {
        if (ai->b34 != 0) {
            if (npc->b16 == 0 && !(obj->target->w0.flags & 0x200000) && npcGetThreatFromPC(obj) >= 2744) {
                ai->w24.b.kneel = 0;
                npcRequestKneel(obj);
            }
            ai->b34--;
        } else
            ai->action = 0;
    }
    if (ai->b36 != 0) {
        ai->b36--;
        if (ai->b36 == 15) {
            uint8_t *flagp = obj->bits;

            if (nqTestBit(flagp, 3) && D_8011F846 != obj->id && !nqTestBit(flagp, 10)) {
                CASRequestAction(obj->id, 46);
                ai->action = 46;
                D_8011F846 = obj->id;
            }
        }
    } else if (obj->target->we8 & 0x8000) {
        if (obj == gPlayerInfo || obj == sf_gPlayer2Info)
            kind = obj->info->kind;
        else
            kind = nq_gameObjectsInfo[obj->id].h24 & 0x3F;
        if (kind != 22) {
            id = obj->target->w0.s.id;
            if (id == gPlayerInfo->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id)) {
                if (npc->fl.f0.w & 0x40) {
                    if (obj->health->h6 > 200) {
                        if (npc->b13 < 80)
                            npc->b13 += 20;
                        else
                            npc->b13 -= 20;
                        if (obj->bits[12] == 2)
                            npcRequestKneelRelease(obj);
                        else
                            npcRequestKneel(obj);
                    }
                    ai->b36 = 20;
                }
            }
        }
    }
    if (npc->w0c.w & 0x30) {
        if (((nq_gExeTick + obj->id) & 0x1F) == 0)
            NPCSound(0, obj->move, 960, obj->id);
    }
    if (npc->fl.f0.w & 0x100) {
        /* FORCED: $4/$2 register hints on the timer and its decrement, the step word read once into a temporary (word view
         * of the bitfield word) and an empty asm barrier between the script and timer loads: retail allocates timer a0 /
         * step*10 a1 and loads the timer after the script pointer. Plain form ('index = ai->w24.b.step; action =
         * ai->script[index].action; ...; if (ai->timer == 0x7FFE || ai->timer == 0x7FFF) ... else ai->timer--;') is
         * 5,136 bytes with the timer load late and a0/a1 swapped (4 words). */
        register int32_t t asm("$4");
        uint32_t w = ai->w24.w;

        step = ai->script;
        __asm__ volatile ("");
        t = (uint16_t)ai->timer;
        index = w & 0xF;
        action = step[index].action;
        pointActionMoveMode = step[index].moveMode;
        if (t == 0x7FFE || t == 0x7FFF)
            doPointAction(obj, ai->script[index].action);
        else {
            register int32_t d asm("$2") = t - 1;

            ai->timer = d;
        }
        mode = pointActionMoveMode;
        if (ai->timer <= 0 || (npc->fl.f1 & 0x2000) || (action == 11 && (npc->w0c.w & 0x30) == 0x20)) {
            index++;
            if (action == 0) {
                npc->fl.f0.w &= ~0x100;
                ai->timer = 0;
                ai->w24.b.step = 0;
                npc->fl.f0.w = (npc->fl.f0.w | 0x200) & ~0x2000;
                npc->fl.f1 &= ~0x2000;
                mode = ai->mode;
                ai->w24.b.wait = 0;
            } else {
                ai->timer = ai->script[index].time;
                if (ai->script[index].randMask)
                    ai->timer += ai->script[index].randMask & rand();
                npc->fl.f0.b.shoot = ai->script[index].flags;
                if (npc->fl.f0.w & 0x2000)
                    ai->w24.b.kneel = 0;
                doPointAction(obj, ai->script[index].action);
                ai->w24.b.step = index;
            }
        }
        D_801333C4 = ai->dir;
    } else if (npc->fl.f1 & 0x800) {
        cad.x = pathInfo[npc->b14].x;
        cad.y = pathInfo[npc->b14].y;
        cad.z = pathInfo[npc->b14].z;
        func_8007CAD0(obj, &cad);
        D_801333C4 = ai->dir;
    }
    f = npc->fl;
    if (!(f.f0.w & 0x100)) {
        if (pathInfo == 0) {
            mode = 6;
            goto face;
        }
        if ((f.f0.w & 0x400) || (!(f.f0.w & 0x800000) && (f.f0.w & 0x30000)))
            mode = 6;
        else if (!(f.f0.w & 0x200)) {
            target.x = pathInfo[npc->point].x;
            target.y = pathInfo[npc->point].y;
            target.z = pathInfo[npc->point].z;
            off.x = obj->move->vel[0] / 4096;
            off.y = obj->move->vel[1] / 4096;
            off.z = obj->move->vel[2] / 4096;
            pos.x = obj->move->pos[0] + off.x;
            pos.y = obj->move->pos[1] + off.y;
            pos.z = obj->move->pos[2] + off.z;
            D_801333C4.x = target.x - pos.x;
            D_801333C4.y = target.y - pos.y;
            D_801333C4.z = target.z - pos.z;
            if (ai->dir.x * D_801333C4.x + ai->dir.z * D_801333C4.z <= 0) {
                cur = npc->point;
                if (cur == npc->b15) {
                    if (npc->fl.f0.w & 0x18000000) {
                        nq_SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                        mode = 6;
                        obj->npc->fl.f0.w = (obj->npc->fl.f0.w | 0x20000) & ~0x800000;
                        npc->fl.f0.w &= ~0x10000000;
                        npc->fl.f0.w &= ~0x08000000;
                    }
                    npc->b15 = 255;
                } else if (npc->fl.f1 & 0x4000000)
                    nq_SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                npc->fl.f0.w &= ~0x80000;
                if (!((npc->fl.f0.w & 0x1000) || (npc->w0c.w & 0x30) == 0x10) || (npc->fl.f0.w & 0x800000))
                    func_8007DC80(pathInfo, obj, 0);
                else
                    func_8007DC80(pathInfo, obj, 6);
            }
            if (f.f0.w & 0x80000) {
                if (!(f.f0.w & 0x800000))
                    NPCRethinkNextPoint(obj, pathInfo);
                npc->fl.f0.w &= ~0x80000;
            }
        }        f = npc->fl;
        if ((f.f0.w & 0x200) && (obj->move->w154 & 0x40000)) {
            if (((ai->w24.w >> 8) & 0x1F) == 0) {
                if (mode != 6) {
                    NqNpc *n = obj->npc;

                    point = npc->point;
                    if (!(n->fl.f1 & 0x40))
                        n->w0c.b.ptMode = (pathInfo[point].flags & 0xF0) >> 4;
                    if (obj->npc->fl.f1 & 0x40000) {
                        if (sf_npc_hook_second)
                            sf_npc_hook_second(obj);
                    }
                    if (NPCPickNextPoint(obj, pathInfo, point)) {
                        target.x = pathInfo[npc->point].x;
                        target.y = pathInfo[npc->point].y;
                        target.z = pathInfo[npc->point].z;
                        npcMovementGobjSetPathEndPoints(obj, point, npc->point, 0);
                        ai->dir.x = target.x - npcPos.x;
                        ai->dir.y = target.y - npcPos.y;
                        ai->dir.z = target.z - npcPos.z;
                        y = pathInfo[point].y; /* FORCED: single-use int temporary (sign-extending lh); plain is lhu */
                        obj->move->h106 = y;
                        nq_GTEMath_VectorNormal(&ai->dir, &ai->dir);
                        D_801333C4 = ai->dir;
                        npc->fl.f0.w &= ~0x200;
                        if (npc->w0c.w & 0x30) {
                            a = (pathInfo[npc->point].flags & 0xF00) >> 8;
                            b = (pathInfo[ai->b3c].flags & 0xF00) >> 8;
                            if (a == b) {
                                ai->w24.b.kneel = 0;
                                if (a == 4)
                                    npcRequestKneel(obj);
                                else if (a == 5) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 46);
                                    ai->action = 46;
                                } else if (a == 6) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 111);
                                    ai->action = 111;
                                }
                            } else if (a == 6) {
                                if (obj->bits[12] == 2 && !(f.f0.w & 0x4000)) {
                                    CASRequestAction(obj->id, 12);
                                    npc->fl.f0.w |= 0x4000;
                                }
                                npc->b16 = 255;
                                mode = 8;
                            }
                        }
                    } else
                        mode = 6;
                }
                if (mode == 6)
                    func_8007DC80(pathInfo, obj, 0);
            } else {
                mode = 6;
                ai->w24.w = (ai->w24.w & ~0x1F00) | ((((ai->w24.w >> 8) & 0x1F) + 1) & 0x1F) << 8;
            }
        }
    }
face:
    f = npc->fl;
    if (f.f0.w & 0x400)
        NPCFaceDirection(obj, &ai->dir);
    else if (npc->w0c.w & 0x1000)
        MovementGobjRegisterCharacterMovement(obj, 0, 6);
    else if (mode == 6 || npc->point == ai->b3c || (f.f0.w & 0x200)) {
        if ((npc->fl.f0.w & 2) && obj->health->health > 0 && ai->b37 > 20) {
            id = obj->health->attacker;
            if (!((id == gPlayerInfo->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id))
                  && nq_gGobjArray[id]->info->kind == 18))
                id = -1;
            DamageGOBJ(id, id, obj->id, 0x7FFF, 77);
        } else {
          if (npc->fl.f1 & 0x800) {
            D_801333C4.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801333C4, 6);
          } else if ((npc->w0c.w & 0x30) == 0x20
                   && !(!(obj->target->w0.flags & 0x20000) && (npc->fl.f0.w & 0x800) && ai->b3b > 20 && obj->id == aimID)) {
            tgt = obj->target;
            action = 0;
            tobj = 0;
            tid = tgt->w0.s.id;
            if (tid >= 0)
                tobj = nq_gGobjArray[tid];
            if (tobj == 0 || !(tgt->w0.flags & 0xA0000)) {
                if (nq_gameObjectsInfo[obj->id].b2a == 2
                    && (tid == gPlayerInfo->id || (gMultiPlayerFlag && tid == sf_gPlayer2Info->id)))
                    action = 1;
                else {
                    D_801333C4.x = 0;
                    D_801333C4.z = 0;
                }
            } else if (tid != gPlayerInfo->id && !(gMultiPlayerFlag && tid == sf_gPlayer2Info->id)) {

                NqMatrix *m = tobj->model->matrix;

                target.x = m->t[0];
                target.y = m->t[1];
                target.z = m->t[2];
                target.y = -target.y;
                D_801333C4.x = target.x - npcPos.x;
                D_801333C4.y = target.y - npcPos.y;
                D_801333C4.z = target.z - npcPos.z;
                D_801333C4.y = 0;
                nq_GTEMath_VectorNormal(&D_801333C4, &D_801333C4);
            } else if (gLevData2[44] || (npc->fl.f1 & 0x1000))
                action = 1;
            if (action) {
                D_801333C4.x = obj->npc->ai->pos[0] - npcPos.x;
                D_801333C4.y = obj->npc->ai->pos[1] - npcPos.y;
                D_801333C4.z = obj->npc->ai->pos[2] - npcPos.z;
            }
            D_801333C4.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801333C4, 6);
          } else
            MovementGobjRegisterCharacterMovement(obj, 0, 6);
        }
        if ((npc->w0c.w & 0x30) == 0x20 && !(f.f0.w & 0x100) && ai->action == 0)
            NPCRandomActions(obj);
    } else {
        NqMatrix *m;

        ai->b3b = 0;
        m = obj->model->matrix;
        target.x = m->m[0][2];
        target.y = m->m[1][2];
        target.z = m->m[2][2];
        target.y = -target.y;
        if (mode == 8 && ai->w24.b.sawPlayer && obj->bits[12] != 2 && (f.f0.w & 0x200) && ai->action == 0) {
            CASRequestAction(obj->id, 72);
            ai->action = 72;
        }
        MovementGobjRegisterCharacterMovement(obj, &D_801333C4, mode);
    }
    CASRequestAction(obj->id, 5);
    ai->w24.b.sawPlayer = nqTestBit(obj->bits, 1) != 0;
    if (D_8011F83C && D_8011F804)
        nq_SysPostMessage(24, 4, obj->id, D_8011F6B0, 0, 0, 0, 0);
}
