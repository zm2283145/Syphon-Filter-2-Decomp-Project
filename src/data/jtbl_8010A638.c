/* MAIN .rdata 0x8010A638-0x8010A6D4 (156 bytes): 2 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8005C770[];
extern char L_8005C778[];
extern char L_8005C780[];
extern char L_8005FD70[];
extern char L_8005FDD4[];
extern char L_8005FE4C[];
extern char L_8005FEAC[];

/* referenced by the switch at 0x8005C758 (in or after iModifyTargetAnimateFactor) */
const unsigned int jtbl_8010A638[14] = {
    (unsigned int)L_8005C780, (unsigned int)L_8005C780, (unsigned int)L_8005C780, (unsigned int)L_8005C780,
    (unsigned int)L_8005C770, (unsigned int)L_8005C780, (unsigned int)L_8005C778, (unsigned int)L_8005C780,
    (unsigned int)L_8005C780, (unsigned int)L_8005C780, (unsigned int)L_8005C780, (unsigned int)L_8005C780,
    (unsigned int)L_8005C780, (unsigned int)L_8005C780,
};

/* referenced by the switch at 0x8005FD58 (in or after iModifyAnimateFactor) */
const unsigned int jtbl_8010A670[25] = {
    (unsigned int)L_8005FEAC, (unsigned int)L_8005FEAC, (unsigned int)L_8005FE4C, (unsigned int)L_8005FE4C,
    (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4,
    (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4,
    (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4,
    (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4, (unsigned int)L_8005FDD4,
    (unsigned int)L_8005FD70, (unsigned int)L_8005FD70, (unsigned int)L_8005FD70, (unsigned int)L_8005FD70,
    (unsigned int)L_8005FD70,
};
