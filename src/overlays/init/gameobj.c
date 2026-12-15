#include "sf/recovered.h"

void ObjectMakeMinimumBox(int32_t *object, int32_t minX, int32_t minY, int32_t minZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (diff < minX) {
        diff = (minX - diff) >> 1;
        object[0] -= diff;
        object[4] += diff;
    }
    if (object[5] - object[1] < minY) {
        half = (minY - (object[5] - object[1])) >> 1;
        object[1] -= half;
        object[5] += half;
    }
    if (object[6] - object[2] < minZ) {
        half = (minZ - (object[6] - object[2])) >> 1;
        object[2] -= half;
        object[6] += half;
    }
}

void ObjectMakeMaximumBox(int32_t *object, int32_t maxX, int32_t maxY, int32_t maxZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (maxX < diff) {
        diff = (diff - maxX) >> 1;
        object[0] += diff;
        object[4] -= diff;
    }
    if (maxY < object[5] - object[1]) {
        half = ((object[5] - object[1]) - maxY) >> 1;
        object[1] += half;
        object[5] -= half;
    }
    if (maxZ < object[6] - object[2]) {
        half = ((object[6] - object[2]) - maxZ) >> 1;
        object[2] += half;
        object[6] -= half;
    }
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/* ===== ObjectRaiseTopOfBoxIfTooShort (INIT.OVL 0x5C70) =====
 * Named by the January 17 SYPHON.MAP init.text order: it follows
 * ObjectMakeMaximumBox and precedes iObjHasPath, with the same 0x200-byte
 * span. The object's rotation is copied with the odd elements negated, and
 * the axis whose rotated vy is largest in magnitude is chosen; if the bounding
 * box on that axis is shorter than minHeight, the edge facing up is moved out
 * by the shortfall (a branchless clamp). The shortfall reuses the
 * largest-magnitude temporary, as the retail register allocation does. */
void ObjectRaiseTopOfBoxIfTooShort(uint8_t *object, int32_t minHeight)
{
    typedef struct { int16_t m[3][3]; int32_t t[3]; } BoxMatrix;
    typedef struct { int32_t vx, vy, vz, pad; } BoxVector;

    BoxMatrix m;
    BoxVector v[3];
    uint8_t *p;
    int16_t *s;
    BoxVector *b;
    int32_t a0, a1, a2, mx, k, t;

    p = *(uint8_t **)(object + 8);
    if (p == 0)
        return;
    s = *(int16_t **)(p + 0xc);
    b = *(BoxVector **)(p + 0x10);
    m.m[0][0] = s[0];
    m.m[0][1] = -s[1];
    m.m[0][2] = s[2];
    m.m[1][0] = -s[3];
    m.m[1][1] = s[4];
    m.m[1][2] = -s[5];
    m.m[2][0] = s[6];
    m.m[2][1] = -s[7];
    m.m[2][2] = s[8];
    v[0].vx = m.m[0][0];
    v[0].vy = m.m[1][0];
    v[0].vz = m.m[2][0];
    v[1].vx = m.m[0][1];
    v[1].vy = m.m[1][1];
    v[1].vz = m.m[2][1];
    v[2].vx = m.m[0][2];
    v[2].vy = m.m[1][2];
    v[2].vz = m.m[2][2];
    a0 = abs(v[0].vy);
    a1 = abs(v[1].vy);
    a2 = abs(v[2].vy);
    t = a1;
    if (t < a2)
        t = a2;
    mx = a0;
    if (mx < t)
        mx = t;
    if (mx == a0) {
        mx = minHeight - (b[1].vx - b[0].vx);
        k = -(mx > 0);
        mx &= k;
        if (v[0].vy >= 0)
            b[1].vx += mx;
        else
            b[0].vx -= mx;
    } else if (mx == a1) {
        mx = minHeight - (b[1].vy - b[0].vy);
        k = -(mx > 0);
        mx &= k;
        if (v[1].vy >= 0)
            b[0].vy -= mx;
        else
            b[1].vy += mx;
    } else if (mx == a2) {
        mx = minHeight - (b[1].vz - b[0].vz);
        k = -(mx > 0);
        mx &= k;
        if (v[2].vy >= 0)
            b[1].vz += mx;
        else
            b[0].vz -= mx;
    }
}

int32_t iObjHasPath(const int16_t *object)
{
    extern void InitCallee_8002D3A8(int32_t id, uint32_t *first,
                                    uint32_t *second);
    uint32_t first;
    uint32_t second = 0;
    InitCallee_8002D3A8(object[1], &first, &second);
    return second && first;
}

void iObjMultiStateInit(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    extern void InitCallee_800467D8(uint8_t *object, int32_t mode);
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    if (*(int32_t *)(entry + 0x30) != -1) {
        InitCallee_800467D8(object, 0);
    } else {
        SfAddress linked = *(SfAddress *)(object + 0x18);
        *(int16_t *)(uintptr_t)(linked + 8) = -1;
        object[0x27] |= 2;
    }
}

void UseObjectTeleportCameraSetup(uint8_t *object)
{
    extern int32_t InitCallee_800459E4(int16_t id, int32_t mode);
    extern SfAddress initTable_8011EEF8;
    int16_t candidate = InitCallee_800459E4(*(int16_t *)(object + 2), 0x1E);
    int16_t next;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(object + 2) == candidate || object[0x26] == 2) {
        return;
    }
    next = InitCallee_800459E4(candidate, 0x5B);
    if (next == candidate) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(int16_t *)(entry + 0x48) = next;
}

/* iObjectInitCleanupAssociatedFireData: January SYPHON.MAP name. Empties up to seven associated-fire lists, then
 * resets every path-driven type-7 object to its first point and its vehicle animation state. */
void iObjectInitCleanupAssociatedFireData(void) {
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern int32_t gLevelGameObjCount;
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    int32_t i, n; SfListNode *node, *next; uint8_t *o;
    { int32_t m = 7; n = D_80168AA8.count; if (n > m) n = m; }
    for (i = 0; i < n; i++) {
        node = (SfListNode *)D_80168AA8.lists[i];
        while (node != 0) {
            next = (SfListNode *)node->next;
            EGSListRemove(&D_80168AA8.lists[i], node);
            node = next;
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] == 7 && (o[1] & 0x80)) {
            PathSetPositionToPoint(o, 0);
            if (*(uint16_t *)(gameObjectsInfo + *(int16_t *)(o + 2) * 0x4C + 0x4A) & 4) {
                ObjectVehicleAnimDisplayState(o, 0);
            }
        }
    }
}

void iCalcOffsetOfFireFromObject(uint8_t *object, uint8_t *other)
{
    extern SfAddress initTable_8011EEF8;
    uint32_t position[3];
    int32_t index;
    uint8_t *entry;
    EGSFrameGetPosition((SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        (SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(other + 8) + 0xC),
                        position);
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(uint16_t *)(entry + 0x4A) = position[0];
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFF0000u) | (position[1] & 0xFFFFu);
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFFu) | ((position[2] << 16) & 0xFFFF0000u);
}

/* iAssociateFireWithObject: January SYPHON.MAP name. Raises the fire level of every object on the source fire list and
 * links them to the object, then walks the fire chain and computes each object fire offset once. */
void iAssociateFireWithObject(int32_t level, uint8_t *obj, uint8_t *src) {
    typedef struct { int32_t model; uint8_t pad04[0x44]; int16_t fireLink; int16_t pad4A; } GOInfoT;
    typedef struct { uint8_t f0; uint8_t f1; int16_t id; uint32_t w4; } GobjHdrT;
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern void iCalcOffsetOfFireFromObject(uint8_t *, uint8_t *);
    SfListNode *node;
    uint8_t *o;
    int32_t id;
    uint32_t w = *(uint32_t *)(src + 4);
    if (((w & 0xF000) >> 12) < level) {
        w &= 0xFF;
        if (level >= 8) {
            level = 7;
        }
        for (node = (SfListNode *)D_80168AA8.lists[w]; node != 0; node = (SfListNode *)node->next) {
            o = (uint8_t *)node->value;
            ((GOInfoT *)gameObjectsInfo)[((GobjHdrT *)o)->id].fireLink = ((GobjHdrT *)obj)->id;
            ((GobjHdrT *)o)->w4 = (((GobjHdrT *)o)->w4 & 0xFFFF0FFF) | ((level << 12) & 0xF000);
        }
        id = *(int16_t *)(obj + 2);
        do {
            obj = (uint8_t *)gGobjArray[id];
            if (!(obj[0x27] & 2)) {
                obj[0x27] |= 2;
                iCalcOffsetOfFireFromObject(obj, src);
            }
            id = *(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x48);
        } while (id != -1);
    }
}

