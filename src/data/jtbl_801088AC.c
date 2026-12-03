/* MAIN .rdata 0x801088AC-0x801088C0 (20 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80022464[];
extern char L_80022500[];
extern char L_80022508[];
extern char L_80022520[];

/* referenced by the switch at 0x8002244C (in or after EGSDeviceControllerUpdateVibration) */
const unsigned int jtbl_801088AC[5] = {
    (unsigned int)L_80022464, (unsigned int)L_80022464, (unsigned int)L_80022500, (unsigned int)L_80022508,
    (unsigned int)L_80022520,
};
