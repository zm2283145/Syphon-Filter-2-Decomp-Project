#include "sf/recovered.h"

/* Claude MAIN matcher round 21: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iMovementGobjTurn: turns a non-player character toward its controller's desired direction: skips type 6, hands players to JoystickGobjTurn, otherwise takes ratan2 of the wanted x/z, wraps the delta to +-0x800, scales it by the turn speed chosen from the controller modes (0 when frozen, mode pair 6/9/10 or type 9) and adds it to the gobj angular velocity y. Fresh C; the ratan2 result is stored through a scalar int32 pointer into the 8-byte stack pair and the type pointer is read through a struct type, so the scheduler may move that load above the store (gcc 2.7 alias rule: struct-varying vs scalar-fixed) */
void iMovementGobjTurn(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define SF_TURN_MODE(m) ((m) == 6 || (m) == 9 || (m) == 10)
    typedef struct SfTurnVec { int32_t x, y, z, pad; } SfTurnVec;
    typedef struct SfTurnGobj { uint8_t pad[16]; uint8_t *type; } SfTurnGobj;
    extern uint8_t *sfTurnPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfTurnPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfJoystickTurn(uint8_t *gobj, SfTurnVec *dir) __asm__("JoystickGobjTurn");
    uint8_t *ctl;
    SfTurnVec dir;
    SfTurnVec rot;
    struct { int32_t ang, delta; } r;
    SfTurnVec d;
    SfTurnVec t;
    int32_t speed;
    int32_t cur;

    ctl = *(uint8_t **)(*(uint8_t **)(gobj + 0xc) + 0x158);
    if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xc) + 0x154) & 0x82) == 2 || BIT_ARRAY_TEST(*(uint8_t **)(gobj + 0x10), 0x20)) {
        if ((*(uint8_t **)(gobj + 0x10))[0xc] == 6)
            return;
        if (gobj == sfTurnPlayer1 || gobj == sfTurnPlayer2) {
            sfJoystickTurn(gobj, &dir);
            return;
        }
        dir = *(SfTurnVec *)(ctl + 8);
        if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
            rot = *(SfTurnVec *)(*(uint8_t **)(gobj + 0xc) + 0x80);
            cur = rot.y;
            *(int32_t *)&r = ratan2(dir.x, dir.z); /* scalar store: lets the gobj->type load move above it (sched alias rule) */
            if (BIT_ARRAY_TEST(((SfTurnGobj *)gobj)->type, 0x1a))
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && !SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = 0;
            else if ((*(uint8_t **)(gobj + 0x10))[0xc] == 9)
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = *(int32_t *)ctl;
            else
                speed = *(int32_t *)(ctl + 4);
            r.delta = (r.ang - cur) & 0xfff;
            if (r.delta > 0x800)
                r.delta -= 0x1000;
            r.delta = speed * r.delta;
            memset(&t, 0, sizeof(t));
            t.x = 0;
            t.y = r.delta;
            t.z = 0;
            d = t;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf0) += d.x;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf4) += d.y;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf8) += d.z;
        }
    }
#undef BIT_ARRAY_TEST
#undef SF_TURN_MODE
}

