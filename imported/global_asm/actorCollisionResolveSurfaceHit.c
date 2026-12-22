// actorCollisionResolveSurfaceHit: C from the decomp_dk64 repo (its src/global/7BBD0_actor_collision.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorCollisionResolveSurfaceHit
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
u8 actorCollisionReflectAndPush(Actor *self, Actor *other);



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


void actorCollisionResolveSurfaceHit(Actor *self, Actor *other, f32 *pos, f32 *verts, s8 mtxIndex, s32 hitRadius, s32 maxClamp, u8 flag) {
    ActorSub140 *selfBounds;
    ActorSub140 *otherBounds;
    ModelNode *node;
    CollisionMtxF selfMtx;
    f32 worldX;
    f32 worldY;
    f32 worldZ;
    f32 triX[3];
    f32 triY[3];
    f32 triZ[3];
    f32 edge1[3];
    f32 edge2[3];
    f32 cross[3];
    f32 normal[3];
    f32 scale;
    f32 norm;
    s32 clamp;
    PlayerState *playerState;
    f32 scaledNormal[3];
    s32 i;
    f32 pushX;
    f32 pushZ;
    u8 hit;

    selfBounds = self->collision;
    otherBounds = other->collision;
    D_global_asm_807FB603 = selfBounds->pushBothSides;
    D_global_asm_807FB5FD = 1;
    D_global_asm_807FB600 = 1;
    D_global_asm_807FB547 = 0;
    func_global_asm_80672E90(otherBounds->scaledX, otherBounds->scaledY, otherBounds->scaledZ);
    actorSetCameraBoundaryMode(other->actorType);
    if (flag != 0) {
        hit = func_global_asm_80673708(otherBounds->scaledX, otherBounds->scaledY, otherBounds->scaledZ, hitRadius, selfBounds->box_start, selfBounds->box_end, &other->arcYawMin, &other->arcYawMax);
    } else {
        actorSetTargetAngleBounds(selfBounds->box_start + otherBounds->hitBoxIndex);
        if (!(self->renderFlags & 0x10)) {
            hit = func_global_asm_806738D0(otherBounds->scaledX, otherBounds->scaledY, otherBounds->scaledZ, hitRadius, selfBounds->box_start, selfBounds->box_end);
        } else {
            hit = func_global_asm_80673708(otherBounds->scaledX, otherBounds->scaledY, otherBounds->scaledZ, hitRadius, selfBounds->box_start, selfBounds->box_end, &other->arcYawMin, &other->arcYawMax);
        }
    }
    if ((*(u8 *)&flag != 0) && (D_global_asm_807FD610[playerFindIndexByActor(other)].stickMag > 30.0)) { // FAKE: punned *(u8 *)&flag re-reads the u8 param from its stack home (lbu 343(sp) into t8, not a callee-saved copy)
        hit = 1;
    }
    if (hit != 0) {
        actorGetMatrix(selfBounds, selfMtx, mtxIndex);
        guMtxXFMF(selfMtx, pos[0], pos[1], pos[2], &worldX, &worldY, &worldZ);
        pushX = worldX;
        if (self->renderFlags & 0x10) {
            pushZ = worldZ;
        } else {
            for (i = 0; i < 3; i++) {
                guMtxXFMF(selfMtx, verts[i * 3], verts[i * 3 + 1], verts[i * 3 + 2], &triX[i], &triY[i], &triZ[i]);
            }
            edge1[0] = triX[2] - triX[0];
            edge1[1] = triY[2] - triY[0];
            edge1[2] = triZ[2] - triZ[0];
            edge2[0] = triX[1] - triX[0];
            edge2[1] = triY[1] - triY[0];
            edge2[2] = triZ[1] - triZ[0];
            cross[0] = (edge1[1] * edge2[2]) - (edge1[2] * edge2[1]);
            cross[1] = (edge1[2] * edge2[0]) - (edge1[0] * edge2[2]);
            cross[2] = (edge1[0] * edge2[1]) - (edge1[1] * edge2[0]);
            norm = sqrtf((cross[0] * cross[0]) + (cross[1] * cross[1]) + (cross[2] * cross[2]));
            normal[0] = cross[0] / norm;
            normal[1] = cross[1] / norm;
            normal[2] = cross[2] / norm;
            if (other->collisionFlags & 1) {
                scale = (character_change_array[cc_player_index].sizeMode == PLAYER_SIZE_NORMAL ? (f32)D_global_asm_80753D50[D_global_asm_807FD584] : (f32)D_global_asm_80753D60[D_global_asm_807FD584]) / 8;
                playerState = other->customState;
                scaledNormal[0] = normal[0] * scale;
                scaledNormal[1] = normal[1] * scale;
                scaledNormal[2] = normal[2] * scale;
                playerState->wallContactX = worldX - scaledNormal[0];
                playerState->wallContactZ = worldZ - scaledNormal[2];
            }
            if (otherBounds->actorPushDist != 0) {
                clamp = D_global_asm_807FB5D0 = otherBounds->actorPushDist + 5;
                if (maxClamp < clamp) {
                    clamp = D_global_asm_807FB5D0 = maxClamp;
                }
            } else {
                clamp = D_global_asm_807FB5D0 = hitRadius;
                if (clamp < 0xF) {
                    clamp = D_global_asm_807FB5D0 = 0xF;
                }
                if (maxClamp < clamp) {
                    clamp = D_global_asm_807FB5D0 = maxClamp;
                }
            }
            normal[0] *= (f32)clamp / 8;
            normal[1] *= (f32)clamp / 8;
            normal[2] *= (f32)clamp / 8;
            do {} while (0); // FAKE: splits BB so pushX/pushZ can reuse $f0 after the CSE'd division
            pushX = worldX - normal[0];
            pushZ = worldZ - normal[2];
            actorAppendCallbackS32(self, other, clamp);
        }
        actorAppendMoveTarget2D(self, other, pushX, pushZ, 1, 1);
        for (node = otherBounds->nodes; node != 0; node = node->next) {
            if (node->active != 0) {
                other->hasArcBounds |= func_global_asm_80673708(node->scaledX, node->scaledY, node->scaledZ, node->scaledRadius, selfBounds->box_start, selfBounds->box_end, &other->arcYawMin, &other->arcYawMax);
            }
        }
    } else {
        for (node = otherBounds->nodes; node != 0; node = node->next) {
            if (node->active != 0) {
                other->hasArcBounds |= func_global_asm_80673708(node->scaledX, node->scaledY, node->scaledZ, node->scaledRadius, selfBounds->box_start, selfBounds->box_end, &other->arcYawMin, &other->arcYawMax);
            }
        }
    }
    other->collisionHit = D_global_asm_807FB547;
}
s32 actorIsTargetWithinAngle(s16 angle, s16 threshold);
s32 actorCheckFacingTarget(Actor *actor);

#endif
