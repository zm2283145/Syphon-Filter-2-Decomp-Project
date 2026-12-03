#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), bank loader. Names from SYPHON.MAP. */

void snd_TransCallback(void)
{
    gTransfering = 0;
    if (gTransferDoneCallback) {
        ((void (*)(void))(uintptr_t)gTransferDoneCallback)();
    }
}

uint8_t *snd_FindBankByID(uint32_t id)
{
    uint8_t *bank = (uint8_t *)(uintptr_t)gBankListHead;
    while (bank) {
        if (*(uint32_t *)(bank + 0x0c) == id)
            return bank;
        bank = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x14);
    }
    return bank;
}

uint8_t *snd_FindBankByNum(uint8_t num)
{
    uint8_t *bank = (uint8_t *)(uintptr_t)gBankListHead;
    while (bank) {
        if (*(uint8_t *)(bank + 0x10) == num)
            return bank;
        bank = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x14);
    }
    return bank;
}

void snd_InsertMIDIBlockInList(uint8_t *block)
{
    uint8_t *walk;
    if (gMIDIListHead == 0) {
        gMIDIListHead = (SfAddress)(uintptr_t)block;
    } else {
        for (walk = (uint8_t *)(uintptr_t)gMIDIListHead; *(SfAddress *)(walk + 0x0c); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x0c))
            ;
        *(SfAddress *)(walk + 0x0c) = (SfAddress)(uintptr_t)block;
    }
}
