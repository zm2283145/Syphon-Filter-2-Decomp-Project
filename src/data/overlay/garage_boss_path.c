/* Node records include the trailing byte of compiler padding in their
 * twelve-byte stride. The initial path is replaced during the encounter. */
typedef struct {
    short x, y, z;
    unsigned char flags[2];
    signed char links[3];
} GaragePathNode;
GaragePathNode slumsBossPath[2] = {
    {0, 0, 0, {0, 0}, {0, -1, -1}},
    {0, 0, 0, {0, 1}, {0, -1, -1}}
};
