/* MAIN .rdata 0x8010A058-0x8010A0CC (116 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8003CAB8[];
extern char L_8003CAF0[];
extern char L_8003CB40[];
extern char L_8003CB58[];
extern char L_8003CB70[];
extern char L_8003CBB8[];
extern char L_8003CC08[];
extern char L_8003CC20[];
extern char L_8003CC68[];
extern char L_8003CC80[];

/* referenced by the switch at 0x8003CAA0 (in or after PlayerOpenDoorCASAnimCB) */
const unsigned int jtbl_8010A058[29] = {
    (unsigned int)L_8003CB40, (unsigned int)L_8003CB58, (unsigned int)L_8003CB70, (unsigned int)L_8003CBB8,
    (unsigned int)L_8003CC08, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80,
    (unsigned int)L_8003CC80, (unsigned int)L_8003CAB8, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80,
    (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC20,
    (unsigned int)L_8003CC68, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80,
    (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80,
    (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80, (unsigned int)L_8003CC80,
    (unsigned int)L_8003CAF0,
};
