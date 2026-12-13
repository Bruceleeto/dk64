// DK64's music and sound effects through AICAflow: see audio_aicaflow.h. Modelled on DKR's
// dreamcast/audio_aicaflow.c: the same sound slots, end ring, preemption, controls and room reverb, with
// DK64's four sequence players and its channel level controllers in place of DKR's one song and jingles.
#include "audio_aicaflow.h"

#include <aicaflow/bank.h>
#include <aicaflow/codec.h>
#include <aicaflow/dsp.h>
#include <aicaflow/host.h>
#include <aicaflow/pan.h>
#include <aicaflow/song.h>
#include <kos.h>
#include <malloc.h>
#include <stdalign.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "manifest.h" // tools/dc_aicaflow.py

extern const char *gPcMount; // linux/main.c: /cd or /pc

#define SFX_SLOTS 32       // sounds playing at once (the AICA has 64 channels; songs take the rest)
#define SOUND_CACHE 128    // sounds no pack holds, kept loaded once played
#define SONG_CACHE 8       // songs kept loaded, the four players' among them
#define PLAYERS 4
#define PENDING 32         // sounds waiting for a voice
#define PENDING_TRIES 6    // audio frames a sound waits before it is dropped (the N64 player tries twice, 33 ms apart)
#define MUSIC_INSTANCES 8  // the players' songs, and the ones still ending

#define SFX_DIRTY_GAIN 1u
#define SFX_DIRTY_PITCH 2u
#define SFX_DIRTY_PAN 4u
#define SFX_DIRTY_FX 8u

// A busy driver lock is a moment's wait; an asset an ended instance still holds is freed as soon as
// AICAflow's event thread has recycled the instance.
#define AFX_RETRY(call) ({ \
    int retry_result; \
    unsigned retry_count = 0; \
    while (((retry_result = (call)) == -AFX_BUSY || retry_result == -AFX_ASSET_REFERENCED) && ++retry_count < 250) \
        thd_sleep(1); \
    retry_result; \
})

alignas(32) static const unsigned char sFirmware[] = {
#embed "../third_party/aicaflow/firmware/aicaflow.drv"
};

typedef struct {
    uint16_t id;
    uint16_t channels;
    afx_asset_t flow;
    uint16_t *fields; // each channel's setup, which the controls scale
} Sound;

typedef struct {
    afx_bank_t bank;
    Sound *sounds;
    uint16_t count;
} SoundBank;

typedef struct {
    SoundBank bank; // one sound
    uint32_t used;  // when it last played
} CachedSound;

typedef struct {
    afx_bank_t bank;
    afx_asset_t flow; // an AFM (a song that loops for ever) or an AFX
    uint16_t song;    // 0: free
    uint8_t loops;
    uint32_t used;
} Song;

typedef struct {
    void *owner; // NULL once preempted: its end then frees nothing
    afx_instance_t instance;
    const SoundBank *bank;
    const Sound *sound;
    uint32_t dirty;
    uint8_t gain, pan, fx, priority, initializing, stopping;
    float pitch;
} Slot;

typedef struct {
    void *owner;
    uint16_t id;
    uint8_t priority, tries;
} Pending;

typedef struct {
    afx_instance_t instance;
    Song *song;
    int8_t player; // -1 once the player has moved on
} MusicInstance;

// A sequence player, as the game sees it, and its channels' levels as n_csplayer.c keeps them.
typedef struct {
    MusicInstance *playing; // NULL until activated, and once ended
    Song *song;             // resident song, or NULL if it couldn't load
    uint16_t number;        // the song the game set
    uint8_t wanted;         // playing as far as the game knows
    uint8_t gain;
    uint32_t tempo;         // microseconds per beat
    uint8_t level[16], target[16], rate[16]; // chanState unk0d, unk0e, unk0f
    uint32_t step_us;       // time towards the next fade step
    uint32_t dirty;         // 1 gain, 2 tempo, 4 lanes
    uint32_t lanes_dirty;
} Player;

static int sReady;
static SoundBank sCore, sScene;
static unsigned sSceneMap = ~0u;
static CachedSound sCache[SOUND_CACHE];
static Song sSongs[SONG_CACHE];
static Slot sSlots[SFX_SLOTS];
static Pending sPending[PENDING];
static MusicInstance sMusic[MUSIC_INSTANCES];
static Player sPlayers[PLAYERS];
static uint32_t sClock; // audio frames, for the caches' least recently used
static uint64_t sLastUs;

// ---------------------------------------------------------------- files

static int read_asset(const char *path, uint8_t **out_data, uint32_t *out_size) {
    FILE *file = fopen(path, "rb");
    long length;
    uint8_t *data;
    if (!file) return -AFX_BAD_BOUNDS;
    if (fseek(file, 0, SEEK_END) || (length = ftell(file)) <= 0 || length > AFX_ASSET_MAX || fseek(file, 0, SEEK_SET)) {
        fclose(file);
        return -AFX_BAD_BOUNDS;
    }
    data = memalign(32, (size_t)length);
    if (!data) {
        fclose(file);
        return -AFX_NO_HOST_RAM;
    }
    if (fread(data, 1, (size_t)length, file) != (size_t)length) {
        free(data);
        fclose(file);
        return -AFX_BAD_BOUNDS;
    }
    fclose(file);
    *out_data = data;
    *out_size = (uint32_t)length;
    return AFX_OK;
}

