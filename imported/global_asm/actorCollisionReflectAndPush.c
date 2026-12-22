// actorCollisionReflectAndPush: C from the decomp_dk64 repo (its src/global/7BBD0_actor_collision.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorCollisionReflectAndPush
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7AF60_hit_conditions.h"
#include "proto/global/7BBD0_actor_collision.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8F4B0.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/9BF30_projectile_ring.h"
#include "proto/global/9CE20_projectile_behaviours.h"
#include "proto/global/9DD70.h"
#include "proto/global/A2F10.h"
#include "proto/global/A6280.h"
#include "proto/global/A7710_countdown_timer.h"
#include "proto/global/A8400_text_box.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/B1F60_enemy_patrol.h"
#include "proto/global/B2CE0_enemy_attack.h"
#include "proto/global/B5EC0_kong_item_enemy.h"
#include "proto/global/B6C50_smoke_target.h"
#include "proto/global/B7490_enemy_swim_fly.h"
#include "proto/global/BA790_enemy_chaser.h"
#include "proto/global/BB300_enemy_pulse.h"
#include "proto/global/BC3B0_cursor_emitters.h"
#include "proto/global/BD820_delivery_door.h"
#include "proto/global/BDEE0_armadillo_fairy.h"
#include "proto/global/C0EE0_enemy_grid.h"
#include "proto/global/C1E70_rings.h"
#include "proto/global/C2A90.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/C8C10.h"
#include "proto/global/CB230_spotlight_follower.h"
#include "proto/global/CBEA0_banner_text.h"
#include "proto/global/CEAE0_player_update.h"

