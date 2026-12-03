#include "sf/recovered.h"

int EGSFrameAddNode(uint8_t *frame, uint8_t *parent)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern int EGSFrameCreateNode_l(uint8_t *frame, uint8_t *parent) __asm__("EGSFrameCreateNode");
    extern void EGSFrameUpdateNode_l(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameRemoveNode_l(uint8_t *frame) __asm__("EGSFrameRemoveNode");
    extern void EGSFrameSetMatrix_l(uint8_t *frame, int mode, Mat *m) __asm__("EGSFrameSetMatrix");
    Mat mat;
    int err;

    if (frame == 0 && parent == 0) {
        return 24;
    }
    if (parent != 0 && *(uint8_t **)(parent + 32) == 0 && frame != 0
        && (err = EGSFrameCreateNode_l(parent, 0)) != 0) {
        return err;
    }
    if (frame == 0) {
        return 0;
    }
    if (*(uint8_t **)(frame + 32) == 0) {
        if (parent != 0 && (err = EGSFrameCreateNode_l(frame, parent)) != 0) {
            return err;
        }
    } else {
    EGSFrameUpdateNode_l(frame);
    if (*(uint8_t **)(*(uint8_t **)(frame + 32) + 32) != 0) {
        EGSFrameRemoveNode_l(frame);
    }
    *(uint8_t **)(*(uint8_t **)(frame + 32) + 32) = parent;
    if (parent != 0) {
        *(uint8_t **)(*(uint8_t **)(frame + 32) + 36) = *(uint8_t **)(*(uint8_t **)(parent + 32) + 40);
        *(uint8_t **)(*(uint8_t **)(parent + 32) + 40) = frame;
    }
    mat.m[0][0] = ((Mat *)frame)->m[0][0];
    mat.m[0][1] = -((Mat *)frame)->m[0][1];
    mat.m[0][2] = ((Mat *)frame)->m[0][2];
    mat.m[1][0] = -((Mat *)frame)->m[1][0];
    mat.m[1][1] = ((Mat *)frame)->m[1][1];
    mat.m[1][2] = -((Mat *)frame)->m[1][2];
    mat.m[2][0] = ((Mat *)frame)->m[2][0];
    mat.m[2][1] = -((Mat *)frame)->m[2][1];
    mat.m[2][2] = ((Mat *)frame)->m[2][2];
    mat.t[0] = ((Mat *)frame)->t[0];
    mat.t[1] = -((Mat *)frame)->t[1];
    mat.t[2] = ((Mat *)frame)->t[2];
    EGSFrameSetMatrix_l(frame, 0, &mat);
    }
    return 0;
}
