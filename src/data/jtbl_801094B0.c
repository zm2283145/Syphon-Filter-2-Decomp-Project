/* MAIN .rdata 0x801094B0-0x80109558 (168 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80038E44[];
extern char L_80039254[];
extern char L_80039574[];
extern char L_80039594[];
extern char L_800395E8[];
extern char L_8003972C[];

/* referenced by the switch at 0x80038E2C (in or after iGameCameraScriptedCamCollapsePathToSinglePoint) */
const unsigned int jtbl_801094B0[42] = {
    (unsigned int)L_800395E8, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_80039254,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_80038E44, (unsigned int)L_80039574,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C, (unsigned int)L_8003972C,
    (unsigned int)L_8003972C, (unsigned int)L_80039594,
};
