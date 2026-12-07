#include "sf/recovered.h"

/* Bulk sweep round 35: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* sf_func_8003E1E0: Knife/taser CAS follow-up. When the actor has a live target that is not
 * suppressed, it copies both positions into a line-of-sight query and either drops the target
 * (state 0x10 = -1) or, for an unaware NPC, forces its awareness and flags it. It then marks the
 * state and, for each active player (two in multiplayer), computes the yaw difference to the camera
 * target and writes a +/-20 camera or object nudge, using the D_8011F0DC/D_8011F668 timer.
 * The GNU statement expressions keep the LOS query and yaw vectors in reusable temporary stack
 * slots, as retail does; they emit no extra instructions. */
void sf_func_8003E1E0(uint8_t *gobj)
{
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        void *target;
        int32_t pad_10[3];
        int32_t clear_1c[6];
    } LOSInfo;
    typedef struct { int32_t v[4]; } Vec4;
    typedef struct { uint8_t *gobj_00; uint8_t pad_04[1368]; } Player;
    extern int32_t D_8011F940;
    extern uint8_t *D_801357FC;
    extern int16_t D_8011F960;
    extern int32_t D_8011F668;
    extern uint8_t D_8011F6D0;
    extern int32_t D_8011F0DC;
    extern Player D_8012A574[];
    extern int32_t _LOSPoint2Point(LOSInfo *los);
    extern void npcForceAwarenessLevel(uint8_t *gobj, int32_t level);
    int32_t player = 0;
    int32_t i = 0;
    uint8_t *info = *(uint8_t **)(gobj + 0x20);
    uint8_t *state = info + 4;
    int32_t id = *(int32_t *)(info + 0x14);
    Vec4 from;
    Vec4 to;

    if (id != -1 && !(*(int32_t *)(info + 0x34) & 0x10000)) {
        uint8_t *obj = (uint8_t *)(uintptr_t)gGobjArray[id];

        from = **(Vec4 **)(gobj + 0xc);
        to = **(Vec4 **)(obj + 0xc);
        ({ LOSInfo los;
        los.from = from.v;
        los.to = to.v;
        los.source = gobj;
        los.target = 0;
        los.clear_1c[0] = 0;
        los.clear_1c[1] = 0;
        los.clear_1c[2] = 0;
        los.clear_1c[3] = 0;
        los.clear_1c[4] = 0;
        los.clear_1c[5] = 0;
        _LOSPoint2Point(&los); });
        if ((D_8011F940 == 0 && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0)
            || (*(int32_t *)(D_801357FC + 0x48) != *(int32_t *)(obj + 8)
                && *(uint32_t *)(D_801357FC + 4) < (uint32_t)D_8011F960)) {
            *(int32_t *)(state + 0x10) = -1;
        } else if (obj[0x26] == 2 && *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) != 0x7fff) {
            npcForceAwarenessLevel(obj, 0);
            *(int32_t *)(*(uint8_t **)(obj + 0x1c) + 0xc) |= 0x1000;
        }
    }
    *(int32_t *)(state + 0x30) |= 0x10000;
    do {
        uint8_t *pl;
        uint8_t *type;
        int32_t value;

        if (gMultiPlayerFlag) {
            if (i == 0) {
                player = gobj == D_8012A574[0].gobj_00 ? 0 : gobj == D_8012A574[1].gobj_00 ? 1 : -1;
            } else {
                if (player == 0) {
                    player = 1;
                } else {
                    player = 0;
                }
            }
        }
        pl = D_8012A574[player].gobj_00;
        type = *(uint8_t **)(pl + 0x10);
        value = -1;
        if ((*(int32_t *)(type + 8) & 0x80) || type[0xc] == 8) {
            int32_t d;

            ({ int32_t *out = &d; Vec4 a; Vec4 b;
                a = *(Vec4 *)(*(uint8_t **)(pl + 0xc) + 0x80);
                b = *(Vec4 *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xe0) + 0x40);
                *out = (-b.v[1] + a.v[1]) & 0xfff;
                if (*out > 0x800) {
                    *out -= 0x1000;
                }
                *out = abs(*out); });
            if ((d < 1100 && (*(uint8_t **)(pl + 0x10))[0xc] == 8)
                || (d > 1100 && (*(uint8_t **)(pl + 0x10))[0xc] != 8)) {
                value = -20;
            } else {
                D_8011F0DC = D_8011F668;
                value = 20;
            }
        } else if (type[0xc] == 5 || type[0xc] == 10) {
            if ((uint32_t)(D_8011F668 - D_8011F0DC) < 5) {
                value = 20;
            }
        } else {
            if (D_8011F6D0) {
                value = -20;
            }
            D_8011F0DC = 0;
        }
        if (value != -1) {
            uint8_t *cam = **(uint8_t ***)(*(uint8_t **)(gobj + 0x20) + 0xe0);
            if (*(uint8_t **)(pl + 8) == *(uint8_t **)(cam + 0x9c)) {
                *(int16_t *)(cam + 0x1a2) = value;
            } else {
                (*(uint8_t **)(pl + 8))[0x16] = value;
            }
        }
        i++;
    } while (gMultiPlayerFlag && i != 2);
}