// ---------------------------------------------------------------- ended instances

static void sfx_ended(Slot *slot) {
    void *owner = slot->owner;
    *slot = (Slot){0};
    if (owner) sndp_aicaflow_complete(owner);
}

static void music_ended(MusicInstance *music) {
    if (music->player >= 0) {
        Player *player = &sPlayers[music->player];
        player->playing = NULL;
        // A song that ends (it has no endless loop) leaves its player stopped, as the N64's does.
        player->wanted = 0;
    }
    *music = (MusicInstance){0};
}

// AICAflow reports each instance that ended from its event thread. The game's audio state belongs to the
// game threads, so the callback only queues the report.
#define ENDED_CAPACITY 128u
static afx_instance_t sEnded[ENDED_CAPACITY];
static uint32_t sEndedHead, sEndedTail;

static void on_instance_end(afx_instance_t instance, const afx_instance_status_t *status, void *user) {
    uint32_t head = sEndedHead;
    (void)status;
    (void)user;
    if (head - __atomic_load_n(&sEndedTail, __ATOMIC_ACQUIRE) >= ENDED_CAPACITY) return; // see instance_gone
    sEnded[head % ENDED_CAPACITY] = instance;
    __atomic_store_n(&sEndedHead, head + 1u, __ATOMIC_RELEASE);
}

static void instance_ended(afx_instance_t instance) {
    for (unsigned i = 0; i < SFX_SLOTS; ++i)
        if (sSlots[i].instance == instance) sfx_ended(&sSlots[i]);
    for (unsigned i = 0; i < MUSIC_INSTANCES; ++i)
        if (sMusic[i].instance == instance) music_ended(&sMusic[i]);
}

static int instance_gone(afx_instance_t instance) {
    afx_instance_status_t status;
    return afx_instance_status(instance, &status) == -AFX_STALE_GENERATION;
}

static void take_ended(void) {
    uint32_t tail = sEndedTail, head = __atomic_load_n(&sEndedHead, __ATOMIC_ACQUIRE);
    for (; tail != head; ++tail) instance_ended(sEnded[tail % ENDED_CAPACITY]);
    __atomic_store_n(&sEndedTail, tail, __ATOMIC_RELEASE);
}

// ---------------------------------------------------------------- sound banks

static int sound_bank_release(SoundBank *bank) {
    int result;
    for (unsigned i = 0; i < bank->count; ++i) {
        if (!bank->sounds[i].flow) continue;
        if ((result = AFX_RETRY(afx_asset_free(bank->sounds[i].flow)))) return result;
        bank->sounds[i].flow = AFX_ASSET_INVALID;
    }
    if (bank->bank.asset && (result = AFX_RETRY(afx_bank_release(&bank->bank)))) return result;
    for (unsigned i = 0; i < bank->count; ++i) free(bank->sounds[i].fields);
    free(bank->sounds);
    *bank = (SoundBank){0};
    return AFX_OK;
}

static int sound_flow_load(SoundBank *bank, Sound *sound, uint16_t id, const char *path) {
    afx_file_header_t header;
    uint8_t *data;
    uint32_t bytes;
    int result = read_asset(path, &data, &bytes);
    if (result) return result;
    result = afx_file_validate_layout(data, bytes, &header);
    if (!result && (!header.setup_count || header.setup_count > UINT16_MAX)) result = -AFX_BAD_FORMAT;
    if (!result && !(sound->fields = calloc(header.setup_count, AFX_SETUP_BYTES))) result = -AFX_NO_HOST_RAM;
    if (!result) {
        const uint8_t *setups = data + header.image_offset;
        for (uint32_t setup = 0; setup < header.setup_count; ++setup)
            for (uint32_t field = 0; field < AFX_FIELD_COUNT; ++field)
                sound->fields[setup * AFX_FIELD_COUNT + field] = afx_read16(setups + setup * AFX_SETUP_BYTES + field * 2);
        result = AFX_RETRY(afx_bank_flow_upload(&bank->bank, data, bytes, &sound->flow));
    }
    free(data);
    if (result) {
        free(sound->fields);
        *sound = (Sound){0};
        return result;
    }
    sound->id = id;
    sound->channels = (uint16_t)header.setup_count;
    return AFX_OK;
}

