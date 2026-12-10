#include "sf/recovered.h"

/* SF2 retail MAIN 0x800B6A58 (1200 bytes). Builds one 512x512 floor
 * collision quad under a valid object. The SF3 counterpart has the same
 * instruction shape; SF2 addresses and the full retail body were verified.
 * Record views describe only the fields accessed here. */
void *sf_func_800B6A58(void *arg0)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { int32_t vx, vy, vz; } OFS;
    typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;
    typedef struct {
        int32_t f08;
        uint8_t *flag;
        SVECTOR *normal;
        SVECTOR n;
        int32_t count;
        SVECTOR *v[4];
    } Poly;
    typedef struct Face {
        struct Face *prev;
        struct Face *next;
        Poly p;
    } Face;
    typedef struct { uint8_t pad[0xF8]; int32_t y; } Floor;
    typedef struct { VECTOR pos; uint8_t pad10[0x14]; int32_t f24; uint8_t pad28[0x12C]; uint32_t f154; Floor *floor; } Obj;
    typedef struct { uint8_t pad[0x28]; void *f28; } Ent;
    typedef struct { uint8_t pad[8]; Ent *ent; Obj *obj; uint32_t *gobj; } Arg;
    extern Face D_8013C158[];
    extern SVECTOR D_8013C188[][4];
    extern uint8_t D_8011FA20[1];
    Arg *arg = (Arg *)arg0;

    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            bits[word] |= mask;
        }
    }
    auto inline int32_t usable(Arg *arg);
    inline int32_t usable(Arg *arg)
    {
        int32_t ok;
        Obj *obj;
        ok = 0;
        if (((uint8_t *)arg->gobj)[12] == 4 || (testBit(arg->gobj, 0x17) && !testBit(arg->gobj, 0x10))) {
            obj = arg->obj;
            if ((obj->f154 & 0x80) && obj->f24 < 0x522D) return ok;
            if (testBit(arg->gobj, 1) && ((uint8_t *)arg->gobj)[12] != 6 && arg != 0 && obj != 0 && obj->floor != 0) ok = 1;
        }
        return ok;
    }
    VECTOR pos;
    OFS off;
    int32_t i, j;

    if (!usable(arg)) return arg->ent->f28;
    for (i = 0; i < 1; i++) {
        D_8013C158[i].p.f08 = 0;
        D_8013C158[i].p.count = 4;
        for (j = 0; j < 4; j++) D_8013C158[i].p.v[j] = &D_8013C188[i][j];
        D_8013C158[i].p.normal = &D_8013C158[i].p.n;
        D_8013C158[i].p.flag = &D_8011FA20[i];
        D_8013C158[i].p.normal->pad = 0;
        *D_8013C158[i].p.flag = 0;
        setBit((uint32_t *)&D_8013C158[i].p.n.pad, 15);
        D_8013C158[i].prev = (i - 1 >= 0) ? &D_8013C158[i - 1] : 0;
        D_8013C158[i].next = (i + 1 < 1) ? &D_8013C158[i + 1] : 0;
    }
    pos = arg->obj->pos;
    pos.vy = arg->obj->floor->y;
    off.vx = -0x100; off.vy = 0; off.vz = -0x100;
    D_8013C158[0].p.v[0]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[0]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[0]->vz = pos.vz + off.vz;
    off.vx = -0x100; off.vy = 0; off.vz = 0x100;
    D_8013C158[0].p.v[1]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[1]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[1]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = 0x100;
    D_8013C158[0].p.v[2]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[2]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[2]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = -0x100;
    D_8013C158[0].p.v[3]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[3]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[3]->vz = pos.vz + off.vz;
    D_8013C158[0].p.normal->vx = 0;
    D_8013C158[0].p.normal->vy = 0x1000;
    D_8013C158[0].p.normal->vz = 0;
    return D_8013C158;
}