/* ObjectSetSectorLighting: for the light sector of a terrain sector with a light array, re-applies the light of every state-4 object in gGobjArray: objects with flag bits 0x12 are skipped unless +0x27 bit 1 is set, plain bit-1 objects get bit 1 cleared, and each object's light reference (gameObjectsInfo +0x30, skipped when -1) is re-lit with EGSDisplaySectorLight or, for animated light types 52..54, killed with EGSDisplayKillAnimatedLight; returns 9. Port of SF3 claude/sf3-match-main 5627b44 (object_set_sector_lighting.c, SF1 round-4 form) unchanged except the gLevelGameObjCount declaration */
int32_t ObjectSetSectorLighting(int32_t sector)
{
    typedef struct SfSlDisplay {
        uint8_t pad00[32];
        int32_t lightSector;
    } SfSlDisplay;
    typedef struct SfSlModel {
        uint8_t pad00[16];
        SfSlDisplay *display;
    } SfSlModel;
    typedef struct SfSlSector {
        SfSlModel *model;
        uint8_t pad04[60];
    } SfSlSector;
    typedef struct SfSlObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } s;
        } h;
        uint8_t pad04[34];
        uint8_t state;
        uint8_t flags27;
    } SfSlObj;
    typedef struct SfSlInfo {
        uint8_t pad00[42];
        uint8_t type;
        uint8_t pad2B[5];
        int32_t refId;
        uint8_t pad34[24];
    } SfSlInfo;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern int32_t gLevelGameObjCount;
    extern int32_t EGSDisplayGetSectorLightArray(int32_t sector);
    extern void EGSDisplaySectorLight(int32_t sector, int32_t light, int32_t on);
    extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t light);
    extern SfSlInfo *sfSlInfos __asm__("gameObjectsInfo");
    extern SfSlObj **sfSlGobjs __asm__("gGobjArray");
    SfSlSector *ts;
    int32_t lightSector;
    int32_t i;
    SfSlObj *gobj;
    uint32_t flags;
    int32_t type;
    int16_t ref;

    if (sector < gTerrSectorCount && sector >= 0) {
        ts = &((SfSlSector *)gTerrSector)[sector];
    } else {
        ts = 0;
    }
    lightSector = ts->model->display->lightSector;
    if (EGSDisplayGetSectorLightArray(lightSector)) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            gobj = sfSlGobjs[i];
            if (gobj != 0 && gobj->state == 4) {
                flags = gobj->h.word & 0x12;
                if (flags == 0x12 && !(gobj->flags27 & 2)) {
                    continue;
                }
                if (flags == 2) {
                    gobj->h.s.flags0 &= ~2;
                }
                ref = sfSlInfos[gobj->h.s.id].refId;
                if (ref != -1) {
                    type = sfSlInfos[i].type;
                    if (type != 52 && type != 54 && type != 53) {
                        EGSDisplaySectorLight(lightSector, ref, 0);
                    } else {
                        EGSDisplayKillAnimatedLight(lightSector, ref);
                    }
                }
            }
        }
    }
    return 9;
}

/* ObjectTeleportPlayer: teleports a gobj to an object's position/orientation (initial ones for multiplayer sector 666); for negative sectors keeps the gobj height, mirrors position and direction through a linked door (category 8) when the gobj is on the other side, and uses the player camera sector; for sectors >= 0 raises the target by the gobj pivot height. Ends with TerrainZoomAndOrient or (sector < -1) TerrainZoom. Fresh SF2 body following the SF3 claude/sf3-match-main ObjectTeleportPlayer (b172e1a) without SF3's saved-point block and level-19 height rule */
void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t sector, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfTeleportVector;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTeleportMatrix;
    extern uint8_t **gPlayerCameraF8;
    extern void objIDGetInitOrientation(int16_t id, SfTeleportVector *dir);
    extern void objIDGetInitPosition(int16_t id, SfTeleportVector *pos);
    extern void ObjectIDGetOrientation(int16_t id, SfTeleportVector *dir);
    extern void ObjectIDGetPosition(int16_t id, SfTeleportVector *pos);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoomAndOrient(uint8_t *gobj, SfTeleportVector *pos, SfTeleportVector *dir, int32_t sector, uint8_t flag);
    extern void TerrainZoom(uint8_t *gobj, SfTeleportVector *pos, int32_t sector, uint8_t flag);
    SfTeleportVector dir;
    SfTeleportVector door_dir;
    SfTeleportVector pos;
    SfTeleportVector door_pos;
    SfTeleportVector local;
    SfTeleportVector player;
    SfTeleportMatrix *frame;
    uint8_t *door;
    uint8_t orient = 1;

    if (gMultiPlayerFlag && sector == 666) {
        objIDGetInitOrientation(id, &dir);
        objIDGetInitPosition(id, &pos);
    } else {
        ObjectIDGetOrientation(id, &dir);
        ObjectIDGetPosition(id, &pos);
    }
    if (sector < 0) {
        player = **(SfTeleportVector **)(gobj + 0xC);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 8);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfTeleportMatrix **)(*(uint8_t **)(door + 8) + 0xC);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((uint32_t *)&pos, 0, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), (uint32_t *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((uint32_t *)&local, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), 0, (uint32_t *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    } else {
        pos.y += MovementGobjGetPivotPointHeightAboveLowestPoint(gobj);
        if (sector == 666)
            sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    }
    if (orient)
        TerrainZoomAndOrient(gobj, &pos, &dir, sector, flag);
    else
        TerrainZoom(gobj, &pos, sector, flag);
}
