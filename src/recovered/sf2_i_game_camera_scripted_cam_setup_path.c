#include "sf/recovered.h"

/* iGameCameraScriptedCamSetupPath: SYPHON.MAP name (port of SF3 main-a; SF2 camera offsets are 76 lower). Builds the
 * scripted camera's position spline (cam+5436) from the source gobj's path (cam+5428) and, when the look-at object
 * (cam+5432) is a class 0x4D object, its look-at spline (cam+6420); short paths (< 48 time units) collapse to a single
 * point. */
void iGameCameraScriptedCamSetupPath(uint8_t *cam, uint8_t flags, uint8_t fixup, int32_t mode)
{
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t flag);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *player, uint8_t *source, uint8_t *target,
                                                              int32_t flags);
    extern void iGameCameraScriptedCamGetPathFromGobj(uint8_t *gobj, int32_t flags, int32_t *points, int32_t *count,
                                                      int32_t *time);
    extern void iGameCameraScriptedCamCreateSplineFromPath(int32_t *points, int32_t count, uint8_t *spline,
                                                           int32_t *spline_count);
    extern int32_t iGameCameraScriptedCamRecordTimeAtSplinePoints_l(uint8_t *spline, uint8_t *other, int32_t count,
                                                                    int32_t time)
        __asm__("iGameCameraScriptedCamRecordTimeAtSplinePoints");
    uint8_t *rec = cam + 5428;
    uint8_t *pos_spline = cam + 5436;
    uint8_t *target = *(uint8_t **)(cam + 5432);
    uint8_t *look_spline = cam + 6420;
    uint8_t *source = *(uint8_t **)(cam + 5428);
    uint8_t look = gameObjectsInfo[*(int16_t *)(target + 2) * 76 + 42] == 0x4D;
    int32_t points[34];
    int32_t count;
    int32_t time;
    int32_t pos_count;
    int32_t look_time;
    int32_t look_count;

    if (fixup && look) {
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
        iGameCameraFixUpLastPathPointOfScriptedCamera(gPlayerInfo_gobj, source, target, flags);
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    }
    iGameCameraScriptedCamGetPathFromGobj(source, flags, points, &count, &time);
    iGameCameraScriptedCamCreateSplineFromPath(points, count, pos_spline, &pos_count);
    if (look) {
        iGameCameraScriptedCamGetPathFromGobj(target, flags, points, &count, &look_time);
        iGameCameraScriptedCamCreateSplineFromPath(points, count, look_spline, &look_count);
    }
    if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(pos_spline, look_spline, pos_count, time) < 48 && look) {
        iGameCameraScriptedCamCollapsePathToSinglePoint(pos_spline, pos_count);
        if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(look_spline, pos_spline, look_count, time) < 48)
            iGameCameraScriptedCamCollapsePathToSinglePoint(look_spline, look_count);
        rec[1976] = 1;
    } else {
        rec[1976] = 0;
    }
    {
        int32_t t = time;
        int32_t c = pos_count;
        *(int16_t *)(rec + 1982) = mode;
        *(int16_t *)(rec + 1984) = 0;
        *(int16_t *)(rec + 1986) = 0;
        *(int16_t *)(rec + 1978) = t;
        *(int16_t *)(rec + 1980) = c;
    }
}
