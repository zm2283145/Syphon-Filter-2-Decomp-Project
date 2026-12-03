/* MAIN .rdata 0x8010B68C-0x8010B718 (140 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800EFCE8[];
extern char L_800EFD00[];
extern char L_800EFD18[];
extern char L_800EFD2C[];

/* referenced by the switch at 0x800EFCD0 (in or after iBonesModGetSkeletonState) */
const unsigned int jtbl_8010B68C[35] = {
    (unsigned int)L_800EFCE8, (unsigned int)L_800EFD00, (unsigned int)L_800EFD18, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C, (unsigned int)L_800EFD2C,
    (unsigned int)L_800EFCE8, (unsigned int)L_800EFD00, (unsigned int)L_800EFD18,
};
