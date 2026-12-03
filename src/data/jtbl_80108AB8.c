/* MAIN .rdata 0x80108AB8-0x80108AF0 (56 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80029920[];
extern char L_8002995C[];
extern char L_800299F8[];
extern char L_80029A48[];
extern char L_80029AAC[];
extern char L_80029B1C[];
extern char L_80029D84[];
extern char L_80029DD8[];
extern char L_80029E3C[];
extern char L_80029E54[];

/* referenced by the switch at 0x80029908 (in or after EGSQuatFromAngleAxis) */
const unsigned int jtbl_80108AB8[14] = {
    (unsigned int)L_8002995C, (unsigned int)L_80029E54, (unsigned int)L_80029E54, (unsigned int)L_80029920,
    (unsigned int)L_80029A48, (unsigned int)L_8002995C, (unsigned int)L_80029E54, (unsigned int)L_80029AAC,
    (unsigned int)L_80029B1C, (unsigned int)L_80029D84, (unsigned int)L_80029DD8, (unsigned int)L_800299F8,
    (unsigned int)L_800299F8, (unsigned int)L_80029E3C,
};
