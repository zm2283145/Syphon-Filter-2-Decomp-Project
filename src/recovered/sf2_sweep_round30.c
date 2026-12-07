#include "sf/recovered.h"

/* Bulk sweep round 30: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* PlayerDetermineGrenadeInitialConditions: Computes a grenade's start point, speed, spread and destination for a player (aim, sniper or target based) or for an NPC thrower, then hands off to the throw setup routine. */
void PlayerDetermineGrenadeInitialConditions(uint8_t *player, int32_t *start, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } SfGrenVec;
    extern uint8_t *sfGrenPlayers[] __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern int32_t *SniperGetTarget(uint8_t *player, int32_t *index);
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern void npcGetGrenadeDestination(uint8_t *grenade, int32_t *dest);
    extern void func_80040590(uint8_t *player, uint8_t *target, int32_t speed, int32_t spread, int32_t *dest, int32_t *start, int32_t arg);
    uint8_t *target;
    int32_t speed;
    int32_t spread;
    int32_t *dest;
    SfGrenVec npcDest;
    SfGrenVec aim;
    SfGrenVec half;
    int32_t index;
    uint8_t *m;

    m = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x20);
    target = 0;
    start[0] = *(int32_t *)(m + 0x14);
    speed = 1351;
    start[1] = *(int32_t *)(m + 0x18);
    spread = 0;
    start[2] = *(int32_t *)(m + 0x1C);
    start[1] = -start[1];
    dest = 0;
    if (player == sfGrenPlayers[0] || player == sf_gPlayer2Info) {
        uint8_t *pi = *(uint8_t **)(player + 0x20);
        uint8_t *pw = pi + 4;
        int32_t flags;
        int32_t v;
        int32_t tick;
        uint8_t *am;

        if (*(int32_t *)(pi + 0x34) & 2)
            tick = *(int32_t *)(pi + 0xC);
        else
            tick = gExeTick - *(int32_t *)(pi + 8);
        am = **(uint8_t ***)(*(uint8_t **)(player + 8) + 0x18);
        aim.x = *(int32_t *)(am + 0x14);
        aim.y = *(int32_t *)(am + 0x18);
        aim.z = *(int32_t *)(am + 0x1C);
        aim.y = -aim.y;
        half.x = aim.x - start[0];
        half.y = aim.y - start[1];
        half.z = aim.z - start[2];
        half.x /= 2;
        half.y /= 2;
        half.z /= 2;
        start[0] += half.x;
        start[1] += half.y;
        start[2] += half.z;
        flags = *(int32_t *)(pw + 0x30);
        if (flags & 4) {
            dest = (int32_t *)(pw + 0x1C);
        } else if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x204) != 0) {
            dest = SniperGetTarget(player, &index);
        } else {
            int16_t *mdl = *(int16_t **)(player + 0x14);
            int32_t id = mdl[0];

            if (id >= 0 || (flags & 8)) {
                int32_t hp;
                int32_t pct;

                if (flags & 8) {
                    hp = *(int16_t *)(pw + 0x2C);
                    id = *(int16_t *)(pw + 0x2E);
                } else {
                    hp = mdl[0x1F];
                }
                pct = 100;
                if (hp < 100)
                    pct = hp;
                target = ((uint8_t **)gGobjArray)[id];
                spread = ((100 - pct) / 10) << 5;
            } else {
                int32_t lo = 20;
                int32_t hi;
                int32_t t = lo > tick ? lo : tick;

                hi = 80;
                spread = (t < hi ? t : hi) << 5;
            }
        }
        v = (tick << 12) / 60;
        {
            int32_t z = 0;
            v &= -(z < v);
        }
        {
            int32_t t = 0x800;
            if (v < 0x800)
                t = v;
            speed = t + 0x28f;
        }
    } else if (player != sfGrenPlayers[0] && player != sf_gPlayer2Info) {
        npcGetGrenadeDestination(npcFindGrenade(player), &npcDest.x);
        dest = &npcDest.x;
        if (gSysInfo == 20) {
            speed = 3276;
            npcDest.y -= (npcDest.y - start[1]) / 2;
        } else if (gSysInfo != 8) {
            speed = 2703;
            if (npcDest.y - start[1] < 480)
                speed = 1351;
        }
    }
    func_80040590(player, target, speed, spread, dest, start, arg);
}

/* JoystickGobjAlterHipMotion: Scales a player's stick value by joystick mode and movement-type bits, then limits hip speed by the vertical velocity. */
void JoystickGobjAlterHipMotion(uint8_t *gobj, uint8_t *stick)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfHipVec;
    extern uint8_t *sfHipPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info;
#define SF_HIP_BIT_TEST(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *joy;
    uint8_t *type;
    int32_t bit;
    int32_t lim;
    register int32_t max __asm__("$9");
    int32_t a;
    SfHipVec v;

    if (gobj != sfHipPlayer1 && gobj != sf_gPlayer2Info)
        return;
    joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xdc);
    if (*(uint32_t *)(joy + 0x1ec) >= 2) {
        if (!(uint8_t)JoystickGobjIsInFastWalkBack(gobj))
            *(int32_t *)(stick + 8) = -*(int32_t *)(stick + 8);
        else if (SF_HIP_BIT_TEST(*(uint8_t **)(gobj + 0x10), 2))
            *(int32_t *)(stick + 8) = -(*(int32_t *)(stick + 8) * 2);
    } else {
        uint8_t *cur = *(uint8_t **)(gobj + 0x10);

        if (SF_HIP_BIT_TEST(cur, 0x24))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 4;
        else if (cur[0xc] == 1 && SF_HIP_BIT_TEST(cur, 2))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 2;
    }
    type = *(uint8_t **)(gobj + 0x10);
    bit = SF_HIP_BIT_TEST(type, 0x24);
    if (!bit && type[0xc] == 1 && SF_HIP_BIT_TEST(type, 3)) {
        max = *(int32_t *)(joy + 0x20c);
        v = *(SfHipVec *)(*(uint8_t **)(gobj + 0xc) + 0xa0);
        lim = (0x155555 - __builtin_abs(v.vy)) / 341;
        lim &= -(lim > bit);
        a = max;
        if (lim < a)
            a = lim;
        *(int32_t *)(stick + 8) = EGSMathFIXMul(*(int32_t *)(stick + 8), a);
    }
}
#undef SF_HIP_BIT_TEST
