#include "sf/recovered.h"

int WeaponGetSaveInfo(struct wsave { int16_t x; int16_t y; int16_t z; int16_t id; } *out)
{
    struct frame { int pad[5]; int x; int y; int z; int pad2; };
    extern uint32_t mWeaponUsed[30];
    extern struct frame mWeaponFramePool[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern void WeaponDrop(uint32_t, int);
    int i;

    for (i = 0; i < 30; i++) {
        uint32_t w = mWeaponUsed[i];
        if ((w & 0x80000000) && w != (uint32_t)-1 && *(short *)(*(uint8_t **)(w + 24) + 8) <= 0) {
            WeaponDrop(w, 1);
        }
    }
    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];
        uint32_t used = mWeaponUsed[i];
        if (!(used & 0x80000000)) {
            struct frame *f = &mWeaponFramePool[i];
            out[i].x = f->x;
            out[i].y = f->y;
            out[i].z = f->z;
            out[i].id = anim[22] | ((used & 0xff) << 8);
        } else {
            out[i].id = 0;
        }
    }
    return 1;
}
