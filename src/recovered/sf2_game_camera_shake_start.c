#include "sf/recovered.h"

void GameCameraShakeStart(uint8_t *cam, uint8_t *shake, int32_t magnitude, int32_t duration, int32_t *amplitude, uint8_t *frame, int32_t *position)
{
    typedef struct {
        uint8_t active;
        uint8_t pad1[3];
        int32_t magnitude;
        int32_t duration;
        int32_t amplitude[4];
        uint8_t *frame;
        uint8_t ownFrame[20];
        int32_t pos[3];
        int32_t hasParent;
    } CameraShake;
    typedef struct { int32_t v[4]; } Vec4;
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern int EGSListFind_l(void *list, int key, void *item) __asm__("EGSListFind");
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    CameraShake *s;
    int i;

    if (magnitude == 0 || duration == 0 || amplitude == 0) {
        return;
    }
    if (magnitude < 0 && shake == 0) {
        return;
    }
    s = 0;
    if (shake != 0) {
        s = (CameraShake *)shake;
    } else {
        for (i = 0; i < 5; i++) {
            CameraShake *e = (CameraShake *)(cam + 4916 + i * 68);
            if (!e->active) {
                s = e;
                break;
            }
            if (s == 0 || e->magnitude < s->magnitude) {
                s = e;
            }
        }
    }
    s->active = 1;
    s->magnitude = magnitude;
    s->duration = duration;
    *(Vec4 *)s->amplitude = *(Vec4 *)amplitude;
    if (frame != 0) {
        s->frame = frame;
    } else if (position != 0) {
        s->frame = s->ownFrame;
        if (s->hasParent == 0) {
            s->pos[0] = position[0];
            s->pos[1] = -position[1];
            s->pos[2] = position[2];
        } else {
            EGSFrameSetPosition_l(s->ownFrame, 0, position);
        }
    } else {
        s->frame = 0;
    }
    if (!EGSListFind_l(cam + 4912, 0, s)) {
        *(void **)(cam + 4912) = EGSListAdd_l(cam + 4912, s);
    }
}