static int sound_bank_load(SoundBank *bank, const char *afb, const char *controls, const uint16_t *ids, unsigned count) {
    int result = AFX_RETRY(afx_bank_load_file(&bank->bank, afb));
    if (result) return result;
    if (!(bank->sounds = calloc(count, sizeof(*bank->sounds)))) {
        (void)AFX_RETRY(afx_bank_release(&bank->bank));
        return -AFX_NO_HOST_RAM;
    }
    bank->count = (uint16_t)count;
    for (unsigned i = 0; i < count && !result; ++i) {
        char path[96];
        snprintf(path, sizeof(path), "%s/%u.afx", controls, ids[i]);
        result = sound_flow_load(bank, &bank->sounds[i], ids[i], path);
    }
    if (result && sound_bank_release(bank)) printf("DK64 AICAFLOW: %s left in AICA RAM\n", afb);
    return result;
}

static int bank_playing(const SoundBank *bank) {
    for (unsigned i = 0; i < SFX_SLOTS; ++i)
        if (sSlots[i].instance && sSlots[i].bank == bank) return 1;
    return 0;
}

static int song_in_use(const Song *song) {
    for (unsigned i = 0; i < PLAYERS; ++i)
        if (sPlayers[i].song == song && (sPlayers[i].wanted || sPlayers[i].playing)) return 1;
    for (unsigned i = 0; i < MUSIC_INSTANCES; ++i)
        if (sMusic[i].instance && sMusic[i].song == song) return 1;
    return 0;
}

static int song_release(Song *song) {
    int result;
    if (song->flow && (result = AFX_RETRY(afx_asset_free(song->flow)))) return result;
    song->flow = AFX_ASSET_INVALID;
    if (song->bank.asset && (result = AFX_RETRY(afx_bank_release(&song->bank)))) return result;
    for (unsigned i = 0; i < PLAYERS; ++i)
        if (sPlayers[i].song == song) sPlayers[i].song = NULL;
    *song = (Song){0};
    return AFX_OK;
}

// Frees the least recently used sound or song that nothing plays. Returns 0 when there was none.
static int evict_one(void) {
    CachedSound *sound = NULL;
    Song *song = NULL;
    for (unsigned i = 0; i < SOUND_CACHE; ++i) {
        CachedSound *c = &sCache[i];
        if (c->bank.bank.asset && !bank_playing(&c->bank) && (!sound || c->used < sound->used)) sound = c;
    }
    for (unsigned i = 0; i < SONG_CACHE; ++i) {
        Song *s = &sSongs[i];
        if (s->song && !song_in_use(s) && (!song || s->used < song->used)) song = s;
    }
    if (sound && (!song || sound->used <= song->used)) return !sound_bank_release(&sound->bank);
    if (song) return !song_release(song);
    return 0;
}

// The sound's bank and its index there: the map's pack, the resident pack, or a sound loaded on its own.
static const SoundBank *sound_find(unsigned id, unsigned *index) {
    const SoundBank *packs[2] = {&sScene, &sCore};
    for (unsigned p = 0; p < 2; ++p)
        for (unsigned i = 0; i < packs[p]->count; ++i)
            if (packs[p]->sounds[i].id == id) {
                *index = i;
                return packs[p];
            }
    for (unsigned i = 0; i < SOUND_CACHE; ++i)
        if (sCache[i].bank.count && sCache[i].bank.sounds[0].id == id) {
            sCache[i].used = sClock;
            *index = 0;
            return &sCache[i].bank;
        }
    return NULL;
}

// A sound no pack holds loads when it first plays: a disc read in the middle of the game, as in DKR. The
// packs (dreamcast/dk64.afsfx) are there to keep these rare.
static const SoundBank *sound_load(unsigned id) {
    CachedSound *slot = NULL;
    char afb[96];
    uint16_t id16 = (uint16_t)id;
    int result;
    for (unsigned i = 0; i < SOUND_CACHE && !slot; ++i)
        if (!sCache[i].bank.bank.asset) slot = &sCache[i];
    if (!slot) {
        if (!evict_one()) return NULL;
        for (unsigned i = 0; i < SOUND_CACHE && !slot; ++i)
            if (!sCache[i].bank.bank.asset) slot = &sCache[i];
        if (!slot) return NULL;
    }
    char controls[96];
    snprintf(afb, sizeof(afb), "%s/aicaflow/fallback/%u.afb", gPcMount, id);
    snprintf(controls, sizeof(controls), "%s/aicaflow/fallback/controls", gPcMount);
    while ((result = sound_bank_load(&slot->bank, afb, controls, &id16, 1)) == -AFX_NO_AICA_RAM &&
           evict_one()) {
    }
    if (result) {
        printf("DK64 AICAFLOW: sound %u did not load (%d)\n", id, result);
        return NULL;
    }
    slot->used = sClock;
    return &slot->bank;
}

// ---------------------------------------------------------------- sound controls

