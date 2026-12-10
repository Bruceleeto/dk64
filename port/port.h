// Port hooks the game C calls under TARGET_PC.
#ifndef PORT_H
#define PORT_H

// Called by the asset loader (code_6AF80.c) once per freshly loaded file.
void portAssetSwap(s32 table, s32 index, void *buffer, u32 size);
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
