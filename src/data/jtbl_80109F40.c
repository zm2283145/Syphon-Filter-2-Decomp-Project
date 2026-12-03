/* MAIN .rdata 0x80109F40-0x8010A054 (276 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8003C4C4[];
extern char L_8003C4D8[];
extern char L_8003C4EC[];
extern char L_8003C500[];
extern char L_8003C53C[];
extern char L_8003C578[];
extern char L_8003C590[];

/* referenced by the switch at 0x8003C4AC (in or after PlayerEdgeGrabWithLeftHand) */
const unsigned int jtbl_80109F40[69] = {
    (unsigned int)L_8003C4C4, (unsigned int)L_8003C4D8, (unsigned int)L_8003C4EC, (unsigned int)L_8003C578,
    (unsigned int)L_8003C500, (unsigned int)L_8003C53C, (unsigned int)L_8003C578, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590, (unsigned int)L_8003C590,
    (unsigned int)L_8003C4EC,
};
