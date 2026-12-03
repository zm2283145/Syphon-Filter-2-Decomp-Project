/* MAIN .rdata 0x8010A620-0x8010A634 (20 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8005C590[];
extern char L_8005C5AC[];
extern char L_8005C5C8[];
extern char L_8005C640[];

/* referenced by the switch at 0x8005C578 (in or after iModifyTargetAnimateFactor) */
const unsigned int jtbl_8010A620[5] = {
    (unsigned int)L_8005C640, (unsigned int)L_8005C640, (unsigned int)L_8005C590, (unsigned int)L_8005C5AC,
    (unsigned int)L_8005C5C8,
};
