#include <stdint.h>

/* SF2 NPC path-mode action selector. SF3 supplied the shared control
 * flow; SF2 gates case 5 and uses entity type 0x16 in place of 0x1F.
 * These local record views cover only the fields read here. */
void sf_func_8007DC80(void *path_arg, void *obj_arg, int32_t state)
{


typedef struct { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } PathNode;
typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int16_t s0; uint16_t s2; int16_t s4, s6; int16_t s8; } ActDef;
typedef struct {
    uint8_t pad0[0x10];
    int32_t x10;
    uint8_t pad14[0x20 - 0x14];
    ActDef *act;
    uint32_t f0 : 4;
    uint32_t f4 : 12;
    uint32_t f16 : 5;
    uint32_t f21 : 11;
    uint16_t w28;
} AnimCtl;
typedef struct {
    union {
        int32_t w;
        struct { uint32_t lo : 13; uint32_t b13 : 1; uint32_t hi : 18; } b;
    } flags0;
    int32_t flags4;
    AnimCtl *anim;
    uint32_t mode : 4;
    uint32_t stance : 2;
    uint32_t fC6 : 10;
    int16_t timer;
    int16_t target;
    uint8_t b12;
    uint8_t path;
    uint8_t b14;
    uint8_t b15;
    uint8_t b16;
    uint8_t b17;
    uint8_t b18;
} NpcAI;
typedef struct { uint8_t pad[0x154]; int32_t w154; } P0C;
typedef struct { int32_t target : 16; uint32_t f16 : 1; uint32_t f17 : 1; uint32_t f18 : 14; uint8_t pad[0x3E - 4]; int16_t s3E; } P14;
typedef struct { uint8_t pad[8]; int16_t s8; } P18;
typedef struct { int32_t pad[5]; int32_t x, y, z; } Frame;
typedef struct { uint8_t pad[8]; uint8_t b8; uint8_t pad9[3]; Frame *frame; } P8;
typedef struct {
    uint8_t b0, b1;
    int16_t idx;
    int32_t w4;
    P8 *p8;
    P0C *p0C;
    uint8_t pad10[4];
    P14 *p14;
    P18 *p18;
    NpcAI *ai;
} Obj;
typedef struct { uint8_t pad[0x24]; uint16_t type : 6; uint16_t rest : 10; uint8_t pad26[0x4C - 0x26]; } Ent;
typedef struct { Obj *obj; uint8_t pad[0x55C - 4]; } Plr;

extern Plr D_8012D79C[2];
extern Ent *D_80121BFC;
extern Obj **D_80121C00;
extern int16_t D_801225E0;
extern int16_t sf2_path_case5_enabled;
extern int32_t D_8012D9B8;
extern int16_t D_8012246C;
extern ActDef D_80117BF0, D_80117C24, D_80117C74, D_80117CA8, D_80117CD0, D_80117CE4, D_80117D0C, D_80117D2C, D_80117D54;
extern VECTOR D_80137C38, D_80137C48;

