/* iPickupHandleMatchedWeaponID: SF3 port (relocation-masked match). Returns the
 * associated weapon when the player already owns it. */
int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon)
{
#ifdef SF_PS1_MATCHING
#define PICKUP_REGISTER(name) __asm__(name)
#else
#define PICKUP_REGISTER(name)
#endif
    typedef struct SfWeaponMatchView {
        uint8_t pad_00[12];
        uint8_t pickupAmmo_0c;
        uint8_t pad_0d[3];
        uint32_t flags_10;
        uint8_t pad_14[16];
    } SfWeaponMatchView;
    extern SfWeaponMatchView gWeaponInfo[];
    register int32_t original PICKUP_REGISTER("$7") = weapon;
    register int32_t ammo PICKUP_REGISTER("$5");

    if (gWeaponInfo[original].pickupAmmo_0c != 0) {
        register uint32_t flags PICKUP_REGISTER("$2") = gWeaponInfo[original].flags_10;
        ammo = flags >> 8;
#ifdef SF_PS1_MATCHING
        /* Keep the original ID and both stages of the six-bit lookup live together. */
        __asm__("" : : "r"(ammo), "r"(flags), "r"(original));
#endif
        ammo &= 0x3F;
    } else {
        ammo = 0;
    }

    if (!((gWeaponInfo[original].flags_10 >> 6) & 1) && ammo != 0) {
        uint32_t *bits = (uint32_t *)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[id] + 32) + 60);
        int32_t index = ammo;
        uint32_t tag = (uintptr_t)bits & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index = ammo + (tag << 3);
            bits = (uint32_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = index >> 5;
        mask = 1u << (index & 0x1F);
        if (bits[word] & mask)
            return ammo;
    }
    return original;
#undef PICKUP_REGISTER
}
