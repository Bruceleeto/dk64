#ifndef COMMON_H
#define COMMON_H

#include "ultra64.h"

enum CspOutputMode {
    CSP_OUTPUT_MONO = 1,
    CSP_OUTPUT_STEREO = 2,
    CSP_OUTPUT_NARROW_PAN = 3,
    CSP_OUTPUT_SURROUND = 4
};

enum AuxBusOutputMode {
    AUX_BUS_KEEP = 0,
    AUX_BUS_INVERTED_IF_SURROUND = 2,
    AUX_BUS_STEREO_IF_SURROUND = 3,
    AUX_BUS_STEREO = 4,
    AUX_BUS_STEREO_INVERTED = 5
};

enum TransitionStartMode {
    TRANSITION_START_OUT = 2,
    TRANSITION_START_IN = 3
};

enum SndpEventType {
    SNDP_EVT_PLAY = 1,
    SNDP_EVT_STOP = 2,
    SNDP_EVT_PAN = 4,
    SNDP_EVT_VOL = 8,
    SNDP_EVT_PITCH = 16,
    SNDP_EVT_FRAME_TICK = 32,
    SNDP_EVT_DECAY = 64,
    SNDP_EVT_END = 128,
    SNDP_EVT_FX_MIX = 256,
    SNDP_EVT_PLAY_CHAINED = 512,
    SNDP_EVT_STOP_REQUEST = 1024,
    SNDP_EVT_GROUP_VOL = 2048,
    SNDP_EVT_STOP_SUSTAINED = 4096
};

enum AssetCompressType {
    ASSET_COMPRESS_NONE = 0,
    ASSET_COMPRESS_GZIP = 1
};

enum TransitionPhase {
    TRANSITION_PHASE_OUT = 1,
    TRANSITION_PHASE_IN = 2,
    TRANSITION_PHASE_DONE = 3
};

enum PlayerInputSource {
    INPUT_SOURCE_PAD = 0,
    INPUT_SOURCE_DEMO = 2,
    INPUT_SOURCE_WAYPOINT_PATH = 3
};

enum GameMode {
    GAME_MODE_PLAY = 0,
    GAME_MODE_CAM_PATH = 1,
    GAME_MODE_ARCADE = 3,
    GAME_MODE_JETPAC = 4,
    GAME_MODE_TRANSITION = 6
};

f32 mathSinF(s16);
f32 mathCosF(s16);
s32 mathAsinFixed(s32);

// Hand-written asm (asm/global/17A10.s): polynomial sine/cosine of an angle in radians.
f32 sinApprox(f32);
f32 cosApprox(f32);

// Square of an expression (squared distances); the argument is evaluated twice.
#define SQ(x) ((x) * (x))

// Linear interpolation from a (t = 0) to b (t = 1); a is evaluated twice.
#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))

// A function of whichever overlay is loaded at addr (every overlay links at VRAM 0x80024000), stored in
// non-overlay data: the N64 calls the raw address. A port may predefine it (e.g. as a per-overlay thunk).
#ifndef OVL_FN
#define OVL_FN(type, addr) ((type)(addr))
#endif

// A point in world space (mathPickCloserTargetPoint3D, 936B0.c).
typedef struct TargetVec3f {
    f32 x, y, z;
} TargetVec3f;

// Per-track point arrays from the map header (mapHeaderLoad): entry i is the first point of track i and
// entry i + 1 ends it, so D_global_asm_807F5FD4[i + 1] - D_global_asm_807F5FD4[i] counts the points.
extern TargetVec3f **D_global_asm_807F5FD4;

// A 3D float vector passed and returned by value (vec3f* helpers, 17540.c).
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

extern u32 global_properties_bitfield;
extern u32 D_global_asm_807FBB64; // per-map overlay/mode flag bits (3C10 copies overlayFlags from the map table entry)
extern u32 object_timer;
extern u32 D_global_asm_8076A068; // advances like object_timer except while global_properties_bitfield & 2 (450.c)

// Controller pads, defined in F600.c: current and previous frame (F600 copies 58 -> 60 each frame and derives newly_pressed_input_copy).
extern OSContPad D_global_asm_807ECD58;
extern OSContPad D_global_asm_807ECD60;
// Set while a controller read started by controllerStartRead (F600.c) is pending; the EEPROM thread polls it.
extern u8 D_global_asm_807ECD08;
// Per-pad buttons newly pressed this frame, written by controllerUpdate (F600.c); single player uses [0].
extern u16 newly_pressed_input[];

// Buttons newly pressed this frame: set in cur and clear in prev.
#define BUTTONS_PRESSED(cur, prev) (((cur) ^ (prev)) & (cur))

// RDP output buffer allocated by loadOverlay (15050) and handed to every gfx task (schedSubmitGfxTask, 14CF0).
extern u8 *D_global_asm_807F05A4;
extern s32 D_global_asm_807F0984;

#endif