/* iFinishAssociatedFireInit: Fire association finish: walks the chain of linked fire objects (type 5) from the object, giving each its predecessor's id at +0x48, and when the chain ends at a real object calls 0x8015EA58 with the chain length and the last fire object. */
void iFinishAssociatedFireInit(struct Gobj { int16_t f0; int16_t f2; uint8_t pad04[0x22]; uint8_t f26; uint8_t f27; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Gobj **gGobjs __asm__("gGobjArray");
    extern void func_8015EA58(int32_t count, struct Gobj *last);
    int32_t id;
    int32_t count;
    struct Gobj *prev;
    struct Gobj *g;

    id = gGOI[obj->f2].f30;
    if (id != -1 && !(obj->f27 & 2)) {
        prev = obj;
        count = 1;
        g = gGobjs[id];
        while (id != -1) {
            if (g->f26 != 5)
                break;
            gGOI[id].f48 = prev->f2;
            id = gGOI[g->f2].f30;
            prev = g;
            g = gGobjs[id];
            count++;
        }
        if (id != -1)
            func_8015EA58(count, prev);
    }
}

/* iObjectAssociatedFireObjectModelCheck: Associated-fire model check: clears the object's fire index bits, finds the object's model key among the first (up to 7) keys of the fire table at 0x80168AA8 and adds the object to that key's list, else appends a new key and list (when fewer than 7) and bumps the count. */
void iObjectAssociatedFireObjectModelCheck(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Model { uint8_t pad00[0x10]; int32_t key; } *f8; } *obj)
{
    struct FireTab { int16_t count; int16_t pad; int32_t keys[7]; SfAddress lists[8]; };
    extern struct FireTab D_80168AA8;
    int32_t n, i, c, lim;
    uint8_t add;

    obj->f1 &= 0x80;
    obj->f4 &= ~0xFF;
    obj->f4 &= 0xFFFF0FFF;
    lim = 7;
    c = D_80168AA8.count;
    add = 1;
    if (c > lim)
        c = lim;
    n = c;
    for (i = 0; i < n; i++) {
        if (D_80168AA8.keys[i] == obj->f8->key) {
            add = 0;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            EGSListAdd(&D_80168AA8.lists[i], (uint32_t)obj);
            break;
        }
    }
    if (add) {
        if (D_80168AA8.count < 7) {
            i = D_80168AA8.count;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            D_80168AA8.keys[i] = obj->f8->key;
            D_80168AA8.lists[i] = 0;
            EGSListAdd(&D_80168AA8.lists[i], (uint32_t)obj);
        }
        D_80168AA8.count++;
    }
}

void iObjectBeamAttachFlashlightVehicle(uint8_t *object, uint8_t *source)
{
    typedef struct ObjectRecord {
        uint8_t before[0x24];
        SfAddress handle;
        uint8_t after[76 - 0x28];
    } ObjectRecord;
    extern uint8_t *InitCallee_80025AD0(int32_t size);
    extern void InitCallee_80017624(uint8_t *beam);
    extern void InitCallee_80046950(uint8_t *object, int32_t kind);
    extern void InitCallee_80024000(uint8_t *value);
    extern void InitCallee_800241D8(SfAddress a, SfAddress b);
    extern SfAddress InitGlobal_8011EEF8;
    uint8_t *handle = InitCallee_80025AD0(8);
    uint8_t *beam = InitCallee_80025AD0(0x50);
    *(SfAddress *)handle = (SfAddress)(uintptr_t)beam;
    InitCallee_80017624(beam);
    *(uint32_t *)(*(SfAddress *)handle + 4) |= 2;
    ((ObjectRecord *)(uintptr_t)InitGlobal_8011EEF8)[*(int16_t *)(object + 2)].handle =
        (SfAddress)(uintptr_t)handle;
    object[0] |= 2;
    InitCallee_80046950(object, 2);
    InitCallee_80024000((uint8_t *)(uintptr_t)(*(SfAddress *)handle + 8));
    {
        SfAddress beamAddress = *(SfAddress *)handle;
        SfAddress sourceAddress = *(SfAddress *)(source + 8);
        InitCallee_800241D8(*(SfAddress *)(beamAddress + 8),
                             *(SfAddress *)(sourceAddress + 0xC));
    }
    *(uint32_t *)(handle + 4) &= 0xFFFEFFFF;
    source[0] |= 2;
    *(uint16_t *)(handle + 4) = *(uint16_t *)(source + 2);
}

/* INIT.OVL 0x66A4, after iObjectBeamAttachFlashlightVehicle, as iFinishBeamInit
 * follows it in the January 17 prototype map. Links a beam to its flashlight
 * vehicle and copies the vehicle frame onto the beam and its partner. */
void iFinishBeamInit(uint8_t *arg0) {
    struct BeamGobjHdr_ { uint8_t b0; uint8_t b1; int16_t id; };
#define INFO(i) (gameObjectsInfo + (i) * 0x4C)
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void iObjectBeamAttachFlashlightVehicle(uint8_t *, uint8_t *);
    extern int32_t ObjectMatchTwoToRefID(int32_t, int32_t, int32_t *, int32_t *, int32_t);
    extern uint8_t *ObjectMatchToRefID(int32_t, int32_t);
    uint8_t *s0;
    uint8_t *s2;
    uint8_t *s1p;
    uint8_t *m;
    int32_t idx;
    int32_t s1;
    int16_t id;
    uint8_t s4;
    int32_t sp18;
    int32_t sp1C;

    id = *(int16_t *)(arg0 + 2);
    idx = *(int32_t *)(INFO(id) + 0x30);
    if (idx != -1) {
        s0 = (uint8_t *)gGobjArray[idx];
        *(int16_t *)(INFO(idx) + 0x48) = id;
        if (s0[0x26] == 14) {
            if (*(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) != -1) {
                return;
            }
            s1 = *(int32_t *)(INFO(*(int16_t *)(s0 + 2)) + 0x30);
            if (s1 == -1) {
                return;
            }
            s2 = (uint8_t *)gGobjArray[s1];
            s4 = s2[0x26];
            if (s4 != 7) {
                return;
            }
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
            if (s2[1] & 0x80) {
                iObjectBeamAttachFlashlightVehicle(arg0, s2);
                {
                int32_t val = **(int32_t **)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                *(int32_t *)(INFO(*(int16_t *)(s2 + 2)) + 0x30) = val;
                }
            }
            sp18 = *(int16_t *)(s0 + 2);
            if (ObjectMatchTwoToRefID(s1, *(uint8_t *)(INFO(((struct BeamGobjHdr_ *)s0)->id) + 0x2A), &sp18, &sp1C, 0) & 0xFF) {
                s1p = (uint8_t *)gGobjArray[sp1C];
                m = ObjectMatchToRefID(*(int16_t *)(s1p + 2), 9);
                if (*(int16_t *)(m + 2) != *(int16_t *)(s1p + 2)) {
                    *(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) = *(int16_t *)(m + 2);
                    *(int16_t *)(INFO(*(int16_t *)(m + 2)) + 0x48) = *(int16_t *)(arg0 + 2);
                    *(int16_t *)(INFO(*(int16_t *)(s1p + 2)) + 0x48) = *(int16_t *)(m + 2);
                    if (s2[0x26] == s4) {
                        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(m + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
                        if (s2[1] & 0x80) {
                            {
                            int32_t val = *(int32_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                            *(int32_t *)(INFO(*(int16_t *)(m + 2)) + 0x24) = val;
                            }
                            m[0] |= 2;
                        }
                    }
                }
            }
        } else if (s0[0x26] == 11) {
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s0 + 8) + 0xC)));
        }
    }
#undef INFO
}

