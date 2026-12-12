// Port hooks the game C calls under TARGET_PC.
#ifndef PORT_H
#define PORT_H

// Called by the asset loader (code_6AF80.c) once per freshly loaded file.
void portAssetSwap(s32 table, s32 index, void *buffer, u32 size);
s32 pc_pack_file(s32 table, s32 index, void *dst, u32 cap, s32 *ready); // linux/reimpl.c: -1 without a pack
void portNatFileLoaded(s32 table, s32 index, void *buf, u32 size); // linux/gfx/gfx_native.c
void portNatMemFreed(void *p);                                   // linux/gfx/gfx_native.c
// zeros after each texture file the game loads (code_6AF80.c getPointerTableFile; tools/pc_texwalk.c matches it)
#define PC_TEXTURE_TAIL 0x400
void portAssetQueued(s32 slot, s32 table, s32 index, void *buffer, u32 size);
void portAssetDrained(s32 slot);
void portSwapCollisionTris(void *tris, u32 size);
void portSwap16(void *p, u32 count);
void portSwap32(void *p, u32 count);
// Audio (port/endian/audio_swap.c): a bank file before alBnkfNew, a sequence header before n_alCSeqNew.
void portSwapBankFile(void *ctl);
void portSwapSeqHeader(void *hdr);
// The renderer keeps framebuffers big-endian, as RDRAM; CPU writes to one must be reported.
void portGfxCpuWrote(const void *p, u32 len);

#endif
