/* MAIN .rdata 0x8010A9A4-0x8010AA04 (96 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8008819C[];
extern char L_800887CC[];
extern char L_8008889C[];
extern char L_800889BC[];
extern char L_80088A18[];
extern char L_80088AD0[];
extern char L_80088B3C[];
extern char L_80088BA4[];
extern char L_80088C08[];
extern char L_80088C70[];
extern char L_80088CA0[];
extern char L_80088CE4[];
extern char L_80088D18[];
extern char L_80088D20[];
extern char L_80088EF0[];
extern char L_80089084[];
extern char L_80089158[];
extern char L_800891EC[];

/* referenced by the switch at 0x80088184 (in or after iDamageShowParticleGlassSpark) */
const unsigned int jtbl_8010A9A4[24] = {
    (unsigned int)L_8008819C, (unsigned int)L_800889BC, (unsigned int)L_80088B3C, (unsigned int)L_8008889C,
    (unsigned int)L_80088D20, (unsigned int)L_80088EF0, (unsigned int)L_800889BC, (unsigned int)L_800889BC,
    (unsigned int)L_800891EC, (unsigned int)L_80089084, (unsigned int)L_80088A18, (unsigned int)L_80088C08,
    (unsigned int)L_80088AD0, (unsigned int)L_80088A18, (unsigned int)L_800889BC, (unsigned int)L_80088C70,
    (unsigned int)L_80088D18, (unsigned int)L_80088CA0, (unsigned int)L_80088BA4, (unsigned int)L_80088AD0,
    (unsigned int)L_80089158, (unsigned int)L_80088B3C, (unsigned int)L_800887CC, (unsigned int)L_80088CE4,
};
