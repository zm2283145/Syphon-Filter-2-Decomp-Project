/* iFaceListCalculateHumanBox (SYPHON.MAP): bounding box of a human game object from the world
 * positions of five skeleton frames (head raised, feet pushed forward). The 5-byte frame list
 * iFaceListHumanBoxBones (sdata 0x8011F1D4) is an authored name. */
#include "sf/recovered.h"

void iFaceListCalculateHumanBox(uint8_t *gobj, int32_t *box)
{
    typedef struct SfHumanBoxBones { int8_t frame[5]; } SfHumanBoxBones;
    extern SfHumanBoxBones iFaceListHumanBoxBones;
    SfHumanBoxBones bones = iFaceListHumanBoxBones;
    int32_t pos[3];
    uint8_t *model;
    const SfFrame *relative;
    int32_t i;

    model = *(uint8_t **)(gobj + 8);
    relative = *(const SfFrame **)(model + 12);
    box[0] = box[1] = -32;
    box[4] = box[5] = 32;
    box[2] = -19;
    box[6] = 19;
    for (i = 0; i < 5; i++) {
        EGSFrameGetPosition((*(const SfFrame ***)(model + 24))[bones.frame[i]], relative, (uint32_t *)pos);
        if (bones.frame[i] == 0) {
            pos[1] += 24;
        } else if (bones.frame[i] == 8 || bones.frame[i] == 2) {
            pos[2] += 32;
        }
        if (pos[0] < box[0]) {
            box[0] = pos[0];
        } else if (box[4] < pos[0]) {
            box[4] = pos[0];
        }
        if (pos[1] < box[1]) {
            box[1] = pos[1];
        } else if (box[5] < pos[1]) {
            box[5] = pos[1];
        }
        if (pos[2] < box[2]) {
            box[2] = pos[2];
        } else if (box[6] < pos[2]) {
            box[6] = pos[2];
        }
    }
}
