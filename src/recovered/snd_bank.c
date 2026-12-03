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

int32_t snd_RegisterMIDI(uint8_t *block)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    void snd_InsertMIDIBlockInList(uint8_t *block);
    SfMultiMIDIBlock *multi;
    uint8_t *child;
    int32_t i;
    switch (*(uint32_t *)block) {
    case 0x2044494D: /* "MID " */
        *(SfAddress *)(block + 0x14) = (SfAddress)(uintptr_t)snd_FindBankByID(*(uint32_t *)(block + 0x10));
        *(uint32_t *)(block + 0x0c) = 0;
        *(SfAddress *)(block + 0x20) = 0;
        *(SfAddress *)(block + 0x18) += (SfAddress)(uintptr_t)block;
        *(SfAddress *)(block + 0x1c) = *(SfAddress *)(block + 0x18);
        snd_InsertMIDIBlockInList(block);
        break;
    case 0x44494D4D: /* "MMID" */
        multi = (SfMultiMIDIBlock *)block;
        multi->next_0c = 0;
        snd_InsertMIDIBlockInList((uint8_t *)multi);
        for (i = 0; i < multi->count_07; i++) {
            child = (uint8_t *)(uintptr_t)(multi->blocks_10[i] + (SfAddress)(uintptr_t)multi);
            multi->blocks_10[i] = (SfAddress)(uintptr_t)child;
            snd_RegisterMIDI(child);
            *(SfAddress *)(child + 0x20) = (SfAddress)(uintptr_t)multi;
        }
        break;
    }
    return 0;
}

void snd_UnregisterMIDI(uint8_t *block)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    extern uint32_t sf_midi_unregistering_word;
    void snd_MIDIStreamGone(uint8_t *stream);
    SfMultiMIDIBlock *multi;
    uint8_t *head, *walk;
    int32_t i;
    if (sf_midi_unregistering_word == 0)
        snd_MIDIStreamGone(block);
    if (*(uint32_t *)block == 0x44494D4D) {
        sf_midi_unregistering_word = 1;
        multi = (SfMultiMIDIBlock *)block;
        for (i = 0; i < multi->count_07; i++)
            snd_UnregisterMIDI((uint8_t *)(uintptr_t)multi->blocks_10[i]);
        sf_midi_unregistering_word = 0;
    }
    head = (uint8_t *)(uintptr_t)gMIDIListHead;
    if (head) {
        if (head == block) {
            gMIDIListHead = *(SfAddress *)(block + 0x0c);
        } else {
            for (walk = head; *(SfAddress *)(walk + 0x0c) != (SfAddress)(uintptr_t)block; walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x0c))
                ;
            *(SfAddress *)(walk + 0x0c) = *(SfAddress *)(block + 0x0c);
        }
    }
}

int32_t snd_EndBankTransfer(uint8_t *bank)
{
    typedef struct SfProgram8 {
        uint8_t count_00;
        uint8_t opaque_01[3];
        SfAddress tones_04;
    } SfProgram8;
    SfProgram8 *program;
    uint8_t *head, *walk;
    int32_t i, offset;
    for (i = 0; i < *(int16_t *)(bank + 0x1c); i++)
        *(uint32_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x28) + i * 24 + 0x14) += *(uint32_t *)(bank + 0x2c);
    for (i = 0; i < *(int16_t *)(bank + 0x1a); i++) {
        offset = i * 8;
        program = (SfProgram8 *)(offset + (uintptr_t)*(SfAddress *)(bank + 0x24));
        program->tones_04 = (SfAddress)(uintptr_t)bank + program->tones_04;
    }
    head = (uint8_t *)(uintptr_t)gBankListHead;
    if (head == 0) {
        gBankListHead = (SfAddress)(uintptr_t)bank;
    } else {
        for (walk = head; *(SfAddress *)(walk + 0x14); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x14))
            ;
        *(SfAddress *)(walk + 0x14) = (SfAddress)(uintptr_t)bank;
    }
    return 0;
}

