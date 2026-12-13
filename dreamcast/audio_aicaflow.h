// DK64's music and sound effects on the Dreamcast's AICA, through AICAflow (third_party/aicaflow), as DKR
// plays its own (../Diddy-Kong-Racing/dreamcast/audio_aicaflow.c). tools/dc_aicaflow.py converts every song
// and sound offline; the game's sound player (n_sndplayer.c) and its four sequence players (code_6710.c and
// the alSeqp/alCSP calls in src/global_asm/audio) call in here instead of the N64 synthesizer, which no
// longer runs (DK64_AICAFLOW, Makefile.dc).
//
// Game threads take turns (linux/reimpl.c), so these calls never overlap. AICAflow's own event thread only
// queues the instances that ended; dk64_afx_update takes them.
#ifndef DK64_AUDIO_AICAFLOW_H
#define DK64_AUDIO_AICAFLOW_H

// The audio thread (audioThreadMain): once before its loop, and then once per audio frame (every other VI)
// in place of building an audio task.
int dk64_afx_init(void);
void dk64_afx_update(void);
// A map starts (code_FB0.c): its pack of sounds (dreamcast/dk64.afsfx) replaces the last map's.
void dk64_afx_scene(unsigned map);

// Sound effects. owner is the sound player's state for the sound (struct sndstate), which stays allocated
// until sndp_aicaflow_complete hands it back. play returns 0 when the sound started, 1 when it waits for a
// voice (then sndp_aicaflow_started or sndp_aicaflow_complete follows), and a negative value when it can't
// play (the caller frees owner).
int dk64_afx_sfx_play(unsigned id, void *owner, unsigned priority);
// gain 0..255 (linear), pitch a ratio, pan 0..127 (64 centre), fx the sound player's fxmix (0..127 plus the
// sound's own send).
void dk64_afx_sfx_controls(void *owner, unsigned gain, float pitch, unsigned pan, unsigned fx);
void dk64_afx_sfx_gain(void *owner, unsigned gain);
void dk64_afx_sfx_pitch(void *owner, float pitch);
void dk64_afx_sfx_pan(void *owner, unsigned pan);
void dk64_afx_sfx_fx(void *owner, unsigned fx);
void dk64_afx_sfx_priority(void *owner, unsigned priority);
// Returns 1 if the sound was still waiting for a voice: then it is forgotten and the caller frees it now.
int dk64_afx_sfx_stop(void *owner);
// Called by the runtime, defined by the sound player (n_sndplayer.c).
void sndp_aicaflow_started(void *owner);
void sndp_aicaflow_complete(void *owner);

// The sequence players, 0..3 (D_global_asm_8076BF20). dk64AfxPlayer (code_6710.c) finds a player's index.
int dk64AfxPlayer(void *seqp);
// seqLoadAndPlay: stops the player's song, makes song resident, starts it with its channels at full level.
void dk64_afx_music_play(int player, unsigned song);
// alCSPPlay on a stopped player: its song again, from the top.
void dk64_afx_music_resume(int player);
void dk64_afx_music_stop(int player);
// alSeqpGetState: 1 playing, 0 stopped.
int dk64_afx_music_state(int player);
// alSeqpSetVol: the N64 player's volume, 0..0x7FFF.
void dk64_afx_music_volume(int player, int volume);
// The song's tempo in microseconds per beat: what alSeqpGetTempo reads and alSeqpSetTempo sets.
int dk64_afx_music_tempo_get(int player);
void dk64_afx_music_tempo_set(int player, int us_per_beat);
// A MIDI message the game sends the player: DK64's channel level controllers (n_csplayer.c).
void dk64_afx_music_midi(int player, unsigned status, unsigned byte1, unsigned byte2);

#endif
