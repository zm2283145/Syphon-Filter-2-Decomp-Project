#include "sf/recovered.h"

/* Claude MAIN matcher round 22: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* sf_func_800182E0: GMD face facing test (descriptive guess; SF3 uses the guessed name iEGSDisplayGMDApply for its copy): for a face record whose vertex count (+0x14) is not 3 and when the test flag is set, transforms the four vertices (+0x18 pointers to int16 x/y/z, y negated) to screen space, and for each of the two triangles (0,1,3) and (1,2,3) that is not wholly in front (some screen z <= 0) takes the screen-space cross product z with OuterProduct0 and returns 0 when its sign disagrees with the ccw flag; otherwise returns 1. Fresh C; the edge vectors are filled completely and their z cleared afterwards (b.z then a.z), and the cross-product z is read into a local */
int32_t sf_func_800182E0(uint8_t *poly, int32_t unused, uint8_t test, uint8_t ccw)
{
    typedef struct { int32_t x, y, z, pad; } SfQuadVec;
    typedef struct { int16_t x, y, z; } SfQuadPoint;
    extern void EGSDisplayTransformWorldToScreen(SfQuadVec *world, SfQuadVec *screen);
    extern void OuterProduct0(SfQuadVec *a, SfQuadVec *b, SfQuadVec *out);
    SfQuadVec w;
    SfQuadVec s[4];
    SfQuadVec a;
    SfQuadVec b;
    SfQuadVec c;
    SfQuadVec a2;
    SfQuadVec b2;
    SfQuadVec c2;
    int32_t n;
    int32_t i;
    int32_t z;
    SfQuadPoint **v;

    n = *(int32_t *)(poly + 20);
    v = (SfQuadPoint **)(poly + 24);
    if (n == 3 || !test)
        return 1;
    for (i = 0; i < n; i++) {
        w.x = v[i]->x;
        w.y = v[i]->y;
        w.z = v[i]->z;
        w.y = -w.y;
        EGSDisplayTransformWorldToScreen(&w, &s[i]);
        s[i].y = -s[i].y;
    }
    if (s[0].z <= 0 || s[1].z <= 0 || s[3].z <= 0) {
        a.x = s[0].x - s[1].x;
        a.y = s[0].y - s[1].y;
        a.z = s[0].z - s[1].z;
        b.x = s[3].x - s[1].x;
        b.y = s[3].y - s[1].y;
        b.z = s[3].z - s[1].z;
        b.z = 0;
        a.z = 0;
        OuterProduct0(&a, &b, &c);
        z = c.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    if (s[1].z <= 0 || s[2].z <= 0 || s[3].z <= 0) {
        a2.x = s[1].x - s[2].x;
        a2.y = s[1].y - s[2].y;
        a2.z = s[1].z - s[2].z;
        b2.x = s[3].x - s[2].x;
        b2.y = s[3].y - s[2].y;
        b2.z = s[3].z - s[2].z;
        b2.z = 0;
        a2.z = 0;
        OuterProduct0(&a2, &b2, &c2);
        z = c2.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    return 1;
}

/* sf_func_8007B74C: NPC cover/stance decision (descriptive guess): returns and stores in the target record (+0x35) 6 (release kneel when the player is dead and the NPC is close and free), 7 or 8 from the NPC brain flags (+0x00 copy, +0x04, +0x0C state bits 0x30), the path-zone nibble of its node and of the target's node (pathInfo 12-byte records, flags +6 bits 8..11), the distance (+0x0E) against 192/640/800, the courage byte (+0x13), the grenade-landed check and npcIsPosInThisDirection; calls npcRequestKneelRelease on the release paths. Fresh C */
int32_t sf_func_8007B74C(uint8_t *npc)
{
    typedef struct SfKneelB {
        uint32_t flags;
        uint32_t flags2;
        uint8_t *target;
        uint16_t state;
        int16_t dist;
        uint8_t pad10[2];
        uint8_t node;
        uint8_t courage;
    } SfKneelB;
    typedef struct { uint32_t flags, flags2; } SfKneelFlags;
    typedef struct { uint8_t pad[6]; uint16_t flags; uint8_t pad8[4]; } SfKneelPath;
    extern SfKneelPath *pathInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t npcGrenadeLandedCheck;
    extern int32_t npcPos[];
    extern int32_t pcPos[];
    extern void npcRequestKneelRelease(uint8_t *npc);
    SfKneelB *b;
    uint8_t *t;
    SfKneelFlags fl;
    int32_t r;
    uint32_t zone;

    b = *(SfKneelB **)(npc + 0x1c);
    t = b->target;
    fl = *(SfKneelFlags *)b;
    r = -1;
    zone = (pathInfo[b->node].flags & 0xF00) >> 8;
    if (*(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x18) + 8) <= 0 && !(b->flags2 & 0x10000) && b->dist < 640) {
        r = 6;
        npcRequestKneelRelease(npc);
    } else if (fl.flags & 0x40000000) {
        r = 7;
    } else if ((int32_t)fl.flags < 0) {
        r = 8;
    } else if (zone == (pathInfo[t[60]].flags & 0xF00) >> 8) {
        if (!(*(uint32_t *)&b->state & 0x30)) {
            if (zone == 3)
                r = 8;
        } else if (zone == 2) {
            npcRequestKneelRelease(npc);
            r = 7;
        }
    }
    if (r < 0) {
        if (fl.flags & 0x20000000) {
            if (!(fl.flags & 0x200) && (npcIsPosInThisDirection(npcPos, (int32_t *)(t + 16), pcPos) > 0 || b->dist < 192))
                r = 6;
            else if (b->dist < 192)
                r = 7;
            else
                r = 8;
        } else if (!(*(uint32_t *)&b->state & 0x30)) {
            r = 7;
        } else if ((fl.flags & 0x1000) && **(int16_t **)(npc + 0x14) >= 0) {
            r = 7;
        } else if (fl.flags & 1) {
            r = 8;
        } else if ((fl.flags & 0x800000) && (*(uint32_t *)&b->state & 0x30)) {
            r = 8;
        } else if (b->dist < 800 && (fl.flags & 0x800) && b->courage >= 80 && (*(uint16_t *)(npc + 2) & 1) && !npcGrenadeLandedCheck) {
            r = 7;
        } else {
            r = 8;
        }
    }
    t[53] = r;
    return r;
}

/* iSniperClearMode: leaves the player's highest active aim/sniper mode: for modes 2/3 re-arms the sniper camera target from the player's view record (+0xA4: 827 when the camera is not in use, one word or the whole vector from +0x3C) when bit 11 of the weapon bit array is set, then restores the camtroller mode (sniper, grenade after recording the manual aim point, aim or look by mode), clears the request word and the HUD flag bit 4, resets the interface mode unless it is 10/11, clears the mode bit and the next highest set bit, and calls iSniperUpdateMode. Fresh C; 9-case switch with its jump table at 0x8010A36C */
void iSniperClearMode(uint8_t *gobj)
{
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
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfSnVec;
    extern void JoystickSetCamtrollerModeSniper(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeGrenade(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeAim(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeLook(uint8_t *gobj, int32_t a, int32_t b);
    extern void PlayerRecordGrenadeTargetPointUponManualAimRelease(uint8_t *gobj);
    extern void iSniperUpdateMode(uint8_t *gobj, int32_t mode);
    extern uint32_t sfSetMode(uint8_t *iface, int32_t mode) __asm__("InterfaceSetMode");
    uint8_t *state;
    uint8_t *player;
    uint8_t *iface;
    uint8_t *view;
    int32_t mode;
    uint8_t cleared = 0;

    state = *(uint8_t **)(gobj + 32) + 512;
    player = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 224);
    mode = iSniperGetHighestSetMode(state);
    iface = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 216);
    switch (mode) {
    case 3:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 96) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 96) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 96) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 2:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 92) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 92) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 92) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 4:
    case 6:
        JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        cleared = 1;
        break;
    case 7:
        PlayerRecordGrenadeTargetPointUponManualAimRelease(gobj);
    case 8:
        JoystickSetCamtrollerModeGrenade(gobj, 0, 0);
        cleared = 1;
        break;
    case 1:
    case 5:
        JoystickSetCamtrollerModeAim(gobj, 0, 0);
        cleared = 1;
        break;
    case 9:
        JoystickSetCamtrollerModeLook(gobj, 0, 0);
        cleared = 1;
        break;
    }
    *(int32_t *)(state + 4) = 0;
    (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    if (*(int32_t *)(iface + 100) && (uint32_t)(*(int32_t *)(iface + 96) - 10) >= 2)
        sfSetMode(iface, 1);
    if (cleared)
        *(uint32_t *)(state + 8) &= ~(1 << mode);
    mode = iSniperGetHighestSetMode(state);
    *(uint32_t *)(state + 8) &= ~(1 << mode);
    iSniperUpdateMode(gobj, mode);
#undef BIT_ARRAY_TEST
}
