/* MAIN .rdata 0x8010942C-0x80109468 (60 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80031C44[];
extern char L_80031C54[];
extern char L_80031C6C[];
extern char L_80031CC4[];
extern char L_80031E20[];
extern char L_80031F64[];

/* referenced by the switch at 0x80031C2C (in or after iGameCameraResetFrameInfo) */
const unsigned int jtbl_8010942C[15] = {
    (unsigned int)L_80031C6C, (unsigned int)L_80031F64, (unsigned int)L_80031C44, (unsigned int)L_80031C54,
    (unsigned int)L_80031C6C, (unsigned int)L_80031CC4, (unsigned int)L_80031CC4, (unsigned int)L_80031CC4,
    (unsigned int)L_80031CC4, (unsigned int)L_80031E20, (unsigned int)L_80031C54, (unsigned int)L_80031C44,
    (unsigned int)L_80031E20, (unsigned int)L_80031E20, (unsigned int)L_80031C6C,
};