// AICA pitch: a 4-bit octave and a 10-bit fraction. Scaled as the N64 multiplies its voice's pitch.
static uint16_t scaled_pitch(uint16_t base, float scale) {
    int octave = (base >> 11) & 15;
    float ratio;
    int fraction;
    if (octave >= 8) octave -= 16;
    if (!(scale > 0.0f)) scale = 1.0f;
    ratio = (1.0f + (base & 1023) / 1024.0f) * scale;
    while (ratio >= 2.0f && octave < 7) ratio *= 0.5f, ++octave;
    while (ratio < 1.0f && octave > -8) ratio *= 2.0f, --octave;
    if (ratio < 1.0f) ratio = 1.0f;
    if (ratio >= 2.0f) ratio = 2047.0f / 1024.0f;
    fraction = (int)((ratio - 1.0f) * 1024.0f + 0.5f);
    if (fraction > 1023) fraction = 1023;
    return (uint16_t)(((octave & 15) << 11) | fraction);
}

// libultra's fxMix is an equal-power crossfade, the wet part sin(pi/2 * fx/127): in AICA's 3 dB IMXL steps
// (15 = 0 dB, 0 = off), as afx_n64 maps the music's CC 91 (DKR's table).
static const uint8_t sN64FxImxl[128] = {
     0,  2,  4,  5,  6,  7,  7,  8,  8,  9,  9,  9,  9, 10, 10, 10,
    10, 10, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14,
    14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14,
    14, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
};

static void apply_sfx_controls(Slot *slot) {
    uint32_t dirty = slot->dirty;
    if (!dirty) return;
    if ((dirty & SFX_DIRTY_GAIN) && afx_instance_gain(slot->instance, slot->gain)) return;
    for (uint32_t channel = 0; channel < slot->sound->channels; ++channel) {
        const uint16_t *setup = slot->sound->fields + channel * AFX_FIELD_COUNT;
        uint16_t values[AFX_FIELD_COUNT];
        uint32_t mask = 0, count = 0;
        if (dirty & SFX_DIRTY_PITCH) {
            mask |= 1u << AFX_FIELD_PITCH;
            values[count++] = scaled_pitch(setup[AFX_FIELD_PITCH], slot->pitch);
        }
        if (dirty & SFX_DIRTY_FX) {
            // The sound player's mix: the state's fxmix plus 8 per step of the sound's own (keyMax & 0xF), which
            // afx_n64 put in the setup's send.
            unsigned fx = (slot->fx & 0x7Fu) + ((setup[AFX_FIELD_DSP_SEND] >> 4) & 15u) * 8u;
            if (fx > 127) fx = 127;
            mask |= 1u << AFX_FIELD_DSP_SEND;
            values[count++] = (uint16_t)((setup[AFX_FIELD_DSP_SEND] & ~0xF0u) | sN64FxImxl[fx] << 4);
        }
        if (dirty & SFX_DIRTY_PAN) {
            // libultra pans with an equal-power pair over 0..127; afx_pan_steps rounds the level difference
            // to DIPAN's 3 dB steps, added to the sound's own pan.
            mask |= 1u << AFX_FIELD_DIRECT;
            values[count++] = afx_dipan_add(setup[AFX_FIELD_DIRECT], afx_pan_steps(slot->pan & 127u, 127));
        }
        if (mask && afx_instance_patch(slot->instance, (uint8_t)channel, mask, values)) return;
    }
    slot->dirty = 0;
}

static Slot *sfx_slot(void *owner) {
    if (!owner) return NULL;
    for (unsigned i = 0; i < SFX_SLOTS; ++i)
        if (sSlots[i].owner == owner) return &sSlots[i];
    return NULL;
}

// Makes room for a sound of this priority: stops the least important sound no more important than it.
// The N64 player takes a voice the same way (__n_handleEvent's AL_SNDP_PLAY_EVT).
static void sfx_preempt(unsigned priority) {
    Slot *victim = NULL;
    for (unsigned i = 0; i < SFX_SLOTS; ++i) {
        Slot *slot = &sSlots[i];
        if (!slot->owner || slot->priority > priority) continue;
        if (!victim || slot->priority < victim->priority) victim = slot;
    }
    if (!victim || afx_instance_stop(victim->instance)) return;
    void *owner = victim->owner;
    victim->owner = NULL; // its end frees nothing: the state goes back now
    sndp_aicaflow_complete(owner);
}

static int sfx_start(unsigned id, void *owner, unsigned priority) {
    const SoundBank *bank;
    unsigned index;
    if (!(bank = sound_find(id, &index)) && !(bank = sound_load(id))) return -AFX_BAD_FORMAT;
    if (bank != &sCore && bank != &sScene) index = 0;
    for (unsigned i = 0; i < SFX_SLOTS; ++i) {
        Slot *slot = &sSlots[i];
        int result;
        if (slot->instance) continue;
        result = afx_instance_activate(bank->sounds[index].flow, &slot->instance);
        if (result == -AFX_IPC_FULL) return -AFX_BUSY;
        if (result == -AFX_NO_FLOW_SLOTS || result == -AFX_NO_CHANNELS || result == -AFX_NO_EXEC_BUDGET) {
            slot->instance = 0;
            sfx_preempt(priority);
            return -AFX_BUSY;
        }
        if (result) {
            slot->instance = 0;
            return result;
        }
        *slot = (Slot){.owner = owner, .instance = slot->instance, .bank = bank, .sound = &bank->sounds[index],
                       .dirty = SFX_DIRTY_GAIN | SFX_DIRTY_PITCH | SFX_DIRTY_PAN | SFX_DIRTY_FX,
                       .gain = 255, .pan = 64, .pitch = 1.0f, .priority = (uint8_t)priority, .initializing = 1};
        return AFX_OK;
    }
    sfx_preempt(priority);
    return -AFX_BUSY;
}