void BEAMObjInit(uint8_t *object)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t option);
    extern SfAddress InitGlobal_8011EEF8;
    SfAddress outer;
    SfAddress inner;
    int16_t id;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    outer = *(SfAddress *)(object + 8);
    inner = *(SfAddress *)(uintptr_t)(outer + 0x10);
    *(uint32_t *)(uintptr_t)(inner + 0x28) |= 0x100000;
    object[0] &= 0xBD;
    id = *(int16_t *)(object + 2);
    *(int16_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x48) = -1;
    *(SfAddress *)(object + 4) = 0;
}

/* INIT.OVL routines recovered by agent ovl-a; names from SYPHON.MAP unless marked AUTHORED. */
void iFinishDoorInit(uint8_t *object)
{
    uint8_t *info;
    int16_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    int32_t count = 1;
    if (link != -1) {
        SfAddress *gobjs = gGobjArray;
        info = gameObjectsInfo;
        do {
            uint8_t *gobj = (uint8_t *)(uintptr_t)gobjs[link];
            uint8_t *entry = (uint8_t *)(link * 76 + (uintptr_t)info);
            if (entry[42] == 91) {
                *(int16_t *)(info + *(int16_t *)(object + 2) * 76 + 72) = link;
                return;
            }
            if (gobj != 0 && gobj[38] != 8) {
                return;
            }
            if (++count >= 3) {
                return;
            }
            link = *(int32_t *)(entry + 48);
        } while (link != -1);
    }
}

void DOORObjInit(uint8_t *gobj, int32_t kind)
{
    extern void LevelCreateGOBJ(int32_t index, int32_t flags);
    extern void PathSetupEX(uint8_t *object, int32_t mode);
    extern void PathSetPositionToPoint(uint8_t *object, int32_t point);
    int32_t width;
    gobj[38] = 8;
    LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
    ((uint8_t *)(uintptr_t)*(SfAddress *)(gobj + 8))[9] = 64;
    PathSetupEX(gobj, 1);
    if (*(SfAddress *)(gobj + 12)) {
        PathSetPositionToPoint(gobj, 0);
        gobj[1] |= 0x80;
    } else {
        gobj[1] &= 0x7F;
    }
    gobj[0] &= 0x96;
    gobj[1] &= 0xF8;
    gobj[0] &= 0xEF;
    if ((uint32_t)(kind - 17) >= 2) {
        gobj[36] |= 0x80;
        gobj[0] &= ~2;
    } else {
        gobj[0] |= 2;
    }
    *(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) = 0x7FFF;
    width = !(uint8_t)IsWideDoor(gobj) ? 6 : 15;
    gobj[1] = width | (gobj[1] & 0x80);
    *(int32_t *)(gobj + 4) = -1;
    if ((*(uint32_t *)gobj & 0x8002) == 0x8000) {
        gobj[0] &= 0x7F;
    }
}

/* EFFECTSObjInit: January SYPHON.MAP name. Retail keeps the map order DOORObjInit (0x14C bytes), EFFECTSObjInit (188 bytes),
 * EFFECTS2ObjInit. Sets mode byte 0x10, runs the init callee, sets flag bit 3 of the attached record, then for action 0x4E
 * copies the object gameObjectsInfo count (+0x4A, default 1) into byte +1, or for 0x4F runs PathSetupEX. */
void EFFECTSObjInit(uint8_t *object, int32_t action)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void PathSetupEX(uint8_t *object, int32_t one);
    int16_t value;
    int8_t count;

    object[0x26] = 0x10;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[8] |= 8;
    if (action == 0x4E) {
        value = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x4A);
        count = 1;
        if (value)
            count = value;
        object[1] = count;
    } else if (action == 0x4F) {
        PathSetupEX(object, 1);
    }
}

void EFFECTS2ObjInit(uint8_t *object, uint32_t mode)
{
    extern void InitCallee_8015BB50(int16_t type, uint32_t zero);
    extern void InitCallee_8002D3A8(int16_t type, SfAddress *first,
                                     SfAddress *second);
    uint8_t flags;
    SfAddress first;
    SfAddress second;

    object[0x26] = 0x10;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = 0x7fff;
    flags = object[0];
    object[0] = flags & 0xbf;
    if (mode == 0x52) {
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 8) |= 8;
    } else if (mode == 0x53) {
        object[0] = flags & 0xbd;
        InitCallee_8002D3A8(*(int16_t *)(object + 2), &first, &second);
        if (second)
            *(SfAddress *)(uintptr_t)(second + 4) = second + 8;
    }
}

void EFFECTS4ObjInit(uint8_t *gobj)
{
    gobj[0x27] = 0;
    gobj[0x24] &= 0xDF;
}

/* iFinishElevatorDoorsInit: January SYPHON.MAP name. Walks the chained door objects of an elevator and marks each
 * linked door as closed and hidden. */
void iFinishElevatorDoorsInit(uint8_t *obj) {
    typedef struct { uint8_t b0 : 1; uint8_t r0 : 7; uint8_t count : 7; uint8_t flag : 1; } ElevatorDoorBits;
    int32_t i;
    uint8_t *o, *p;
    i = *(int16_t *)(obj + 2);
    for (i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30); i != -1; i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30)) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] != 8 || !(o[1] & 0x80)) break;
        ((ElevatorDoorBits *)o)->b0 = 1;
        ((ElevatorDoorBits *)o)->count = 0;
        (*(uint8_t **)(o + 8))[0xA] |= 0x40;
    }
}

/* ELEVATORObjInit: January SYPHON.MAP name. Sets object type 0xC, initialises the model and path when present, and
 * records the path point count in byte +1. */
void ELEVATORObjInit(uint8_t *obj, int32_t unusedKind) {
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(uint8_t *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    
    (void)unusedKind;
    obj[0x26] = 0xC;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        (*(uint8_t **)(obj + 8))[0xB] &= 0xFE;
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10) + 0x14) = 0xA6;
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(obj + 8) + 0xC, 0);
        PathSetupEX(obj, 1);
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
            PathSetPositionToPoint(obj, 0);
            obj[1] &= 0x80;
            obj[1] |= (obj[1] & 0x80) ? (PathGetNumPoints(obj) & 0x7F) : 1;
            goto store;
        }
    }
    obj[1] &= 0x7F;
store:
    *(int32_t *)(obj + 4) = 0;
    obj[0] &= 0x45;
    obj[0x27] |= 4;
}

void FALLINGObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_801631C0(uint8_t *object, int32_t mode);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b,
                                     int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t flags, int32_t mode);
    extern void InitCallee_8008FBA4(uint8_t *object, SfAddress value,
                                     int32_t kind, int32_t flags,
                                     int32_t one, int32_t mask);
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x24] |= 0x80;
    if (mode == 0x78) {
        object[0] = 0;
        object[1] &= 0xF8;
    } else {
        object[0] &= 0xA7;
    }
    InitCallee_801631C0(object, 1);
    if (*(SfAddress *)(object + 0x0C)) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
        InitCallee_80066924(object, 0, 0, 0, 0);
    }
    *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_80039750(object, 0xA000, 1);
    InitCallee_8008FBA4(object,
                         *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x0C) + 4),
                         0x666, 0x800, 1, 0xC00);
}

void FIREObjInit(uint8_t *object)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_801631C0(uint8_t *object, int32_t mode);
    extern void InitCallee_800F67FC(SfAddress first, SfAddress second);
    extern SfAddress InitGlobal_8011EEF8;
    extern SfAddress InitGlobal_8011EEFC;
    uint8_t *inner;
    int32_t next;
    SfAddress partner;
    uint8_t second_flags;
    uint8_t first_flags;
    int32_t id;
    object[0x26] = 5;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x10;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x80;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[8] |= 8;
    second_flags = *(volatile uint8_t *)(object + 1);
    first_flags = *(volatile uint8_t *)object;
    id = *(int16_t *)(object + 2);
    *(SfAddress *)(object + 4) = 0;
    second_flags &= 0x80;
    first_flags &= 0xBF;
    object[0] = first_flags;
    object[1] = second_flags;
    next = *(int32_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x30);
    if (next != -1)
        partner = *(SfAddress *)(uintptr_t)(InitGlobal_8011EEFC + next * 4);
    else
        partner = 0;
    if (partner && *(uint8_t *)(uintptr_t)(partner + 0x26) == 7) {
        *(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = -1;
        object[0x27] |= 2;
    } else {
        object[0x27] &= 0xFD;
    }
    InitCallee_801631C0(object, 1);
    {
        SfAddress outer = *(SfAddress *)(object + 8);
        SfAddress child = *(SfAddress *)(uintptr_t)(outer + 0x0C);
        InitCallee_800F67FC(child, child);
    }
}

