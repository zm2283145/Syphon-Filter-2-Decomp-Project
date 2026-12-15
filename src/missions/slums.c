#include "sf/recovered.h"

void SlumsInit(void)
{
}

void DOORSLUMSObjDispatch(void *message)
{
    typedef struct {
        uint16_t type;
        uint8_t unknown_02[2];
        int32_t sender;
        int32_t target;
        int32_t *payload;
    } SF2SlumsMessage;
    extern void CobjAddBulletCollisionBoxGobj(SF2MissionActor *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(SF2MissionActor *);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(
        SfMatrixTranslation32View **frame, SfMatrixTranslation32View *source);
    extern void EGSAnimShowDetailDef(SF2MissionNode *);
    extern void EGSDisplayRemoveDamage(SF2MissionActor *);
    extern void ParticleSmoke(int32_t, SfVector3Words12 *, SfVector3Words12 *, int32_t, int32_t);
    extern SfVector3Words12 gExploDir;
    extern int32_t SysPlaySong(int32_t, int32_t, SF2MissionActor *, int32_t);
    extern void LevelCreateGOBJ(int32_t id, int32_t mode);
    register SF2SlumsMessage *msg __asm__("$4") = message;
    SF2MissionActor *self = (SF2MissionActor *)gGobjArray[msg->target];
    uint32_t type = msg->type;
    int32_t id = self->id;
    SfVector3Words12 point;
    SfMatrixTranslation32View *frame;

#define RESTORE_DOOR() { \
    int32_t link = ((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[self->id])[12]; \
    if (link != -1) { \
        SF2MissionActor *other = (SF2MissionActor *)gGobjArray[link]; \
        if (other->kind == 7) \
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX( \
                &self->node->frame, other->node->frame); \
    } \
    if (self->node->unknown_00[10] & 8) \
        EGSAnimShowDetailDef(self->node); \
}
    if (type == 5) {
        CobjAddBulletCollisionBoxGobj(self, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)self, 1, 0, 1, 0);
    } else if (type == 4) {
        CobjRemoveBulletCollisionBoxGobj(self);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)self);
    } else if (type == 16) {
        if (!(self->flags & 0x20)) {
            self->flags |= 0x20;
            RESTORE_DOOR();
            EGSDisplayRemoveDamage(self);
            frame = self->node->frame;
            point.word[0] = frame->translation.word[0];
            point.word[1] = frame->translation.word[1];
            point.word[2] = frame->translation.word[2];
            point.word[1] = -point.word[1];
            ParticleSmoke(-1, &point, &gExploDir, 4096, 0);
            SysPlaySong(0, 56, self, 0);
        }
    } else if (type == 39) {
        *msg->payload = self->flags;
    } else if (type == 40) {
        int32_t value = *msg->payload;
        self->flags = value;
        if (value & 0x20)
            RESTORE_DOOR();
    } else if (type == 2) {
        LevelCreateGOBJ(id, 0);
        self->kind = 0;
        self->flags &= ~0x20;
        self->health->current = 32767;
        ((uint8_t *)self)[36] |= 0x80;
    }
#undef RESTORE_DOOR
}
