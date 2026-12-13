// renderEntryListSortByDistance: C from the decomp_dk64 repo (its src/global/35000_render_entry.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_renderEntryListSortByDistance
#include "common.h"
#include "render.h"
#include "sched.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/70FD0_collision_geometry.h"


extern RenderEntry *gRenderListWorld;

extern RenderEntry *gRenderListPending;

extern RenderEntry *gRenderListScreen;

extern RenderEntry *D_global_asm_807F5FFC;
void renderEntryListsReset(void);
s32 renderEntryIsTranslucent(u8 renderType, void *object);
void renderEntryListFreeTranslucent(void);
RenderEntry *renderEntryAddOrUpdate(RenderEntry *list, u8 type, void *targetId, f32 posX, f32 posY, f32 posZ, s16 maxDist, s16 priority, u8 autoPurge, s16 chunkIndex, u8 listIndex);
RenderEntry *renderEntryRemove(RenderEntry *list, void *targetId, u8 listIndex, u8 *outFound);
void renderEntryListFree(RenderEntry *list);
RenderEntry *renderEntryListPurgeUntouched(RenderEntry *list);
void renderEntryListClearTouched(RenderEntry *list);
void renderEntrySetDistanceOverride(RenderEntry *list, void *targetId, u8 listIndex, u8 forceInfiniteDist, u8 *outFound);



RenderEntry *renderEntryListSortByDistance(RenderEntry *list, f32 camX, f32 camY, f32 camZ, RenderEntry **outClosest) {
    RenderEntry *node;
    f32 dx;
    f32 dy;
    f32 dz;
    RenderEntry *head;
    RenderEntry *cur;
    RenderEntry *ins;
    s32 inserted;
    f32 insKey;
    f32 dist;
    f32 key;
    RenderEntry *next;

    dist = 0.0f;
    node = list;
    head = list;
    *outClosest = NULL;
    while (node != NULL) {
        dx = node->x - camX;
        dy = node->y - camY;
        dz = node->z - camZ;
        if (node->camDist != -1.0) {
            node->camDist = sqrtf(dx * dx + dy * dy + dz * dz);
        }
        node = node->next;
    }
    if (head != NULL) {
        if (head->camDist < head->maxDist || head->maxDist == -2) {
            *outClosest = head;
            if (head->maxDist == -2) {
                dist = 9999.0f;
            } else {
                dist = head->camDist;
            }
        }
        cur = head->next;
        while (cur != NULL) {
            inserted = 0;
            if ((dist < cur->camDist && cur->camDist < cur->maxDist) || cur->maxDist == -2) {
                *outClosest = cur;
                if (cur->maxDist == -2) {
                    dist = 9999.0f;
                } else {
                    dist = cur->camDist;
                }
            }
            key = (cur->maxDist < cur->camDist) ? 9999.0 : cur->camDist;
            ins = cur->prev;
            while (ins != NULL && inserted == 0) {
                insKey = (ins->maxDist < ins->camDist) ? 9999.0 : ins->camDist;
                if (key <= insKey || cur->maxDist == -2) {
                    inserted = 1;
                    if (ins != cur->prev) {
                        cur->prev->next = cur->next;
                        if (cur->next != NULL) {
                            cur->next->prev = cur->prev;
                        }
                        next = ins->next;
                        ins->next = cur;
                        cur->next = next;
                        if (cur->next != NULL) {
                            cur->next->prev = cur;
                        }
                        cur->prev = ins;
                    }
                }
                ins = ins->prev;
            }
            if (inserted == 0) {
                cur->prev->next = cur->next;
                if (cur->next != NULL) {
                    cur->next->prev = cur->prev;
                }
                cur->prev = NULL;
                cur->next = head;
                head->prev = cur;
                head = cur;
            }
            cur = cur->next;
        }
    }
    return head;
}


extern FrameMatrices *D_global_asm_8076A048;

extern u8 D_global_asm_807F6009;

extern Mtx D_2000180;
Gfx *renderEntryListBuildDisplayList(Gfx *glist, RenderEntry *list, f32 camX, f32 camY, f32 camZ, s32 renderMask, s16 layer, u8 playerIndex);



extern u8 D_global_asm_807444FC;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;
Gfx *renderActorEntryBuildDisplayList(FrameMatrices *frame, Actor *actor, Gfx *glist, u8 playerIndex);
void actorBuildModelMatrix(Actor *actor, f32 *dst);
void actorBuildModelMatrixFromAngles(Actor *actor, f32 *dst, f32 pitch, f32 roll, f32 yaw);
void renderActor(Actor *actor, u8 concat);

#endif