int dk64_afx_sfx_play(unsigned id, void *owner, unsigned priority) {
    int result;
    if (!sReady || !owner || !id || id > DK64_AFX_SOUND_COUNT) return -AFX_BAD_COMMAND;
    result = sfx_start(id, owner, priority);
    if (result != -AFX_BUSY) return result;
    for (unsigned i = 0; i < PENDING; ++i)
        if (!sPending[i].owner) {
            sPending[i] = (Pending){owner, (uint16_t)id, (uint8_t)priority, 0};
            return 1;
        }
    return -AFX_NO_CHANNELS;
}

static void retry_pending(void) {
    for (unsigned i = 0; i < PENDING; ++i) {
        Pending *pending = &sPending[i];
        int result;
        if (!pending->owner) continue;
        result = sfx_start(pending->id, pending->owner, pending->priority);
        if (result == -AFX_BUSY && ++pending->tries < PENDING_TRIES) continue;
        void *owner = pending->owner;
        *pending = (Pending){0};
        if (result) sndp_aicaflow_complete(owner);
        else sndp_aicaflow_started(owner);
    }
}

void dk64_afx_sfx_controls(void *owner, unsigned gain, float pitch, unsigned pan, unsigned fx) {
    Slot *slot = sfx_slot(owner);
    if (!slot) return;
    slot->gain = (uint8_t)(gain > 255 ? 255 : gain);
    slot->pitch = pitch;
    slot->pan = (uint8_t)pan;
    slot->fx = (uint8_t)fx;
    slot->dirty = SFX_DIRTY_GAIN | SFX_DIRTY_PITCH | SFX_DIRTY_PAN | SFX_DIRTY_FX;
    apply_sfx_controls(slot);
}

void dk64_afx_sfx_gain(void *owner, unsigned gain) {
    Slot *slot = sfx_slot(owner);
    if (!slot) return;
    if (gain > 255) gain = 255;
    if (slot->gain != gain) slot->gain = (uint8_t)gain, slot->dirty |= SFX_DIRTY_GAIN;
    if (slot->initializing) apply_sfx_controls(slot);
}

void dk64_afx_sfx_pitch(void *owner, float pitch) {
    Slot *slot = sfx_slot(owner);
    if (!slot) return;
    if (slot->pitch != pitch) slot->pitch = pitch, slot->dirty |= SFX_DIRTY_PITCH;
    if (slot->initializing) apply_sfx_controls(slot);
}

void dk64_afx_sfx_pan(void *owner, unsigned pan) {
    Slot *slot = sfx_slot(owner);
    if (!slot) return;
    if (slot->pan != pan) slot->pan = (uint8_t)pan, slot->dirty |= SFX_DIRTY_PAN;
    if (slot->initializing) apply_sfx_controls(slot);
}

void dk64_afx_sfx_fx(void *owner, unsigned fx) {
    Slot *slot = sfx_slot(owner);
    if (!slot) return;
    if (slot->fx != fx) slot->fx = (uint8_t)fx, slot->dirty |= SFX_DIRTY_FX;
    if (slot->initializing) apply_sfx_controls(slot);
}

void dk64_afx_sfx_priority(void *owner, unsigned priority) {
    Slot *slot = sfx_slot(owner);
    if (slot) slot->priority = (uint8_t)priority;
    for (unsigned i = 0; i < PENDING; ++i)
        if (sPending[i].owner == owner) sPending[i].priority = (uint8_t)priority;
}

int dk64_afx_sfx_stop(void *owner) {
    Slot *slot = sfx_slot(owner);
    for (unsigned i = 0; i < PENDING; ++i)
        if (sPending[i].owner == owner) {
            sPending[i] = (Pending){0};
            return 1;
        }
    if (!slot) return 0;
    slot->stopping = 1;
    (void)afx_instance_stop(slot->instance);
    return 0;
}

// Sends running sounds their controls; a stop asked for before a sound started is sent now. A handle gone
// stale ended with its report dropped (the ring was full).
static void update_sfx(void) {
    for (unsigned i = 0; i < SFX_SLOTS; ++i) {
        Slot *slot = &sSlots[i];
        afx_instance_status_t status;
        int result;
        if (!slot->instance) continue;
        if ((result = afx_instance_status(slot->instance, &status))) {
            if (result == -AFX_STALE_GENERATION && !slot->initializing) sfx_ended(slot);
            continue;
        }
        if (status.state == AFX_RUNNING || status.state == AFX_PARKED) {
            slot->initializing = 0;
            if (slot->stopping) (void)afx_instance_stop(slot->instance);
            else apply_sfx_controls(slot);
        }
    }
}

