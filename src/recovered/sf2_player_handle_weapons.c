#include "sf/recovered.h"

int32_t iPlayerHandleWeapons(uint8_t *player, uint32_t action, int32_t started)
{
    extern int32_t weaponActionTick[] __asm__("gExeTick");
    extern int32_t playerWeaponActionPending;
    extern uint8_t playerWeaponActionReady[];
    extern void playerWeaponActionUpdate(uint8_t *player, uint32_t action);
    uint8_t *weapon = *(uint8_t **)(player + 0x20);
    register int32_t handled __asm__("$19") = 1;

    if (action - 22 < 2) {
        if (started && (*(uint32_t *)(weapon + 0x34) & 1) &&
            **(uint8_t **)(weapon + 0x18)) {
            register uint32_t mask __asm__("$3") = ~1u;
            register uint32_t flags __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            *(int32_t *)(weapon + 8) = weaponActionTick[0];
            __asm__ ("" : : : "memory");
            flags = *(uint32_t *)(weapon + 0x34) & mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~2u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~8u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            *(uint32_t *)(weapon + 0x34) = flags & ~4u;
        }
        if (playerWeaponActionPending)
            playerWeaponActionPending = 0;
        return handled;
    }

    if (action - 19 < 2) {
        register uint32_t key __asm__("$5") = *(uint32_t *)(player + 0x10);
        register int32_t index __asm__("$4");
        register uint32_t residue __asm__("$2") = key & 3;
        register uint32_t mask __asm__("$3");
        register uint32_t word __asm__("$2");
        __asm__ volatile ("" : "=r"(key), "=r"(residue) : "0"(key), "1"(residue));
        index = 29;
        if (residue) {
            index = (residue << 3) + 29;
            key &= ~3u;
        }
        __asm__ ("" : "=r"(key), "=r"(index) : "0"(key), "1"(index));
        word = (int32_t)index >> 5;
        index &= 31;
        mask = 1;
        __asm__ ("" : "=r"(word), "=r"(index), "=r"(mask) : "0"(word), "1"(index), "2"(mask));
        word = ((uint32_t *)(uintptr_t)key)[word];
        mask <<= index;
        __asm__ ("" : "=r"(word), "=r"(mask) : "0"(word), "1"(mask));
        if (!(word & mask) &&
            LOSOverrideGetValue() == (uint32_t)-1) {
            uint32_t flags = *(uint32_t *)(weapon + 0x10);
            if (flags & 4) {
                *(uint32_t *)(weapon + 0x10) = flags & ~4u;
                playerWeaponActionUpdate(player, action);
            }
        }
        return handled;
    }

    {
        register uint32_t actionOffset __asm__("$2") = action * 8;
        register int32_t result __asm__("$3") = 0;
        __asm__ ("" : "=r"(actionOffset) : "0"(actionOffset));
        if (!playerWeaponActionReady[(actionOffset + action) * 4 + 2])
            result = action != 0;
        __asm__ ("" : "=r"(result) : "0"(result));
        handled = result;
        __asm__ ("" : "=r"(handled) : "0"(handled));
    }
    return handled;
}