enum ActorHitMode {
    ACTOR_HIT_PLAIN = 0,
    ACTOR_HIT_SURFACE = 1,
    ACTOR_HIT_REFLECT = 2
};
extern CollisionInteractionEntry D_8074AC10[1];
extern CollisionInteractionEntry D_8074AC1C[1];
extern CollisionInteractionEntry D_8074AC28[1];
extern CollisionInteractionEntry D_8074AC34[1];
extern CollisionInteractionEntry D_8074AC40[1];
extern CollisionInteractionEntry D_8074AC4C[1];
extern CollisionInteractionEntry D_8074AC58[6];
extern CollisionInteractionEntry D_8074ACA0[1];
extern CollisionInteractionEntry D_8074ACAC[1];
extern CollisionInteractionEntry D_8074ACB8[4];
extern CollisionInteractionEntry D_8074ACE8[1];
extern CollisionTableEntry D_8074ACF4[15];
extern CollisionInteractionEntry D_8074AD6C[1];
extern CollisionTableEntry D_8074AD78[2];
extern CollisionInteractionEntry D_8074AD88[1];
extern CollisionTableEntry D_8074AD94[2];
extern CollisionTableEntry D_8074ADA4[2];
extern CollisionInteractionEntry D_8074ADB4[4];
extern CollisionTableEntry D_8074ADE4[3];
extern CollisionInteractionEntry D_8074ADFC[2];
extern CollisionTableEntry D_8074AE14[2];
extern CollisionInteractionEntry D_8074AE24[1];
extern CollisionInteractionEntry D_8074AE30[2];
extern CollisionTableEntry D_8074AE48[3];
extern CollisionInteractionEntry D_8074AE60[2];
extern CollisionTableEntry D_8074AE78[2];
extern CollisionInteractionEntry D_8074AE88[1];
extern CollisionInteractionEntry D_8074AE94[1];
extern CollisionInteractionEntry D_8074AEA0[1];
extern CollisionTableEntry D_8074AEAC[6];
extern CollisionInteractionEntry D_8074AEDC[2];
extern CollisionInteractionEntry D_8074AEF4[1];
extern CollisionInteractionEntry D_8074AF00[2];
extern CollisionInteractionEntry D_8074AF18[2];
extern CollisionInteractionEntry D_8074AF30[1];
extern CollisionTableEntry D_8074AF3C[5];
extern CollisionTableEntry D_8074AF64[6];
extern CollisionTableEntry D_8074AF94[9];
extern CollisionInteractionEntry D_8074AFDC[3];
extern CollisionInteractionEntry D_8074B000[1];
extern CollisionTableEntry D_8074B00C[4];
extern CollisionInteractionEntry D_8074B02C[2];
extern CollisionInteractionEntry D_8074B044[1];
extern CollisionTableEntry D_8074B050[3];
extern CollisionInteractionEntry D_8074B068[2];
extern CollisionInteractionEntry D_8074B080[1];
extern CollisionTableEntry D_8074B08C[3];
extern CollisionInteractionEntry D_8074B0A4[2];
extern CollisionInteractionEntry D_8074B0BC[2];
extern CollisionTableEntry D_8074B0D4[3];
extern CollisionInteractionEntry D_8074B0EC[2];
extern CollisionTableEntry D_8074B104[2];
extern CollisionInteractionEntry D_8074B114[3];
extern CollisionTableEntry D_8074B138[3];
extern CollisionInteractionEntry D_8074B150[2];
extern CollisionTableEntry D_8074B168[2];
extern CollisionInteractionEntry D_8074B178[2];
extern CollisionTableEntry D_8074B190[2];
extern CollisionTableEntry D_8074B1A0[2];
extern CollisionTableEntry D_8074B1B0[2];
extern CollisionTableEntry D_8074B1C0[2];
extern CollisionTableEntry D_8074B1D0[2];
extern CollisionInteractionEntry D_8074B1E0[3];
extern CollisionTableEntry D_8074B204[2];
extern CollisionTableEntry D_8074B214[1];
extern CollisionInteractionEntry D_8074B21C[3];
extern CollisionTableEntry D_8074B240[5];
extern CollisionTableEntry D_8074B268[2];
extern CollisionInteractionEntry D_8074B278[2];
extern CollisionTableEntry D_8074B290[2];
extern CollisionInteractionEntry D_8074B2A0[8];
extern CollisionInteractionEntry D_8074B300[4];
extern CollisionTableEntry D_8074B330[5];
extern CollisionInteractionEntry D_8074B358[1];
extern CollisionTableEntry D_8074B364[3];
extern CollisionTableEntry D_8074B37C[3];
extern CollisionInteractionEntry D_8074B394[1];
extern CollisionInteractionEntry D_8074B3A0[2];
extern CollisionTableEntry D_8074B3B8[3];
extern CollisionTableEntry D_8074B3D0[3];
extern CollisionTableEntry D_8074B3E8[2];
extern CollisionInteractionEntry D_8074B3F8[2];
extern CollisionTableEntry D_8074B410[3];
extern CollisionTableEntry D_8074B428[4];
extern CollisionInteractionEntry D_8074B448[7];
extern CollisionInteractionEntry D_8074B49C[1];
extern CollisionInteractionEntry D_8074B4A8[2];
extern CollisionTableEntry D_8074B4C0[5];
extern CollisionTableEntry D_8074B4E8[10];
extern CollisionTableEntry D_8074B538[6];
extern CollisionInteractionEntry D_8074B568[8];
extern CollisionTableEntry D_8074B5C8[7];
extern CollisionInteractionEntry D_8074B600[11];
extern CollisionInteractionEntry D_8074B684[2];
extern CollisionInteractionEntry D_8074B69C[2];
extern CollisionTableEntry D_8074B6B4[6];
extern CollisionInteractionEntry D_8074B6E4[2];
extern CollisionTableEntry D_8074B6FC[6];
extern CollisionInteractionEntry D_8074B72C[2];
extern CollisionTableEntry D_8074B744[3];
extern CollisionInteractionEntry D_8074B75C[9];
extern CollisionInteractionEntry D_8074B7C8[1];
extern CollisionTableEntry D_8074B7D4[5];
extern CollisionInteractionEntry D_8074B7FC[9];
extern CollisionTableEntry D_8074B868[6];
extern CollisionInteractionEntry D_8074B898[11];
extern CollisionInteractionEntry D_8074B91C[4];
extern CollisionTableEntry D_8074B94C[6];
extern CollisionInteractionEntry D_8074B97C[10];
extern CollisionTableEntry D_8074B9F4[6];
extern CollisionInteractionEntry D_8074BA24[3];
extern CollisionInteractionEntry D_8074BA48[1];
extern CollisionInteractionEntry D_8074BA54[1];
extern CollisionTableEntry D_8074BA60[5];
extern CollisionInteractionEntry D_8074BA88[1];
extern CollisionTableEntry D_8074BA94[6];
extern CollisionInteractionEntry D_8074BAC4[1];
extern CollisionInteractionEntry D_8074BAD0[1];
extern CollisionTableEntry D_8074BADC[3];
extern CollisionTableEntry D_8074BAF4[2];
extern CollisionInteractionEntry D_8074BB04[1];
extern CollisionTableEntry D_8074BB10[3];
extern CollisionInteractionEntry D_8074BB28[1];
extern CollisionInteractionEntry D_8074BB34[1];
extern CollisionTableEntry D_8074BB40[4];
extern CollisionTableEntry D_8074BB60[2];
extern CollisionTableEntry D_8074BB70[2];
extern CollisionInteractionEntry D_8074BB80[1];
extern CollisionTableEntry D_8074BB8C[2];
extern CollisionInteractionEntry D_8074BB9C[1];
extern CollisionTableEntry D_8074BBA8[2];
extern CollisionTableEntry D_8074BBB8[5];
extern CollisionInteractionEntry D_8074BBE0[1];
extern CollisionTableEntry D_8074BBEC[5];
extern CollisionInteractionEntry D_8074BC14[1];
extern CollisionTableEntry D_8074BC20[2];
extern CollisionTableEntry D_8074BC30[5];
extern CollisionInteractionEntry D_8074BC58[3];
extern CollisionTableEntry D_8074BC7C[2];
extern CollisionInteractionEntry D_8074BC8C[4];
extern CollisionInteractionEntry D_8074BCBC[2];
extern CollisionTableEntry D_8074BCD4[6];
extern CollisionInteractionEntry D_8074BD04[3];
extern CollisionInteractionEntry D_8074BD28[2];
extern CollisionTableEntry D_8074BD40[3];
extern CollisionInteractionEntry D_8074BD58[2];
extern CollisionInteractionEntry D_8074BD70[2];
extern CollisionTableEntry D_8074BD88[4];
extern CollisionInteractionEntry D_8074BDA8[4];
extern CollisionTableEntry D_8074BDD8[4];
extern CollisionInteractionEntry D_8074BDF8[2];
extern CollisionInteractionEntry D_8074BE10[1];
extern CollisionInteractionEntry D_8074BE1C[2];
extern CollisionTableEntry D_8074BE34[5];
extern CollisionInteractionEntry D_8074BE5C[1];
extern CollisionTableEntry D_8074BE68[3];
extern CollisionInteractionEntry D_8074BE80[1];
extern CollisionTableEntry D_8074BE8C[2];
extern CollisionInteractionEntry D_8074BE9C[1];
extern CollisionTableEntry D_8074BEA8[2];
extern CollisionInteractionEntry D_8074BEB8[1];
extern CollisionTableEntry D_8074BEC4[2];
extern CollisionInteractionEntry D_8074BED4[1];
extern CollisionTableEntry D_8074BEE0[2];
extern CollisionTableEntry D_8074BEF0[2];
extern CollisionInteractionEntry D_8074BF00[1];
extern CollisionTableEntry D_8074BF0C[3];
extern CollisionInteractionEntry D_8074BF24[1];
extern CollisionTableEntry D_8074BF30[2];
extern CollisionTableEntry D_8074BF40[2];
extern CollisionTableEntry D_8074BF50[2];
extern CollisionTableEntry D_8074BF60[2];
extern CollisionTableEntry D_8074BF70[2];
extern CollisionInteractionEntry D_8074BF80[2];
extern CollisionTableEntry D_8074BF98[2];
extern CollisionTableEntry D_8074BFA8[2];
extern CollisionInteractionEntry D_8074BFB8[6];
extern CollisionTableEntry D_8074C000[4];
extern CollisionInteractionEntry D_8074C020[1];
extern CollisionTableEntry D_8074C02C[2];
extern CollisionInteractionEntry D_8074C03C[1];
extern CollisionInteractionEntry D_8074C048[2];
extern CollisionTableEntry D_8074C060[3];
extern CollisionInteractionEntry D_8074C078[2];
extern CollisionTableEntry D_8074C090[2];
extern void (*D_global_asm_8074C0A0[345])(void);
extern CollisionTableSlot gActorTypeCollisionTables[344];
extern ActorTypeStat gActorTypeStats[344];
extern u16 D_global_asm_8074D624[344];
extern u8 gActorTypeInitIndex[344];


