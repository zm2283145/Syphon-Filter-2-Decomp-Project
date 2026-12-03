/* MAIN .rdata 0x8010A36C-0x8010A390 (36 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80048B90[];
extern char L_80048C5C[];
extern char L_80048D28[];
extern char L_80048D40[];
extern char L_80048D48[];
extern char L_80048D60[];
extern char L_80048D78[];

/* referenced by the switch at 0x80048B78 (in or after ObjectDoQuip) */
const unsigned int jtbl_8010A36C[9] = {
    (unsigned int)L_80048D60, (unsigned int)L_80048C5C, (unsigned int)L_80048B90, (unsigned int)L_80048D28,
    (unsigned int)L_80048D60, (unsigned int)L_80048D28, (unsigned int)L_80048D40, (unsigned int)L_80048D48,
    (unsigned int)L_80048D78,
};
