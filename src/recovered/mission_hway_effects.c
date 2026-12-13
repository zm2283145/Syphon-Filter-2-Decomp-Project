#include "sf/recovered.h"

void iHwayRemovePoly_678(int32_t index, int32_t *position, SfAddress display)
{
    typedef uint32_t Light[11];
    typedef uint32_t Poly[12];
    extern int32_t mHwayLightState_1F18[], mHwayLightId_1EF0[];
    extern uint8_t mHwayFlag_1EC4;
    extern Light mHwayLights_1DE8[];
    extern Poly mHwayPolys_2840[];
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void ParticleFireHide(int16_t);
    extern int32_t ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern void SysStopSong(int32_t, int32_t);
    int32_t slot, *state;

    if (mHwayFlag_1EC4 && !(index & 7)) {
        int32_t *states = mHwayLightState_1F18;
        slot = index >> 3;
        state = &states[slot];
        if (*state) {
            ParticleFireHide(*state);
            SysStopSong(0, mHwayLightId_1EF0[slot]);
        }
        *state = index | (gExeTick << 8);
        if (ParticleFireShow(*state, position, 2048, 2))
            mHwayLightId_1EF0[slot] = SysPlaySong(0, 37, 0, position);
        else
            *state = 0;
    }
    slot = index / 16;
    if (index & 15) {
        Light *lights = mHwayLights_1DE8;
        uint32_t *light = lights[slot];
        if (*light)
            EGSDisplayPointSourceOff(light);
    }
    EGSDisplayDeletePoly(display, (uint8_t *)&mHwayPolys_2840[index]);
}

int32_t iHwayRandomColor_7EC(void)
{
    extern int rand(void);
    int32_t red = rand() & 4095;
    int32_t green = rand() & 4095;
    int32_t blue = rand() & 4095;
    int32_t temp;
    if (red < green) {
        temp = green;
        green = red;
        red = temp;
    }
    if (red < blue) {
        temp = blue;
        blue = red;
        red = temp;
    }
    if (green < blue) {
        temp = blue;
        blue = green;
        green = temp;
    }
    red = red * 180 / 4096 + 75;
    green = green * 160 / 4096 + 75;
    blue = blue * 120 / 4096 + 75;
    return (blue << 16) + (green << 8) + red;
}

void iHwayVelocity_1418(int32_t *origin, int32_t *end, int32_t *out)
{
    extern int32_t SquareRoot0(int32_t);
    int32_t height, dist, speed, value, angle;
    out[0] = end[0] - origin[0];
    out[1] = end[1] - origin[1];
    out[2] = end[2] - origin[2];
    height = out[1];
    out[1] = 0;
    dist = EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)out, (uint32_t *)out);
    speed = 0x19a1000;
    speed -= height * 20736;
    value = speed - 4 * (dist * dist);
    if (value >= 0)
        speed = SquareRoot0(value);
    else {
        dist = SquareRoot0(speed / 4);
        speed = 0;
    }
    angle = ratan2(EGSMathFIXDiv(speed - 0x1440, -(dist * 2)), 4096);
    speed = rcos(angle) * 72;
    out[0] = EGSMathFIXMul(out[0], speed);
    out[1] = EGSMathFIXMul(out[1], speed);
    out[2] = EGSMathFIXMul(out[2], speed);
    speed = rsin(angle) * 72;
    out[0] /= 4096;
    out[1] = speed / 4096;
    out[2] /= 4096;
}

void iHwayInterruptB_15C0(void)
{
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    SysPlaySong(0, 32, 0, 0);
}

void iHwayInterruptA_15EC(void)
{
    typedef struct { SfFrame *frame; int16_t x, y, z, pad; } Item;
    typedef uint32_t Poly[12];
    typedef uint32_t Light[11];
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern uint8_t *gPlayerInfo[];
    extern Item mHwayFrames_18F8[];
    extern Poly mHwayPolys_2840[];
    extern Light mHwayLights_1DE8[], mHwayLight_1E98;
    extern Vec mHwayDirections_1F40[], mHwayPositions_23C0[];
    extern uint8_t mHwayFlag_1EC4;
    extern int32_t mHwayIndex_18F0;
    extern void WeaponGetTip(uint8_t *, int32_t *);
    extern Vec *SniperGetTarget(uint8_t *, int32_t);
    extern void iHwayVelocity_1418(int32_t *, int32_t *, int32_t *);
    extern int32_t iHwayRandomColor_7EC(void);
    extern void iHwayUpdate_8E0(int32_t);
    extern int rand(void);
    int32_t origin[4], velocity[4];
    Vec *target, *p, *dir;
    SfFrame *frame;
    Item *item = &mHwayFrames_18F8[mHwayIndex_18F0];
    Poly *poly = &mHwayPolys_2840[mHwayIndex_18F0];
    if (!(*poly)[0])
        EGSDisplayAddPoly(**(uint8_t ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 224), (uint8_t *)poly);
    WeaponGetTip(gPlayerInfo[0], origin);
    target = SniperGetTarget(gPlayerInfo[0], 0);
    p = &mHwayPositions_23C0[mHwayIndex_18F0];
    p->x = target->x;
    p->y = target->y;
    p->z = target->z;
    dir = &mHwayDirections_1F40[mHwayIndex_18F0];
    dir->x = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x6c);
    dir->y = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x70);
    dir->z = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x74);
    iHwayVelocity_1418(origin, &p->x, velocity);
    item->x = velocity[0];
    item->y = velocity[1];
    item->z = velocity[2];
    frame = item->frame;
    if (!frame->node) {
        frame->x_14 = origin[0];
        frame->y_18 = -origin[1];
        frame->z_1c = origin[2];
    } else {
        register uint32_t *pos __asm__("$6") = (uint32_t *)origin;
        __asm__("" : "=r"(pos) : "0"(pos));
        EGSFrameSetPosition(frame, 0, pos);
    }
    ((uint32_t *)poly)[4] = ((uint32_t *)poly)[6] =
        ((uint32_t *)poly)[8] = ((uint32_t *)poly)[10] = 0x04000400;
    if (mHwayIndex_18F0 & 15) {
        Light *light = &mHwayLights_1DE8[mHwayIndex_18F0 / 16];
        int32_t value;
        EGSDisplayPointSourceOn(*light);
        value = (rand() & 255) + 256;
        EGSDisplayPointSourceParams((uint8_t *)light, value, iHwayRandomColor_7EC());
    }
    if (++mHwayIndex_18F0 >= 72)
        mHwayIndex_18F0 = 0;
    if (mHwayFlag_1EC4) {
        iHwayUpdate_8E0(0);
        EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptA_15EC, 1, 0);
        if (!mHwayLight_1E98[0])
            EGSDisplayPointSourceOn(mHwayLight_1E98);
        else
            EGSDisplayPointSourceParams((uint8_t *)&mHwayLight_1E98, 200, iHwayRandomColor_7EC());
    } else {
        EGSDisplayQueueInterrupt((SfAddress)iHwayUpdate_8E0, 1, 0);
        EGSDisplayPointSourceOff(mHwayLight_1E98);
    }
}
