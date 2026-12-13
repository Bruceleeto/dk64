// actorTargetTableLoad: C from the decomp_dk64 repo (its src/global/67890_target_table.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorTargetTableLoad
#include "common.h"
#include "actor.h"
#include "map.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/67890_target_table.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"


typedef struct ActorTargetQuad {
    /* 0x00 */ f32 texCoords[4][2];
    /* 0x20 */ s16 x[4];
    /* 0x28 */ s16 y[4];
    /* 0x30 */ s16 z[4];
    /* 0x38 */ s16 portalSlot;
    /* 0x3A */ s16 fadeStart;
    /* 0x3C */ s16 fadeEnd;
    /* 0x3E */ u8 alphaNear;
    /* 0x3F */ u8 alphaFar;
} ActorTargetQuad;
 // size = 0x40

typedef struct ActorTargetDistanceEntry {
    /* 0x00 */ f32 distance;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ u8 alpha;
    /* 0x11 */ u8 visible;
    /* 0x12 */ u8 scrollS;
    /* 0x13 */ u8 scrollT;
} ActorTargetDistanceEntry;
 // size = 0x14

extern ActorTargetQuad *D_global_asm_807F93F0;

extern ActorTargetDistanceEntry *D_global_asm_807F93F4;

extern s32 D_global_asm_807F93F8;

extern Vtx *D_global_asm_807F93FC;

extern void *D_global_asm_807F9400;

extern u8 *D_global_asm_807F6C2C;


void actorTargetTableLoad(MapFileHeader *header) {
    u8 *base;
    s32 i;
    s32 j;
    s32 vtxIndex;

    base = (u8 *)header;
    vtxIndex = 0;
    D_global_asm_807F93F8 = *(s32 *)(base + header->targetQuadsOff);
    if (D_global_asm_807F93F8 != 0) {
        D_global_asm_807F93F0 = (ActorTargetQuad *)(base + header->targetQuadsOff + 4);
        D_global_asm_807F93F4 = malloc(D_global_asm_807F93F8 * sizeof(ActorTargetDistanceEntry));
        D_global_asm_807F93FC = malloc(D_global_asm_807F93F8 * sizeof(Vtx) * 4);
        for (i = 0; i < D_global_asm_807F93F8; i++) {
            for (j = 0; j < 4; j++) {
                D_global_asm_807F93FC[vtxIndex].v.ob[0] = D_global_asm_807F93F0[i].x[j];
                D_global_asm_807F93FC[vtxIndex].v.ob[1] = D_global_asm_807F93F0[i].y[j];
                D_global_asm_807F93FC[vtxIndex].v.ob[2] = D_global_asm_807F93F0[i].z[j];
                D_global_asm_807F93FC[vtxIndex].v.tc[0] = (s32)(D_global_asm_807F93F0[i].texCoords[j][0] * 50.0f) << 5;
                D_global_asm_807F93FC[vtxIndex].v.tc[1] = (s32)(D_global_asm_807F93F0[i].texCoords[j][1] * 50.0f) << 5;
                vtxIndex++;
            }

            D_global_asm_807F93F4[i].centerX = (D_global_asm_807F93F0[i].x[0] + D_global_asm_807F93F0[i].x[1] + D_global_asm_807F93F0[i].x[2] + D_global_asm_807F93F0[i].x[3]) * 0.25;
            D_global_asm_807F93F4[i].centerY = (D_global_asm_807F93F0[i].y[0] + D_global_asm_807F93F0[i].y[1] + D_global_asm_807F93F0[i].y[2] + D_global_asm_807F93F0[i].y[3]) * 0.25;
            D_global_asm_807F93F4[i].centerZ = (D_global_asm_807F93F0[i].z[0] + D_global_asm_807F93F0[i].z[1] + D_global_asm_807F93F0[i].z[2] + D_global_asm_807F93F0[i].z[3]) * 0.25;
        }
        D_global_asm_807F9400 = getPointerTableFile(7, 0x3C7, 1, 0);
    }
}
s32 actorTargetTableHasPortalSlot(s32 portalSlot);
void actorCalculateTargetDistancesAndAngles(f32 camX, f32 camY, f32 camZ);
Gfx *renderDepthSortedTargets(Gfx *glist);
Gfx *renderTargetQuad(Gfx *glist, s32 targetIdx);

#endif
