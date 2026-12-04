#include "sf/recovered.h"

/* TargetViewConeCheck: SYPHON.MAP name. Returns 1 when target lies inside the yaw cone (fov) of dir seen from eye and
 * within range, 2 for a wider close-range lock (players with weapon class 1 or within 640 units, inside 90 degrees),
 * 0 otherwise; a player holding a class-2 (scoped) weapon outside free-look also needs the pitch inside the cone.
 * Ported from SF3 main-a's match (SF2 weapon index at mode +204, weapon class in gWeaponInfo +12, free-look +1352). */

int TargetViewConeCheck(int id, int32_t *eye, int32_t *dir, int range, int fov, int32_t *target)
{
    typedef struct { int32_t vx, vy, vz, pad; } TvcVec4;
    
    typedef struct {
        int32_t dirYaw;
        int32_t targetYaw;
        int32_t yawDiff;
        int32_t dirPitch;
        int32_t targetPitch;
        int32_t pitchDiff;
    } TvcConeAngles;
    typedef struct { uint8_t pad[12]; uint32_t lo : 27; uint32_t type : 3; uint32_t hi : 2; uint8_t pad2[20]; } WeaponInfo36;
    extern WeaponInfo36 gWeaponInfo[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int ratan2(int y, int x);
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(TvcVec4 *v, int32_t *angle);
    int32_t dist[2];
    TvcVec4 d;
    TvcConeAngles a;
    int result = 0;
    uint8_t visible = 1;
    uint8_t *gobj;
    uint8_t *mi;
    int adiff;

    EGSGeometry_GetFuzzyDistancePoint2Point(eye, target, dist);
    if (dist[0] < range) {
        gobj = (uint8_t *)gGobjArray[id];
        *(int32_t *)((uint8_t *)&a + 0) = ratan2(dir[0], dir[2]);
        d.vx = ((TvcVec4 *)target)->vx - ((TvcVec4 *)eye)->vx;
        d.vy = ((TvcVec4 *)target)->vy - ((TvcVec4 *)eye)->vy;
        d.vz = ((TvcVec4 *)target)->vz - ((TvcVec4 *)eye)->vz;
        a.targetYaw = ratan2(d.vx, d.vz);
        a.yawDiff = (a.targetYaw - a.dirYaw) & 0xFFF;
        if (a.yawDiff > 2048)
            a.yawDiff -= 4096;
        if ((gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0])
            || (mi = *(uint8_t **)(gobj + 32), gWeaponInfo[*(int32_t *)(mi + 204)].type == 2 && mi[1352] == 0)) {
            {
                EGSGeometryINT_VectorGetAngleFromXZPlane((TvcVec4 *)dir, &a.dirPitch);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &a.targetPitch);
                {
                    int32_t dp = a.dirPitch;
                    int32_t tp = a.targetPitch;
                    a.pitchDiff = (tp - dp) & 0xFFF;
                }
                if (a.pitchDiff > 2048)
                    a.pitchDiff -= 4096;
                if ((a.pitchDiff < 0 ? -a.pitchDiff : a.pitchDiff) > (fov >> 1))
                    visible = 0;
            }
        }
        adiff = __builtin_abs(a.yawDiff);
        if (adiff <= (fov >> 1)) {
            result = 1;
        } else if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0]) {
            if (gWeaponInfo[*(int32_t *)(*(uint8_t **)(gobj + 32) + 204)].type == 1 || dist[0] <= 640) {
                if (adiff <= 1024)
                    result = 2;
            }
        }
    }
    if (!visible)
        result = 0;
    return result;
}