/* Claude overlay matcher round co8: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* GENObjInit: Generic object init: creates the object GOBJ, sets the clip height and object flags, then applies the per-type setup (0x23, 0x42, 0x43, 0x0A, 0x7A, 0x2A, 4) before making the minimum 16x16x16 box. */
void GENObjInit(uint8_t *object, uint32_t mode)
{
    extern void InitCallee_8015BB50(int16_t type, uint32_t zero);
    extern void InitBxv(uint8_t *box);
    extern void ObjectMakeMinimumBox(uint8_t *object, uint32_t x, uint32_t y, uint32_t z);
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    object[0] = (object[0] & 0xbf) | 3;
    if (mode == 0x23) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
    } else if (mode == 0x42) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x20;
        object[0] &= 0xfe;
    } else if (mode == 0x43) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 8;
    } else if (mode == 0x0a) {
        *(uint32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x17;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x28) |= 0x100000;
        goto common_flags;
    } else if (mode == 0x7a) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x2a) {
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
        InitBxv(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
        *(uint16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3a) = 0x180;
    } else if (mode == 4) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
common_flags:
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    }
    ObjectMakeMinimumBox(object, 16, 16, 16);
}

/* INIT offset 0x74F0 (no map name). Initialises a target object; the type
 * code selects its object kind, bounding-volume setup and path setup. */
void InitFunction_074F0(uint8_t *arg0, int32_t arg1) {
    #define M2C_FIELD(e, t, o) (*(t)((uint8_t *)(e) + (o)))
    extern uint8_t InitGlobal_8012C7D8[];
    uint8_t var_v0;
    uint8_t var_v0_2;

    InitCallee_8015BB50(*(int16_t *)(arg0 + 2), 0);
    M2C_FIELD(arg0, uint8_t *, 0x26) = (arg1 == 0x61) ? 3 : ((arg1 == 0x29) ? 0xF : 0xE);
    M2C_FIELD(arg0, int32_t *, 0x10) = 0;
    M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0x35);
    M2C_FIELD(arg0, uint8_t *, 1) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 1) & 0x7F);
    if (((uint32_t) (arg1 - 0x26) >= 2U) && (arg1 != 0x28)) {
        if (arg1 != 0x24) {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0xFE);
            if (((uint32_t) (arg1 - 0x2B) < 2U) || (arg1 == 0x25)) {
                InitBxv(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10), int16_t *, 0x3A) = 0x180;
                if (arg1 != 0x2B) {
                    PathSetupEX_NoMoveInfo(arg0, 0);
                }
            } else if (arg1 == 0x29) {
                InitBxv(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10), int16_t *, 0x3A) = 0x180;
            } else if (arg1 == 0x61) {
                M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x40;
                M2C_FIELD(arg0, uint8_t *, 1) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 1) | 0x80);
            }
        } else {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x17;
        }
    } else {
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x15;
        M2C_FIELD(arg0, uint8_t *, 0x24) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0x24) | 0x20);
    }
    if ((M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), uint8_t *, 0xA) & 8) || (M2C_FIELD(arg0, uint8_t *, 0x26) == 0xF)) {
        var_v0_2 = M2C_FIELD(arg0, uint8_t *, 0x24) | 0x80;
    } else {
        var_v0_2 = M2C_FIELD(arg0, uint8_t *, 0x24) & 0x7F;
    }
    M2C_FIELD(arg0, uint8_t *, 0x24) = var_v0_2;
    TargetInitGobj((int32_t) arg0, (int32_t) InitGlobal_8012C7D8, 0);
    if (arg1 == 0x61) {
        if (!(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), uint8_t *, 0xA) & 8)) {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 0x18), int16_t *, 8) = -1;
        }
    }
    ObjectMakeMinimumBox(arg0, 32, 16, 32);
#undef M2C_FIELD
}

void InitFunction_07758(uint8_t *object, int16_t variant)
{
    extern SfAddress InitCallee_80045AA4(int16_t id, int16_t variant);
    extern void InitCallee_8002CFCC(uint8_t *other, SfAddress data);
    uint8_t *base = object;
    uint8_t *other;
    other = (uint8_t *)(uintptr_t)InitCallee_80045AA4(
        *(int16_t *)(base + 2), variant);
    if (*(int16_t *)(other + 2) != *(int16_t *)(base + 2)) {
        SfAddress info = *(SfAddress *)(base + 8);
        SfAddress linked;
        InitCallee_8002CFCC(other, *(SfAddress *)(uintptr_t)(info + 0xC));
        linked = *(SfAddress *)(other + 0x18);
        other[0x25] = 0xFF;
        *(uint16_t *)(uintptr_t)(linked + 8) = *(uint16_t *)(uintptr_t)(linked + 6);
        other[0x24] |= 0x10;
    }
}

void InitFunction_077E8(uint8_t *gobj)
{
    extern void InitCallee_8015FFD0(uint8_t *gobj, uint32_t kind);
    gobj[0x25] = 0xFF;
    InitCallee_8015FFD0(gobj, 0x2E);
    InitCallee_8015FFD0(gobj, 0x19);
}

void HELICOPTERObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t mode);
    extern int32_t InitCallee_8015E6E8(uint8_t *object);
    extern void InitCallee_8002CED4(uint8_t *value, int32_t zero);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_8008FBA4(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t extra);
    extern void InitCallee_8015ECC0(uint8_t *object);
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 0x11;
    *(SfAddress *)(object + 0x10) = 0;
    InitCallee_8004CD34(object, (void *)(uintptr_t)*(SfAddress *)(object + 0x14), 3);
    object[0x24] = (object[0x24] | 0x10) & 0x7F;
    object[0] &= 0x17;
    if ((uint8_t)InitCallee_8015E6E8(object) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    InitCallee_80066924(object, 0, 0, 0, 0);
    InitCallee_80039750(object, 0xA000, 1);
    InitCallee_8008FBA4(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         -1, 0x800, -1, 0xC00);
    if (mode == 0x2D) InitCallee_8015ECC0(object);
}

void IMAGEObjInit(uint8_t *object, int32_t mode, int32_t option)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t zero);
    extern uint8_t InitGlobal_8012C7D8;
    SfAddress inner;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 0;
    InitCallee_8004CD34(object, &InitGlobal_8012C7D8, 0);
    *(SfAddress *)(object + 0x10) = 0;
    object[0] &= 0x7F;
    if (mode != 0x2F || option != 1) {
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 8) &= 0xF7;
        object[0x24] |= 0x80;
    } else {
        inner = *(SfAddress *)(object + 8);
        *(uint8_t *)(uintptr_t)(inner + 8) |= 8;
    }
}

/* Claude overlay matcher round co11: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* INTERACTObjInit: INTERACT object init: creates the GOBJ when the model has a name, sets type 0x12 and the flag bits, then per interact type (11, 12, 0x6B, 0x77, 0x67, default) sets the animation/target state, the target health 0x7FFF or the target info (0x8012C7D8), and for type 0x31 on level 7 calls 0x8015E4E8. */
void INTERACTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t f0[8]; uint8_t f8; uint8_t f9; } *anim; uint8_t pad0c[0xc]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type, int32_t flags)
{
    struct GOI { int32_t def; uint8_t pad04[0x48]; };
    struct GMI { int32_t f0; uint8_t *name; uint8_t pad08[0xc]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo;
    extern uint8_t D_8012C7D8[];
    extern void func_8015BB50(int16_t id, int32_t a);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);
    extern void func_8015E4E8(struct Gobj *obj, int32_t a);

    if (*gGMI[gGOI[obj->f2].def].name != 0)
        func_8015BB50(obj->f2, 0);
    obj->f26 = 0x12;
    obj->f1 = 0;
    obj->f0 &= 0xC3;
    if (type == 0xB) {
        if (flags & 1) {
            obj->anim->f9 = 0x40;
        } else {
            obj->anim->f8 |= 8;
            obj->target->f8 = 0x7FFF;
            obj->f0 |= 0x10;
        }
        obj->f1 = 0x18;
        TargetInitGobj(obj, D_8012C7D8, 0);
    } else if (type == 0xC) {
        TargetInitGobj(obj, D_8012C7D8, 0);
        obj->f24 |= 0x80;
    } else if (type == 0x6B) {
        obj->f1 = 0x1B;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x77) {
        obj->f1 = 0x19;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x67) {
        obj->f1 = 0x1F;
        obj->target->f8 = 0x7FFF;
    } else {
        if (*gGMI[gGOI[obj->f2].def].name != 0)
            obj->anim->f9 = 0x40;
        obj->target->f8 = 0x7FFF;
        if (type == 0x31 && gSysInfo == 7)
            func_8015E4E8(obj, 0x60);
    }
}

