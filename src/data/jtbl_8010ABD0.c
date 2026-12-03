/* MAIN .rdata 0x8010ABD0-0x8010AC10 (64 bytes): 2 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800A4E40[];
extern char L_800A4E84[];
extern char L_800A4EB4[];
extern char L_800A4EE4[];
extern char L_800A4F14[];
extern char L_800A4F3C[];
extern char L_800A4FAC[];
extern char L_800A5024[];
extern char L_800A5054[];
extern char L_800A5084[];
extern char L_800A50B4[];
extern char L_800A50F0[];
extern char L_800A52F0[];

/* referenced by the switch at 0x800A4E28 (in or after FlushStreamRequests) */
const unsigned int jtbl_8010ABD0[8] = {
    (unsigned int)L_800A4EB4, (unsigned int)L_800A4EE4, (unsigned int)L_800A4E40, (unsigned int)L_800A4E84,
    (unsigned int)L_800A52F0, (unsigned int)L_800A4F14, (unsigned int)L_800A4F3C, (unsigned int)L_800A4E40,
};

/* referenced by the switch at 0x800A4F94 (in or after FlushStreamRequests) */
const unsigned int jtbl_8010ABF0[8] = {
    (unsigned int)L_800A5054, (unsigned int)L_800A5084, (unsigned int)L_800A4FAC, (unsigned int)L_800A5024,
    (unsigned int)L_800A52F0, (unsigned int)L_800A50B4, (unsigned int)L_800A50F0, (unsigned int)L_800A4FAC,
};
