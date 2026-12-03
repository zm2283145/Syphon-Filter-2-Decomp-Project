/* MAIN .rdata 0x801090B0-0x801090EC (60 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8002BA40[];
extern char L_8002BAA4[];
extern char L_8002BAB4[];
extern char L_8002BB50[];
extern char L_8002BC0C[];
extern char L_8002BC28[];

/* referenced by the switch at 0x8002BA28 (in or after RestoreIRMode) */
const unsigned int jtbl_801090B0[15] = {
    (unsigned int)L_8002BA40, (unsigned int)L_8002BC28, (unsigned int)L_8002BC28, (unsigned int)L_8002BAA4,
    (unsigned int)L_8002BB50, (unsigned int)L_8002BC28, (unsigned int)L_8002BC28, (unsigned int)L_8002BC0C,
    (unsigned int)L_8002BC28, (unsigned int)L_8002BC28, (unsigned int)L_8002BC28, (unsigned int)L_8002BAB4,
    (unsigned int)L_8002BAB4, (unsigned int)L_8002BC28, (unsigned int)L_8002BC28,
};