/* sf_func_80041DE4: CAS animation request. Clears the request bits on the object's display
 * handle, runs the matching entry of the animation's callback sequence (selecting the follow-on key
 * when the request is a 0x04000000-class key), then records the request in the first matching
 * channel slot (state 1 -> 2) and, for 0x80000000 requests, queues it and raises CAS action 0x5B. */
void sf_func_80041DE4(int32_t unused, uint32_t flags, int32_t *req)
{
    typedef struct {
        int32_t key;
        void (*fn)(int32_t, int32_t, int32_t);
    } SeqEntry;
    typedef struct {
        int32_t id;
        int32_t pad_04;
        uint8_t a;
        uint8_t b;
        int32_t c;
        int32_t d;
    } QEntry;
    typedef struct {
        int32_t pad_00;
        int32_t ids[3];
        int32_t state[3];
        int32_t x1c[3];
        struct { uint8_t a; uint8_t b; } pair[3];
        int32_t x30[3];
        uint8_t pad_3c[0x28];
        int16_t count;
        int16_t pad_66;
        QEntry q[1];
    } Base;
    extern int16_t *D_8012C440[];
    extern SeqEntry *D_80113230[];
    extern void iCASUpdateAnimData(uint8_t *, int32_t, int32_t);
    extern int8_t *CASGetAnimSequence(int32_t, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t found;
    uint8_t *obj;
    uint8_t *ha;
    Base *base;
    int16_t *entry;
    SeqEntry *seq;
    int32_t i;
    int32_t j;
    int32_t sel;
    uint8_t done;
    int8_t *anim;

    obj = (uint8_t *)gGobjArray[req[0]];
    ha = EGSDisplayGetHA(*(uint8_t **)(obj + 8), req[1]);
    *(uint32_t *)(ha + 0x20) &= ~flags;
    found = -1;
    entry = D_8012C440[req[1]];
    base = (Base *)(*(int32_t *)(*(uint8_t **)(obj + 0x10) + 0x10) + 8);
    if (entry[1] != -1) {
        seq = D_80113230[entry[1]];
    } else {
        seq = 0;
    }
    if (entry != 0) {
        if (flags == 0x80000000) {
            iCASUpdateAnimData(obj, req[1], -1);
        }
        if (seq != 0) {
            i = 0;
            sel = -1;
            done = 0;
            for (; seq[i].key != -1; i++) {
                if ((flags & 0xFFFF0000) == 0x04000000 && (flags & 0xFF) == seq[i].key) {
                    done = 1;
                    if (seq[i + 1].key != -1) {
                        sel = i + 1;
                    } else {
                        int8_t *a = CASGetAnimSequence(req[4], ((uint8_t *)req)[9], req[3]);
                        if ((*(int32_t *)(ha + 0x28) == 0x8000 && a[9] == -1) ||
                            (*(int32_t *)(ha + 0x28) == 0x4000 && a[10] == -1) ||
                            a[11] == -1) {
                            sel = 0;
                        }
                    }
                    if (sel != -1) {
                        *(uint32_t *)(ha + 0x20) = ((*(uint32_t *)(ha + 0x20) & ~0xFF) | 0x04000000) | seq[sel].key;
                    }
                } else if ((flags & 0xFFFF0000) == 0x80000000 && seq[i].key == -1) {
                    done = 1;
                }
                if (done) {
                    seq[i].fn(*(int16_t *)(obj + 2), *(int16_t *)req[4], i);
                    break;
                }
            }
        }
    }
    for (j = 0; j < 3; j++) {
        int32_t v = base->ids[j];
        if (v != 0xFF && v == req[1]) {
            found = j;
            break;
        }
    }
    if (found != -1 && base->state[found] == 1 && flags == 0x80000000) {
        base->state[found] = 2;
        base->x1c[found] = *(int16_t *)req[4];
        base->pair[found].a = ((uint8_t *)req)[8];
        base->pair[found].b = ((uint8_t *)req)[9];
        base->x30[found] = req[3];
        CASRequestAction(*(int16_t *)(obj + 2), 0x5B);
    }
    if (flags == 0x80000000) {
        anim = CASGetAnimSequence(req[4], ((uint8_t *)req)[9], req[3]);
        if (((uint8_t *)anim)[15] != 0) {
            CASRequestAction(*(int16_t *)(obj + 2), ((uint8_t *)anim)[15]);
        }
        if (*(int16_t *)(anim + 0x10) != -1 || ((uint8_t *)anim)[0x12] != 0) {
            uint8_t *e = (uint8_t *)base + base->count * 20;
            *(int32_t *)(e + 0x68) = req[0];
            e[0x70] = ((uint8_t *)req)[8];
            e[0x71] = ((uint8_t *)req)[9];
            *(int32_t *)(e + 0x74) = req[3];
            *(int32_t *)(e + 0x78) = req[4];
            base->count++;
            CASRequestAction(*(int16_t *)(obj + 2), 0x5B);
        }
    }
}
