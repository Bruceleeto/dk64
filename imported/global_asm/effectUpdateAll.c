// effectUpdateAll: C from the decomp_dk64 repo (its src/global/119370_effect_grid.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_effectUpdateAll
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "render.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"

extern u8 D_global_asm_807444FC;

extern u8 D_global_asm_80750AB4;

extern u8 gHiResScale;

extern PlayerStruct *character_change_array;

extern Actor *gPlayerPointer;

extern u8 D_global_asm_807F6009;

extern void *D_global_asm_807F600C;

extern u8 cc_player_index;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern Mtx D_2000000;

extern Mtx D_20000C0;

extern Mtx D_2000180;

extern Mtx D_2000200;


extern s16 sEffectScreenRotation;

extern EffectGridNode *D_global_asm_807FDB00;

extern EffectNode *D_global_asm_807FDB04;

extern EffectNode *sEffectListTail;

extern u8 sEffectPendingColorR;

extern u8 sEffectPendingColorG;

extern u8 sEffectPendingColorB;

extern u8 sEffectPendingColorA;

extern s32 sEffectPendingDuration;

extern EffectCallback sEffectPendingCallback;

extern u8 sEffectPendingDepth;

extern s16 sEffectPendingStartDelay;

extern u8 sEffectPendingFrameDelay;

extern u8 sEffectPendingScreenSpace;

extern f32 sEffectPendingScaleX;

extern f32 sEffectPendingScaleY;

extern u8 sEffectPendingHasScale;

extern s32 sEffectPendingSpeed;

extern s32 sEffectPendingStartFrame;

extern u16 sEffectPendingFlags;

extern s16 sEffectPendingChunkFilter;

extern s16 sEffectPendingMaxDist;

extern s16 sEffectPendingBoundsMinX;

extern s16 sEffectPendingBoundsMinY;

extern s16 sEffectPendingBoundsMaxX;

extern s16 sEffectPendingBoundsMaxY;


// Effect sprite sheets (124780.c), in address order.
extern EffectGridAsset D_8071FA80, D_8071FAAC, D_8071FAD8, D_8071FAF0, D_global_asm_8071FB08;

extern EffectGridAsset D_global_asm_8071FB34, D_global_asm_8071FB54, D_8071FB88, gEffectSpriteDustPuffBrown, D_global_asm_8071FBC8;

extern EffectGridAsset gEffectSpriteRing, D_global_asm_8071FC0C, D_global_asm_8071FC40, D_global_asm_8071FC58, D_global_asm_8071FC8C;

extern EffectGridAsset gEffectSpriteSparkleGreen, D_8071FCF4, D_8071FD50, D_8071FDAC, D_global_asm_8071FE08;

extern EffectGridAsset D_8071FE3C, gEffectSpriteBarrelDebrisDark, gEffectSpriteBarrelDebrisLight, gEffectSpriteBarrelDebrisPlank, gEffectSpriteWaterRipple;

extern EffectGridAsset sEffectImpactPuffConfig, gEffectSpriteDustPuff, D_global_asm_8071FF40, gEffectSpriteSleepZ, D_8071FF70;

extern EffectGridAsset D_8071FF88, D_global_asm_8071FFA0, gEffectSpriteMelonWobble, D_global_asm_80720020, D_global_asm_80720054;

extern EffectGridAsset D_global_asm_8072006C, gEffectSpritePeanut, gEffectSpriteMuzzleFlash, D_global_asm_807200EC, D_global_asm_80720120;

extern EffectGridAsset D_global_asm_8072014C, D_80720180, gEffectSpritePineapple, gEffectSpriteFlame, D_global_asm_80720268;

extern EffectGridAsset gEffectSpriteGrape, gEffectSpriteMelonSplat, D_global_asm_8072030C, D_global_asm_80720340, D_global_asm_8072038C;

extern EffectGridAsset gEffectSpriteCoinRed, gEffectSpriteCoinGreen, gEffectSpriteCoinBlue, gEffectSpriteCoinYellow, gEffectSpriteCoinPurple;

