/* MAIN .rdata 0x80109E88-0x80109F3C (180 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8003A600[];
extern char L_8003A688[];
extern char L_8003A97C[];
extern char L_8003AB9C[];
extern char L_8003ACC8[];
extern char L_8003AD2C[];
extern char L_8003AD44[];
extern char L_8003AD58[];
extern char L_8003AD6C[];
extern char L_8003ADCC[];
extern char L_8003B0B0[];
extern char L_8003B180[];
extern char L_8003B214[];
extern char L_8003B2E8[];
extern char L_8003B4AC[];
extern char L_8003B584[];
extern char L_8003B590[];
extern char L_8003B59C[];
extern char L_8003B5D8[];

/* referenced by the switch at 0x8003A5E8 (in or after PlayerCleanupBeforeNastiness) */
const unsigned int jtbl_80109E88[45] = {
    (unsigned int)L_8003A600, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003AD44, (unsigned int)L_8003AD58, (unsigned int)L_8003B5D8, (unsigned int)L_8003A688,
    (unsigned int)L_8003A97C, (unsigned int)L_8003B5D8, (unsigned int)L_8003ADCC, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003B5D8, (unsigned int)L_8003B59C, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003ACC8, (unsigned int)L_8003ACC8, (unsigned int)L_8003ACC8, (unsigned int)L_8003ACC8,
    (unsigned int)L_8003ACC8, (unsigned int)L_8003AD2C, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003B5D8, (unsigned int)L_8003ACC8, (unsigned int)L_8003AB9C, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003AD6C, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8, (unsigned int)L_8003ACC8,
    (unsigned int)L_8003ACC8, (unsigned int)L_8003B0B0, (unsigned int)L_8003B180, (unsigned int)L_8003B5D8,
    (unsigned int)L_8003B214, (unsigned int)L_8003B5D8, (unsigned int)L_8003B5D8, (unsigned int)L_8003B2E8,
    (unsigned int)L_8003B4AC, (unsigned int)L_8003B5D8, (unsigned int)L_8003B584, (unsigned int)L_8003B590,
    (unsigned int)L_8003ACC8,
};