void iFinishBeaconLightInit(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    extern SfAddress initObjects_8011EEFC;
    extern void InitCallee_8002CED4(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *table = (uint8_t *)(uintptr_t)initTable_8011EEF8;
    int16_t linkedId = *(int16_t *)(table + id * 76 + 0x48);
    uint8_t *linked;
    uint8_t *entry;
    SfAddress frame;
    if (linkedId == -1) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(linkedId * 76 + (SfAddress)(uintptr_t)table);
    if (entry[0x2A] != 0x72) {
        return;
    }
    linked = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_8011EEFC + linkedId * 4);
    frame = *(SfAddress *)(linked + 8);
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(frame + 0xC), 0);
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(linked + 8) + 0xC));
}

void InitFunction_07D24(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry;
    int32_t value;
    object[0] |= 0x21;
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    value = *(int16_t *)(entry + 0x4A);
    if (value != 0) {
        object[1] = (object[1] & 0x80) | (value & 0x7F);
    } else {
        *(int16_t *)(entry + 0x4A) = 0x14;
        object[1] = (object[1] & 0x80) | 0x14;
    }
}

/* LIGHTObjInit: LIGHT object init: creates the GOBJ (type 4), flags the model master and animation, runs PathSetupEX, then per light type makes the maximum box and/or runs the blink setup (InitFunction_07D24) or marks the object, sets the target state, and makes the minimum box. */
void LIGHTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t pad00[8]; uint8_t f8; uint8_t f9; uint8_t fa; uint8_t fb; uint8_t pad0c[4]; struct Master { uint8_t pad00[0x28]; int32_t f28; } *master; uint8_t pad14[4]; int32_t f18; } *anim; uint8_t pad0c[4]; int32_t f10; uint8_t pad14[4]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type)
{
    extern uint8_t D_8012C7D8[];
    extern void func_8015BB50(int16_t id, int32_t a);
    extern void PathSetupEX(struct Gobj *obj, int32_t a);
    extern void ObjectMakeMaximumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void ObjectMakeMinimumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void InitFunction_07D24(struct Gobj *obj);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    func_8015BB50(obj->f2, 0);
    obj->f26 = 4;
    obj->f10 = 0;
    obj->anim->master->f28 |= 0x100000;
    obj->anim->f18 = 0;
    obj->anim->f9 = 0x17;
    obj->anim->fb |= 0x80;
    obj->f0 |= 0x12;
    obj->f0 &= 0x1E;
    obj->f1 &= 0x7F;
    PathSetupEX(obj, 0);
    obj->f24 &= 0x7F;
    if (type == 0x3F || type == 0x62 || type == 0x63 || type == 0x38 || type == 0x36 || type == 0x39) {
        obj->f24 |= 8;
        ObjectMakeMaximumBox(obj, 0x40, 0x40, 0x20);
        if (type == 0x38 || type == 0x39)
            InitFunction_07D24(obj);
    } else if (type == 0x37 || type == 0x80) {
        InitFunction_07D24(obj);
    } else if (type == 0x3B || type == 0x3C || type == 0x35) {
        obj->f24 |= 0x80;
    }
    if (type != 0x63 && type != 0x39 && type != 0x3E) {
        TargetInitGobj(obj, D_8012C7D8, 0);
    } else {
        obj->target->f8 = 0x7FFF;
        if (type == 0x3E) {
            obj->anim->f8 |= 8;
            obj->f0 &= 0xEF;
        }
    }
    ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x20);
}

/* INIT offset 0x7F8C (no map name). Clears the object's type and state
 * words, sets its health word to 0x7FFF and negates five of its
 * gameObjectsInfo fields. */
void InitFunction_07F8C(uint8_t *gobj)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    int16_t index;

    index = *(int16_t *)(gobj + 2);
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + index * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(index, 0);
        *(*(uint8_t **)(gobj + 8) + 8) |= 8;
    }
    gobj[0x26] = 0;
    *(int32_t *)(gobj + 0x10) = 0;
    gobj[0] &= 0xED;
    *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12);
    *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C) = -*(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C);
}

/* INIT.OVL 0x8140: attaches a flashlight gobj to its holder, copying the
 * holder frame into both objects and refreshing the flashlight frame. */
void InitFunction_08140(uint8_t *gobj)
{
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress src);
    int16_t index;
    int32_t link;
    int32_t parent;
    uint8_t *other;
    uint8_t *owner;
    uint32_t *light;

    index = *(int16_t *)(gobj + 2);
    link = *(int32_t *)(gameObjectsInfo + index * 0x4C + 0x30);
    if (link == -1) {
        return;
    }
    other = (uint8_t *)gGobjArray[link];
    if (other[0x26] != 0xE) {
        return;
    }
    
    *(int16_t *)(gameObjectsInfo + link * 0x4C + 0x48) = index;
    parent = *(int32_t *)(gameObjectsInfo + link * 0x4C + 0x30);
    if (parent != -1) {
        owner = (uint8_t *)gGobjArray[parent];
        if (owner[0x26] != 7) {
            return;
        }
        *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x48) = *(uint16_t *)(owner + 2);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(other, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(gobj, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
        if (owner[1] & 0x80) {
            return;
        }
    } else {
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(other + 8) + 0xC), 0);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(gobj + 8) + 0xC), *(SfAddress *)(*(uint8_t **)(other + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
    }
    light[1] |= 2;
}

void InitFunction_0832C(void *unused, uint8_t *object, uint32_t value)
{
    extern void InitCallee_80017624(uint8_t *object);
    extern void InitCallee_8001768C(uint8_t *object, int32_t a, int32_t b, int32_t c);
    InitCallee_80017624(object);
    InitCallee_8001768C(object, 100, 14, 4);
    *(uint32_t *)(object + 0x1C) = value;
}

/* INIT offset 0x837C (no map name). Initialises a target object with
 * movement, physics and collision blocks and attaches a flashlight frame;
 * type 0x40 takes a separate flag path. */
void InitFunction_0837C(uint8_t *arg0, int32_t arg1) {
    #define M2C_FIELD(e, t, o) (*(t)((uint8_t *)(e) + (o)))
    extern uint8_t InitGlobal_8012C7D8[];
    int32_t temp_v0;
    uint8_t *temp_v1;

    InitCallee_8015BB50(M2C_FIELD(arg0, int16_t *, 2), 0);
    M2C_FIELD(arg0, int8_t *, 0x26) = 0xB;
    TargetInitGobj((int32_t) arg0, (int32_t) InitGlobal_8012C7D8, 0);
    M2C_FIELD(arg0, int32_t *, 0x10) = 0;
    if (arg1 != 0x40) {
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x17;
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0xDF);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((int32_t) (M2C_FIELD(arg0, uint8_t **, 8) + 0xC), 0);
    } else {
        temp_v1 = M2C_FIELD(arg0, uint8_t **, 8);
        M2C_FIELD(temp_v1, uint8_t *, 8) = (uint8_t) (M2C_FIELD(temp_v1, uint8_t *, 8) | 8);
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 0x20);
        M2C_FIELD(arg0, int32_t *, 4) = (int32_t) ((M2C_FIELD(arg0, int32_t *, 4) & ~0xFF) | 0x12);
    }
    M2C_FIELD(arg0, int8_t *, 1) = 0;
    M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) ((M2C_FIELD(arg0, uint8_t *, 0) | 3) & 0xB7);
    MovementGobjInit((int32_t) arg0, 0, 0, 0, 0);
    PhysicsGobjBasicInit((int32_t) arg0, 0x800, 1);
    CollisionGobjBasicInit((int32_t) arg0, M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 0xC), int32_t *, 4), 0x666, 0x1000, 0x800, 0);
    temp_v0 = EGSMemMalloc(0x50);
    M2C_FIELD(((M2C_FIELD(arg0, int16_t *, 2) * 0x4C) + gameObjectsInfo), int32_t *, 0x24) = temp_v0;
    InitFunction_0832C(arg0, temp_v0, 0xFF);
    EGSDisplayFlashlightFrame(temp_v0, M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0xC), 0);
    if (arg1 != 0x40) {
        M2C_FIELD(temp_v0, int32_t *, 4) = (int32_t) (M2C_FIELD(temp_v0, int32_t *, 4) | 2);
    }