extern EffectGridAsset D_80720464, gEffectSpriteFilm, gEffectSpriteOrange, gEffectSpriteCrystal, gEffectSpriteGoldenBanana;

extern EffectGridAsset gEffectSpriteBananaMedal, gEffectSpriteBananaRed, gEffectSpriteBananaGreen, gEffectSpriteBananaBlue, gEffectSpriteBananaYellow;

extern EffectGridAsset gEffectSpriteBananaPurple, gEffectSpriteChaserRemains, D_80720690, gEffectSpriteCoconut, gEffectSpriteCoconutShard;

extern EffectGridAsset gEffectSpriteMelonSlice, gEffectSpriteShardGold, gEffectSpriteCrate, gEffectSpriteDkCoin, gEffectSpriteBlueprintBlue;

extern EffectGridAsset gEffectSpriteCannonball, D_80720830, gEffectSpriteFeather, gEffectSpriteGuitar, gEffectSpriteBongos;

extern EffectGridAsset gEffectSpriteSaxophone, gEffectSpriteTriangle, gEffectSpriteTrombone, gEffectSpriteNotePairYellow, gEffectSpriteNoteYellow;

extern EffectGridAsset gEffectSpriteNoteGreen, gEffectSpriteNotePairPink, gEffectSpriteNotePairRed, gEffectSpriteNoteRed, gEffectSpriteNotePairPaleBlue;

extern EffectGridAsset gEffectSpriteBlueprintRed, gEffectSpriteBlueprintGreen, gEffectSpriteBlueprintYellow, gEffectSpriteBlueprintPurple, D_global_asm_80720A7C;

extern EffectGridAsset D_80720AA0, D_80720AB8, D_80720AD0, D_80720AE8, gEffectSpriteCloud;

extern EffectGridAsset gEffectSpriteLightningArc, gEffectSpriteWaterDroplet, D_80720B70, D_80720B88, gEffectSpriteGrapeShard;

extern EffectGridAsset D_global_asm_80720BC4, D_global_asm_80720BE8, gControlStickSprite, D_80720C64, gEffectSpriteWaterDrip;

extern EffectGridAsset D_global_asm_80720CF0, D_global_asm_80720D14, gZButtonSprite, gCDownButtonSprite, gCUpButtonSprite;

extern EffectGridAsset D_80720DA4, D_80720DC8, gEffectSpriteBurstGreen, gEffectSpriteTargetRing, gEffectSpriteGooGreen;

extern EffectGridAsset gEffectSpriteStrawTuft, gEffectSpriteStrawBundle, D_80720E74, gEffectSpriteStrawWisp, gEffectSpritePlankRed;

extern EffectGridAsset gEffectSpriteBananaBunchGreen, gEffectSpriteBananaBunchRed, gEffectSpriteBananaBunchBlue, gEffectSpriteBananaBunchYellow, gEffectSpriteBananaBunchPurple;

extern EffectGridAsset gEffectSpriteBananaBalloonGreen, gEffectSpriteBananaBalloonRed, gEffectSpriteBananaBalloonYellow, gEffectSpriteBananaBalloonBlue, gEffectSpriteBananaBalloonPurple;

extern EffectGridAsset gRButtonSprite, D_80721070, gFairySprite, gEffectSpriteKey, gCrownSprite;

extern EffectGridAsset gEffectSpriteRareCoin, gEffectSpriteNintendoCoin, gEffectSpriteNoSign, gEffectSpriteHeadphones, D_80721194;

extern EffectGridAsset gStartButtonSprite, gEffectSpriteQuestionMark, gEffectSpriteCandyHead, gEffectSpriteCrankyHead, gEffectSpriteSnideHead;

extern EffectGridAsset gEffectSpriteFunkyHead, gEffectSpriteArrow, gEffectSpriteTwinkle, D_global_asm_807212B0, D_global_asm_807212C8;

extern EffectGridAsset gEffectSpriteLeaf, D_80721300, D_80721318, D_80721330, D_80721358;

