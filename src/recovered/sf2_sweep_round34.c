#include "sf/recovered.h"

/* Bulk sweep round 34: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* sf_func_800386EC: Scripted-camera keyframe step. Stops (returns 1) once the step counter passes
 * the path length; otherwise advances the cached previous/next key pair to bracket the counter in
 * the active key track, then for the camera object (and the paired target object when it is a type
 * 0x4D record) interpolates x/y/z between the bracketing keys and sets the frame position, before
 * bumping the counter.
 * Register hint: retail keeps the camera block pointer in $s0; the local register-variable hint
 * (cam -> $16) reproduces that allocation and emits no instructions. */
int32_t sf_func_800386EC(uint8_t *obj)
{
    typedef struct { int16_t x; int16_t y; int16_t z; int16_t t; } SfKfKey;
    typedef struct {
        uint8_t *gobj0;
        uint8_t *gobj1;
        SfKfKey keysA[123];
        SfKfKey keysB[123];
        uint8_t useB;
        int16_t total;
        int16_t count;
        int16_t counter;
        int16_t prev;
        int16_t next;
    } SfKfCam;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfKfVec;
    typedef struct { uint8_t pad00[0x2A]; uint8_t type; uint8_t pad2b[0x21]; } SfKfRecord;
    extern SfKfRecord *sfKfObjects __asm__("gameObjectsInfo");
    register SfKfCam *cam __asm__("$16");
    int32_t num;
    int32_t den;
    int32_t prev;
    int32_t next;
    SfKfKey *keysA;
    SfKfKey *keysB;
    SfKfKey *keys;
    uint8_t *g0;
    uint8_t *g1;
    uint8_t *gobj;
    uint8_t *frame;
    uint8_t both;
    int32_t i;
    SfKfVec d;
    SfKfVec pos;

    num = 0;
    den = 0;
    prev = 0;
    next = 0;
    cam = (SfKfCam *)(obj + 0x1534);
    keysA = cam->keysA;
    g1 = cam->gobj1;
    keysB = cam->keysB;
    both = sfKfObjects[*(int16_t *)(g1 + 2)].type == 0x4D;
    g0 = cam->gobj0;
    if (cam->total < cam->counter)
        return 1;
    if (cam->counter != 0 && cam->counter != cam->total) {
        keys = cam->useB ? cam->keysB : cam->keysA;
        next = cam->next;
        prev = cam->prev;
        for (; cam->counter > keys[next].t; next++) {
            if (keys[next].t > keys[prev].t)
                prev = next;
        }
        cam->prev = prev;
        cam->next = next;
        num = cam->counter - keys[prev].t;
        den = keys[next].t - keys[prev].t;
    }
    for (i = 0; i < 2; i++) {
        keys = i == 0 ? keysA : keysB;
        gobj = i == 0 ? g0 : g1;
        if (!both && i == 1)
            continue;
        if (cam->counter == 0) {
            pos.x = keys[0].x;
            pos.y = keys[0].y;
            pos.z = keys[0].z;
        } else if (cam->counter == cam->total) {
            pos.x = keys[cam->count - 1].x;
            pos.y = keys[cam->count - 1].y;
            pos.z = keys[cam->count - 1].z;
        } else {
            d.x = keys[next].x - keys[prev].x;
            d.y = keys[next].y - keys[prev].y;
            d.z = keys[next].z - keys[prev].z;
            d.x = d.x * num;
            d.y = d.y * num;
            d.z = d.z * num;
            d.x = d.x / den;
            d.y = d.y / den;
            d.z = d.z / den;
            pos.x = keys[prev].x + d.x;
            pos.y = keys[prev].y + d.y;
            pos.z = keys[prev].z + d.z;
        }
        frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
        if (*(int32_t *)(frame + 0x20) == 0) {
            *(int32_t *)(frame + 0x14) = pos.x;
            *(int32_t *)(frame + 0x18) = -pos.y;
            *(int32_t *)(frame + 0x1C) = pos.z;
        } else {
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        }
    }
    cam->counter++;
    return 0;
}

/* sf_func_80078D5C: Resets an NPC to the start of its level path. Clears the NPC state words and
 * markers, looks up the object's path entry (clamping the start index), applies the record's
 * special flags (type 0x12 remapping to path mode 2), places the object and its frame at the
 * first path point, initialises its CAS mode from the flag table and picks its movement mode.
 * Register hints: retail holds the clamped start index in $a0, the remapped record flags in $v0
 * and the loaded record flags in $v1; the three local register-variable hints (st -> $4,
 * nf -> $2, fl -> $3) reproduce that allocation and emit no instructions. */
