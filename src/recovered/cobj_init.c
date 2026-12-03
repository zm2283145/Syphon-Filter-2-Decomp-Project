/* CobjInit (SYPHON.MAP): builds the collision-info free list, clears the two dummy sectors, wires the
 * vertex/normal pointers of tempAnimFace/losAnimFace and resets every terrain sector's collision state. */
#include "sf/recovered.h"

int32_t CobjInit(void)
{
    typedef struct SfCiInfo { uint8_t data_00[20]; } SfCiInfo;
    typedef struct SfCiSector {
        SfAddress w_00;
        uint8_t pad_04[0x10];
        SfAddress w_14;
        uint8_t b_18;
        uint8_t b_19;
        uint8_t b_1a;
        uint8_t b_1b;
        uint8_t b_1c;
        uint8_t pad_1d[3];
        int32_t w_20;
        int32_t w_24;
        int32_t list_28[5];
        int32_t w_3c;
    } SfCiSector;
    typedef struct SfCiFace {
        uint8_t pad_00[8];
        int16_t *normal_08;
        int16_t normal_0c[4];
        int32_t count_14;
        int16_t *verts_18[4];
    } SfCiFace;
    extern SfCiInfo mCobjInfoAllocation[];
    extern uint8_t *mCobjInfoUnusedList;
    extern SfCiSector gCobjDummySector_RotBox;
    extern SfCiSector gCobjDummySector_Gobj;
    extern SfCiFace tempAnimFace;
    extern SfCiFace losAnimFace;
    extern int16_t tempAnimFaceVertices[4][4];
    extern SfCiSector *gTerrSector;
    extern int32_t gTerrSectorCount;
    int32_t iCobjInfoAdd(uint8_t *info, uint8_t **list);
    int32_t i;
    int32_t j;

    mCobjInfoUnusedList = 0;
    for (i = 1; i < 115; i++) {
        iCobjInfoAdd(mCobjInfoAllocation[i].data_00, &mCobjInfoUnusedList);
    }
    gCobjDummySector_RotBox.w_00 = 0;
    gCobjDummySector_RotBox.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_RotBox.list_28[i] = 0;
    }
    gCobjDummySector_Gobj.w_00 = 0;
    gCobjDummySector_Gobj.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_Gobj.list_28[i] = 0;
    }
    tempAnimFace.verts_18[0] = tempAnimFaceVertices[0];
    tempAnimFace.verts_18[1] = tempAnimFaceVertices[1];
    tempAnimFace.verts_18[2] = tempAnimFaceVertices[2];
    tempAnimFace.verts_18[3] = tempAnimFaceVertices[3];
    tempAnimFace.normal_08 = tempAnimFace.normal_0c;
    losAnimFace.normal_08 = losAnimFace.normal_0c;
    for (i = 0; i < gTerrSectorCount; i++) {
        gTerrSector[i].w_14 = gTerrSector[i].w_00;
        gTerrSector[i].b_18 = 3;
        gTerrSector[i].b_19 = 1;
        gTerrSector[i].b_1a = 0;
        gTerrSector[i].b_1b = 0;
        gTerrSector[i].w_20 = 0;
        gTerrSector[i].b_1c = 0;
        gTerrSector[i].w_24 = 0;
        for (j = 4; j >= 0; j--) {
            gTerrSector[i].list_28[j] = 0;
        }
    }
    return 1;
}
