#include "sf/recovered.h"

/* Adapted under MIT from Syphon-Filter-3-Decomp-Project,
 * src/recovered/i_game_camera_scrim_update.c at 5690e1f8ddc44c552a22ffc64eec4aa8fd03a74d. */
void iGameCameraScrimUpdate(uint8_t *cam)
{
    typedef struct SfGsVec { int32_t vx, vy, vz, pad; } SfGsVec;
    typedef struct SfGsMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGsMatrix;
    typedef struct { int16_t x, y, z, pad; } ScrimAngles;
    typedef struct { ScrimAngles input, staging; } ScrimRotation;
    extern int32_t scrimClock[];
    extern uint16_t scrimMode[];
    extern uint8_t scrimPackets[][32];
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSFrameSetRotationMatrix(uint8_t *frame, uint8_t *parent, SfGsMatrix *m);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *poly);
    extern SfGsMatrix *MulMatrix0(SfGsMatrix *a, SfGsMatrix *b, SfGsMatrix *out);
    extern void RotMatrixYXZ();
    SfGsVec base;
    SfGsVec out;
    SfGsMatrix *mat;
    uint8_t *disp;
    uint8_t *cursor;
    int32_t i;
    int32_t k;
    int32_t fade;
    register int32_t t __asm__("$16");

#define SF_GS_POS(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
    auto inline void sfRot(int32_t *rr, SfGsMatrix *mm, ScrimRotation *rotation)
    {
        memset(&rotation->staging, 0, sizeof(rotation->staging));
        rotation->staging.x = rr[0];
        rotation->staging.y = rr[1];
        rotation->staging.z = rr[2];
        rotation->input = rotation->staging;
        RotMatrixYXZ(&rotation->input, mm);
    }

    auto inline int32_t SfGsWave(int32_t period, int32_t amp, int32_t phase)
    {
        return rsin((scrimClock[0] % period) * 4096 / period + phase) * amp / 4096;
    }

    if ((uint8_t)(cam[0x132C] + 1) >= 2) {
        mat = **(SfGsMatrix ***)cam;
        base.vx = mat->t[0];
        base.vy = mat->t[1];
        base.vz = mat->t[2];
        base.vy = -base.vy;
        for (i = 0, cursor = cam, fade = 0; i < 2; cursor += 4, i++, fade += 0x333) {
            /* Keep the retail cursor base and loop index live independently. */
            __asm__ ("" : "=r"(cursor) : "0"(cursor), "r"(i));
            if (*(uint8_t **)(cursor + 4896) != 0) {
                if (i) {
                    int32_t x, mask;
                    t = 0x1000;
                    __asm__ ("" : "=r"(t) : "0"(t));
                    t -= fade;
                    mask = -(t > 0);
                    x = base.vx;
                    __asm__ ("" : "=r"(x) : "0"(x), "r"(mask));
                    out.vx = EGSMathFIXMul(x, t & mask);
                    out.vy = base.vy;
                    __asm__ ("" : "=r"(t) : "0"(t));
                    out.vz = EGSMathFIXMul(base.vz, SF_GS_POS(t));
                    out.vy = base.vy;
                } else {
                    SfGsVec d;
                    SfGsVec s;

                    mat = **(SfGsMatrix ***)cam;
                    d.vx = mat->m[0][2];
                    d.vy = mat->m[1][2];
                    d.vz = mat->m[2][2];
                    d.vy = -d.vy;
                    s.vx = EGSMathFIXMul(d.vx, 0x20);
                    s.vy = EGSMathFIXMul(d.vy, 0x20);
                    s.vz = EGSMathFIXMul(d.vz, 0x20);
                    out.vx = base.vx + s.vx;
                    out.vy = base.vy + s.vy;
                    out.vz = base.vz + s.vz;
                }
                EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(cursor + 4896) + 0xC), 0, (uint32_t *)&out);
            }
            __asm__ ("" : : "r"(i));
        }
        if ((uint32_t)(scrimMode[0] - 5) < 2) {
            SfGsVec save;
            SfGsVec ang;
            SfGsMatrix mz;
            SfGsMatrix my;
            SfGsMatrix mx;
            struct { SfGsMatrix m; ScrimRotation angles; } work;

            memset(&ang, 0, sizeof(ang));
            ang.vx = SfGsWave(2580, 26, 0x400) + SfGsWave(320, 20, 0x400);
            ang.vy = SfGsWave(2580, 227, 0) + SfGsWave(320, 22, 0);
            ang.vz = SfGsWave(1460, 22, -0x800) + SfGsWave(300, 11, 0);
            save = ang;
            ang.vx = save.vx;
            ang.vy = 0;
            ang.vz = 0;
            sfRot(&ang.vx, &mx, &work.angles);
            ang.vx = 0;
            ang.vy = save.vy;
            ang.vz = 0;
            sfRot(&ang.vx, &my, &work.angles);
            ang.vx = 0;
            ang.vy = 0;
            ang.vz = save.vz;
            sfRot(&ang.vx, &mz, &work.angles);
            MulMatrix0(&mz, &my, &work.m);
            MulMatrix0(&mx, &work.m, &work.m);
            for (i = 0; i < 2; i++) {
                if (((uint8_t **)(cam + 4896))[i] != 0)
                    EGSFrameSetRotationMatrix(*(uint8_t **)(((uint8_t **)(cam + 4896))[i] + 0xC), 0, &work.m);
            }
        }
    }
    if (*(int32_t *)(cam + 0x1328) != 0) {
        disp = *(uint8_t **)cam;
        if (*(int32_t *)(cam + 0x1328) < 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayAddPoly(disp, scrimPackets[k]);
            {
                register int32_t enabled __asm__("$2") = *(int32_t *)(cam + 0x1328);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tnop\n\t"
                                  "subu %0,$0,%0\n1:\n\t.set\treorder"
                                  : "=r"(enabled) : "0"(enabled));
                *(int32_t *)(cam + 0x1328) = enabled;
            }
        } else if (*(int32_t *)(cam + 0x1328) > 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayDeletePoly((SfAddress)disp, scrimPackets[k]);
            *(int32_t *)(cam + 0x1328) = -*(int32_t *)(cam + 0x1328);
        }
    }
#undef SF_GS_POS
}