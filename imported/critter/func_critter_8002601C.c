// func_critter_8002601C: C from the decomp_dk64 repo (its src/critter/0_groups.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_critter_8002601C
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "proto/critter/0_groups.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/CEAE0_player_update.h"

typedef struct CritterZoneShape {
    /* 0x00 */ s16 radius;
    /* 0x02 */ s16 reactDistSq;
    /* 0x04 */ s16 height;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 extraHeight;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 ringRadius;
    /* 0x10 */ s32 nearDistSq;
} CritterZoneShape;


typedef struct CritterZone {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ CritterZoneShape shape;
    /* 0x1C */ u8 flags;
    /* 0x1D */ u8 pad1D[3];
    /* 0x20 */ f32 distSq;
    /* 0x24 */ u8 frame;
    /* 0x25 */ u8 near;
    /* 0x26 */ u8 alpha;
    /* 0x27 */ u8 pad27;
    /* 0x28 */ s16 chunkIdx;
    /* 0x2A */ u8 pad2A[2];
} CritterZone;


typedef struct CritterObj {
    /* 0x00 */ s16 yaw;
    /* 0x02 */ s16 pitch;
    /* 0x04 */ s16 prevYaw;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 yBob;
    /* 0x18 */ f32 offX;
    /* 0x1C */ f32 offY;
    /* 0x20 */ f32 offZ;
    /* 0x24 */ f32 turnRate;
    /* 0x28 */ f32 speed;
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ f32 accel;
    /* 0x34 */ f32 targetSpeed;
    /* 0x38 */ f32 scale;
    /* 0x3C */ f32 distSq;
    /* 0x40 */ u8 frame;
    /* 0x41 */ u8 pad41;
    /* 0x42 */ s16 anim;
    /* 0x44 */ s16 prevAnim;
    /* 0x46 */ u8 pad46[2];
    /* 0x48 */ f32 flapA;
    /* 0x4C */ f32 flapB;
    /* 0x50 */ u8 zoneIdx;
    /* 0x51 */ u8 pad51[3];
    /* 0x54 */ CritterZone *zone;
    /* 0x58 */ CritterZone *homeZone;
    /* 0x5C */ u8 pad5C[4];
    /* 0x60 */ Mtx mtx[3][2];
    /* 0x1E0 */ u8 state;
    /* 0x1E1 */ u8 flags;
    /* 0x1E2 */ u8 role;
    /* 0x1E3 */ u8 pad1E3;
    /* 0x1E4 */ u16 texId[2];
    /* 0x1E8 */ void *tex[2];
} CritterObj;


enum CritterKind {
    CRITTER_KIND_FLAPPER = 0,
    CRITTER_KIND_FLAPPER_ALT = 1,
    CRITTER_KIND_SWIMMER = 2,
    CRITTER_KIND_WING_PAIR = 3,
    CRITTER_KIND_GROUNDED = 4
};


typedef struct CritterGroup {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 zoneCount;
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ CritterZone *zones;
    /* 0x08 */ CritterObj *objs;
} CritterGroup;


typedef struct CritterGroups {
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ CritterGroup *groups;
} CritterGroups;


typedef struct CritterZoneRow {
    CritterZoneShape shape;
    s16 yOffset;
    s16 pad16;
} CritterZoneRow;
extern Vtx critterType3LeftWingVtx[4];
extern Vtx critterType3RightWingVtx[4];
extern Vtx critterType1Vtx[13];
extern Vtx critterType2TailVtx[4];
extern Vtx critterType2BodyVtx[9];
extern Vtx critterType4Vtx[11];
extern Gfx critterRenderStateDL[11];
extern Gfx critterType3SetupDL[3];
extern Gfx critterType1SetupDL[2];
extern Gfx critterType1BodyDL[7];
extern Gfx critterType2SetupDL[2];
extern Gfx critterType4SetupDL[3];
extern CritterGroups *critterGroups;
extern CritterZone *D_critter_80029BA4;
extern void *critterCurrentTexture;
extern CritterZoneRow critterPlayerZoneRows[8][5];
void critterSetTargetSpeed(CritterObj *obj, CritterGroup *grp, f32 baseSpeed);
void func_critter_8002409C(CritterGroup *grp);
void func_critter_800240EC(CritterGroup *grp);
void func_critter_80024154(CritterGroup *grp);
void func_critter_8002427C(CritterGroup *grp);
extern f32 D_critter_80029F7C;
void critterPlayAudio(CritterObj *obj);
void critterStopAudio(CritterObj *obj);
void critterUpdateAudio(CritterObj *obj);


extern u8 D_global_asm_80770DC9;
void critterUpdateObjType1(CritterObj *obj);


extern u8 D_global_asm_807444FC;
Gfx *critterDrawObjType1(Gfx *gdl, CritterObj *obj);
void critterUpdateObjType3(CritterObj *obj);
Gfx *critterDrawObjType3(Gfx *gdl, CritterObj *obj);


