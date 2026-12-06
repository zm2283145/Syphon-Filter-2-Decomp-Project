#include "sf/recovered.h"

/* Claude MAIN matcher round 9: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* GameSysMoveOther: applies a gobj's pending move (movement info +324): offsets the frame position by it (the frame stores Y negated) through EGSFrameSetPosition, writes the new position into the current and previous position slots (+0, +64) and the delta scaled to 20.12 into the four velocity slots, refreshes the frame hierarchy when the frame has one and clears the pending move. The negation of Y precedes the X/Y/Z additions, which sets the retail register choice */
void GameSysMoveOther(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    Vec delta;
    Vec pos;
    Vec vel;

    if (mi == 0)
        return;
    delta = *(Vec *)(mi + 324);
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
        pos.vx += delta.vx;
        pos.vy += delta.vy;
        pos.vz += delta.vz;
        EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    }
    vel.vx = delta.vx << 12;
    vel.vy = delta.vy << 12;
    vel.vz = delta.vz << 12;
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        *(Vec *)(mi + 0) = pos;
        *(Vec *)(mi + 64) = pos;
    }
    *(Vec *)(mi + 16) = vel;
    *(Vec *)(mi + 80) = vel;
    *(Vec *)(mi + 32) = vel;
    *(Vec *)(mi + 96) = vel;
    if (*(int32_t *)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    *(int32_t *)(mi + 324) = 0;
    *(int32_t *)(mi + 328) = 0;
    *(int32_t *)(mi + 332) = 0;
}