static int sfx_stop_all(void) {
    for (unsigned attempt = 0; attempt < 100; ++attempt) {
        int active = 0;
        take_ended();
        for (unsigned i = 0; i < SFX_SLOTS; ++i) {
            if (!sSlots[i].instance) continue;
            if (instance_gone(sSlots[i].instance)) {
                sfx_ended(&sSlots[i]);
                continue;
            }
            active = 1;
            (void)afx_instance_stop(sSlots[i].instance);
        }
        if (!active) return AFX_OK;
        thd_sleep(1);
    }
    return -AFX_BUSY;
}

// ---------------------------------------------------------------- packs

void dk64_afx_scene(unsigned map) {
    char afb[96], controls[96];
    int result;
    if (!sReady || map == sSceneMap) return;
    // The last map's pack goes, with the sounds playing from it.
    if (sScene.bank.asset) {
        for (unsigned i = 0; i < PENDING; ++i)
            if (sPending[i].owner) {
                void *owner = sPending[i].owner;
                sPending[i] = (Pending){0};
                sndp_aicaflow_complete(owner);
            }
        if (sfx_stop_all() || sound_bank_release(&sScene)) return;
    }
    sSceneMap = map;
    if (map >= DK64_AFX_MAP_COUNT || !dk64_afx_scene_count[map]) return;
    snprintf(afb, sizeof(afb), "%s/aicaflow/scenes/%u.afb", gPcMount, map);
    snprintf(controls, sizeof(controls), "%s/aicaflow/scenes/%u", gPcMount, map);
    while ((result = sound_bank_load(&sScene, afb, controls, &dk64_afx_scene_ids[dk64_afx_scene_first[map]],
                                     dk64_afx_scene_count[map])) == -AFX_NO_AICA_RAM && evict_one()) {
    }
    if (result) printf("DK64 AICAFLOW: map %u's sounds did not load (%d)\n", map, result);
}

// ---------------------------------------------------------------- music

static Song *song_load(unsigned number) {
    char path[96];
    Song *song = NULL;
    uint8_t *data = NULL;
    uint32_t bytes;
    int result;
    for (unsigned i = 0; i < SONG_CACHE; ++i)
        if (sSongs[i].song == number) {
            sSongs[i].used = sClock;
            return &sSongs[i];
        }
    if (number >= DK64_AFX_SONG_COUNT || !dk64_afx_song_bytes[number]) return NULL;
    for (unsigned i = 0; i < SONG_CACHE && !song; ++i)
        if (!sSongs[i].song) song = &sSongs[i];
    if (!song) {
        Song *oldest = NULL;
        for (unsigned i = 0; i < SONG_CACHE; ++i)
            if (!song_in_use(&sSongs[i]) && (!oldest || sSongs[i].used < oldest->used)) oldest = &sSongs[i];
        if (!oldest || song_release(oldest)) return NULL;
        song = oldest;
    }
    snprintf(path, sizeof(path), "%s/aicaflow/music/%u.afb", gPcMount, number);
    while ((result = AFX_RETRY(afx_bank_load_file(&song->bank, path))) == -AFX_NO_AICA_RAM && evict_one()) {
    }
    if (!result) {
        song->loops = dk64_afx_song_loops[number];
        snprintf(path, sizeof(path), "%s/aicaflow/music/%u.%s", gPcMount, number, song->loops ? "afm" : "afx");
        result = read_asset(path, &data, &bytes);
    }
    if (!result) {
        const afx_bank_t *banks[1] = {&song->bank};
        do
            result = song->loops ? AFX_RETRY(afx_song_load(banks, 1, data, bytes, &song->flow))
                                 : AFX_RETRY(afx_bank_flow_upload(&song->bank, data, bytes, &song->flow));
        while (result == -AFX_NO_AICA_RAM && evict_one());
    }
    free(data);
    if (result) {
        printf("DK64 AICAFLOW: song %u did not load (%d)\n", number, result);
        (void)song_release(song);
        return NULL;
    }
    song->song = (uint16_t)number;
    song->used = sClock;
    return song;
}

static void player_retire(Player *player) {
    if (!player->playing) return;
    (void)afx_instance_stop(player->playing->instance);
    player->playing->player = -1; // it ends on its own; the player is free now
    player->playing = NULL;
}

// The channel levels a song starts with (resetCSPChannelStates).
static void player_reset_channels(Player *player) {
    memset(player->level, 0xFF, sizeof(player->level));
    memset(player->target, 0xFF, sizeof(player->target));
    memset(player->rate, 0, sizeof(player->rate));
    player->step_us = 0;
    player->lanes_dirty = 0xFFFF;
    player->dirty |= 4;
}

void dk64_afx_music_play(int index, unsigned number) {
    Player *player;
    if (!sReady || index < 0 || index >= PLAYERS) return;
    player = &sPlayers[index];
    player_retire(player);
    player->number = (uint16_t)number;
    player->song = song_load(number);
    player->tempo = number < DK64_AFX_SONG_COUNT && dk64_afx_song_tempo[number] ? dk64_afx_song_tempo[number] : 500000;
    player->dirty |= 3;
    player_reset_channels(player);
    // A song that didn't load is silence that plays: the game doesn't ask for it again every frame.
    player->wanted = 1;
}

