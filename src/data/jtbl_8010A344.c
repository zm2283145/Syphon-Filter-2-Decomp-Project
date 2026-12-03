/* MAIN .rdata 0x8010A344-0x8010A368 (36 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80048624[];
extern char L_8004865C[];
extern char L_800486AC[];
extern char L_800486CC[];
extern char L_800488B8[];
extern char L_800488D0[];

/* referenced by the switch at 0x8004860C (in or after ObjectDoQuip) */
const unsigned int jtbl_8010A344[9] = {
    (unsigned int)L_800488B8, (unsigned int)L_8004865C, (unsigned int)L_80048624, (unsigned int)L_800486AC,
    (unsigned int)L_800488B8, (unsigned int)L_800486AC, (unsigned int)L_800486CC, (unsigned int)L_800486CC,
    (unsigned int)L_800488D0,
};