/* ParticleHitFlakJacket: spark burst off a hit object's flak jacket along the impact normal (skipped for a player whose +0x204 scope flag is set): emitter point offset by the normal, side offset from EGSDisplayHMDSortOffset for live objects, biased by the player view facing, then ParticleStart(8, 7, 1) and, when bit 1 of the object's tagged flag array is set and chain >= 0, a dust burst ParticleStart(6, 7, 2). The register-asm hint on gobj ($16) emits no instruction; it fixes the s0/s1 order of gobj and pos/group */
uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct { int32_t x, y, z, pad; } FlakVec;
    extern uint8_t **flak_gobjs[] __asm__("gGobjArray");
    extern uint8_t *flak_p1[] __asm__("gPlayerInfo");
    extern uint8_t *flak_p2[] __asm__("sf_gPlayer2Info");
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern void ParticleInitDirection(SfOffset4 *direction, int32_t spread, int32_t zero);
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 31;
            return bits[word] & (1 << shift);
        }
    }
    FlakVec at;
    FlakVec n;
    FlakVec view;
    register uint8_t *gobj __asm__("$16");
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;
    uint8_t *m;

    side = 0;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = flak_gobjs[0][id];
    }
    if ((gobj == flak_p1[0] || gobj == flak_p2[0]) && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
        return 0;
    }
    GTEMath_VectorNormal((uint32_t *)normal, (uint32_t *)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((SfOffset4 *)&at);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(8, 0x406080);
    if (gobj != 0) {
        side = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    if (gobj == flak_p1[0] || gobj == flak_p2[0]) {
        m = ***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xE0);
        view.x = *(int16_t *)(m + 4);
        view.y = *(int16_t *)(m + 10);
        view.z = *(int16_t *)(m + 16);
        behind = 8;
        view.y = -view.y;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    particleInitFlag = behind | (gobj != 0 ? 0x20820 : 0x820);
    ParticleInitDirection((SfOffset4 *)&n, 0x1FFF, 2);
    group = ParticleStart(8, 7, 1);
    if (group != 0) {
        group[0x2C] = 3;
        *(int16_t *)(group + 0x1E) = id;
        group[0x2E] = side;
        *(int16_t *)(group + 0x24) = 0x40;
        if (chain >= 0) {
            if (!testBit(*(uint32_t **)(gobj + 0x10), 1)) {
                return group;
            }
            ParticleInitEmitterPoint((SfOffset4 *)&at);
            ParticleInitAngle(0x555, 0, 0xFF);
            ParticleInitLifeColorFade(5, 0x808080);
            particleInitFlag = behind | (gobj != 0 ? 0x40420 : 0x420);
            ParticleInitDirection((SfOffset4 *)&n, 0x1FF, 0);
            particleInitRadius = 6;
            dust = ParticleStart(6, 7, 2);
            if (dust != 0) {
                dust[0x2E] = side;
                *(int16_t *)(dust + 0x24) = 0x10;
                *(int16_t *)(dust + 0x1E) = id;
            }
        }
    }
    return group;
}

/* GameCamDeathViewCASAnimCB: player death-animation callback (single player only): sets interface mode 10 unless anim 20, takes a randomised side-on direction from the player facing, and picks the death camtroller - fixed position 320 units back along it (anims 16-19, 77, 81 on a coin flip), circle (16-21), freeze (142) - unless the controller state is 4-5; anim 96 also clears the camera collision; stops a playing XA */
void GameCamDeathViewCASAnimCB(int16_t id, uint32_t anim, int32_t flag)
{
    typedef struct { int32_t x, y, z, pad; } DeathVec;
    extern uint8_t **death_gobjs[] __asm__("gGobjArray");
    extern uint8_t *death_p1[] __asm__("gPlayerInfo");
    extern uint8_t *death_p2[] __asm__("sf_gPlayer2Info");
    extern uint8_t death_multi[] __asm__("gMultiPlayerFlag");
    extern int rand(void);
    extern void sf_func_8003B5FC(int16_t id, int32_t anim, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFixedPosition(uint8_t *gobj, int32_t a1, DeathVec *eye, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFreeze(uint8_t *gobj, int32_t a1, int32_t a2, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathCircle(uint8_t *gobj, int32_t a1, int32_t flag);
    extern void SysStopXA(void);
    uint8_t *gobj;
    uint8_t *pi;
    uint8_t *camera;
    uint8_t *ctl;
    uint8_t *cam;
    DeathVec pos;
    DeathVec dir;
    DeathVec eye;
    DeathVec side;
    DeathVec *eyep;
    int32_t view;
    int32_t freeze;
    int16_t *m;

    eyep = 0;
    freeze = 0;
    gobj = death_gobjs[0][id];
    pi = *(uint8_t **)(gobj + 0x20);
    camera = *(uint8_t **)(pi + 0xE0);
    ctl = *(uint8_t **)(pi + 0xDC);
    cam = pi + 0xE4;
    if (gobj != death_p1[0] && gobj != death_p2[0]) {
        return;
    }
    if (death_multi[0] != 0) {
        return;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 15) < 2) {
        return;
    }
    if (anim != 20) {
        InterfaceSetMode(*(int32_t *)(pi + 0xD8), 10);
    }
    pos = **(DeathVec **)(gobj + 12);
    m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = m[2];
    dir.y = m[5];
    dir.z = m[8];
    dir.y = -dir.y;
    if (anim == 18 && (rand() & 1)) {
        dir.x = -dir.x;
        dir.y = dir.y;
        dir.z = -dir.z;
    }
    side.x = dir.z / 2;
    side.y = 0;
    side.z = -dir.x / 2;
    if (rand() & 1) {
        dir.x = dir.x + side.x;
        dir.y = dir.y + side.y;
        dir.z = dir.z + side.z;
    } else {
        dir.x = dir.x - side.x;
        dir.y = dir.y - side.y;
        dir.z = dir.z - side.z;
    }
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    switch (anim) {
    case 96:
        view = 15;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 77:
    case 81:
        if ((rand() & 1) || anim == 96) {
            view = 15;
            freeze = 1;
            if (anim == 96) {
                eye.x = EGSMathFIXMul(dir.x, 0);
                eye.y = EGSMathFIXMul(dir.y, 0);
                eye.z = EGSMathFIXMul(dir.z, 0);
            } else {
                eye.x = EGSMathFIXMul(dir.x, 320);
                eye.y = EGSMathFIXMul(dir.y, 320);
                eye.z = EGSMathFIXMul(dir.z, 320);
            }
            eye.x += pos.x;
            eye.y += pos.y;
            eye.z += pos.z;
            if (anim == 96) {
                eye.y += 624;
            }
            eyep = &eye;
        } else {
            view = 16;
        }
        break;
    case 20:
        view = 16;
        break;
    case 21:
        sf_func_8003B5FC(id, 21, flag);
        view = 16;
        break;
    case 142:
        view = 14;
        break;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 4) >= 2) {
        switch (view) {
        case 14:
            JoystickSetCamtrollerModeDeathFreeze(gobj, 1, 0, cam, freeze);
            break;
        case 15:
            JoystickSetCamtrollerModeDeathFixedPosition(gobj, 1, eyep, cam, freeze);
            break;
        case 16:
            JoystickSetCamtrollerModeDeathCircle(gobj, 1, freeze);
            break;
        }
    }
    if (anim == 96) {
        GameCameraSetCollision(camera, 0);
    }
    if (SysSoundIsXAPlaying() & 0xFF) {
        SysStopXA();
    }
}