extern u8 D_global_asm_807FB600;

extern u8 D_global_asm_807FB5FF;

extern u8 D_global_asm_807FB5FD;
s32 collisionSpheresOverlap(s32, s32, s32, s32, s32, s32, s32, s32);
u8 func_global_asm_80673708(s32, s32, s32, s32, CollisionBox *, CollisionBox *, s16 *, s16 *);
u8 actorCheckCollisionsAgainstActiveActors(Actor *self, s16 *arcMin, s16 *arcMax);


typedef f32 CollisionMtxF[4][4];


extern s32 D_global_asm_807FB5C4;

extern s32 D_global_asm_807FB5C8;

extern s32 D_global_asm_807FB5CC;

extern s32 D_global_asm_807FB5D0;

extern CollisionBox *D_global_asm_807FB5D8;
s32 func_global_asm_806744A8(CollisionBox *, s32, s32, s32, s32);


u8 actorCollisionReflectAndPush(Actor *self, Actor *other) {
    f32 posX;
    f32 posY;
    u8 hitMode;
    CollisionMtxF otherMtx;
    CollisionMtxF invMtx;
    f32 posZ;
    s32 i;
    f32 padD0[1];
    f32 localPos[3];
    f32 ptX[3];
    f32 ptY[3];
    f32 ptZ[3];
    f32 localPts[3][3];
    ActorSub140 *selfBounds;
    ActorSub140 *otherBounds;

    hitMode = ACTOR_HIT_PLAIN;
    selfBounds = self->collision;
    otherBounds = other->collision;
    if (func_global_asm_806744A8(D_global_asm_807FB5D8, selfBounds->scaledX, selfBounds->scaledY, selfBounds->scaledZ, selfBounds->scaledRadius) == 0) {
        return 0;
    }
    if ((self->flags2 & 2) && (other->flags2 & 4)) {
        hitMode = ACTOR_HIT_SURFACE;
    }
    if (actorCheckFacingTarget(self) == 0) {
        hitMode = ACTOR_HIT_PLAIN;
    }
    if (other->flags2 & 8) {
        hitMode = ACTOR_HIT_REFLECT;
    }
    selfBounds->hitBoxIndex = D_global_asm_807FB5D8 - otherBounds->box_start;
    actorGetMatrix(otherBounds, otherMtx, D_global_asm_807FB5D8->mtxIndex);
    matrix4Invert(invMtx, otherMtx);
    if (other->renderFlags & 0x10) {
        posX = self->x;
        posY = self->y;
        posZ = self->z;
    } else {
        posX = (f32)D_global_asm_807FB5C4 / 8;
        posY = (f32)D_global_asm_807FB5C8 / 8;
        posZ = (f32)D_global_asm_807FB5CC / 8;
    }
    if (!(self->flags & 0x800)) {
        guMtxXFMF(invMtx, posX, posY, posZ, &localPos[0], &localPos[1], &localPos[2]);
    } else {
        localPos[0] = selfBounds->hitBoxPosX;
        localPos[1] = selfBounds->hitBoxPosY;
        localPos[2] = selfBounds->hitBoxPosZ;
    }
    selfBounds->hitBoxPosX = localPos[0];
    selfBounds->hitBoxPosY = localPos[1];
    selfBounds->hitBoxPosZ = localPos[2];

    ptX[0] = (f32)D_global_asm_807FB5D8->x0 / 8;
    ptY[0] = (f32)D_global_asm_807FB5D8->y0 / 8;
    ptZ[0] = (f32)D_global_asm_807FB5D8->z0 / 8;
    ptX[1] = (f32)D_global_asm_807FB5D8->x1 / 8;
    ptY[1] = (f32)D_global_asm_807FB5D8->y1 / 8;
    ptZ[1] = (f32)D_global_asm_807FB5D8->z1 / 8;
    ptX[2] = (f32)D_global_asm_807FB5D8->x2 / 8;
    ptY[2] = (f32)D_global_asm_807FB5D8->y2 / 8;
    ptZ[2] = (f32)D_global_asm_807FB5D8->z2 / 8;

    for (i = 0; i < 3; i++) {
        guMtxXFMF(invMtx, ptX[i], ptY[i], ptZ[i], &localPts[i][0], &localPts[i][1], &localPts[i][2]);
    }

    selfBounds->hitNormalYaw = D_global_asm_807FB5D8->normalYaw;
    if (D_global_asm_807FB5D8->normalFlipped != 0) {
        selfBounds->hitNormalYaw -= 0x800;
    }
    if (selfBounds->hitNormalYaw < 0) {
        selfBounds->hitNormalYaw += 0x1000;
    }

    switch (hitMode) {
    case ACTOR_HIT_REFLECT:
        if (self->collisionFlags & 1) {
            actorReflectCollisionAngle(self, D_global_asm_807FB5D8, selfBounds);
        }
    case ACTOR_HIT_PLAIN:
        actorAppendCollisionHit(self, other, &localPos[0], &localPts[0][0], D_global_asm_807FB5D8->mtxIndex, D_global_asm_807FB5D0, actorGetCollisionThreshold(self));
        break;
    case ACTOR_HIT_SURFACE:
        actorAppendSurfaceHit(self, other, self->yaw, (s16)(s32)self->speedXZ, &localPos[0], &localPts[0][0], D_global_asm_807FB5D8->mtxIndex, D_global_asm_807FB5D0, actorGetCollisionThreshold(self));
        if (actorIsTargetWithinAngle(D_global_asm_807FD610[0].stickAngle, 400) && (f64)D_global_asm_807FD610[0].stickMag > 30.0) {
            self->yaw = selfBounds->hitNormalYaw;
        }
        break;
    }
    return hitMode == ACTOR_HIT_SURFACE;
}



extern u8 D_global_asm_807444FC;
void actorGetMatrix(ActorSub140 *owner, CollisionMtxF dst, s8 mtxIndex);


extern u8 D_global_asm_807FB603;

extern u8 D_global_asm_807FB547;

extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern s16 D_global_asm_80753D50[];

extern s16 D_global_asm_80753D60[];

extern s16 D_global_asm_807FD584;
void func_global_asm_80672E90(s32, s32, s32);
u8 func_global_asm_806738D0(s32, s32, s32, s32, CollisionBox *, CollisionBox *);
void actorCollisionResolveSurfaceHit(Actor *self, Actor *other, f32 *pos, f32 *verts, s8 mtxIndex, s32 hitRadius, s32 maxClamp, u8 flag);
s32 actorIsTargetWithinAngle(s16 angle, s16 threshold);
s32 actorCheckFacingTarget(Actor *actor);

#endif
