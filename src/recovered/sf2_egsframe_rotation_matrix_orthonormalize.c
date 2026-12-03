#include "sf/recovered.h"

int EGSFrameRotationMatrixOrthonormalize(char *frame)
{
    extern void MatrixNormal_0(char *, char *);
    if (frame == 0)
        return 24;
    if (*(char **)(frame + 0x20)) {
        MatrixNormal_0(*(char **)(frame + 0x20), *(char **)(frame + 0x20));
        *(*(char **)(frame + 0x20) + 0x2c) = 1;
    } else {
        MatrixNormal_0(frame, frame);
    }
    return 0;
}
