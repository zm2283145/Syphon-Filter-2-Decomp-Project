#include "sf/recovered.h"

/* iWeaponAllocateAnim: SYPHON.MAP name. Picks a weapon animation slot for 'owner' from the 30-entry ring
 * mWeaponUsed / mWeaponAnimPool: scans forward from the slot after mCurWeaponAnimIdx until a never-used slot (-1),
 * remembering the first slot whose owner word has bit 31 clear; if the scan wrapped round and the slot's animation
 * is still busy (+12), the remembered slot (or the next one) is taken. Records the owner, makes it current, returns
 * the index through 'index' and the animation. */
uint8_t *iWeaponAllocateAnim(int32_t owner, int32_t *index)
{
    extern int32_t mCurWeaponAnimIdx;
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    int32_t i = mCurWeaponAnimIdx + 1;
    int32_t spare = -1;

    if (i >= 30)
        i = 0;
    while (i != mCurWeaponAnimIdx) {
        int32_t used = mWeaponUsed[i];

        if (used == -1)
            break;
        if (!(used & 0x80000000) && spare < 0)
            spare = i;
        i++;
        if (i >= 30)
            i = 0;
    }
    if (i == mCurWeaponAnimIdx) {
        if (*(int32_t *)(mWeaponAnimPool[i] + 12) != 0) {
            if (spare >= 0)
                i = spare;
            else
                i++;
        }
    }
    mWeaponUsed[i] = owner;
    mCurWeaponAnimIdx = i;
    if (index != 0)
        *index = i;
    return mWeaponAnimPool[i];
}
