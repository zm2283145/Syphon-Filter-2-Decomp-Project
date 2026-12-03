/* MAIN .rdata 0x8010A880-0x8010A8A4 (36 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8007DDB0[];
extern char L_8007DE40[];
extern char L_8007DE68[];
extern char L_8007DEB0[];
extern char L_8007DF64[];
extern char L_8007E078[];
extern char L_8007E088[];
extern char L_8007E0AC[];
extern char L_8007E1A8[];

/* referenced by the switch at 0x8007DD98 (in or after doPointAction) */
const unsigned int jtbl_8010A880[9] = {
    (unsigned int)L_8007DDB0, (unsigned int)L_8007DE40, (unsigned int)L_8007DF64, (unsigned int)L_8007E078,
    (unsigned int)L_8007E088, (unsigned int)L_8007E1A8, (unsigned int)L_8007DE68, (unsigned int)L_8007DEB0,
    (unsigned int)L_8007E0AC,
};
