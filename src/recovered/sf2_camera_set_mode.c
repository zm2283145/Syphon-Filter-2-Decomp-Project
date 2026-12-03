#include "sf/recovered.h"

/* CameraSetMode: SYPHON.MAP name. The nested inline helpers iCameraGetModeMoveValue, iCameraGetTargetValue and
 * iCameraGetEntTarget are AUTHORED names (inlined in retail, no MAP symbol). The two-level inline for the target lookup
 * reproduces retail's separate return copy (move v0,t0 / move v1,v0). Jump tables: .rdata 0x8010937C, 112 bytes. */
unsigned char CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info)
{
typedef struct { int32_t w[4]; } CamVec4;
typedef struct {
    int32_t value;
    int32_t *valuePtr;
    CamVec4 vec;
    int32_t *vecPtr;
} CamMoveInfo;
typedef struct {
    uint8_t kind;
    uint8_t pad[3];
    int32_t type;
    int32_t data;
    int32_t moveIndex;
    uint32_t moveType;
    int32_t target;
    int32_t targetType;
} CamModeEntry;

    extern unsigned char CameraGetMoveValue(void *source, void *aux, uint32_t type, CamMoveInfo *move);
    inline unsigned char iCameraGetModeMoveValue(uint8_t *list, int32_t index, uint32_t type, CamMoveInfo *move)
    {
        uint8_t *m = list + index * 324;
        unsigned char ok;
        switch (type) {
        case 0: ok = CameraGetMoveValue(m + 12, 0, *(uint32_t *)(m + 4), move); break;
        case 1: ok = CameraGetMoveValue(m + 60, 0, *(uint32_t *)(m + 4), move); break;
        case 2: ok = CameraGetMoveValue(m + 156, m + 188, *(uint32_t *)(m + 4), move); break;
        case 3: ok = CameraGetMoveValue(m + 172, m + 204, *(uint32_t *)(m + 4), move); break;
        case 4: ok = CameraGetMoveValue(m + 220, m + 268, *(uint32_t *)(m + 4), move); break;
        case 5: ok = CameraGetMoveValue(m + 236, m + 284, *(uint32_t *)(m + 4), move); break;
        case 6: ok = CameraGetMoveValue(m + 252, m + 300, *(uint32_t *)(m + 4), move); break;
        case 7: ok = CameraGetMoveValue(m + 140, 0, *(uint32_t *)(m + 4), move); break;
        default: ok = 0; break;
        }
        return ok;
    }
    inline int32_t iCameraGetTargetValue(uint8_t *cam, int32_t target, int32_t type)
    {
    int32_t ok = 1;
    int32_t *src;
    CamMoveInfo *move;
    if (target == -2) {
        src = (int32_t *)(cam + 12);
        move = (CamMoveInfo *)(cam + 168);
        switch (type) {
        case 0:
            move->value = src[0];
            move->valuePtr = src;
            break;
        case 1:
            move->vec = *(CamVec4 *)(src + 1);
            move->vecPtr = src + 1;
            break;
        case 2:
            move->vec = *(CamVec4 *)(src + 5);
            move->vecPtr = src + 5;
            break;
        case 3:
            move->vec = *(CamVec4 *)(src + 9);
            move->vecPtr = src + 9;
            break;
        case 7:
            move->vec = *(CamVec4 *)(src + 25);
            move->vecPtr = src + 25;
            break;
        case 9:
            move->value = src[33];
            move->valuePtr = src + 33;
            break;
        default:
            switch (type) {
            case 4:
                move->vec = *(CamVec4 *)(src + 13);
                move->vecPtr = src + 13;
                break;
            case 5:
                move->vec = *(CamVec4 *)(src + 17);
                move->vecPtr = src + 17;
                break;
            case 6:
                move->vec = *(CamVec4 *)(src + 21);
                move->vecPtr = src + 21;
                break;
            default:
                ok = 0;
                break;
            }
            break;
        }
        return ok;
    } else {
        src = (int32_t *)(target * 140 + *(int32_t *)(cam + 156));
        move = (CamMoveInfo *)(cam + 168);
        switch (type) {
        case 0:
            move->value = src[0];
            move->valuePtr = src;
            break;
        case 1:
            move->vec = *(CamVec4 *)(src + 1);
            move->vecPtr = src + 1;
            break;
        case 2:
            move->vec = *(CamVec4 *)(src + 5);
            move->vecPtr = src + 5;
            break;
        case 3:
            move->vec = *(CamVec4 *)(src + 9);
            move->vecPtr = src + 9;
            break;
        case 7:
            move->vec = *(CamVec4 *)(src + 25);
            move->vecPtr = src + 25;
            break;
        case 9:
            move->value = src[33];
            move->valuePtr = src + 33;
            break;
        default:
            if (type == 8) {
                move->vec = *(CamVec4 *)(src + 29);
                move->vecPtr = src + 29;
            } else {
                ok = 0;
            }
            break;
        }
        return ok;
    }
    return ok;
    }


    inline int32_t iCameraGetEntTarget(uint8_t *cam, CamModeEntry *ent)
    {
        if (ent->target != -1 && ent->targetType != -1)
            return iCameraGetTargetValue(cam, ent->target, ent->targetType);
        return 0;
    }

    uint8_t *oldMode;
    unsigned char ok = 1;
    int32_t i;
    uint8_t *dst;
    uint8_t *src;
    CamModeEntry *ent;

    if (info == 0)
        ok = *(uint8_t **)(cam + 216) != 0;
    else
        *(uint8_t **)(cam + 216) = info;

    if (ok == 1) {
        oldMode = *(uint8_t **)(cam + 8);
        *(uint8_t **)(cam + 8) = mode;
        for (i = 0; i < *(int32_t *)(cam + 160); i++) {
            dst = *(uint8_t **)(cam + 164) + i * 324;
            src = *(uint8_t **)(*(uint8_t **)(cam + 216) + 4) + i * 48;
            ent = (CamModeEntry *)*(uint8_t **)(*(uint8_t **)(cam + 8) + 12) + i;

            if (dst != 0 && src != 0 && ent != 0) {
                dst[0] = ent->kind;
                *(int32_t *)(dst + 4) = ent->type;
                *(int32_t *)(dst + 8) = ent->data;
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                } else {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 160) = *(int32_t *)(dst + 192) = 0x80000001;
                    *(int32_t *)(dst + 164) = *(int32_t *)(dst + 196) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 176) = *(int32_t *)(dst + 208) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 180) = *(int32_t *)(dst + 212) = 0x7FFFFFFF;
                }
                EGSMiscMemcpy(dst + 220, src, 12);
                EGSMiscMemcpy(dst + 268, src, 12);
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 140) = 0;
                } else {
                    *(int32_t *)(dst + 140) = 0;
                    *(int32_t *)(dst + 144) = 0;
                    *(int32_t *)(dst + 148) = 0;
                }
            } else {
                ok = 0;
            }
        }
    }
    if (ok == 1) {
        for (i = 0; i < *(int32_t *)(cam + 160); i++) {
            unsigned char moveOk;
            uint32_t targetOk;
            int32_t *moveSrc;
            int32_t *targetVec;
            int32_t *targetVal;
            ent = (CamModeEntry *)*(uint8_t **)(*(uint8_t **)(cam + 8) + 12) + i;
            dst = *(uint8_t **)(cam + 164) + i * 324;

            if (ent->moveType < 2) {
                moveOk = iCameraGetModeMoveValue(*(uint8_t **)(cam + 164), ent->moveIndex, ent->moveType, (CamMoveInfo *)(cam + 168));
            } else {
                moveOk = 0;
            }
            moveSrc = *(int32_t **)(cam + 192);
            targetOk = iCameraGetEntTarget(cam, ent);
            targetVec = *(int32_t **)(cam + 192);
            targetVal = *(int32_t **)(cam + 172);

            if (moveOk == 1)
                *(int32_t **)(dst + 316) = moveSrc;
            else if (targetOk == 1 && ent->targetType != 0)
                *(int32_t **)(dst + 316) = targetVec;
            else
                *(int32_t *)(dst + 316) = 0;
            if (targetOk == 1 && ent->targetType == 0)
                *(int32_t **)(dst + 320) = targetVal;
            else
                *(int32_t *)(dst + 320) = 0;
        }
    }

    if (ok == 1 && *(uint8_t **)(cam + 8) != oldMode)
        ok = (**(unsigned char (**)(uint8_t *))*(uint8_t **)(cam + 8))(cam);
    return ok;
}