#undef M2C_FIELD
}

void NIGHTVISIONObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNightVisionGobjID;
    gNightVisionGobjID = id;
    gobj[0x27] = 0;
    gobj[0x24] &= 0xFD;
}

void NIGHTVISIONSTRINGSObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    gNPCNightVisionStringsGobjID = id;
    gobj[0x27] = 0;
}

void PATHObjInit(uint8_t *object, int32_t variant)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t option);
    extern void InitCallee_801631C0(uint8_t *object, int32_t option);
    (void)variant;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x40;
    object[0] &= 0xD7;
    InitCallee_801631C0(object, 1);
    if (*(SfAddress *)(object + 0xC)) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
}

/*
 * InitFunction_085EC - INIT.OVL offset 0x85EC (nominal 0x80160E64), 272 bytes.
 * Whole allocation: the previous routine ends with jr ra/nop at the entry and
 * the next prologue starts directly at the end. No January SYPHON.MAP routine
 * has a 0x110-byte span, so it keeps the offset-based name; the repository
 * already links its callers to func_80160E64. Seeds object byte +1 from the
 * player model or the gameObjectsInfo 6-bit level field, then sets bit 0x40
 * for players and for flag14 objects whose type is not 0x41. The retail return
 * copy (move v0,a2 into each exit) shows the second test was an inlined helper,
 * written here as a GNU nested inline function with a byte return.
 */
void InitFunction_085EC(void *arg)
{
    typedef struct { uint8_t pad0[0x24]; uint16_t level : 6; uint16_t fpad : 8; uint16_t flag14 : 1; uint16_t flag15 : 1; uint8_t pad26[4]; uint8_t type; uint8_t pad2b[0x21]; } ObjInfo;
    typedef struct { uint8_t pad0[0xCC]; int32_t cc; } Model;
    typedef struct { uint8_t b0; uint8_t b1; int16_t index; uint8_t pad4[0x1C]; Model *model; } Obj;
    extern Obj *gPlayerInfo;
    extern Obj *sf_gPlayer2Info;
    Obj *o = arg;
    auto inline uint8_t IsPlayerOrFlagged(Obj *p);
    uint8_t IsPlayerOrFlagged(Obj *p)
    {
        ObjInfo *info;
        int32_t r = 0;

        if (p == gPlayerInfo || p == sf_gPlayer2Info) {
            r = 1;
        } else {
            if (((ObjInfo *)gameObjectsInfo)[p->index].type != 0x41 && ((ObjInfo *)gameObjectsInfo)[p->index].flag14) {
                r = 1;
            }
        }
        return r;
    }


    if (o == gPlayerInfo || o == sf_gPlayer2Info) {
        o->b1 = o->model->cc;
    } else {
        o->b1 = ((ObjInfo *)gameObjectsInfo)[o->index].level;
    }
    if (IsPlayerOrFlagged(o)) {
        o->b1 |= 0x40;
    }
}

/* Creates the animated model for a gobj from a level model name and its X-prefixed variant, places it at the object
 * start position and matrix, and attaches the secondary model when present. */
void sf_func_80160F74(int16_t id, char *name) {
    extern void EGSFrameSetRotationMatrix(void *, int32_t, void *);
    extern void EGSFrameUpdateHierarchy(void *);
    extern void EGSAnimSimpleCreate(int32_t, uint8_t *, int32_t, uint8_t **);
    extern void LevelGetGameObjectStartPosition(int32_t, SfVector3Words12 *);
    extern void LevelGetGameObjectMatrix(int32_t, void *);
    uint8_t *obj = (uint8_t *)gGobjArray[id];
    char buf[0x10];
    int32_t m[8];
    SfOffset4 pos;
    uint32_t model, model2;
    uint8_t *anim;
    strcpy(buf, name);
    buf[0] = 'X';
    LevelGetModel((uint32_t)name, &model);
    LevelGetModel((uint32_t)buf, &model2);
    if (model != 0) {
        uint8_t *info = gameObjectsInfo + id * 0x4C;
        *(int32_t *)(info + 0x24) = 0;
        EGSAnimSimpleCreate(model, info + 4, 0x4010000, &anim);
        if (anim != 0) {
            uint8_t *frame;
            *(int32_t *)(anim + 0x18) = 0;
            anim[9] = 0x11;
            frame = *(uint8_t **)(anim + 0xC);
            *(int16_t *)(anim + 0x14) = id + 0x2000;
            LevelGetGameObjectStartPosition(id, (void *)&pos);
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
            LevelGetGameObjectMatrix(id, m);
            EGSFrameSetRotationMatrix((void *)frame, 0, (void *)m);
            EGSFrameUpdateHierarchy((void *)frame);
        }
    } else {
        anim = 0;
    }
    *(uint8_t **)(obj + 8) = anim;
    if (anim != 0 && model2 != 0) {
        *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x24) = model2;
        (*(uint8_t **)(obj + 8))[0xA] |= 8;
    }
    *(uint8_t **)(obj + 0x18) = gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x38;
}

void iFinishWeaponCrateInit(uint8_t *object, int32_t kind)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void EGSAnimShowDetailDef(SfAddress anim);
    int16_t first;
    int16_t second;
    int32_t model;
    if (kind != 71) {
        UseObjectTeleportCameraSetup(object);
    } else {
        *(int32_t *)(object + 4) = -1;
    }
    PickupSetDataIDs(object[1], (uint16_t *)&first, (uint16_t *)&second);
    if (second == 0) {
        if (first != 0) {
            return;
        }
        object[0] |= 0x20;
        model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76);
        if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0
            && (((uint8_t *)(uintptr_t)*(SfAddress *)(object + 8))[10] & 8)) {
            EGSAnimShowDetailDef(*(SfAddress *)(object + 8));
        }
    } else if (first != 0) {
        object[1] &= ~0x40;
    }
}

/* InitFunction_089DC: Finish-init helper after iFinishWeaponCrateInit: follows the object's linked-object chain through gameObjectsInfo while each linked GOBJ exists and has type 10, giving each one the object's id at +0x48. Register hint (documented in source): more in $6. */
void InitFunction_089DC(struct Obj { int16_t f0; int16_t f2; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    register uint8_t more __asm__("$6") = 1; /* register hint: retail keeps the continue flag in a2 (gameObjectsInfo in a3); emits no code */
    int32_t id = obj->f2;

    do {
        id = gGOI[id].f30;
        if (id != -1 && gGobjArray[id] != 0 && ((uint8_t *)gGobjArray[id])[0x26] == 10)
            gGOI[id].f48 = obj->f2;
        else
            more = 0;
    } while (more);
}

/* PICKUPObjInit: January SYPHON.MAP name. Sets object type 0xA, resolves the pickup data ids, and either initialises
 * the model or creates the weapon crate model by name. */
void PICKUPObjInit(uint8_t *obj, int32_t kind) {
    extern uint8_t *gameObjectsModelInfo;
    extern void func_80160E64(void);
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void func_8015E4E8(uint8_t *, int32_t);
    extern void func_80160F74(int16_t id, char *name);
    extern uint8_t D_8012F624[][0x24];
    extern char D_80158BA4[];
    int16_t bit6;
    int16_t dataId;
    bit6 = 0;
    dataId = 0;
    obj[0x26] = 0xA;
    if (*(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) != 0) {
        if (kind != 0x49) {
            func_80160E64();
            PickupSetDataIDs(obj[1], (uint16_t *)&bit6, (uint16_t *)&dataId);
        }
        *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) = 0;
    }
    if (kind != 0x47) {
        if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
            InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
            (*(uint8_t **)(obj + 8))[9] = 0x40;
            func_8015E4E8(obj, 0x60);
            if (kind == 0x49) {
                (*(uint8_t **)(obj + 8))[0xB] |= 0x40;
            }
        }
    } else {
        func_80160F74(*(int16_t *)(obj + 2), dataId != 0 ? *(char **)D_8012F624[dataId] : D_80158BA4);
        if (bit6 == 1) {
            *(int16_t *)(*(uint8_t **)(obj + 8) + 0x16) = 0x40;
        }
    }
    obj[0] &= 0xDB;
    *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
}

