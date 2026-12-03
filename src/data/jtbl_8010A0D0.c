/* MAIN .rdata 0x8010A0D0-0x8010A274 (420 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8003D62C[];
extern char L_8003D638[];
extern char L_8003D650[];
extern char L_8003D6C0[];
extern char L_8003D820[];
extern char L_8003D878[];
extern char L_8003DAB8[];

/* referenced by the switch at 0x8003D614 (in or after PlayerOpenDoorCASAnimCB) */
const unsigned int jtbl_8010A0D0[105] = {
    (unsigned int)L_8003D650, (unsigned int)L_8003D62C, (unsigned int)L_8003D62C, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003D62C, (unsigned int)L_8003D638, (unsigned int)L_8003D638,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003D638, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003D638, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003D62C,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003D6C0, (unsigned int)L_8003D820, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8, (unsigned int)L_8003DAB8,
    (unsigned int)L_8003D878,
};
