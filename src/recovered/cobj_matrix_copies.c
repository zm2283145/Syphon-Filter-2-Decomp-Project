#include "sf/recovered.h"

/* Static duplicate of SYPHON.MAP MATRIX_180_AROUND_Y (header copy compiled into the collision code); suffix authored. */
void MATRIX_180_AROUND_Y_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[1][0];
    m[4] = v[1][1];
    m[7] = v[1][2];
    m[2] = v[2][0];
    m[5] = v[2][1];
    m[8] = v[2][2];
}

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}