void snd_ResolveBankXREFS(void)
{
    typedef struct SfSound36 {
        int32_t type_00;
        uint32_t data_04;
        uint32_t orig_data_08;
        uint8_t orig_type_0c;
        uint8_t b_0d;
        uint8_t b_0e;
        uint8_t b_0f;
        uint8_t b_10;
        uint8_t b_11;
        uint8_t b_12;
        uint8_t b_13;
        uint16_t h_14;
        uint16_t h_16;
        uint8_t b_18;
        uint8_t index_19;
        uint8_t pad_1a[2];
        SfAddress midi_1c;
        uint32_t flags_20;
    } SfSound36;
    typedef struct SfBank {
        uint8_t opaque_00[8];
        uint32_t flags_08;
        uint8_t opaque_0c[8];
        struct SfBank *next_14;
        int16_t num_sounds_18;
        uint8_t opaque_1a[6];
        SfSound36 *sounds_20;
    } SfBank;
    extern SfBank *bank_list_head __asm__("gBankListHead");
    SfBank *bank, *target;
    SfSound36 *sound, *src, *entry;
    int32_t i, tried;
    for (bank = bank_list_head; bank; bank = bank->next_14) {
        for (i = 0; i < bank->num_sounds_18; i++) {
            if (bank->sounds_20[i].flags_20 & 1) {
                bank->sounds_20[i].type_00 = bank->sounds_20[i].orig_type_0c;
                bank->sounds_20[i].data_04 = bank->sounds_20[i].orig_data_08;
            }
            target = 0;
            tried = 0;
            if ((uint32_t)(bank->sounds_20[i].type_00 - 7) < 2) {
                target = (SfBank *)snd_FindBankByID(bank->sounds_20[i].data_04);
                tried = 1;
            }
            if ((uint32_t)(bank->sounds_20[i].type_00 - 9) < 5) {
                target = (SfBank *)snd_FindBankByNum(*(uint8_t *)&bank->sounds_20[i].data_04);
                tried = 1;
            }
            if (target) {
                sound = (SfSound36 *)(uintptr_t)(i * 36 + (uint32_t)(uintptr_t)bank->sounds_20);
                if ((uint32_t)(sound->type_00 - 7) < 4) {
                    if (target->num_sounds_18 > sound->index_19) {
                        src = &target->sounds_20[sound->index_19];
                        sound->type_00 = src->type_00;
                        sound->data_04 = (uint32_t)(uintptr_t)target;
                        sound->b_0d = src->b_0d;
                        if (bank->sounds_20[i].orig_type_0c == 7 || bank->sounds_20[i].orig_type_0c == 9) {
                            sound->b_0e = src->b_0e;
                            sound->b_0f = src->b_0f;
                            sound->b_10 = src->b_10;
                            sound->b_11 = src->b_11;
                            sound->b_12 = src->b_12;
                            sound->b_13 = src->b_13;
                            sound->h_14 = src->h_14;
                            sound->h_16 = src->h_16;
                            sound->b_18 = src->b_18;
                        }
                    } else {
                        sound->data_04 = 0;
                    }
                } else {
                    sound->type_00 = sound->type_00 - 10;
                    bank->sounds_20[i].data_04 = (uint32_t)(uintptr_t)target;
                }
                bank->sounds_20[i].flags_20 |= 1;
            } else {
                if (tried)
                    bank->sounds_20[i].data_04 = 0;
                else
                    bank->sounds_20[i].data_04 = (uint32_t)(uintptr_t)bank;
                entry = &bank->sounds_20[i];
                entry->midi_1c = snd_FindMIDIBlock(*(uint32_t *)&entry->orig_type_0c);
            }
        }
        bank->flags_08 |= 2;
    }
}

int32_t snd_BankTransfer(uint8_t *bank, uint8_t *data, uint32_t size, int32_t offset, SfAddress callback)
{
    typedef struct SfSoundBank {
        uint8_t unknown_00[8];
        uint32_t flags;
        uint8_t unknown_0c[0x14];
        uint32_t sounds;
        uint32_t progs;
        uint32_t tones;
        uint32_t sram_loc;
        uint32_t sram_size;
    } SfSoundBank;
    uint32_t snd_SRAMMalloc(uint32_t size);
    uint32_t snd_SRAMMarkUsed(uint32_t addr, uint32_t size);
    uint32_t SpuSetTransferStartAddr(uint32_t addr);
    uint32_t SpuWritePartly(uint8_t *data, uint32_t size);
    void SpuSetTransferCallback(void (*callback)(void));
    void snd_TransCallback(void);
    uint32_t ok;
    if (gTransfering)
        return -4;
    if (offset == 0) {
        if (((SfSoundBank *)bank)->flags & 4)
            ok = ((SfSoundBank *)bank)->sram_loc = snd_SRAMMalloc(((SfSoundBank *)bank)->sram_size);
        else
            ok = snd_SRAMMarkUsed(((SfSoundBank *)bank)->sram_loc, ((SfSoundBank *)bank)->sram_size);
        if (!ok)
            return -15;
        if (SpuSetTransferStartAddr(((SfSoundBank *)bank)->sram_loc) != ((SfSoundBank *)bank)->sram_loc)
            return -13;
        if (!(((SfSoundBank *)bank)->flags & 1)) {
            ((SfSoundBank *)bank)->sounds += (uint32_t)(uintptr_t)bank;
            ((SfSoundBank *)bank)->progs += (uint32_t)(uintptr_t)bank;
            ((SfSoundBank *)bank)->tones += (uint32_t)(uintptr_t)bank;
            ((SfSoundBank *)bank)->flags |= 1;
        }
    }
    gTransferDoneCallback = callback;
    SpuSetTransferCallback(snd_TransCallback);
    if (SpuWritePartly(data, size) < size)
        return -14;
    gTransfering = 1;
    return 0;
}
