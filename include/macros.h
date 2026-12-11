#ifndef __MACROS_H__
#define __MACROS_H__

#define ALIGNED(x) __attribute__((aligned(x)))
#define ARRLEN(x) ((s32)(sizeof(x) / sizeof(x[0])))

#ifndef __GNUC__
#define __attribute__(x)
#endif

// Clamp Rand value within a range
#define RandClamp(a) ((rand() >> 0xF) % a)

// Get a random chance to a maximum precision of 0.1%
// Arg is any value between 0 and 1
#define RandChanceDivisor(a, divisor) (RandClamp(divisor) > (divisor - ((s32)((a) * divisor))))
#define RandChance(a) (RandChanceDivisor(a, 1000))

#define ALIGN16(x) (((x) + 0xF) & ~0xF)
#define ARRAY_COUNT(arr) (sizeof(arr) / sizeof(arr[0]))
#define	ABS(d)		(((d) > 0) ? (d) : -(d))
#define ABS_DIFF(a, b) (((b) < (a)) ? ((a) - (b)) : (-((a) - (b))))
#define ABS_D(d) (((d) > 0.0) ? (d) : -(d))
#define SQ(x) ((x) * (x))
#define reinterpret_cast(type, var) (*((type *)&var))
#define CLAMP(value, min, max) ((value) < (min) ? (min) : MIN(max, value))
#define FILEOFFSET(base, offset) (offset + (s32)base)
#define SECS_TO_FRAMES(s) ((s) * 30)

#define ACTOR_UNINITIALIZED(actor) (!(actor->object_properties_bitfield & 0x10))

// Values read straight from ROM data are big-endian.
#ifdef TARGET_PC
#define BE32(x) ((int)__builtin_bswap32((unsigned int)(x)))
#define BE16(x) ((short)__builtin_bswap16((unsigned short)(x)))
// Swap n bytes of u32s in place, after loading big-endian words from ROM.
#define BE32_BUF(p, n) do { unsigned int *be32_p = (unsigned int *)(p); int be32_i; \
    for (be32_i = 0; be32_i < (int)(n) / 4; be32_i++) be32_p[be32_i] = __builtin_bswap32(be32_p[be32_i]); } while (0)
#else
#define BE32(x) (x)
#define BE16(x) (x)
#define BE32_BUF(p, n) do { } while (0)
#endif

// The RAM the game lays out by hand: the current overlay from 0x80024000, then
// framebuffers, heap and pools down to the end of the depth buffer at
// 0x805FAE00 (global_asm starts just above). On PC it is one array.
#ifdef TARGET_PC
extern unsigned char gPcRam[];
#define RAM_OVERLAY_START ((int)gPcRam)
#else
#define RAM_OVERLAY_START 0x80024000
#endif
// "Is this a RAM pointer rather than an index or a segmented address?" The game
// tests for KSEG0. The PC binary is linked above 0x10000000 (Makefile.pc), so
// host pointers are too, and indices and segmented addresses are below.
#ifdef TARGET_PC
#define IS_RAM_PTR(x) ((unsigned int)(x) >= 0x10000000 && (unsigned int)(x) < 0xFFFF0000)
#else
#define IS_RAM_PTR(x) (((x) >= 0x80000000) && ((x) < 0xA0000000))
#endif
#define RAM_DEPTH_END (RAM_OVERLAY_START + (0x805FAE00 - 0x80024000))

// File-scope data that an imported function (imported/) also uses. The imported
// object holds a weak, zero-filled copy under the same name, which only a global
// definition replaces: on PC these must not be static.
#ifdef TARGET_PC
#define IMPORTED_DATA
#else
#define IMPORTED_DATA static
#endif

#endif
