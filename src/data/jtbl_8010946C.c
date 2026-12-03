/* MAIN .rdata 0x8010946C-0x80109480 (20 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80036724[];
extern char L_80036794[];
extern char L_800367B4[];
extern char L_800367D0[];
extern char L_80036844[];

/* referenced by the switch at 0x8003670C (in or after GameCameraCurrentModeGetDefaultPitchAngle) */
const unsigned int jtbl_8010946C[5] = {
    (unsigned int)L_80036724, (unsigned int)L_80036794, (unsigned int)L_800367B4, (unsigned int)L_800367D0,
    (unsigned int)L_80036844,
};
