#include "sf/recovered.h"

/* EGSFrameRotateYXZ: SYPHON.MAP name (ported from the SF3 main-a match). Applies a YXZ angle rotation (RotMatrixYXZ of the angles, built as an
 * SVECTOR inside an inline helper) to the frame's rotation matrix relative to 'reference' (MulMatrix0), sets it
 * back if it could be read, then re-orthonormalizes the frame. Returns the get/set result.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. The compound literal zero-fills its
 * temporary with memset. */
typedef struct { int16_t vx, vy, vz, pad; } SfRotYXZAngles; typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfRotYXZMatrix; extern void *RotMatrixYXZ(SfRotYXZAngles *r, SfRotYXZMatrix *m); extern void *MulMatrix0(void *a, void *b, void *c); extern int32_t EGSFrameSetRotationMatrix(void *frame, void *reference, SfRotYXZMatrix *m); extern int32_t EGSFrameRotationMatrixOrthonormalize(void *frame); static inline void sfRotYXZFromAngles(int32_t *a, SfRotYXZMatrix *m) { SfRotYXZAngles rot; rot = (SfRotYXZAngles){ a[0], a[1], a[2] }; RotMatrixYXZ(&rot, m); } int32_t EGSFrameRotateYXZ(SfFrame *frame, SfFrame *reference, const void *rotation)
{
    SfRotYXZMatrix current;
    SfRotYXZMatrix rot;
    int32_t result;

    result = EGSFrameGetRotationMatrix(frame, reference, (SfMatrixRotation32View *)&current);
    sfRotYXZFromAngles((int32_t *)rotation, &rot);
    MulMatrix0(&rot, &current, &current);
    if (result == 0)
        result = EGSFrameSetRotationMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize(frame);
    return result;
}