int32_t func_8007C664(PathNode *path, int32_t node, int32_t a, int32_t b);
void func_8007B83C(Obj *obj);
void func_8007C408(Obj *obj);
int32_t func_8007EF84(Obj *obj);
int32_t func_8007EB8C(Obj *obj);
int32_t func_8007EBEC(Obj *obj);
void func_8007E8B8(PathNode *path, Obj *obj, VECTOR *v, int32_t *out);
void func_80027D88(VECTOR *a, VECTOR *b, int32_t *out);
int32_t func_8007E7FC(PathNode *path, Obj *obj);
void func_800801B4(Obj *obj, int32_t id);



    NpcAI *ai;
    AnimCtl *anim;
    ActDef *act;
    int32_t mode;
    int32_t r;
    int32_t t;
    int32_t node;
    int32_t i;
    Frame *f;
    VECTOR v;
    VECTOR *pv;
    VECTOR w;
    int32_t d1;
    int32_t d2;

    ai = ((Obj *)obj_arg)->ai;
    anim = ai->anim;
    ai->flags0.w |= 0x200;
    mode = ((PathNode *)path_arg)[ai->b12].flags & 0xF;
    act = 0;
    if (!(((Obj *)obj_arg)->p0C->w154 & 0x40000))
        return;
    if (mode == 0) {
        if (D_8012D79C[0].obj->p18->s8 <= 0)
            return;
        mode = state;
    }
    if (ai->stance == 0 || mode == state) {
        if (mode == 4) {
            goto case4;
        } else if (mode == 6) {
            r = func_8007C664(((PathNode *)path_arg), ai->b12, 2, 2);
            if (r >= 0) {
                ai->b14 = r;
                ai->flags4 |= 0x80000;
            }
            act = &D_80117CD0;
        }
    } else {
        switch (mode) {
        case 1:
            if (D_80121BFC[((Obj *)obj_arg)->idx].type == 0 &&
                D_8012D79C[0].obj->p14->target == ((Obj *)obj_arg)->idx &&
                D_8012D79C[0].obj->p14->s3E >= 0x33) {
                func_8007B83C(((Obj *)obj_arg));
            } else {
                act = &D_80117BF0;
            }
            break;
        case 2:
            if (!(ai->flags0.w & 0x40)) {
                ai->b14 = ai->b12;
                act = &D_80117C24;
            }
            break;
        case 7:
            if (!(ai->flags0.w & 0x40)) {
                ai->b14 = ai->b12;
                func_8007C408(((Obj *)obj_arg));
                act = &D_80117C74;
                if (D_801225E0 < 0)
                    D_801225E0 = ((Obj *)obj_arg)->idx;
            }
            break;
        case 8:
            if (!(ai->flags0.w & 0x2000000)) {
                ai->flags0.w |= 0x800000;
                if (((Obj *)obj_arg)->ai->stance != 0 && (((Obj *)obj_arg)->ai->flags0.w & 0x40)) {
                    if (D_8012D79C[0].obj->p14->target == ((Obj *)obj_arg)->idx ||
                        (D_8012D9B8 != 0 && (((Obj *)obj_arg)->p8->b8 & 0x40)))
                        act = &D_80117CA8;
                }
            }
            break;
        case 3:
            if (ai->timer > 0x280 && ((Obj *)obj_arg)->idx != D_8012246C && func_8007EF84(((Obj *)obj_arg)) >= 0 &&
                (func_8007EB8C(((Obj *)obj_arg)) != 0 || func_8007EBEC(((Obj *)obj_arg)) != 0)) {
                func_8007E8B8(((PathNode *)path_arg), ((Obj *)obj_arg), &D_80137C38, &anim->x10);
                anim->f16 = 0;
                t = D_80121BFC[((Obj *)obj_arg)->idx].type;
                if (t != 0x16) {
                    ai->b18 = t;
                    D_80121BFC[((Obj *)obj_arg)->idx].type = 0x16;
                }
                act = &D_80117D2C;
            }
            break;
        case 4:
        case4:
            act = &D_80117D0C;
            break;
        case 5:
            if (sf2_path_case5_enabled != 0)
                act = &D_80117CE4;
            break;
        case 9:
            i = ((Obj *)obj_arg)->p14->target;
            if (i >= 0 && !((Obj *)obj_arg)->p14->f17) {
                f = D_80121C00[i]->p8->frame;
                pv = &v;
                v.vx = f->x;
                v.vy = f->y;
                v.vz = f->z;
                v.vy = -v.vy;
                func_80027D88(pv, &D_80137C48, &d1);
                node = func_8007E7FC(((PathNode *)path_arg), ((Obj *)obj_arg));
                w.vx = ((PathNode *)path_arg)[node].x;
                w.vy = ((PathNode *)path_arg)[node].y;
                w.vz = ((PathNode *)path_arg)[node].z;
                func_80027D88(pv, &w, &d2);
                if (d2 < d1) {
                    act = &D_80117D54;
                    ai->b14 = node;
                    ai->flags4 |= 0x100000;
                }
            }
            break;
        }
    }
    if (act != 0) {
        anim->act = act;
        ai->flags0.w = (ai->flags0.w | 0x100) & ~0x200;
        anim->f0 = 0;
        anim->w28 = anim->act->s2;
        ai->flags0.b.b13 = anim->act->s8;
        func_800801B4(((Obj *)obj_arg), anim->act->s0);
    }
}