void ROTATINGObjInit(uint8_t *object, int32_t unusedKind)
{
    typedef struct EffectRecord {
        uint8_t pad[0x4A];
        int16_t effect;
        uint8_t tail[76 - 0x4C];
    } EffectRecord;
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t zero);
    extern void InitCallee_8015E370(uint8_t *object, int32_t a, int32_t b, int32_t c);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_8008FBA4(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t zero);
    extern SfAddress InitGlobal_8011EEF8;
    extern uint8_t InitGlobal_8012C7D8;
    int32_t effect = ((EffectRecord *)(uintptr_t)InitGlobal_8011EEF8)[*(int16_t *)(object + 2)].effect;
    (void)unusedKind;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    InitCallee_8004CD34(object, &InitGlobal_8012C7D8, 0);
    *(int16_t *)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    object[0] &= 0x3F;
    if (effect == 0) {
        object[0] &= 0xFE;
    } else {
        object[0] |= 1;
    }
    *(uint8_t *)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_8015E370(object, 0x20, 0x20, 0x20);
    InitCallee_80066924(object, 0, 0, 0, 0);
    InitCallee_80039750(object, 0x800, 1);
    InitCallee_8008FBA4(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         0x666, 0x1000, 0x800, 0);
}

/* INIT.OVL 0x8D70, between ROTATINGObjInit and SNEAKFAILObjInit: object
 * initializer that places the gobj on its path and, for kind 0x41, allocates
 * and configures a flashlight. */
void InitFunction_08D70(uint8_t *gobj, int32_t kind)
{
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void PathSetupEX(uint8_t *gobj, int32_t mode);
    extern void PathGetPoint(uint8_t *gobj, int32_t index, int32_t *point);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void TargetInitGobj(uint8_t *gobj, void *target, int mode);
    uint32_t *light;
    int32_t *point;

    InitCallee_8015BB50(*(int16_t *)(gobj + 2), 0);
    *(int32_t *)(*(uint8_t **)(gobj + 8) + 0x18) = 0;
    *(*(uint8_t **)(gobj + 8) + 9) = 0x1C;
    gobj[0] = (gobj[0] | 2) & 0x3F;
    PathSetupEX(gobj, 1);
    if (*(int32_t **)(gobj + 0xC) != 0) {
        PathGetPoint(gobj, 0, *(int32_t **)(gobj + 0xC));
        point = *(int32_t **)(gobj + 0xC);
        point[1] = -point[1];
    }
    GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(gobj + 8) + 0xC), 0);
    if (kind != 0x72) {
        if (kind == 0x41) {
            gobj[0x26] = 0xB;
            light = (uint32_t *)EGSMemMalloc(0x50);
            *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) = light;
            EGSDisplayFlashlightInit(light);
            EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
            EGSDisplayFlashlightParams(light, 0x96, 0xC, 6);
            light[1] |= 2;
        } else {
            gobj[0x26] = 0;
            gobj[0x24] |= 0x80;
        }
        gobj[1] = (gobj[1] & 0x80) | 0xC;
    } else {
        gobj[0x26] = 0x12;
        gobj[1] = 0x1A;
        gobj[0] = (gobj[0] & 0x5F) | 0x10;
        gobj[0x24] |= 0x80;
        gobj[0x27] |= 0x30;
    }
    TargetInitGobj(gobj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(gobj + 0x10) = 0;
}

void SNEAKFAILObjInit(uint8_t *object, int32_t id)
{
    extern SfAddress InitGlobal_8011EEF8;
    extern int16_t InitGlobal_8011F62C;
    extern SfAddress InitGlobal_8011F570;
    extern int8_t InitGlobal_8011F5A0;
    extern void InitCallee_8002AC88(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                                    int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int32_t value = *(int16_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x4A);
    int32_t selected = -1;
    InitGlobal_8011F62C = id;
    if (value >= 0 && value < *(int32_t *)(uintptr_t)(InitGlobal_8011F570 + 0x18)) {
        selected = value;
    }
    InitGlobal_8011F5A0 = selected;
    object[0x27] = 0;
    object[0x24] &= 0xFD;
    InitCallee_8002AC88(0x10, 5, InitGlobal_8011F62C, InitGlobal_8011F62C, 0, 0, 0, 0);
}

/* SOUNDObjInit: SOUND object init: clears +0x27, marks the object (+0x24 bit 2 set, bit 1 clear), looks its sound key up in the ambient-object sound table (0x8016A3D0) and copies the sound id and two bytes (or defaults for type 20), posts message 16/5 for type 127, and clears the mark when the key is not found. */
void SOUNDObjInit(struct Gobj { uint8_t pad00[0x24]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; uint16_t f28; } *obj, int32_t id, int32_t type)
{
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    struct GOI { uint8_t pad00[0x4a]; int16_t f4a; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern LevelSoundSet D_8016A3D0;
    int32_t key;
    uint8_t found;
    int32_t i, n;

    key = gGOI[id].f4a;
    found = 0;
    obj->f27 = 0;
    obj->f24 = (obj->f24 & ~2) | 4;
    n = D_8016A3D0.count;
    for (i = 0; i < n; i++) {
        if (D_8016A3D0.info.ids[i] == key) {
            found = 1;
            if (type != 20) {
                obj->f28 = D_8016A3D0.info.ids2[i];
                obj->f26 = D_8016A3D0.info.a[i];
                obj->f25 = D_8016A3D0.info.b[i];
            } else {
                obj->f28 = 0x29;
                obj->f26 = 0;
                obj->f25 = 0;
            }
            if (type == 127)
                SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
            break;
        }
    }
    if (!found)
        obj->f24 &= ~4;
}

void iFinishElevatorSwitchInit(uint8_t *object)
{
    extern SfAddress *gGobjArray;
    extern uint8_t *gameObjectsModelInfo;
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress target, SfAddress source);
    int32_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    if (link != -1) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[link];
        if (gobj[38] == 12) {
            int32_t model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76);
            if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0) {
                GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(SfAddress *)(object + 8) + 12,
                    *(SfAddress *)(uintptr_t)(*(SfAddress *)(gobj + 8) + 12));
            }
        }
    }
}

/* SWITCHObjInit: January SYPHON.MAP name. Sets object type 0xD and the switch mode bits by kind, then registers switch
 * targets and the minimum collision box when a model exists. */
void SWITCHObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t *gameObjectsModelInfo;
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
#define HASMODEL(o) (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)((o) + 2) * 0x4C) * 0x14 + 4) != 0)
    if (HASMODEL(obj)) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
    }
    obj[0x26] = 0xD;
    obj[0] &= 0x5B;
    obj[1] &= 0xF8;
    if (type == 0x56 || type == 0x57 || type == 0x59) {
        obj[1] |= 2;
    } else {
        obj[1] |= 3;
    }
    obj[0] &= 0xEF;
    if (HASMODEL(obj)) {
        if (type == 0x5A) {
            TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
        } else {
            if (type == 0x55 || type == 0x58 || type == 0x59) {
                TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
            }
            obj[0x24] |= 0x80;
            *(int16_t *)(*(uint8_t **)(obj + 0x18) + 6) = *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
        }
        ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x10);
    }
#undef HASMODEL
}

/* TGTObjInit: January SYPHON.MAP name. Sets object type 3, registers the target, and applies per-kind movement,
 * physics, collision and display flags. */
void TGTObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
    obj[0x26] = 3;
    TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(obj + 0x10) = 0;
    obj[0] &= 0x37;
    ObjectMakeMinimumBox(obj, 0x10, 0x10, 0x10);
    PathSetupEX(obj, 0);
    if (type == 0x7B) {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7C) {
        MovementGobjInit(obj, 0, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0xAAA, 1);
        CollisionGobjBasicInit(obj, *(int32_t *)(*(uint8_t **)(obj + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x20 || type == 0x21) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x4A) == 1) {
            (*(uint8_t **)(obj + 8))[8] |= 8;
        } else {
            (*(uint8_t **)(obj + 8))[9] = 0x40;
        }
        obj[0x24] |= 0x80;
    } else if (type == 0x1F) {
        obj[0] &= 0xFD;
        obj[1] &= 0x80;
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7D) {
        obj[1] |= 0x80;
    } else if (type == 0x5D) {
        (*(uint8_t **)(obj + 8))[8] |= 8;
        obj[1] &= 0x80;
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
        }
    } else {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    }
}

void iFinishVehicleSubPartInit(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    extern SfAddress initObjects_8011EEFC;
    extern void InitCallee_8002CED4(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(id * 76 + initTable_8011EEF8);
    int32_t parentIndex = *(int32_t *)(entry + 0x30);
    uint8_t kind = entry[0x2A];
    uint8_t *parent;
    if (parentIndex == -1) {
        return;
    }
    parent = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_8011EEFC + parentIndex * 4);
    if (parent[0x26] != 7) {
        return;
    }
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(parent + 8) + 0xC));
    if (kind == 0x24) {
        SfAddress frame = *(SfAddress *)(object + 8);
        SfAddress linked = *(SfAddress *)(uintptr_t)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(linked + 0x28) |= 0x100000;
    }
}

void iFinishVehicleInit(uint8_t *object)
{
    extern uint8_t *InitCallee_80045B98(int16_t id, int32_t mode);
    extern void InitCallee_80161E28(uint8_t *other);
    extern SfAddress initTable_8011EEF8;
    uint8_t *other;
    int16_t otherId;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) == 0x7FFF) {
        return;
    }
    other = InitCallee_80045B98(*(int16_t *)(object + 2), 5);
    otherId = *(int16_t *)(other + 2);
    if (otherId == *(int16_t *)(object + 2)) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(int16_t *)(entry + 0x48) = otherId;
    InitCallee_80161E28(other);
}

void VEHICLEObjInit(uint8_t *object, int32_t unused, uint32_t options)
{
    extern void InitCallee_8015BB50(int32_t id, int32_t value);
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, uint32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, uint32_t, int32_t, int32_t, int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(void *, int32_t);

    (void)unused;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 7;
    object[0x25] = 0xaa;
    TargetInitGobj(object, *(void **)(object + 0x14), 3);
    if (options & 1)
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;

    {
        register uint32_t keepMotion __asm__("$8") = 0xff00ffff;
        register uint8_t *pathObject __asm__("$4") = object;
        register int32_t pathMode __asm__("$5") = 1;
        register uint32_t state1 __asm__("$6");
        register uint32_t state0 __asm__("$2");
        register uint32_t state24 __asm__("$3");
        register uint32_t flagsMask __asm__("$7");
        register uint32_t flags __asm__("$2");
        register uint32_t toggle __asm__("$6");
        register uint32_t motionMode __asm__("$2");
        register uint32_t combined __asm__("$3");

        __asm__ ("" : "=r"(keepMotion), "=r"(pathObject), "=r"(pathMode)
                    : "0"(keepMotion), "1"(pathObject), "2"(pathMode) : "memory");
        state1 = object[1];
        state0 = object[0];
        state24 = object[0x24];
        __asm__ volatile ("" : "=r"(state1), "=r"(state0), "=r"(state24)
                             : "0"(state1), "1"(state0), "2"(state24));
        flagsMask = 0xfffff0ff;
        __asm__ volatile ("" : "=r"(flagsMask) : "0"(flagsMask) : "memory");
        *(uint32_t *)(object + 0x10) = 0;
        __asm__ ("" : "=r"(state0) : "0"(state0) : "memory");
        state0 &= 0x95;
        __asm__ ("" : "=r"(state0) : "0"(state0));
        object[0] = state0;
        flags = *(uint32_t *)(object + 4);
        __asm__ ("" : "=r"(flags), "=r"(state1) : "0"(flags), "1"(state1));
        state1 &= 0x80;
        __asm__ ("" : "=r"(state1) : "0"(state1));
        object[1] = state1;
        toggle = object[0];
        __asm__ ("" : "=r"(toggle), "=r"(state24) : "0"(toggle), "1"(state24));
        state24 |= 0x80;
        __asm__ ("" : "=r"(state24) : "0"(state24));
        object[0x24] = state24;
        __asm__ ("" : "=r"(flags) : "0"(flags) : "memory");
        flags &= flagsMask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(object + 4) = flags;
        motionMode = options & 4 ? 3 : 0;
        __asm__ ("" : "=r"(motionMode), "=r"(toggle) : "0"(motionMode), "1"(toggle) : "memory");
        motionMode <<= 16;
        combined = *(uint32_t *)(object + 4);
        object[0] = toggle & 0xef;
        combined &= keepMotion;
        combined |= motionMode;
        __asm__ ("" : "=r"(combined) : "0"(combined));
        *(uint32_t *)(object + 4) = combined;
        PathSetupEX(pathObject, pathMode);
    }
    if (*(uint32_t *)(object + 0xc) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7f;
        MovementGobjInit(object, 0, 0, 0, 0);
    }
    PhysicsGobjBasicInit(object, 0xa000, 1);
    CollisionGobjBasicInit(object, *(uint32_t *)(*(uint8_t **)(object + 0xc) + 4),
                           0x406, 0x800, -1, 0xc00);
    if ((object[1] & 0x80) ||
        !(*(uint16_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 74) & 2)) {
        (*(uint8_t **)(object + 8))[0xb] |= 0x40;
    } else {
        (*(uint8_t **)(object + 8))[8] |= 8;
    }
    *(uint32_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 48) = 0;
    GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(object + 8) + 12, 0);
    *(uint32_t *)(object + 4) &= 0xffff0fff;
}

void VIRTUALObjInit(uint8_t *gobj)
{
    gobj[0x27] = 0;
    gobj[0x24] &= 0xD3;
}

/* iFinishGobjInit: January SYPHON.MAP name. Dispatches the second-stage init for a gobj by object type and kind
 * (crates, doors, vehicles, elevators, switches, beacons, multi-state objects). */
void iFinishGobjInit(uint8_t *obj, int32_t kind) {
    extern void func_80161254(uint8_t *object);
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void iFinishVehicleSubPartInit(uint8_t *object);
    extern void func_8015EBB8(uint8_t *object);
    extern void func_8015EF1C(uint8_t *object);
    extern void iFinishVehicleInit(uint8_t *object);
    extern void func_801609B8(uint8_t *object);
    extern void iObjMultiStateInit(uint8_t *object);
    extern void iFinishBeaconLightInit(uint8_t *object);
    extern void InitFunction_077E8(uint8_t *object);
    extern void func_8015F6EC(uint8_t *object);
    if (kind == 0x49) {
        func_80161254(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xA) {
        iFinishWeaponCrateInit(obj, kind);
    } else if (obj[0x26] == 8 && kind != 0xF) {
        iFinishDoorInit(obj);
    } else if (obj[0x26] == 0xE || kind == 0x20 || kind == 0x21) {
        iFinishVehicleSubPartInit(obj);
    } else if (obj[0x26] == 5) {
        func_8015EBB8(obj);
    } else if (kind == 9) {
        func_8015EF1C(obj);
    } else if (obj[0x26] == 7) {
        iFinishVehicleInit(obj);
    } else if (kind == 0x40) {
        func_801609B8(obj);
    } else if (kind == 0x55) {
        iFinishElevatorSwitchInit(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xD || obj[0x26] == 0x12) {
        if (kind != 0x56 && kind != 0x5A) {
            UseObjectTeleportCameraSetup(obj);
        } else {
            *(int32_t *)(obj + 4) = -1;
        }
    } else if (kind == 0x29) {
        iObjMultiStateInit(obj);
    }
    if (kind == 0x63 || kind == 0x39) {
        iFinishBeaconLightInit(obj);
    } else if (kind == 0x2D || kind == 0x6A) {
        InitFunction_077E8(obj);
    } else if (obj[0x26] == 0xC) {
        func_8015F6EC(obj);
    }
}
