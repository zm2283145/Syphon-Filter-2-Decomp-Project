#include "sf/recovered.h"

/* OBJ_VEH.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_veh_* section symbols. */

/* AUTHORED name: OBJ_VEH.BNR +0x0A34 (no SYPHON.MAP symbol). Sets flag 0x80 in byte +0x24; module-base (s7) relative callback pointer passed at +0x640. */
void OBJ_VEH_0A34(uint8_t *gobj)
{
    gobj[0x24] |= 0x80;
}

/* AUTHORED name: OBJ_VEH.BNR +0x0A48 (no SYPHON.MAP symbol). ObjectRemoveAndIgnoreBulletHoles wrapper; s7-relative callback pointer passed to ObjectHierarchialPartsProcessing at +0x5A0 and +0xE00. */
void OBJ_VEH_0A48(uint8_t *gobj)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    ObjectRemoveAndIgnoreBulletHoles(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EA4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1668; bal callers +0x1F84, +0x218C. */
int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EE8 (no SYPHON.MAP symbol). Same body as OBJ_HELI_16AC; bal callers +0x2068, +0x20E8. */
void OBJ_VEH_1EE8(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2120 (no SYPHON.MAP symbol). Same body as OBJ_HELI_18E4 (calls +0x1F2C); bal caller +0x2224. */
uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_VEH_1F2C(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_VEH_1F2C(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_VEH.BNR +0x08C4 (no SYPHON.MAP symbol). Sets the detail nibble of word +4 and shows the anim detail; bal caller +0xC18. */
void OBJ_VEH_08C4(uint8_t *gobj, int32_t level)
{
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    uint8_t *anim;
    *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | ((level << 8) & 0xF00);
    anim = *(uint8_t **)(gobj + 8);
    if (anim[10] & 8)
        EGSAnimShowDetailDef(anim);
}

/* AUTHORED name: OBJ_VEH.BNR +0x09C8 (no SYPHON.MAP symbol). Parts predicate by kind; s7-relative callback pointer passed at +0x598 and +0xDF8. */
int32_t OBJ_VEH_09C8(uint8_t *gobj, int32_t kind)
{
    int32_t result = 0;
    if (kind == 37 || kind == 44
        || ((kind == 32 || kind == 33)
            && *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x4A) == 0))
        result = 1;
    return result;
}

/* AUTHORED name: OBJ_VEH.BNR +0x1028 (no SYPHON.MAP symbol). Timer callback posting message 16; s7-relative pointer passed to SysExeTickQueueTimer at +0x10B4. */
void OBJ_VEH_1028(uint8_t *gobj)
{
    int32_t index;
    gobj[0] &= ~0x20;
    index = *(int16_t *)(gobj + 2);
    SysPostMessage(16, 2, index, index, 0, 0, 0, 0);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2214 (no SYPHON.MAP symbol). Same body as OBJ_HELI_19D8 (via +0x2120); bal callers +0x236C, +0x28C8. */
void OBJ_VEH_2214(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_VEH_2120(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x227C (no SYPHON.MAP symbol). Same body as OBJ_HELI_1A40 (via +0x2160); bal callers +0x23EC, +0x289C. */
void OBJ_VEH_227C(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2160(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_VEH_2160(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x2394 (no SYPHON.MAP symbol). Fire sound / particle stop by flags (calls +0x227C, +0x24C4); bal caller +0x3E0. */
void OBJ_VEH_2394(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void OBJ_VEH_227C(uint8_t *gobj);
    extern void OBJ_VEH_24C4(uint8_t *gobj);
    if (!(flags & 8)) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48) != -1)
            ObjectSmallFireSndStop(gobj);
        else
            OBJ_VEH_227C(gobj);
    } else
        OBJ_VEH_24C4(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2520 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1C08; bal caller +0x49C. */
void OBJ_VEH_2520(uint8_t *attacker, uint8_t *gobj)
{
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t D_8011F68C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    if (gNotKilledByMovingObject) {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            gNotKilledByMovingObject = 0;
            if (D_8011F68C)
                D_8011F68C = 2;
        }
        DamageGOBJDestroy(gobj, attacker, 18);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x0B1C (no SYPHON.MAP symbol). Destroys the vehicle when a point is within 640 units; bal callers +0xCA8, +0xCCC. */
void OBJ_VEH_0B1C(uint8_t *gobj, uint8_t *attacker, int32_t *point)
{
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    SfOffset4 position;
    int32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&position, point, &distance);
    if (distance < 641 && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
        DamageGOBJDestroy(gobj, attacker, 18);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2160 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1924 (via +0x1EA4); bal caller +0x228C. */
uint8_t OBJ_VEH_2160(uint8_t *gobj, int32_t mode)
{
    extern int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force);
    extern void ParticleFireHide(int16_t index);
    if (gobj[0] & 0x10) {
        int32_t count;
        int32_t i;
        gobj[0] &= ~0x10;
        count = OBJ_VEH_1EA4(gobj, mode);
        if (count != 0) {
            for (i = 1; i <= count; i++)
                ParticleFireHide((*(uint16_t *)(gobj + 2) & 0xFFF) | ((i & 0xF) << 12));
        } else
            ParticleFireHide(*(int16_t *)(gobj + 2));
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_VEH.BNR +0x22E4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1AA8 (via +0x2214, +0x2414); bal callers +0x2A8, +0x28D8. */
void OBJ_VEH_22E4(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void OBJ_VEH_2214(uint8_t *gobj);
    extern void OBJ_VEH_2414(uint8_t *gobj);
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
        if (index != -1) {
            uint8_t *fire = (uint8_t *)(uintptr_t)gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 0x18) + 8) = 1;
            fire[0x27] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else
            OBJ_VEH_2214(gobj);
    } else
        OBJ_VEH_2414(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2414 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1B58; bal callers +0x25C, +0x9B0, +0x237C. */
void OBJ_VEH_2414(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    if (index != -1) {
        int32_t position[3];
        int32_t *source = *(int32_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[index] + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleFireShow(*(uint16_t *)(gobj + 2) & 0xFFF, position, 0x4CC, 0);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x25A0 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1C88; bal callers +0x270C, +0x2730. */
void OBJ_VEH_25A0(uint8_t *gobj, int32_t *point, uint32_t range)
{
    extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right, uint32_t *output);
    extern uint8_t D_8011F68C;
    SfOffset4 position;
    uint32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(point, (int32_t *)&position, &distance);
    if (distance < range && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && !D_8011F68C)
        SysPostMessage(12, 4, 0x29A, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}

/* AUTHORED name: OBJ_VEH.BNR +0x0918 (no SYPHON.MAP symbol). Damage thirds to the detail nibble, fire via +0x2414 at state 1; bal callers +0x6A0, +0x7F4. */
void OBJ_VEH_0918(uint8_t *gobj)
{
    extern void OBJ_VEH_2414(uint8_t *gobj);
    uint8_t *damage = *(uint8_t **)(gobj + 0x18);
    int32_t max = *(int16_t *)(damage + 6);
    int32_t hits;
    int32_t third = max / 3;
    int32_t twothirds = max * 2 / 3;
    int32_t state;
    hits = *(int16_t *)(damage + 8);
    if (hits < third)
        state = 2;
    else
        state = hits < twothirds;
    if (state != (*(uint32_t *)(gobj + 4) & 0xF00) >> 8) {
        *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | (state << 8);
        if (state == 1)
            OBJ_VEH_2414(gobj);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x0A68 (no SYPHON.MAP symbol). Vehicle destroy callback (anim state for kinds 58/36); s7-relative callback pointer passed at +0xD70. */
void OBJ_VEH_0A68(uint8_t *gobj, int32_t attacker)
{
    extern void ObjectForceAnimDisplayState(uint8_t *gobj, int32_t state);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    uint8_t kind = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 0x2A];
    if (kind == 58 || kind == 36)
        ObjectForceAnimDisplayState(gobj, 0);
    DamageGOBJDestroy(gobj, attacker != -1 ? (uint8_t *)(uintptr_t)gGobjArray[attacker] : 0, 16);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1070 (no SYPHON.MAP symbol). On flag 4: anim display state, message 23, and queues the +0x1028 timer callback ($s7-relative pointer); bal callers +0x7D4, +0x1218. */
void OBJ_VEH_1070(uint8_t *gobj, uint32_t flags)
{
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    extern void OBJ_VEH_1028(uint8_t *gobj);
    int32_t index;
    if (flags & 4) {
        ObjectVehicleAnimDisplayState(gobj, 0);
        index = *(int16_t *)(gobj + 2);
        SysPostMessage(23, 2, index, index, 0, 0, 0, 0);
        SysExeTickQueueTimer(OBJ_VEH_1028, 4, gobj);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x1250 (no SYPHON.MAP symbol). Timer callback: stops the object's looping song; s7-relative pointer passed to SysExeTickQueueTimer at +0x1330, bal caller +0x620. */
void OBJ_VEH_1250(uint8_t *gobj)
{
    extern void ObjectGetSong(int32_t kind, int32_t sound, int32_t n, int32_t *bank, int32_t *song);
    extern int32_t snd_IsSoundALooper(SfAddress bank, int32_t song);
    extern void SysStopSong(int32_t bank, int32_t song);
    extern SfAddress mSndBankList[];
    int32_t bank;
    int32_t song;
    int32_t id;
    id = *(int16_t *)(gobj + 2);
    bank = -1;
    song = -1;
    ObjectGetSong(gameObjectsInfo[id * 76 + 0x2A], *(int16_t *)(gameObjectsInfo + id * 76 + 0x4A), 2, &bank, &song);
    if (bank != -1 && song != -1 && snd_IsSoundALooper(mSndBankList[bank], song))
        SysStopSong(bank, song);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1308 (no SYPHON.MAP symbol). Starts the ambient sound and queues the +0x1250 stop callback ($s7-relative pointer); bal caller +0x1728. */
void OBJ_VEH_1308(uint8_t *gobj, int32_t kind, int32_t sound)
{
    extern void ObjectStartAmbientSoundCheck(int32_t kind, int32_t sound, int32_t n, uint8_t *gobj, int32_t e);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    extern void OBJ_VEH_1250(uint8_t *gobj);
    ObjectStartAmbientSoundCheck(kind, sound, 2, gobj, 0);
    SysExeTickQueueTimer(OBJ_VEH_1250, 5, gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2668 (no SYPHON.MAP symbol); bal caller +0x27FC. */
void OBJ_VEH_2668(uint8_t *gobj, uint32_t range, int32_t extra)
{
    extern void particleFireMoveForObject(int16_t index, int32_t *position)
        __asm__("ParticleFireMove");
    extern void ParticleFireFade(int16_t index);
    extern void OBJ_VEH_1F2C(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_VEH_25A0(uint8_t *player, int32_t *point, uint32_t range);
    extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj,
                                     int16_t *volume, int16_t *pan);
    extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song,
                                      int16_t volume, int16_t pan);
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t *gPlayerInfo, *D_8012AAD0;
    int32_t position[3];
    int16_t volume, pan;
    int32_t *source;
    /* The sound path reuses the saved range register after the player checks. */
    register uint32_t savedRange __asm__("$17") = range;
    register int32_t scale __asm__("$17");
    register uint8_t *info __asm__("$3");
    register int32_t kind __asm__("$3");
    register int32_t *where __asm__("$5");
    register int32_t soundVolume __asm__("$2");

    (void)extra;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    kind = gobj[38];
    where = position;
    if (kind == 7)
        particleFireMoveForObject(*(int16_t *)(gobj + 2), where);
    else if (kind == 17)
        OBJ_VEH_1F2C(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        OBJ_VEH_25A0(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            OBJ_VEH_25A0(D_8012AAD0, position, savedRange);
    }
    info = *(uint8_t **)(gobj + 12);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        kind = gobj[38];
        if (kind == 7)
            ParticleFireFade(*(int16_t *)(gobj + 2));
        SysSoundGetSongVolPan(0, 16, gobj, &volume, &pan);
        soundVolume = volume;
        scale >>= 9;
        volume = soundVolume * scale >> 7;
        SysSoundPlaySongVolPan(0, 16, volume, pan);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x27D8 (no SYPHON.MAP symbol). Twin of OBJ_HELI_1EC0 (callees +0x2668/+0x227C/+0x2214/+0x22E4); bal caller +0x1D8. */
void OBJ_VEH_27D8(uint8_t *gobj, int32_t flags, uint8_t *done, uint32_t range, int32_t extra)
{
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void OBJ_VEH_2668(uint8_t *gobj, uint32_t range, int32_t extra);
    extern void OBJ_VEH_2214(uint8_t *gobj);
    extern void OBJ_VEH_227C(uint8_t *gobj);
    extern void OBJ_VEH_22E4(uint8_t *gobj, int32_t flags);
    OBJ_VEH_2668(gobj, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        if (gobj[0x26] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
            if (fire != -1) {
                uint8_t *flame = (uint8_t *)(uintptr_t)gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (gobj[0x26] == 0x11) {
            OBJ_VEH_227C(gobj);
        }
        if (gobj[0] & 0x40) {
            if (gobj[0x26] != 7)
                OBJ_VEH_2214(gobj);
            else
                OBJ_VEH_22E4(gobj, flags);
        }
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        *done = 1;
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x24C4 (no SYPHON.MAP symbol). Vehicle helper */
void OBJ_VEH_24C4(uint8_t *gobj)
{
    extern void sf_func_80070F80(int32_t id);
    int16_t id = *(int16_t *)(gobj + 2);
    if (*(int16_t *)(gameObjectsInfo + id * 76 + 0x48) != -1)
        sf_func_80070F80(id & 0xFFF);
}
