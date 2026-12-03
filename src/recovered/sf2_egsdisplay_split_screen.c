#include "sf/recovered.h"

void EGSDisplaySplitScreen(int anim1, int anim2)
{
    typedef struct { int16_t x, y, w, h; } RECT;
    typedef struct {
        uint8_t pad0[6];
        uint16_t flags;
        uint8_t mode;
        uint8_t pad1[3];
        RECT *viewport;
    } EGSCamera;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gSplitVertical;
    extern RECT hR1;
    extern RECT hR2;
    extern RECT vR1;
    extern RECT vR2;
    extern void EGSCameraSetReferenceAnim_l(EGSCamera *camera, int anim) __asm__("EGSCameraSetReferenceAnim");
    EGSCamera *cam1 = **(EGSCamera ***)(gPlayerInfo + 224);
    EGSCamera *cam2 = **(EGSCamera ***)(gPlayerInfo + 1372 + 224);

    cam1->flags |= 0x200;
    if (gSplitVertical) {
        cam1->viewport = &vR1;
    } else {
        cam1->viewport = &hR1;
    }
    EGSCameraSetReferenceAnim_l(cam1, anim1);
    cam2->flags |= 0x200;
    if (gSplitVertical) {
        cam2->viewport = &vR2;
    } else {
        cam2->viewport = &hR2;
    }
    cam2->mode = 0;
    EGSCameraSetReferenceAnim_l(cam2, anim2);
}
