/* MAIN .rdata 0x8010AD98-0x8010B290 (1272 bytes): 3 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800A8990[];
extern char L_800A89AC[];
extern char L_800A89C8[];
extern char L_800A89E4[];
extern char L_800A89F0[];
extern char L_800A89FC[];
extern char L_800A8A08[];
extern char L_800A8A14[];
extern char L_800A8A20[];
extern char L_800A8A2C[];
extern char L_800A8A38[];
extern char L_800A8A44[];
extern char L_800A8A50[];
extern char L_800A8A5C[];
extern char L_800A8A68[];
extern char L_800A8A74[];
extern char L_800A8A80[];
extern char L_800A8A8C[];
extern char L_800A8AE4[];
extern char L_800A8B00[];
extern char L_800A8B1C[];
extern char L_800A8B38[];
extern char L_800A8B44[];
extern char L_800A8B50[];
extern char L_800A8B5C[];
extern char L_800A8B68[];
extern char L_800A8B74[];
extern char L_800A8B80[];
extern char L_800A8B8C[];
extern char L_800A8B98[];
extern char L_800A8BA4[];
extern char L_800A8C5C[];
extern char L_800A8C68[];
extern char L_800A8C74[];
extern char L_800A8C84[];
extern char L_800A8CF0[];
extern char L_800A8D00[];
extern char L_800A8D10[];
extern char L_800A8D50[];
extern char L_800A8DB8[];
extern char L_800A8DBC[];

/* referenced by the switch at 0x800A8978 (in or after iTextDeleteString) */
const unsigned int jtbl_8010AD98[144] = {
    (unsigned int)L_800A89FC, (unsigned int)L_800A8A38, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A2C, (unsigned int)L_800A8A50,
    (unsigned int)L_800A8A5C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A20,
    (unsigned int)L_800A8A44, (unsigned int)L_800A8A08, (unsigned int)L_800A8A14, (unsigned int)L_800A89C8,
    (unsigned int)L_800A89C8, (unsigned int)L_800A89C8, (unsigned int)L_800A89C8, (unsigned int)L_800A89C8,
    (unsigned int)L_800A89C8, (unsigned int)L_800A89C8, (unsigned int)L_800A89C8, (unsigned int)L_800A89C8,
    (unsigned int)L_800A89C8, (unsigned int)L_800A89E4, (unsigned int)L_800A8A68, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A89F0, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A89AC,
    (unsigned int)L_800A89AC, (unsigned int)L_800A89AC, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A80, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8990,
    (unsigned int)L_800A8990, (unsigned int)L_800A8990, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C,
    (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A8C, (unsigned int)L_800A8A74,
};

/* referenced by the switch at 0x800A8ACC (in or after iTextDeleteString) */
const unsigned int jtbl_8010AFD8[90] = {
    (unsigned int)L_800A8B50, (unsigned int)L_800A8B80, (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4, (unsigned int)L_800A8B74, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4, (unsigned int)L_800A8B68,
    (unsigned int)L_800A8B8C, (unsigned int)L_800A8B5C, (unsigned int)L_800A8BA4, (unsigned int)L_800A8B1C,
    (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C,
    (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C, (unsigned int)L_800A8B1C,
    (unsigned int)L_800A8B1C, (unsigned int)L_800A8B38, (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4, (unsigned int)L_800A8B44, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8B00,
    (unsigned int)L_800A8B00, (unsigned int)L_800A8B00, (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8BA4, (unsigned int)L_800A8BA4, (unsigned int)L_800A8B98, (unsigned int)L_800A8BA4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
    (unsigned int)L_800A8AE4, (unsigned int)L_800A8AE4,
};

/* referenced by the switch at 0x800A8C44 (in or after iTextDeleteString) */
const unsigned int jtbl_8010B140[84] = {
    (unsigned int)L_800A8DB8, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8C74, (unsigned int)L_800A8C5C,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8D10,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8C74, (unsigned int)L_800A8DBC,
    (unsigned int)L_800A8DBC, (unsigned int)L_800A8D50, (unsigned int)L_800A8C84, (unsigned int)L_800A8D00,
    (unsigned int)L_800A8C68, (unsigned int)L_800A8DBC, (unsigned int)L_800A8DBC, (unsigned int)L_800A8CF0,
};
