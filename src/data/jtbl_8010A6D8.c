/* MAIN .rdata 0x8010A6D8-0x8010A73C (100 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80060034[];
extern char L_80060084[];
extern char L_800600DC[];
extern char L_8006011C[];

/* referenced by the switch at 0x8006001C (in or after iModifyAnimateFactor) */
const unsigned int jtbl_8010A6D8[25] = {
    (unsigned int)L_8006011C, (unsigned int)L_8006011C, (unsigned int)L_800600DC, (unsigned int)L_800600DC,
    (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084,
    (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084,
    (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084,
    (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084, (unsigned int)L_80060084,
    (unsigned int)L_80060034, (unsigned int)L_80060034, (unsigned int)L_80060034, (unsigned int)L_80060034,
    (unsigned int)L_80060034,
};