extern EffectGridAsset D_global_asm_8071FC40;
void critterUpdateObjType2(CritterObj *obj);
Gfx *critterDrawObjType2(Gfx *gdl, CritterObj *obj);
void critterUpdateObjType4(CritterObj *obj);
Gfx *critterDrawObjType4(Gfx *gdl, CritterObj *obj);


extern Gfx D_1000118;

extern u8 cc_player_index;

extern PlayerStruct *character_change_array;

extern Mtx D_2000200;

extern Mtx D_2000180;
Gfx *critterRenderSetup(Gfx *gdl);
void critterMakeMatrix(f32 (*m)[4], s16 pitch, s16 yaw, s16 roll, f32 scale, f32 x, f32 y, f32 z);
void critterBuildMatrix(CritterObj *obj);


extern s32 D_global_asm_807F6C28;
Gfx *critterRenderGroup(Gfx *gdl, CritterGroup *grp);
Gfx *critterRenderGroups(Gfx *gdl, CritterGroups *groups);
void critterSetOffsetAtAngle(CritterZone *zone, CritterObj *obj, u8 mode, s16 yaw, u8 heightOffset);
void func_critter_80025F3C(CritterZone *zone, CritterObj *obj, u8 mode, u8 heightOffset);
void func_critter_80025F8C(CritterZone *zone, CritterObj *obj, u8 isRandom);


extern Actor *gCurrentPlayer;


void func_critter_8002601C(CritterObj *obj) {
    f32 lim;
    f32 fade;
    f32 playerDistSq;
    f32 camDistSq;
    s16 half;
    s32 f;

    lim = obj->homeZone->shape.nearDistSq + 0x1DE84;
    if (obj->homeZone->frame != D_global_asm_807444FC) {
        half = (obj->homeZone->shape.height + obj->homeZone->shape.extraHeight) >> 1;
        playerDistSq = (obj->homeZone->x - gCurrentPlayer->x) * (obj->homeZone->x - gCurrentPlayer->x) + (obj->homeZone->z - gCurrentPlayer->z) * (obj->homeZone->z - gCurrentPlayer->z);
        fade = 0.0f;
        f = D_critter_80029BA4->y < obj->homeZone->y + half;
        if (f) {
            f = obj->homeZone->y - half < D_critter_80029BA4->y;
        }
        f = (u8)f != 0; // ORIG: the target narrows the in-height flag and re-tests it (andi t5,a3,0xff; sltu a3,zero,t5 at 0x20cc)
        if (f) {
            f = 0;
            if (playerDistSq < obj->homeZone->shape.nearDistSq) {
                f = 1;
            }
        }
        obj->homeZone->near = f;
        obj->homeZone->frame = D_global_asm_807444FC;
        camDistSq = (obj->homeZone->x - character_change_array[cc_player_index].camX) * (obj->homeZone->x - character_change_array[cc_player_index].camX) +
                    (obj->homeZone->y - character_change_array[cc_player_index].camY) * (obj->homeZone->y - character_change_array[cc_player_index].camY) +
                    (obj->homeZone->z - character_change_array[cc_player_index].camZ) * (obj->homeZone->z - character_change_array[cc_player_index].camZ);
        obj->homeZone->distSq = camDistSq;
        if (camDistSq < lim) {
            fade = (lim - camDistSq) * 0.000051020408f;
            if (fade > 1.0f) {
                fade = 1.0f;
            }
        }
        obj->homeZone->alpha = 255.0f * fade;
    }
    if (obj->homeZone->distSq < lim) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
    }
}
CritterZone *critterGetZone(CritterGroup *grp, u8 idx);
void critterPickNewZone(CritterObj *obj, CritterGroup *grp);
void critterTryActivate(CritterObj *obj, CritterGroup *grp);
void critterCalcDistToPlayer(CritterObj *obj);
void critterFollowLeader(CritterObj *obj, CritterObj *leader);
s32 critterSteerToTargetCallback(CritterObj *obj, CritterGroup *grp);
f32 mathTanF(s16);
void critterSteerToTarget(CritterObj *obj, CritterGroup *grp, void (*steerFunc)(CritterObj *, CritterGroup *), s32 (*targetPred)(CritterObj *, CritterGroup *));
void critterUpdateIdle(CritterObj *obj, CritterGroup *grp);
void critterUpdateFollowTarget(CritterObj *obj, CritterGroup *grp);
s32 critterCheckZoneState(CritterObj *obj, CritterGroup *grp);
void critterDispatchAll(CritterGroup *grp);
void critterUpdateGroups(CritterGroups *groups);
void critterLoadData(u8 *data);
void critterInit(void *data);
Gfx *critterRender(Gfx *glist);
void critterCleanup(CritterGroup *grp);
void func_critter_80027118(CritterGroup *grp);

#endif
