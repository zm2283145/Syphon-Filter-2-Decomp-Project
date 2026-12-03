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

void snd_RemoveBank(uint8_t *bank)
{
    void snd_StopAllSoundsInBank(uint8_t *bank);
    void snd_SRAMFree(uint32_t address, uint32_t size);
    uint8_t *walk = (uint8_t *)(uintptr_t)gBankListHead;
    uint8_t *prev = 0;
    if (bank) {
        snd_StopAllSoundsInBank(bank);
        while (walk && walk != bank) {
            prev = walk;
            walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x14);
        }
        if (walk == bank) {
            if (prev)
                *(SfAddress *)(prev + 0x14) = *(SfAddress *)(walk + 0x14);
            else
                gBankListHead = *(SfAddress *)(walk + 0x14);
            snd_SRAMFree(*(uint32_t *)(bank + 0x2c), *(uint32_t *)(bank + 0x30));
        }
    }
}

void snd_MIDIStreamGone(uint8_t *stream)
{
    void snd_StopSound(uint8_t *bank, int32_t sound);
    uint8_t *bank, *tone;
    int32_t sound;
    for (bank = (uint8_t *)(uintptr_t)gBankListHead; bank; bank = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x14)) {
        for (sound = 0; sound < *(int16_t *)(bank + 0x18); sound++) {
            tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
            if (*(SfAddress *)(tone + 0x1c) == (SfAddress)(uintptr_t)stream) {
                snd_StopSound(bank, sound);
                *(SfAddress *)(tone + 0x1c) = 0;
            }
        }
    }
}