extern EffectGridAsset gEffectSpriteRainbowCoin, gEffectSpriteGlowOrange, gEffectSpriteFlameTongue, D_807213F4, effectAssetPathTrail;

extern EffectGridAsset D_8072142C, gEffectSpriteBarrelEnd, D_8072145C, gEffectSpriteBananaBunchRainbow, gEffectSpriteDkHead;

extern EffectGridAsset gEffectSpriteDiddyHead, gEffectSpriteLankyHead, gEffectSpriteTinyHead, gEffectSpriteChunkyHead, gCheckMarkSprite;

extern EffectGridAsset gEffectSpriteWrinkly;
extern EffectGridAsset *D_global_asm_80755390[176];
void effectResetLists(void);
EffectGridAsset *effectGridFindByTargetId(s32 targetId);
void effectGridGetByteDimensions(EffectGridAsset *asset, u8 *outW, u8 *outH);
void effectGridGetCellDimensions(EffectGridAsset *asset, s16 *outCellW, s16 *outCellH);
void effectGridGetScaledDimensions(EffectGridAsset *asset, s16 *outScaledW, s16 *outScaledH);
void effectGridRegister(EffectGridAsset *asset);
void effectSetStartFrame(s32 param);
void effectSetSpeed(s32 initSpeed);
void effectSetScreenSpace(void);
void effectSetStartDelay(s16 delay);
void effectSetScreenRotation(s16 degrees);
void effectSetCallback(EffectCallback callback);
void effectSetFrameDelay(u8 frameDelay);
void effectSetMaxDistance(s16 maxDistance);
void effectSetDepth(u8 depth);
void changeActorColor(u8 r, u8 g, u8 b, u8 a);
void effectSetDuration(s32 duration);
void effectSetScale(f32 scaleX, f32 scaleY);
void effectSetFlags(s16 flags);
void effectFlagsOr(u8 flagBits);
void effectSetChunkFilter(s16 chunk);
void effectSetBounds(s16 minX, s16 minY, s16 maxX, s16 maxY);
void effectResetState(void);
void effectCreateAtModelNode(EffectGridAsset *asset, f32 scale, s32 modelSlot, s32 nodeIndex, u8 anchorType);
EffectNode *effectCreateAtActorBone(EffectGridAsset *asset, f32 scale, Actor *actor, s32 boneIndex, u8 anchorType);
EffectNode *drawSpriteAtPosition(EffectGridAsset *asset, f32 scale, f32 x, f32 y, f32 z);
EffectNode *effectCreate(EffectGridAsset *asset, f32 scale, f32 posX, f32 posY, f32 posZ, Actor *owner, s32 modelSlot, s32 nodeIndex, u8 anchorType);
void effectBuildGridVertices(EffectNode *effect);


