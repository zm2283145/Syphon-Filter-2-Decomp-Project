/* Peek parameters, XA scream tables, direction vector and excitement table.
 * Retail .data 0x80115044-0x801150FC. peek, xDir, mExciteLevelModTable and cdError are
 * placed by unchanged prototype bytes; the three mXA*Scream tables follow the prototype
 * order with sizes assumed (20 bytes each); D_801150A0 holds the remaining retail bytes
 * before xDir (authored name). */

int peek[8] = {
    2621460, 393247, 1376256, 32766, 6, 0, 393216, 0,
};

short mXAMaleFireScream[10] = {
    57, 96, 66, 113, 107, 214, 83, 164, 62, 109,
};

short mXAFemaleFireScream[10] = {
    93, 185, 155, 299, 156, 300, 94, 186, 95, 187,
};

short mXAMaleDeathFallScream[10] = {
    90, 175, 112, 224, 118, 244, 157, 301, 101, 207,
};

signed char D_801150A0[24] = {
    75, -121, -61, -1, 11, 12, 14, 13, 5, 6, 14, 13, 5, 6, 3, 4,
    11, 12, 9, 10, 14, 13, 0, 0,
};

int xDir[4] = {
    4096, 0, 0, 0,
};

int mExciteLevelModTable[3] = {
    101058058, 419495946, 1657635,
};

int cdError[10] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0,
};
