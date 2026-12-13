// actorBuildLightDisplayList: C from the decomp_dk64 repo (its src/global/126260_command_queue.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorBuildLightDisplayList
#include "common.h"
#include "render.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/15050_heap.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"

extern FrameMatrices *D_global_asm_8076A048;

extern u8 D_global_asm_807FDB74;

extern u8 D_global_asm_807FDB75;

extern s16 D_global_asm_807FDB76;

extern s16 D_global_asm_807FDB78;

extern s16 D_global_asm_807FDB7A;

extern u8 D_global_asm_807FDB7C;

extern u8 D_global_asm_807FDB7D;

extern u8 D_global_asm_807FDB7E;

extern u8 D_global_asm_807FDB7F;

extern u8 D_global_asm_807FDB80;
extern s16 gPlayerLightHeight;
extern f32 gPlayerLightRed;
extern f32 gPlayerLightBlue;
extern f32 gPlayerLightGreen;


typedef struct {
    s32 unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 radius;
    u8 red;
    u8 green;
    u8 blue;
    s8 type;
} CommandState;


typedef struct Command {
    Actor *actor;
    s16 x;
    s16 y;
    s16 z;
    u8 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 type;
} Command;


extern CommandState D_global_asm_807FDB60;

extern Command *D_global_asm_807FDB70;
void commandSetParameters(s16 angleOffset, s16 distance, s16 heightOffset, u8 red, u8 green, u8 blue);
void commandSetColor(s8 red, s8 green, s8 blue);
void commandSetFlags(s8 ambientFlag, s8 directionalFlag);
void commandStateInit(void);
void lightEasePlayerTarget(s16 targetRed, s16 targetBlue, s16 targetGreen, s16 targetHeight);
void addActorRecolor(Actor *actor, s16 x, s16 y, s16 z, u8 radius, u8 red, u8 green, u8 blue, u8 type);
s32 commandApplyToLight(u8 lightIndex, Command *cmd, f32 actorX, f32 actorY, f32 actorZ, s16 playerSlotIndex);
void commandQueueReset(void);


extern Actor *gPlayerPointer;

extern f32 *D_global_asm_8076A0B4;

extern f32 *D_global_asm_8076A0B8;

extern f32 *D_global_asm_8076A0BC;

extern PlayerStruct *character_change_array;

extern f32 D_global_asm_807444CC;

extern f32 D_global_asm_807444D0;

extern f32 D_global_asm_807444D4;

extern f32 D_global_asm_807444D8;

extern f32 D_global_asm_807444DC;

extern f32 D_global_asm_807444E0;