void dk64_afx_music_resume(int index) {
    if (!sReady || index < 0 || index >= PLAYERS) return;
    if (!sPlayers[index].song && sPlayers[index].number) sPlayers[index].song = song_load(sPlayers[index].number);
    sPlayers[index].wanted = 1;
}

void dk64_afx_music_stop(int index) {
    Player *player;
    if (!sReady || index < 0 || index >= PLAYERS) return;
    player = &sPlayers[index];
    player->wanted = 0;
    player_retire(player);
    // Stopping ends the channels' fades where they were going (n_csplayer.c's AL_SEQP_STOPPING_EVT).
    memcpy(player->level, player->target, sizeof(player->level));
}

int dk64_afx_music_state(int index) {
    if (index < 0 || index >= PLAYERS) return 0;
    return sPlayers[index].wanted;
}

void dk64_afx_music_volume(int index, int volume) {
    unsigned gain;
    if (index < 0 || index >= PLAYERS) return;
    // The N64 player's volume scales its voices by volume / 0x7FFF; the songs were converted at full volume.
    gain = volume <= 0 ? 0 : volume >= 0x7FFF ? 255 : ((unsigned)volume * 255u + 0x3FFFu) / 0x7FFFu;
    if (sPlayers[index].gain != gain) sPlayers[index].gain = (uint8_t)gain, sPlayers[index].dirty |= 1;
}

int dk64_afx_music_tempo_get(int index) {
    if (index < 0 || index >= PLAYERS) return 0;
    return (int)sPlayers[index].tempo;
}

void dk64_afx_music_tempo_set(int index, int us_per_beat) {
    if (index < 0 || index >= PLAYERS || us_per_beat <= 0) return;
    if (sPlayers[index].tempo != (uint32_t)us_per_beat) sPlayers[index].tempo = (uint32_t)us_per_beat, sPlayers[index].dirty |= 2;
}

// The fade controllers DK64 added to libultra's compact sequence player (__n_CSPHandleMIDIMsg): 0xFC sets a
// channel's level at once, 0xFD its fade rate, 0xFF the level it fades to, a step every 100 ticks. Level 0
// masks the channel. A lane per MIDI channel carries them (afx_n64).
void dk64_afx_music_midi(int index, unsigned status, unsigned byte1, unsigned byte2) {
    Player *player;
    unsigned channel = status & 15u;
    if (index < 0 || index >= PLAYERS || (status & 0xF0u) != 0xB0u) return;
    player = &sPlayers[index];
    switch (byte1) {
        case 0xFC:
            player->level[channel] = player->target[channel] = (uint8_t)byte2;
            player->lanes_dirty |= 1u << channel;
            player->dirty |= 4;
            break;
        case 0xFD:
            player->rate[channel] = (uint8_t)byte2;
            break;
        case 0xFF:
            if (!player->rate[channel]) player->rate[channel] = 0x90;
            player->target[channel] = (uint8_t)byte2;
            break;
        default:
            break;
    }
}

// Steps the channels' fades as the N64 player's 0xFE events do: up by (rate & 0x7F) * 2 when rate has bit 7,
// by rate otherwise, down by rate & 0x7F.
static void player_fade(Player *player, uint32_t elapsed_us) {
    unsigned division = player->number < DK64_AFX_SONG_COUNT ? dk64_afx_song_division[player->number] : 0;
    uint32_t step_us = division ? player->tempo / division * 100u : 0;
    int fading = 0;
    for (unsigned c = 0; c < 16; ++c) fading |= player->level[c] != player->target[c];
    if (!fading || !step_us) {
        player->step_us = 0;
        return;
    }
    player->step_us += elapsed_us;
    for (; player->step_us >= step_us; player->step_us -= step_us)
        for (unsigned c = 0; c < 16; ++c) {
            int level = player->level[c], target = player->target[c], rate = player->rate[c], delta = target - level;
            if (!delta) continue;
            if (delta > 0) {
                if (rate & 0x80) rate = (rate & 0x7F) << 1;
                if (delta > rate) delta = rate;
            } else {
                rate &= 0x7F;
                if (delta < -rate) delta = -rate;
            }
            player->level[c] = (uint8_t)(level + delta);
            player->lanes_dirty |= 1u << c;
            player->dirty |= 4;
        }
}

