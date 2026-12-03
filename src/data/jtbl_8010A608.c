/* MAIN .rdata 0x8010A608-0x8010A61C (20 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8005A604[];
extern char L_8005A660[];
extern char L_8005A6D8[];
extern char L_8005A76C[];
extern char L_8005A80C[];

/* referenced by the switch at 0x8005A5EC (in or after iInterfaceRadarActivate) */
const unsigned int jtbl_8010A608[5] = {
    (unsigned int)L_8005A80C, (unsigned int)L_8005A604, (unsigned int)L_8005A660, (unsigned int)L_8005A6D8,
    (unsigned int)L_8005A76C,
};