Gfx *actorBuildLightDisplayList(Gfx *glist, Actor *targetActor, s16 playerSlotIndex) {
    u8 is_player;
    FrameMatrices *frame;
    Light *secondary;
    Ambient *primary;
    u8 num_lights;
    s32 pad;
    s16 height_offset;
    s16 angle;
    s16 chunk;
    s16 i;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 inv_distance;
    f32 scale;
    f32 dest_blue;
    f32 dest_green;
    f32 dest_red;
    f32 x;
    f32 y;
    f32 z;
    f32 color[3];

    if (targetActor == gPlayerPointer) {
        is_player = 1;
    } else {
        is_player = 0;
    }
    num_lights = 1;
    frame = D_global_asm_8076A048;
    primary = &frame->lightSets[D_global_asm_807FDB75].a;
    secondary = &frame->lightSets[D_global_asm_807FDB75].l[0];

    if (targetActor->lightNodeId) {
        getBonePosition(targetActor, targetActor->lightNodeId, &x, &y, &z);
    } else {
        x = targetActor->x;
        y = targetActor->y;
        z = targetActor->z;
    }

    if (is_player) {
        dest_red = gPlayerLightRed;
        dest_green = gPlayerLightGreen;
        dest_blue = gPlayerLightBlue;
        height_offset = gPlayerLightHeight;
    } else {
        dest_red = D_global_asm_807FDB7E;
        dest_green = D_global_asm_807FDB7F;
        dest_blue = D_global_asm_807FDB80;
        height_offset = 0;
    }

    chunk = targetActor->chunkIndex;
    if (chunk == -1) {
        chunk = 0;
    }

    if (targetActor->renderFlags & 1) {
        scale = 1.0f;
    } else {
        scale = targetActor->tintA / 15.0f;
    }

    if (targetActor->flags & 0x800000) {
        color[0] = targetActor->tintR / 255.0;
        color[1] = targetActor->tintG / 255.0;
        color[2] = targetActor->tintB / 255.0;
    } else {
        color[0] = D_global_asm_8076A0B4[chunk];
        color[1] = D_global_asm_8076A0B8[chunk];
        color[2] = D_global_asm_8076A0BC[chunk];
    }

    primary->l.col[0] = primary->l.colc[0] = (u8)((D_global_asm_807FDB7C ? color[0] * scale : 1.0) * D_global_asm_807FDB60.red);
    primary->l.col[1] = primary->l.colc[1] = (u8)((D_global_asm_807FDB7C ? color[1] * scale : 1.0) * D_global_asm_807FDB60.green);
    primary->l.col[2] = primary->l.colc[2] = (u8)((D_global_asm_807FDB7C ? color[2] * scale : 1.0) * D_global_asm_807FDB60.blue);

    secondary->l.col[0] = (u8)(s32)((D_global_asm_807FDB7D ? color[0] * scale : 1.0) * dest_red);
    secondary->l.col[1] = (u8)(s32)((D_global_asm_807FDB7D ? color[1] * scale : 1.0) * dest_green);
    secondary->l.col[2] = (u8)(s32)((D_global_asm_807FDB7D ? color[2] * scale : 1.0) * dest_blue);
    secondary->l.colc[0] = secondary->l.col[0];
    secondary->l.colc[1] = secondary->l.col[1];
    secondary->l.colc[2] = secondary->l.col[2];

    angle = mathAngleBetweenPoints2D(x, z, character_change_array[playerSlotIndex].eyeX, character_change_array[playerSlotIndex].eyeZ) + D_global_asm_807FDB76;
    dx = (character_change_array[playerSlotIndex].eyeX - (mathSinF(angle) * D_global_asm_807FDB78)) - x;
    dy = height_offset + D_global_asm_807FDB7A;
    dz = (character_change_array[playerSlotIndex].eyeZ - (mathCosF(angle) * D_global_asm_807FDB78)) - z;
    inv_distance = 127.0f / sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    secondary->l.dir[0] = (s8)(dx * inv_distance);
    secondary->l.dir[1] = (s8)(dy * inv_distance);
    secondary->l.dir[2] = (s8)(dz * inv_distance);

    if (is_player) {
        D_global_asm_807444CC = secondary->l.dir[0];
        D_global_asm_807444D0 = secondary->l.dir[1];
        D_global_asm_807444D4 = secondary->l.dir[2];
        D_global_asm_807444D8 = 10.0f;
        D_global_asm_807444DC = -10.0f;
        D_global_asm_807444E0 = 10.0f;
        gPlayerLightHeight += -gPlayerLightHeight * 0.05;
        gPlayerLightRed += (D_global_asm_807FDB7E - gPlayerLightRed) * 0.05;
        gPlayerLightBlue += (D_global_asm_807FDB7F - gPlayerLightBlue) * 0.05;
        gPlayerLightGreen += (D_global_asm_807FDB80 - gPlayerLightGreen) * 0.05;
    }

    for (i = 0; i < D_global_asm_807FDB74; i++) {
        if (D_global_asm_807FDB70[i].actor == targetActor && commandApplyToLight(num_lights, &D_global_asm_807FDB70[i], x, y, z, playerSlotIndex) != 0) {
            num_lights++;
        }
    }

    if (!(global_properties_bitfield & 2) && (targetActor->collisionFlags & 1)) {
        PlayerState *hit = targetActor->customState;
        if (hit->surfaceTimer != 0 && (object_timer & 2)) {
            secondary->l.col[0] = 0;
            secondary->l.col[1] = 0;
            secondary->l.col[2] = 0;
            secondary->l.colc[0] = 0;
            secondary->l.colc[1] = 0;
            secondary->l.colc[2] = 0;
            primary->l.col[2] = 0;
            primary->l.col[1] = 0;
            primary->l.col[0] = 0;
            primary->l.colc[2] = 0;
            primary->l.colc[1] = 0;
            primary->l.colc[0] = 0;
        }
    }

    for (i = 0; i < num_lights; i++) {
        gSPLight(glist++, &frame->lightSets[D_global_asm_807FDB75].l[i], i + 1);
    }
    gSPLight(glist++, &frame->lightSets[D_global_asm_807FDB75].a, num_lights + 1);
    gSPNumLights(glist++, num_lights);
    gDPPipeSync(glist++);

    D_global_asm_807FDB75++;
    if (D_global_asm_807FDB75 >= 0x18) {
        D_global_asm_807FDB75--;
    }
    return glist;
}

#endif
