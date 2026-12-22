// commandApplyToLight: C from the decomp_dk64 repo (its src/global/126260_command_queue.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_commandApplyToLight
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


s32 commandApplyToLight(u8 lightIndex, Command *cmd, f32 actorX, f32 actorY, f32 actorZ, s16 playerSlotIndex) {
    f32 dist;
    f64 dist_d;
    Light *lights;
    Ambient *ambient;
    Light *slot_light;
    f32 intensity;
    f64 falloff;
    f64 dy_d;
    u8 c;
    f32 factor;
    FrameMatrices *fb;

    fb = D_global_asm_8076A048;
    lights = fb->lightSets[D_global_asm_807FDB75].l;
    ambient = &fb->lightSets[D_global_asm_807FDB75].a;
    slot_light = &fb->lightSets[D_global_asm_807FDB75].l[lightIndex];

    if (lightIndex >= 7) {
        return 0;
    }

    if (cmd->type == 5) {
        dist_d = sqrtf(SQ(actorX - cmd->x) + SQ(actorZ - cmd->z));
        dist = MAX(dist_d, 0.001);
        factor = MAX(1.0, dist - cmd->radius / 2);
        falloff = (f32)cmd->radius / (0.5 * factor * factor);
        intensity = MIN(1.0, falloff);
        if (cmd->y + 50 < actorY) {
            dy_d = MIN(20.0, actorY - cmd->y - 50.0f);
            intensity *= 1.0 - dy_d / 20.0;
        }
    } else {
        dist_d = sqrtf(SQ(actorX - cmd->x) + SQ(actorY - cmd->y) + SQ(actorZ - cmd->z));
        dist = MAX(dist_d, 0.001);
        intensity = 1.0f;
    }

    if (cmd->type == 5) {
        if (intensity > 0.1) {
            c = lights->l.col[0] + (cmd->red - lights->l.col[0]) * intensity;
            lights->l.colc[0] = c;
            lights->l.col[0] = c;

            c = lights->l.col[1] + (cmd->green - lights->l.col[1]) * intensity;
            lights->l.colc[1] = c;
            lights->l.col[1] = c;

            c = lights->l.col[2] + (cmd->blue - lights->l.col[2]) * intensity;
            lights->l.colc[2] = c;
            lights->l.col[2] = c;

            c = ambient->l.col[0] + (ambient->l.col[0] / 2.0 - ambient->l.col[0]) * intensity;
            ambient->l.colc[0] = c;
            ambient->l.col[0] = c;

            c = ambient->l.col[1] + (ambient->l.col[1] / 2.0 - ambient->l.col[1]) * intensity;
            ambient->l.colc[1] = c;
            ambient->l.col[1] = c;

            c = ambient->l.col[2] + (ambient->l.col[2] / 2.0 - ambient->l.col[2]) * intensity;
            ambient->l.colc[2] = c;
            ambient->l.col[2] = c;
        }
        return 0;
    }

    if (intensity > 0.02) {
        c = cmd->red * intensity;
        slot_light->l.colc[0] = c;
        slot_light->l.col[0] = c;

        c = cmd->green * intensity;
        slot_light->l.colc[1] = c;
        slot_light->l.col[1] = c;

        c = cmd->blue * intensity;
        slot_light->l.colc[2] = c;
        slot_light->l.col[2] = c;

        factor = 127.0f / dist; // FAKE: reuse of factor for 127/dist raises adjsave 1.5->3.0, colours factor $f2
        slot_light->l.dir[0] = (cmd->x - actorX) * factor;
        slot_light->l.dir[1] = (cmd->y - actorY) * factor;
        slot_light->l.dir[2] = (cmd->z - actorZ) * factor;
        return 1;
    }

    return 0;
}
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
Gfx *actorBuildLightDisplayList(Gfx *glist, Actor *targetActor, s16 playerSlotIndex);

#endif