void effectUpdateAll(u8 paused) {
    EffectNode *effect;
    u8 isDone;
    EffectGridNode *grid;
    s32 i;

    for (effect = D_global_asm_807FDB04; effect != NULL; effect = effect->next) {
        if (effect->startDelay == 0) {
            effect->state = 0;
            effect->freePending = 0;
            effect->displayListIndex = 0;
            effect->grid->lastUsedFrame = object_timer;
            effect->flags &= ~0x10;
            switch (effect->anchorType) {
            case EFFECT_ANCHOR_MODEL_NODE:
                modelSlotGetNodePos(effect->modelSlot, 1, effect->nodeIndex, &effect->x, &effect->y, &effect->z);
                break;
            case EFFECT_ANCHOR_ACTOR_BONE:
                if ((effect->owner->flags & 0x200) != 0 || effect->owner->sub4 == NULL) {
                    getBonePosition(effect->owner, effect->nodeIndex, &effect->x, &effect->y, &effect->z);
                } else {
                    effect->flags |= 0x10;
                }
                break;
            }
            isDone = 0;
            if (!paused || (effect->flags & 1)) {
                if (effect->callback != NULL) {
                    effect->callback(effect, &isDone);
                }
            } else if (effect->callback != NULL) {
                for (i = 0; i < D_global_asm_80750AB4; i++) {
                    if (character_change_array[i].active != 0) {
                        memcpy(&effect->matrices[i][D_global_asm_807444FC], &effect->matrices[i][D_global_asm_807444FC ^ 1], sizeof(Mtx));
                    }
                }
                effect->state = 3;
            }
            if (effect->frame == effect->grid->frameCount) {
                effect->frame = 0;
                effect->durationTimer++;
                if (effect->durationTimer == effect->duration && effect->duration != -1) {
                    effect->freePending = 1;
                }
            }
            if (isDone != 0) {
                effect->freePending = 1;
            }
            if (effect->freePending != 0) {
                effectFreeAndUnlink(effect);
            } else {
                for (i = 1; i < D_global_asm_80750AB4; i++) {
                    if (character_change_array[i].active != 0) {
                        memcpy(&effect->matrices[i][D_global_asm_807444FC], &effect->matrices[0][D_global_asm_807444FC], sizeof(Mtx));
                    }
                }
                if (effect->state != 3) {
                    for (i = 0; i < D_global_asm_80750AB4; i++) {
                        if (character_change_array[i].active != 0) {
                            effectComputeTransformMatrix(&effect->matrices[i][D_global_asm_807444FC], effect->state,
                                                         effect->scaleX, effect->scaleY,
                                                         character_change_array[i].eyeX, character_change_array[i].eyeY, character_change_array[i].eyeZ,
                                                         effect->x, effect->y, effect->z, effect->mode);
                        }
                    }
                    effect->state = 3;
                }
                if (effect->mode == 0) {
                    s32 listIndex;
                    if (effect->flags & 4) {
                        listIndex = 4;
                        if (!(effect->flags & 8)) {
                            effect->chunk = mapChunkFindByPosition(effect->x, effect->y, effect->z, 0);
                        }
                    } else {
                        listIndex = 1;
                    }
                    renderEntryAddOrUpdate(0, RENDER_OBJ_EFFECT_GRID, effect, effect->x, effect->y, effect->z, effect->maxDistance, 0, 1, -1, listIndex);
                } else {
                    renderEntryAddOrUpdate(0, RENDER_OBJ_EFFECT_GRID, effect, effect->x, effect->y, effect->z, 0, 0, 1, -1, 3);
                }
                effectLoadFrameAssets(effect->grid->data, effect->grid->altCategory, effect->grid->slots,
                                      effect->cellCount, effect->frame, effect->frames);
                if (!paused || (effect->flags & 1)) {
                    effect->frameTimer++;
                    if (effect->frameTimer == effect->frameDelay) {
                        effect->frame++;
                        effect->frameTimer = 0;
                    }
                }
            }
            effect->flags |= 8;
        } else if (!paused || (effect->flags & 1)) {
            effect->startDelay--;
        }
    }
    for (grid = D_global_asm_807FDB00; grid != NULL; grid = grid->next) {
        if (object_timer - grid->lastUsedFrame <= 10 && grid->lastUsedFrame != -1) {
            for (i = 0; i < grid->frameCount * grid->width * grid->height; i++) {
                if (grid->slots[i].frame != -1) {
                    if (object_timer - grid->lastUsedFrame == 10) {
                        assetFreeBuffer(grid->slots[i].buffer, 0x319, 0x1F);
                        grid->slots[i].frame = -1;
                    }
                }
            }
        }
    }
}
void effectFreeByOwner(Actor *owner);
void effectFreeAll(void);
void effectFreeAndUnlink(EffectNode *effect);
void effectLoadFrameAssets(s16 *assetIds, u8 altCategory, EffectGridSlot *slots, s32 count, s32 frame, void **outFrames);
void effectComputeTransformMatrix(Mtx *dst, u8 state, f32 scaleX, f32 scaleY, f32 camX, f32 camY, f32 camZ, f32 x, f32 y, f32 z, u8 mode);
f32 distance3D(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);
Gfx *effectGridBuildDisplayList(EffectNode *effect, Gfx *inGlist, s16 chunk);

#endif
