#include "sf/recovered.h"

/* WeaponRestoreSaveInfo: SYPHON.MAP name (SF2 0x80063238). Restores the 30 weapon pickups from the save records written
 * by WeaponGetSaveInfo: position, anim id, owner slot; re-randomises a pickup frame whose matrix is not upright and
 * reloads the pickup's weapon data (gWeaponInfo entries are 36 bytes). Shape from SF1 main-a (SIPHON.MAP
 * WeaponRestoreSaveInfo). mVestMasterAnim is a guess name. */
int32_t WeaponRestoreSaveInfo(int16_t *data_words)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; uint8_t opaque_20[4]; } SfPickupFrame;
    typedef struct { int16_t x, y, z; int16_t id; } SfWeaponSaveEntry;
    SfWeaponSaveEntry *data = (SfWeaponSaveEntry *)data_words;
    extern uint32_t mWeaponUsed[30];
    extern uint8_t mWeaponFramePool[30 * 36];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t gWeaponInfo[];
    extern int32_t mVestMasterAnim;
    extern int rand(void);
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *out);
    int32_t i;
    for (i = 0; i < 30; i++) {
        uint8_t *info = mWeaponAnimPool[i];
        if (data[i].id != 0) {
            SfPickupFrame *frame = &((SfPickupFrame *)mWeaponFramePool)[i];
            uint32_t kind;
            SfPickupFrame *matrix;
            frame->t[0] = data[i].x;
            frame->t[1] = data[i].y;
            frame->t[2] = data[i].z;
            *(int16_t *)(info + 22) = *(uint8_t *)&data[i].id;
            mWeaponUsed[i] = (uint32_t)(data[i].id >> 8);
            matrix = frame;
            if (matrix->m[1][0] != 1 && matrix->m[1][0] != -1) {
                int32_t a[3];
                int32_t b[3];
                a[0] = 0;
                b[0] = (rand() & 1) ? 4096 : -4096;
                b[2] = 0;
                b[1] = 0;
                matrix->m[1][0] = (int16_t)b[0];
                matrix->m[1][1] = (int16_t)b[1];
                matrix->m[1][2] = (int16_t)b[2];
                for (;;) {
                    a[1] = rand() << 1;
                    if (a[1] != 0)
                        break;
                    a[2] = rand() << 1;
                    if (a[2] != 0)
                        break;
                }
                GTEMath_VectorNormal((const uint32_t *)a, (uint32_t *)a);
                OuterProduct12(a, b, b);
                matrix->m[0][0] = (int16_t)a[0];
                matrix->m[0][1] = (int16_t)a[1];
                matrix->m[0][2] = (int16_t)a[2];
                matrix->m[2][0] = (int16_t)b[0];
                matrix->m[2][1] = (int16_t)b[1];
                matrix->m[2][2] = (int16_t)b[2];
            }
            kind = (uint16_t)data[i].id & 0x3f;
            if (kind != 0)
                *(int32_t *)(info + 16) = *(int32_t *)(gWeaponInfo + kind * 36 + 4);
            else
                *(int32_t *)(info + 16) = mVestMasterAnim;
        } else {
            *(int32_t *)(info + 12) = 0;
            mWeaponUsed[i] = 0xFFFFFFFF;
        }
    }
    return 1;
}