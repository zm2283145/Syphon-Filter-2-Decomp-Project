#include "sf/recovered.h"

/* iMovementGobjUpdateParentChildRotation: SYPHON.MAP name (ported from the SF3 main-a match; SF2 retail 0x800675B0, 640 bytes).
 * Rotation counterpart of iMovementGobjUpdateParentChildTranslation: refreshes the frame node, converts its rotation
 * matrix (y-mirrored) to YXZ angles and turns the change against the previous angles (+128) into a wrapped delta
 * (-2048..2048, 12-bit fixed point) stored at movement +372, plus a correction of the angular velocity (+240). A frozen
 * gobj only refreshes the node. '-prev + cur' reproduces retail's load order.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfPrVec; typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfPrMat; void iMovementGobjUpdateParentChildRotation(uint8_t *gobj)
{
    extern uint8_t imovementGobjIsFrozen_r(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void EGSFrameUpdateNode_r(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSGeometry_RotationMatrixToAngleYXZ_r(SfPrMat *m, SfPrVec *angle) __asm__("EGSGeometry_RotationMatrixToAngleYXZ");
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfPrVec c;
    SfPrVec d;
    SfPrVec prev;
    SfPrVec cur;
    SfPrMat m;
    uint8_t *frame;

    if (imovementGobjIsFrozen_r(gobj, mi)) {
        EGSFrameUpdateNode_r(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12));
        return;
    }
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    prev = *(SfPrVec *)(mi + 128);
    EGSFrameUpdateNode_r(frame);
    m.m[0][0] = ((int16_t *)frame)[0];
    m.m[0][1] = -((int16_t *)frame)[1];
    m.m[0][2] = ((int16_t *)frame)[2];
    m.m[1][0] = -((int16_t *)frame)[3];
    m.m[1][1] = ((int16_t *)frame)[4];
    m.m[1][2] = -((int16_t *)frame)[5];
    m.m[2][0] = ((int16_t *)frame)[6];
    m.m[2][1] = -((int16_t *)frame)[7];
    m.m[2][2] = ((int16_t *)frame)[8];
    EGSGeometry_RotationMatrixToAngleYXZ_r(&m, &cur);
    d.vx = (-prev.vx + cur.vx) & 0xFFF;
    if (d.vx > 2048)
        d.vx -= 4096;
    d.vy = (-prev.vy + cur.vy) & 0xFFF;
    if (d.vy > 2048)
        d.vy -= 4096;
    d.vz = (-prev.vz + cur.vz) & 0xFFF;
    if (d.vz > 2048)
        d.vz -= 4096;
    d.vx = d.vx << 12;
    d.vy = d.vy << 12;
    d.vz = d.vz << 12;
    *(SfPrVec *)(mi + 372) = d;
    c.vx = *(int32_t *)(*(uint8_t **)(gobj + 12) + 224) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 240);
    c.vy = *(int32_t *)(*(uint8_t **)(gobj + 12) + 228) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 244);
    c.vz = *(int32_t *)(*(uint8_t **)(gobj + 12) + 232) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 248);
    prev.vx = d.vx - c.vx;
    prev.vy = d.vy - c.vy;
    prev.vz = d.vz - c.vz;
    *(int32_t *)(mi + 240) += prev.vx;
    *(int32_t *)(mi + 244) += prev.vy;
    *(int32_t *)(mi + 248) += prev.vz;
}
