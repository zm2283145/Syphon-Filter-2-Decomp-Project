/* MAIN .rdata 0x8010A8A8-0x8010A944 (156 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800824B8[];
extern char L_80082510[];
extern char L_8008255C[];
extern char L_8008289C[];
extern char L_800828C8[];
extern char L_800828F4[];
extern char L_80082958[];
extern char L_80082B44[];
extern char L_80082E74[];
extern char L_80082E7C[];

/* referenced by the switch at 0x800824A0 (in or after NPCEnableGenerator) */
const unsigned int jtbl_8010A8A8[39] = {
    (unsigned int)L_80082E74, (unsigned int)L_80082E7C, (unsigned int)L_8008289C, (unsigned int)L_800828C8,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_800824B8,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082510, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_8008255C, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C,
    (unsigned int)L_800828F4, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C, (unsigned int)L_80082E7C,
    (unsigned int)L_80082E7C, (unsigned int)L_80082958, (unsigned int)L_80082B44,
};