void sf_func_80078D5C(uint8_t *gobj)
{
    typedef struct {
        uint32_t w00;
        uint32_t w04;
        uint32_t w08;
        unsigned int path : 4;
        unsigned int mode : 2;
        unsigned int f6 : 2;
        unsigned int f8 : 4;
        unsigned int f12 : 1;
        unsigned int f13 : 1;
        int16_t h0e;
        int16_t h10;
        uint8_t b12;
        uint8_t start;
        uint8_t b14;
        uint8_t b15;
        uint8_t b16;
        uint8_t b17;
    } SfNgNpc;
    typedef struct {
        uint8_t pad00[0x18];
        int32_t x;
        int32_t y;
        int32_t z;
        uint16_t flags;
        uint8_t pad26[4];
        uint8_t type;
        uint8_t pad2b[0x1F];
        int16_t h4a;
    } SfNgRecord;
    typedef struct { int16_t x; int16_t y; int16_t z; uint16_t flags; } SfNgPath;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfNgVec;
    extern SfNgRecord *sfNgObjects __asm__("gameObjectsInfo");
    extern SfNgPath *pathInfo;
    extern uint8_t *sfNgPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfNgPlayer2 __asm__("sf_gPlayer2Info");
    extern uint32_t D_8012F630[];
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, SfNgPath **second);
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void EGSFrameUpdateHierarchy(void *frame);
    SfNgNpc *npc;
    SfNgVec pos;
    int32_t start;
    register int32_t st __asm__("$4");
    int16_t flag;
    register int32_t nf __asm__("$2");
    SfNgPath *p;
    register uint16_t fl __asm__("$3");
    uint32_t *pp;
    uint8_t *frame;

    npc = *(SfNgNpc **)(gobj + 0x1C);
    gobj[0x26] = 2;
    npc->w00 = 0;
    npc->w04 = 0;
    npc->f8 = 15;
    npc->b12 = 255;
    npc->b14 = 255;
    npc->b15 = 255;
    npc->f6 = 0;
    npc->h0e = 2400;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &start, &pathInfo);
    if (pathInfo == 0) {
        start = 99;
    } else if (start < 0) {
        start = 2;
    } else if (start >= 99) {
        start = 98;
    }
    npc->mode = 0;
    st = start;
    npc->b16 = 0;
    npc->b17 = 0;
    npc->h10 = -1;
    npc->w08 = 0;
    npc->start = st;
    npc->f12 = 0;
    npc->f13 = 0;
    fl = sfNgObjects[*(int16_t *)(gobj + 2)].flags;
    if (fl & 0x80) {
        npc->w00 |= 1;
    } else if ((fl & 0x3F) == 0x12) {
        nf = (fl & 0xFFC0) | 4;
        sfNgObjects[*(int16_t *)(gobj + 2)].flags = nf;
        npc->mode = 2;
        npc->w04 |= 0x400;
        npc->w00 |= 0x20000;
        npc->w04 |= 0x8000000;
        npc->w04 |= 0x20000;
    }
    flag = 0;
    if (gobj == sfNgPlayer1 || gobj == sfNgPlayer2
        || (sfNgObjects[*(int16_t *)(gobj + 2)].type != 0x41 && (sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x4000)))
        flag = 1;
    if (flag)
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 6) = 1000;
    NPCUninitSlot((SfNpcSlot *)gobj);
    p = pathInfo;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x1C) + 0xA) = 0;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    sfNgObjects[*(int16_t *)(gobj + 2)].x = pos.x;
    sfNgObjects[*(int16_t *)(gobj + 2)].y = -pos.y;
    sfNgObjects[*(int16_t *)(gobj + 2)].z = pos.z;
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    pp = (uint32_t *)&pos;
    if (*(int32_t *)(frame + 0x20) == 0) {
        *(int32_t *)(frame + 0x14) = pos.x;
        *(int32_t *)(frame + 0x18) = -pos.y;
        *(int32_t *)(frame + 0x1C) = pos.z;
    } else {
        EGSFrameSetPosition((SfFrame *)frame, 0, pp);
    }
    EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 0xC));
    npc->path = (pathInfo->flags & 0xF0) >> 4;
    *(uint8_t *)(*(uint8_t **)(gobj + 8) + 0xB) &= 0xDF;
    if (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 15)
        gobj[0x27] |= 2;
    PlayerCASInit(gobj, (D_8012F630[(sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x3F) * 9] >> 27) & 7);
    if (sfNgObjects[*(int16_t *)(gobj + 2)].type == 2) {
        npc->w04 |= 0x10000;
        npc->mode = 2;
        gobj[0x27] |= 0x10;
    } else {
        npc->w04 &= ~0x10000;
        npc->mode = (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 12) & 3;
        if (npc->mode >= 3)
            npc->mode = 2;
    }
    if (sfNgObjects[*(int16_t *)(gobj + 2)].h4a == 15) {
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
        npc->w04 |= 0x400000;
    }
    gobj[0] = 0;
    gobj[1] = 0;
    *(int32_t *)(gobj + 4) = 0;
}