static void player_controls(Player *player) {
    afx_instance_t instance = player->playing->instance;
    uint32_t dirty = player->dirty;
    player->dirty = 0;
    if ((dirty & 1) && afx_instance_gain(instance, player->gain) == -AFX_BUSY) player->dirty |= 1;
    if (dirty & 2) {
        unsigned authored = dk64_afx_song_tempo[player->number];
        uint32_t scale = authored ? ((uint64_t)authored * 256u + player->tempo / 2u) / player->tempo : 256;
        if (scale < 16) scale = 16;
        if (scale > 4096) scale = 4096;
        if (afx_instance_tempo(instance, (uint16_t)scale) == -AFX_BUSY) player->dirty |= 2;
    }
    if ((dirty & 4) && player->lanes_dirty) {
        uint8_t gains[32] = {0}, mutes[32] = {0};
        uint32_t mask = player->lanes_dirty & 0xFFFFu;
        for (unsigned c = 0; c < 16; ++c) {
            gains[c] = player->level[c];
            mutes[c] = player->level[c] == 0;
        }
        if (afx_instance_lanes_set(instance, AFX_LANE_GAIN, 0, mask, gains) == -AFX_BUSY ||
            afx_instance_lanes_set(instance, AFX_LANE_MUTE, 0, mask, mutes) == -AFX_BUSY)
            player->dirty |= 4;
        else
            player->lanes_dirty = 0;
    }
}

static void update_music(uint32_t elapsed_us) {
    for (unsigned m = 0; m < MUSIC_INSTANCES; ++m)
        if (sMusic[m].instance && instance_gone(sMusic[m].instance)) music_ended(&sMusic[m]);
    for (unsigned i = 0; i < PLAYERS; ++i) {
        Player *player = &sPlayers[i];
        player_fade(player, elapsed_us);
        if (player->playing) {
            if (player->wanted) player_controls(player);
            continue;
        }
        if (!player->wanted || !player->song) continue;
        MusicInstance *music = NULL;
        for (unsigned m = 0; m < MUSIC_INSTANCES && !music; ++m)
            if (!sMusic[m].instance) music = &sMusic[m];
        if (!music) continue;
        int result = afx_instance_activate(player->song->flow, &music->instance);
        if (result == -AFX_IPC_FULL || result == -AFX_BUSY) {
            music->instance = 0;
            continue;
        }
        if (result == -AFX_NO_FLOW_SLOTS || result == -AFX_NO_CHANNELS || result == -AFX_NO_EXEC_BUDGET) {
            // Music doesn't wait: a sound makes way.
            music->instance = 0;
            sfx_preempt(255);
            continue;
        }
        if (result) {
            music->instance = 0;
            printf("DK64 AICAFLOW: song %u did not start (%d)\n", player->number, result);
            player->song = NULL; // silence that plays, as for a song that didn't load
            continue;
        }
        music->song = player->song;
        music->player = (int8_t)i;
        player->playing = music;
        player->song->used = sClock;
        // In the same queue right behind the activation: an instance starts at full gain.
        player->dirty |= 7;
        player->lanes_dirty = 0xFFFF;
        player_controls(player);
    }
}

// ---------------------------------------------------------------- reverb

// DKR's room (its Normal level): DK64's own per-map reverb settings aren't followed yet.
static int dsp_room_upload(void) {
    afx_dsp_program_t program;
    int result = afx_dsp_program_room(&program, 20480, 12288, false, 512, false);
    if (!result) result = afx_dsp_program_coefficient(&program, 5, (int16_t)(-(16384 / 2) & ~7));
    if (!result) result = afx_dsp_program_coefficient(&program, 6, 16384);
    for (uint8_t comb = 0; !result && comb < 4; ++comb)
        result = afx_dsp_program_coefficient(&program, (uint8_t)(24 + comb * 12 + 6), 32760);
    if (!result) result = afx_dsp_scene_program(&program, sizeof(program));
    if (!result) result = afx_dsp_scene_returns(true);
    return result;
}

// ---------------------------------------------------------------- frame

int dk64_afx_init(void) {
    int result = afx_init(sFirmware, sizeof(sFirmware));
    if (!result) afx_set_end_callback(on_instance_end, NULL);
    // The DSP's ring first and the resident sounds next: they never move, so the rest of AICA RAM stays whole.
    if (!result) result = dsp_room_upload();
    if (!result && DK64_AFX_CORE_COUNT) {
        char afb[96], controls[96];
        snprintf(afb, sizeof(afb), "%s/aicaflow/core.afb", gPcMount);
        snprintf(controls, sizeof(controls), "%s/aicaflow/core", gPcMount);
        result = sound_bank_load(&sCore, afb, controls, dk64_afx_core_ids, DK64_AFX_CORE_COUNT);
    }
    for (unsigned i = 0; i < PLAYERS; ++i) {
        sPlayers[i].gain = 255;
        player_reset_channels(&sPlayers[i]);
    }
    sReady = result == 0;
    sLastUs = timer_us_gettime64();
    if (result) printf("DK64 AICAFLOW: init failed (%d)\n", result);
    return result;
}

void dk64_afx_update(void) {
    uint64_t now = timer_us_gettime64();
    uint32_t elapsed = (uint32_t)(now - sLastUs > 1000000u ? 1000000u : now - sLastUs);
    sLastUs = now;
    if (!sReady) return;
    ++sClock;
    take_ended();
    update_sfx();
    retry_pending();
    update_music(elapsed);
}
