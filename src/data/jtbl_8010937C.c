/* MAIN .rdata 0x8010937C-0x801093EC (112 bytes): 3 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_8002EBDC[];
extern char L_8002EBE4[];
extern char L_8002EBEC[];
extern char L_8002EC04[];
extern char L_8002EC1C[];
extern char L_8002EC34[];
extern char L_8002EC4C[];
extern char L_8002EC64[];
extern char L_8002ECE8[];
extern char L_8002EDE8[];
extern char L_8002EDF8[];
extern char L_8002EE24[];
extern char L_8002EE50[];
extern char L_8002EE7C[];
extern char L_8002EEA8[];
extern char L_8002EEBC[];

/* referenced by the switch at 0x8002EBC4 (in or after CameraDisplay) */
const unsigned int jtbl_8010937C[8] = {
    (unsigned int)L_8002EBDC, (unsigned int)L_8002EBE4, (unsigned int)L_8002EBEC, (unsigned int)L_8002EC04,
    (unsigned int)L_8002EC1C, (unsigned int)L_8002EC34, (unsigned int)L_8002EC4C, (unsigned int)L_8002EC64,
};

/* referenced by the switch at 0x8002ECD0 (in or after CameraDisplay) */
const unsigned int jtbl_8010939C[10] = {
    (unsigned int)L_8002EDE8, (unsigned int)L_8002EDF8, (unsigned int)L_8002EE24, (unsigned int)L_8002EE50,
    (unsigned int)L_8002ECE8, (unsigned int)L_8002ECE8, (unsigned int)L_8002ECE8, (unsigned int)L_8002EE7C,
    (unsigned int)L_8002ECE8, (unsigned int)L_8002EEA8,
};

/* referenced by the switch at 0x8002EDD0 (in or after CameraDisplay) */
const unsigned int jtbl_801093C4[10] = {
    (unsigned int)L_8002EDE8, (unsigned int)L_8002EDF8, (unsigned int)L_8002EE24, (unsigned int)L_8002EE50,
    (unsigned int)L_8002EEBC, (unsigned int)L_8002EEBC, (unsigned int)L_8002EEBC, (unsigned int)L_8002EE7C,
    (unsigned int)L_8002EEBC, (unsigned int)L_8002EEA8,
};
