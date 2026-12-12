// gcc replacement for bone_matrices.s (handwritten): skeletal animation pose builder.
// Adapted from webby-kong's C transcription (port/src/asm/1E2D0.c, CC0), which
// follows the asm's float operation order; see that file for the full notes.
#ifdef __GNUC__
#include "hasm_c.h"

#define lrintf(x) hasm_cvt_w_s(x)
f32 sqrtf(f32);

static inline u64 portReadBE64(const u8 *p) {
    return ((u64)p[0] << 56) | ((u64)p[1] << 48) | ((u64)p[2] << 40) | ((u64)p[3] << 32) |
           ((u64)p[4] << 24) | ((u64)p[5] << 16) | ((u64)p[6] << 8) | (u64)p[7];
}

// Quarter-wave sine table (in .text after the code in the original).
u32 D_global_asm_8061ACA0[516] = {
    0x00000000, 0x3B491080, 0x3BC91080, 0x3C16CC60, 0x3C491080, 0x3C7B506E,
    0x3C96CA47, 0x3CAFEA3E, 0x3CC90A35, 0x3CE22A2C, 0x3CFB4A23, 0x3D0A3401,
    0x3D16C2F0, 0x3D2351DF, 0x3D2FDFC2, 0x3D3C6DA4, 0x3D48FB87, 0x3D55885D,
    0x3D621427, 0x3D6E9FF1, 0x3D7B2BBB, 0x3D83DB3C, 0x3D8A2014, 0x3D9064ED,
    0x3D96A93F, 0x3D9CED0B, 0x3DA33051, 0x3DA97397, 0x3DAFB656, 0x3DB5F916,
    0x3DBC3AC9, 0x3DC27BF6, 0x3DC8BD23, 0x3DCEFDCA, 0x3DD53DEA, 0x3DDB7CFE,
    0x3DE1BC12, 0x3DE7FAA0, 0x3DEE38A8, 0x3DF475A3, 0x3DFAB29E, 0x3E007747,
    0x3E0394FB, 0x3E06B26C, 0x3E09CF9A, 0x3E0CEC42, 0x3E1008A7, 0x3E1324C8,
    0x3E164064, 0x3E195BFF, 0x3E1C76D1, 0x3E1F9160, 0x3E22ABAC, 0x3E25C572,
    0x3E28DEF4, 0x3E2BF7F0, 0x3E2F10AA, 0x3E3228DD, 0x3E354089, 0x3E3857F3,
    0x3E3B6ED6, 0x3E3E8534, 0x3E419B4E, 0x3E44B09F, 0x3E47C5AC, 0x3E4ADA34,
    0x3E4DEE78, 0x3E5101F3, 0x3E5414E8, 0x3E57279A, 0x3E5A3982, 0x3E5D4B27,
    0x3E605C03, 0x3E636C9C, 0x3E667C6C, 0x3E698BB5, 0x3E6C9A78, 0x3E6FA8B5,
    0x3E72B66B, 0x3E75C359, 0x3E78CFC0, 0x3E7BDBA1, 0x3E7EE6FB, 0x3E80F8C6,
    0x3E827DCC, 0x3E84026D, 0x3E8586CB, 0x3E870AE5, 0x3E888E9B, 0x3E8A11ED,
    0x3E8B94FB, 0x3E8D17C6, 0x3E8E9A2C, 0x3E901C2E, 0x3E919DED, 0x3E931F25,
    0x3E94A03C, 0x3E9620CD, 0x3E97A11B, 0x3E992104, 0x3E9AA088, 0x3E9C1FA7,
    0x3E9D9E84, 0x3E9F1CDA, 0x3EA09AED, 0x3EA2187A, 0x3EA395C4, 0x3EA512A9,
    0x3EA68F08, 0x3EA80B24, 0x3EA986BA, 0x3EAB020C, 0x3EAC7CD9, 0x3EADF740,
    0x3EAF7143, 0x3EB0EAC0, 0x3EB263FA, 0x3EB3DCAD, 0x3EB554FC, 0x3EB6CCC4,
    0x3EB84428, 0x3EB9BB28, 0x3EBB31A1, 0x3EBCA7B5, 0x3EBE1D43, 0x3EBF926C,
    0x3EC10710, 0x3EC27B4E, 0x3EC3EF07, 0x3EC5625A, 0x3EC6D528, 0x3EC8476F,
    0x3EC9B952, 0x3ECB2AAE, 0x3ECC9B84, 0x3ECE0BF6, 0x3ECF7BC0, 0x3ED0EB25,
    0x3ED25A04, 0x3ED3C85C, 0x3ED53650, 0x3ED6A39C, 0x3ED81062, 0x3ED97CC4,
    0x3EDAE87D, 0x3EDC53B1, 0x3EDDBE7F, 0x3EDF28A6, 0x3EE09247, 0x3EE1FB61,
    0x3EE363F5, 0x3EE4CC03, 0x3EE6336A, 0x3EE79A6B, 0x3EE900C5, 0x3EEA6677,
    0x3EEBCBC5, 0x3EED306A, 0x3EEE948A, 0x3EEFF801, 0x3EF15AF3, 0x3EF2BD3C,
    0x3EF41F00, 0x3EF5803D, 0x3EF6E0D2, 0x3EF840C0, 0x3EF9A027, 0x3EFAFF09,
    0x3EFC5D20, 0x3EFDBAB2, 0x3EFF17BE, 0x3F003A00, 0x3F00E7DE, 0x3F019579,
    0x3F0242AF, 0x3F02EFA2, 0x3F039C41, 0x3F04488C, 0x3F04F484, 0x3F05A027,
    0x3F064B88, 0x3F06F683, 0x3F07A13C, 0x3F084B90, 0x3F08F5A1, 0x3F099F4D,
    0x3F0A48B6, 0x3F0AF1BB, 0x3F0B9A6B, 0x3F0C42C8, 0x3F0CEAD1, 0x3F0D9286,
    0x3F0E39D6, 0x3F0EE0E3, 0x3F0F878B, 0x3F102DCF, 0x3F10D3D0, 0x3F11796C,
    0x3F121EB4, 0x3F12C398, 0x3F136827, 0x3F140C63, 0x3F14B03A, 0x3F1553BD,
    0x3F15F6DC, 0x3F1699A6, 0x3F173C0C, 0x3F17DE0D, 0x3F187FBB, 0x3F192114,
    0x3F19C1F8, 0x3F1A6299, 0x3F1B02C5, 0x3F1BA29C, 0x3F1C420F, 0x3F1CE11E,
    0x3F1D7FD8, 0x3F1E1E1D, 0x3F1EBC0E, 0x3F1F599B, 0x3F1FF6D3, 0x3F209396,
    0x3F212FF5, 0x3F21CBFF, 0x3F226794, 0x3F2302D6, 0x3F239DA1, 0x3F243819,
    0x3F24D22D, 0x3F256BCA, 0x3F260503, 0x3F269DE9, 0x3F273659, 0x3F27CE64,
    0x3F28660A, 0x3F28FD3B, 0x3F299418, 0x3F2A2A80, 0x3F2AC083, 0x3F2B5621,
    0x3F2BEB4A, 0x3F2C800F, 0x3F2D146E, 0x3F2DA858, 0x3F2E3BDE, 0x3F2ECEFF,
    0x3F2F61AA, 0x3F2FF3E0, 0x3F3085C2, 0x3F31171E, 0x3F31A815, 0x3F3238A8,
    0x3F32C8C5, 0x3F33587D, 0x3F33E7C0, 0x3F34768E, 0x3F3504F7, 0x3F3592EA,
    0x3F362068, 0x3F36AD82, 0x3F373A26, 0x3F37C654, 0x3F38521E, 0x3F38DD61,
    0x3F396840, 0x3F39F2AA, 0x3F3A7C9E, 0x3F3B062D, 0x3F3B8F36, 0x3F3C17DB,
    0x3F3CA00A, 0x3F3D27B3, 0x3F3DAEF7, 0x3F3E35C6, 0x3F3EBC1F, 0x3F3F4203,
    0x3F3FC760, 0x3F404C59, 0x3F40D0DD, 0x3F4154DA, 0x3F41D873, 0x3F425B85,
    0x3F42DE22, 0x3F43604A, 0x3F43E1FC, 0x3F446339, 0x3F44E3EF, 0x3F456441,
    0x3F45E3FC, 0x3F466352, 0x3F46E222, 0x3F47607C, 0x3F47DE61, 0x3F485BD1,
    0x3F48D8BA, 0x3F49551D, 0x3F49D10B, 0x3F4A4C83, 0x3F4AC786, 0x3F4B41F2,
    0x3F4BBBF9, 0x3F4C357A, 0x3F4CAE75, 0x3F4D26FA, 0x3F4D9F0A, 0x3F4E1683,
    0x3F4E8D97, 0x3F4F0414, 0x3F4F7A1C, 0x3F4FEFAE, 0x3F5064AA, 0x3F50D930,
    0x3F514D40, 0x3F51C0CA, 0x3F5233BE, 0x3F52A64C, 0x3F531844, 0x3F5389C6,
    0x3F53FAC2, 0x3F546B38, 0x3F54DB38, 0x3F554AA1, 0x3F55B995, 0x3F562802,
    0x3F5695EA, 0x3F57034B, 0x3F577026, 0x3F57DC7B, 0x3F58485A, 0x3F58B3A2,
    0x3F591E64, 0x3F5988B1, 0x3F59F267, 0x3F5A5BA7, 0x3F5AC450, 0x3F5B2C73,
    0x3F5B9421, 0x3F5BFB37, 0x3F5C61C8, 0x3F5CC7D2, 0x3F5D2D56, 0x3F5D9253,
    0x3F5DF6BA, 0x3F5E5AAB, 0x3F5EBE06, 0x3F5F20DA, 0x3F5F8327, 0x3F5FE4EF,
    0x3F604620, 0x3F60A6CA, 0x3F6106EE, 0x3F61668C, 0x3F61C593, 0x3F622414,
    0x3F62820E, 0x3F62DF72, 0x3F633C60, 0x3F6398A6, 0x3F63F477, 0x3F644FB1,
    0x3F64AA54, 0x3F650471, 0x3F655E07, 0x3F65B717, 0x3F660F80, 0x3F666773,
    0x3F66BECF, 0x3F671594, 0x3F676BD3, 0x3F67C18B, 0x3F6816AD, 0x3F686B38,
    0x3F68BF3C, 0x3F6912A9, 0x3F696590, 0x3F69B7E1, 0x3F6A09AB, 0x3F6A5ADE,
    0x3F6AAB7A, 0x3F6AFB8F, 0x3F6B4B0E, 0x3F6B99F6, 0x3F6BE857, 0x3F6C3622,
    0x3F6C8366, 0x3F6CD003, 0x3F6D1C19, 0x3F6D67A9, 0x3F6DB292, 0x3F6DFCF4,
    0x3F6E46BF, 0x3F6E8FF3, 0x3F6ED8A1, 0x3F6F20B8, 0x3F6F6838, 0x3F6FAF21,
    0x3F6FF573, 0x3F703B3F, 0x3F708063, 0x3F70C500, 0x3F710907, 0x3F714C77,
    0x3F718F60, 0x3F71D1A2, 0x3F72134D, 0x3F725471, 0x3F7294FF, 0x3F72D4E5,
    0x3F731444, 0x3F73530D, 0x3F73913F, 0x3F73CED9, 0x3F740BDD, 0x3F744849,
    0x3F74841F, 0x3F74BF5D, 0x3F74FA05, 0x3F753416, 0x3F756D8F, 0x3F75A672,
    0x3F75DECE, 0x3F761672, 0x3F764D90, 0x3F768416, 0x3F76BA06, 0x3F76EF5F,
    0x3F772410, 0x3F77583A, 0x3F778BCE, 0x3F77BEBA, 0x3F77F10F, 0x3F7822CD,
    0x3F7853F4, 0x3F788484, 0x3F78B47C, 0x3F78E3DE, 0x3F791299, 0x3F7940BC,
    0x3F796E48, 0x3F799B3D, 0x3F79C79B, 0x3F79F362, 0x3F7A1E82, 0x3F7A490A,
    0x3F7A72FC, 0x3F7A9C56, 0x3F7AC519, 0x3F7AED35, 0x3F7B14BA, 0x3F7B3BA7,
    0x3F7B61FE, 0x3F7B87AD, 0x3F7BACC5, 0x3F7BD146, 0x3F7BF530, 0x3F7C1872,
    0x3F7C3B2E, 0x3F7C5D42, 0x3F7C7EAE, 0x3F7C9F84, 0x3F7CBFC2, 0x3F7CDF6A,
    0x3F7CFE7A, 0x3F7D1CE3, 0x3F7D3AB4, 0x3F7D57DE, 0x3F7D7471, 0x3F7D906D,
    0x3F7DABD2, 0x3F7DC68F, 0x3F7DE0B5, 0x3F7DFA33, 0x3F7E132B, 0x3F7E2B6B,
    0x3F7E4324, 0x3F7E5A36, 0x3F7E70B0, 0x3F7E8683, 0x3F7E9BD0, 0x3F7EB064,
    0x3F7EC472, 0x3F7ED7D8, 0x3F7EEA96, 0x3F7EFCCE, 0x3F7F0E5E, 0x3F7F1F47,
    0x3F7F2F98, 0x3F7F3F53, 0x3F7F4E66, 0x3F7F5CE2, 0x3F7F6AC6, 0x3F7F7803,
    0x3F7F84A9, 0x3F7F90B8, 0x3F7F9C20, 0x3F7FA6DF, 0x3F7FB107, 0x3F7FBA99,
    0x3F7FC393, 0x3F7FCBE6, 0x3F7FD391, 0x3F7FDAB6, 0x3F7FE122, 0x3F7FE708,
    0x3F7FEC46, 0x3F7FF0DC, 0x3F7FF4ED, 0x3F7FF844, 0x3F7FFB16, 0x3F7FFD3F,
    0x3F7FFEC1, 0x3F7FFFAC, 0x3F800000, 0x00000000, 0x00000000, 0x00000000,
};
#define SINTAB ((f32 *)D_global_asm_8061ACA0)

typedef s16 __attribute__((may_alias)) mas16;
typedef u16 __attribute__((may_alias)) mau16;
typedef u32 __attribute__((may_alias)) mau32;
typedef f32 __attribute__((may_alias)) maf32;

extern void *D_global_asm_80746E20;
extern u8 D_global_asm_80746E24[];
extern u8 D_global_asm_80747040[];
extern u8 D_global_asm_8074725C[];
extern u8 D_global_asm_80747478[];
extern f32 D_global_asm_80757490; /* 0x38000001: just above 2^-15 */

#define LB(p, o) (*(const s8 *)((const u8 *)(p) + (o)))
#define LBU(p, o) (*(const u8 *)((const u8 *)(p) + (o)))
#define LH(p, o) ((s32)(*(const mas16 *)((const u8 *)(p) + (o))))
#define LHU(p, o) ((u32)(*(const mau16 *)((const u8 *)(p) + (o))))
#define LW(p, o) (*(const mau32 *)((const u8 *)(p) + (o)))
#define LP(p, o) ((u8 *)LW(p, o)) /* game pointers are 32-bit host addresses */
#define SH(p, o, v) (*(mau16 *)((u8 *)(p) + (o)) = (u16)(v))
#define SW(p, o, v) (*(mau32 *)((u8 *)(p) + (o)) = (u32)(v))
#define F(p, o) (*(maf32 *)((u8 *)(p) + (o)))

/* mult + mflo: low 32 bits of the signed 64-bit product. */
static inline u32 mulLo(u32 a, u32 b) {
    return (u32)((s64)(s32)a * (s64)(s32)b);
}

/* cvt.w.s under the default FCSR rounding mode (nearest, ties to even). */
static inline u32 cvtws(f32 x) {
    return (u32)(s32)lrintf(x);
}

/* ---------------- keyframe bitstream (two parallel streams: frame and next frame) ---------------- */

typedef struct {
    const u8 *t4; /* frame stream byte pointer */
    const u8 *s4; /* next-frame stream byte pointer */
    u64 s3;       /* frame window, consumed bits shifted out at the top */
    u64 s7;       /* next-frame window */
    u32 s2;       /* bits consumed in the current windows */
} BitStreams;

/* Takes the top n bits of both windows (dsrlv by 64-n), then shifts them out (dsllv by n). */
static inline void bitsTake(BitStreams *b, u32 n, u32 *s5, u32 *t8) {
    u32 sh = (64 - n) & 63;
    *s5 = (u32)(b->s3 >> sh);
    *t8 = (u32)(b->s7 >> sh);
    b->s3 <<= n & 63;
    b->s7 <<= n & 63;
}

/* Accounts n more bits; reloads both 8-byte windows at the current byte when they would overflow. */
static inline void bitsReserve(BitStreams *b, u32 n) {
    u32 adv;

    b->s2 += n;
    if ((s32)b->s2 >= 0x41) {
        b->s2 -= n;
        adv = b->s2 >> 3;
        b->s4 += adv;
        b->t4 += adv;
        b->s3 = portReadBE64(b->t4);
        b->s7 = portReadBE64(b->s4);
        b->s2 &= 7;
        b->s3 <<= b->s2;
        b->s7 <<= b->s2;
        b->s2 += n;
    }
}

/* Rotation channel delta: 11-bit signed frame difference interpolated by t9/1024, result << 5. */
static inline u32 bitsRotation(BitStreams *b, u32 n, u32 t9) {
    u32 s5, t8;

    bitsReserve(b, n);
    bitsTake(b, n, &s5, &t8);
    t8 = t8 - s5;
    t8 = (u32)((s32)(t8 << 21) >> 21);
    t8 = (u32)((s32)mulLo(t8, t9) >> 10);
    return (s5 + t8) << 5;
}

/* Scale channel delta: (value << 4) + ((next - value) * t9 >> 6), logical shift as in the asm. */
static inline u32 bitsScale(BitStreams *b, u32 n, u32 t9) {
    u32 s5, t8;

    bitsReserve(b, n);
    bitsTake(b, n, &s5, &t8);
    t8 = t8 - s5;
    t8 = mulLo(t8, t9) >> 6;
    return (s5 << 4) + t8;
}

/*
 * func_80619C2C: decodes one animation slot into rotation array t5 and scale array t1 and returns the
 * root translation (asm outputs $fs1, $fs1f, $fs2). useNext ($t9 on entry) selects the next frame for
 * both streams. A null animation (a2 == 0) zeroes both arrays for every bone and returns 0,0,0.
 */
static void decodePose(u8 *a1, u8 *a2, u8 *t1, u8 *t5, u32 useNext, f32 out[3]) {
    BitStreams b;
    u32 t0, t6, t7, t9, s0, s1, s5, t8, k;
    const u8 *a3;

    if (a2 == NULL) {
        u8 *actor = (u8 *)D_global_asm_80746E20;
        u8 *end = t5 + LBU(LP(actor, 0), 0x20) * 6;
        do {
            SH(t5, 0, 0);
            t5 += 2;
            SH(t1, 0, 0);
            t1 += 2;
        } while (t5 != end);
        out[0] = 0.0f;
        out[2] = out[0];
        out[1] = out[0];
        return;
    }

    t0 = LBU(a2, 0x13);
    a3 = a2 + LH(a2, 6);
    b.t4 = a3 + mulLo((u32)LH(a1, 0xC), t0);
    b.s4 = a3 + mulLo((u32)LH(a1, 0xE), t0);
    if (useNext != 0) {
        b.t4 = b.s4;
    }
    t9 = 0;
    if ((LH(a2, 4) & 0x20) == 0) {
        t9 = cvtws(F(a1, 8) * 1024.0f);
    }
    t6 = (LBU(a2, 0x11) - 1) * 3;
    b.s3 = portReadBE64(b.t4);
    b.s7 = portReadBE64(b.s4);
    b.s2 = 0;

    /* root translation: base << 10 plus the interpolated packed delta, as fixed point 22.10 */
    for (k = 0; k < 3; k++) {
        t7 = (u32)LH(a2, 8 + 2 * k) << 10;
        s0 = LBU(a2, 0xE + k);
        if (s0 != 0) {
            bitsTake(&b, s0, &s5, &t8);
            t8 = t8 - s5;
            t8 = mulLo(t8, t9);
            s5 = s5 << 10;
            b.s2 += s0;
            s5 = s5 + t8;
            t7 = t7 + s5;
        }
        out[k] = (f32)(s32)t7;
    }

    /* channels: descriptor bits 4..15 = rotation base (bit 4 = has scale), bits 0..3 = delta width */
    {
        const u8 *t3 = a2 + 0x14;
        do {
            s0 = LHU(t3, 0);
            s1 = s0 & 0xF;
            s0 &= 0xFFF0;
            if (s1 != 0) {
                s0 = s0 + bitsRotation(&b, s1, t9);
            }
            SH(t5, 0, s0);
            if ((s0 & 0x10) == 0) {
                t6--;
                SH(t1, 0, 0);
                t1 += 2;
                t5 += 2;
                t3 += 2;
                continue;
            }
            s0 = LHU(t3, 2);
            t3 += 4;
            t5 += 2;
            s1 = 0x10;
            if (s0 != 0) {
                s1 = s0 & 0xF;
                s0 ^= s1;
            }
            if (s1 != 0) {
                s0 = s0 + bitsScale(&b, s1, t9);
            }
            t6--;
            SH(t1, 0, s0);
            t1 += 2;
        } while (t6 != 0);
    }
}

/*
 * func_80619F50: decodes a second animation slot and blends it into the rotation (t5) and scale (t1)
 * arrays with weight t0 / 256. Root translation bits are skipped. Bones whose three descriptors have
 * no delta width and no scale flag are left untouched.
 */
static void blendPose(u8 *a1, u8 *a2, u8 *t1, u8 *t5, u32 t0) {
    BitStreams b;
    u32 t6, t7, t9, s0, s1, s5;
    const u8 *a3;
    const u8 *t3;

    t7 = LBU(a2, 0x13);
    a3 = a2 + LH(a2, 6);
    b.t4 = a3 + mulLo((u32)LH(a1, 0xC), t7);
    t9 = cvtws(F(a1, 8) * 1024.0f);
    b.s4 = a3 + mulLo((u32)LH(a1, 0xE), t7);
    t6 = LBU(a2, 0x11) - 1;
    s0 = LBU(a2, 0xF) + LBU(a2, 0xE) + LBU(a2, 0x10);
    b.s2 = s0;
    b.s3 = portReadBE64(b.t4) << (s0 & 63);
    b.s7 = portReadBE64(b.s4) << (s0 & 63);
    t3 = a2 + 0x14;

    do {
        if (((LHU(t3, 0) | LHU(t3, 2) | LHU(t3, 4)) & 0x1F) == 0) {
            t3 += 6;
            t5 += 6;
            t1 += 6;
        } else {
            t7 = 3;
            do {
                s0 = LHU(t3, 0);
                s1 = s0 & 0xF;
                s0 &= 0xFFF0;
                if (s1 != 0) {
                    s0 = s0 + bitsRotation(&b, s1, t9);
                }
                s1 = (u32)LH(t5, 0);
                s0 = (u32)(s32)(s16)s0;
                s5 = s0 - s1;
                s5 = mulLo(s5, t0);
                s0 &= 0x10;
                s5 = (u32)((s32)s5 >> 8) + s1;
                SH(t5, 0, s5);
                if (s0 != 0) {
                    s0 = LHU(t3, 2);
                    t3 += 2;
                    s1 = 0x10;
                    if (s0 != 0) {
                        s1 = s0 & 0xF;
                        s0 ^= s1;
                    }
                    if (s1 != 0) {
                        s0 = s0 + bitsScale(&b, s1, t9);
                    }
                }
                s1 = (u32)LH(t1, 0);
                s0 = (u32)(s32)(s16)s0;
                s5 = s0 - s1;
                s5 = mulLo(s5, t0);
                t7--;
                t3 += 2;
                t5 += 2;
                t1 += 2;
                s5 = (u32)((s32)s5 >> 8) + s1;
                SH(t1, -2, s5);
            } while (t7 != 0);
        }
        t6--;
    } while (t6 != 0);
}

/*
 * func_8061A1A0: applies the anim state's offset list (anim+0x1C; 8-byte records: s8 weight, u8 bone,
 * s16 x/y/z) to the rotation array t0. Positive weight adds weight*v/128; negative weight lerps toward
 * v by |weight|/128. A zero weight ends the list.
 */
static void applyPoseOffsets(const u8 *a0, u8 *t0) {
    const u8 *t4 = LP(a0, 0x1C);
    u32 t6, s0, s1, k;
    u8 *t7;

    if (t4 == NULL) {
        return;
    }
    for (;;) {
        t6 = (u32)(s32)LB(t4, 0);
        if (t6 == 0) {
            return;
        }
        t7 = t0 + LBU(t4, 1) * 6;
        if ((s32)t6 >= 0) {
            for (k = 0; k < 3; k++) {
                s0 = (u32)LH(t4, 2 + 2 * k);
                s1 = (u32)LH(t7, 2 * k);
                s0 = (u32)((s32)mulLo(t6, s0) >> 7) + s1;
                SH(t7, 2 * k, s0);
            }
        } else {
            t6 = 0 - t6;
            for (k = 0; k < 3; k++) {
                s0 = (u32)LH(t4, 2 + 2 * k);
                s1 = (u32)LH(t7, 2 * k);
                s0 = s0 - s1;
                s0 = (u32)((s32)mulLo(s0, t6) >> 7) + s1;
                SH(t7, 2 * k, s0);
            }
        }
        t4 += 8;
    }
}

/* ---------------- sine table lookups ---------------- */

/*
 * Half-angle lookup of func_80619B44: s16 angle (0x10000 per turn) -> sin(a/2) in *odd and cos(a/2)
 * in *even (the asm's $fXXf / $fXX pair). Negative angles negate the cosine slot via fs5 - x (fs5 = 0).
 */
static inline void halfSinCos(s32 angle, f32 fs5, f32 *odd, f32 *even) {
    u32 off = (((u32)angle >> 6) << 2) & 0x7FC;
    u32 off2 = 0x800 - off;

    if (angle >= 0) {
        *odd = SINTAB[off >> 2];
        *even = SINTAB[off2 >> 2];
    } else {
        *even = SINTAB[off >> 2];
        *odd = SINTAB[off2 >> 2];
        *even = fs5 - *even;
    }
}

/*
 * Full-angle lookup of the direct matrix path (1A320..1A4BC): u16 channel value >> 5 = 11-bit angle;
 * sin -> *odd, cos -> *even, quadrant from bits 9..10.
 */
static inline void fullSinCos(u32 v, f32 fs5, f32 *odd, f32 *even) {
    u32 t2 = v >> 5;
    u32 q = t2 & 0x600;
    u32 off = (t2 << 2) & 0x7FC;
    u32 off2 = 0x800 - off;

    if (q == 0x600) {
        *even = SINTAB[off >> 2];
        *odd = SINTAB[off2 >> 2];
        *odd = fs5 - *odd;
    } else if (q == 0x400) {
        *odd = SINTAB[off >> 2];
        *even = SINTAB[off2 >> 2];
        *odd = fs5 - *odd;
        *even = fs5 - *even;
    } else if (q == 0x200) {
        *even = SINTAB[off >> 2];
        *odd = SINTAB[off2 >> 2];
        *even = fs5 - *even;
    } else {
        *odd = SINTAB[off >> 2];
        *even = SINTAB[off2 >> 2];
    }
}

typedef struct {
    f32 ft1, ft1f, ft2, ft2f, ft5, ft5f, ft3, ft3f, fa0, fa0f;
} QuatTerms;

/*
 * func_80619B44: products of the half-angle sines/cosines of the three s16 rotation channels at p
 * (the terms of an Euler -> quaternion conversion).
 */
static void halfAngleQuatTerms(const u8 *p, f32 fs5, QuatTerms *o) {
    f32 fv0, fv0f, fv1, fv1f;

    halfSinCos(LH(p, 0), fs5, &fv0f, &fv0);
    halfSinCos(LH(p, 2), fs5, &fv1f, &fv1);
    o->ft1 = fv0 * fv1;
    o->ft1f = fv0 * fv1f;
    o->ft2 = fv0f * fv1;
    o->ft2f = fv0f * fv1f;
    halfSinCos(LH(p, 4), fs5, &o->ft5f, &o->ft5);
    o->ft3 = o->ft1 * o->ft5;
    o->ft3f = o->ft2f * o->ft5f;
    o->fa0 = o->ft2 * o->ft5;
    o->fa0f = o->ft1f * o->ft5f;
}

/* Matrix element store helpers for the bone matrix being written. */
#define SF(p, o, v) (F(p, o) = (v))

void actorBuildBoneMatrices(void *actor) {
    u8 *a0, *a1, *a2, *a3, *s0p, *t0p, *t2p;
    u32 t5, s1, t6, t7, i, n;
    f32 fv0, fv0f, fv1, fv1f, ft0, ft0f, ft1, ft1f, ft2, ft2f, ft3, ft3f;
    f32 fa0, fa0f, fa1, fa1f, ft4, ft4f, ft5, ft5f;
    f32 fs0, fs0f, fs1, fs1f, fs2, fs2f, fs3, fs3f, fs4, fs4f, fs5, fs5f;
    f32 tr[3];

    D_global_asm_80746E20 = actor;
    a0 = LP(actor, 4);
    fs5 = 0.0f;
    a1 = LP(a0, 0);
    a2 = LP(a1, 0);
    decodePose(a1, a2, D_global_asm_8074725C, D_global_asm_80746E24, 0, tr);
    fs1 = tr[0];
    fs1f = tr[1];
    fs2 = tr[2];
    a1 = LP(a0, 4);
    a2 = LP(a1, 0);
    if (a2 != NULL && LHU(a0, 0x28) != 0) {
        blendPose(a1, a2, D_global_asm_8074725C, D_global_asm_80746E24, LHU(a0, 0x28));
    }
    applyPoseOffsets(a0, D_global_asm_80746E24);
    a1 = LP(a0, 8);
    a2 = LP(a1, 0);
    if (a2 == NULL) {
        a1 = LP(a0, 0);
        a2 = LP(a1, 0);
        if (a2 != NULL) {
            if ((LH(a2, 4) & 0x20) == 0) {
                goto direct;
            }
            /* uninterpolated animation: blend frame and next frame by the frame fraction */
            a1 = LP(a0, 0);
            ft3 = fs1;
            ft3f = fs1f;
            fa0 = fs2;
            decodePose(a1, LP(a1, 0), D_global_asm_80747478, D_global_asm_80747040, 1, tr);
            fs1 = tr[0];
            fs1f = tr[1];
            fs2 = tr[2];
            a1 = LP(a0, 4);
            a2 = LP(a1, 0);
            if (a2 != NULL && LHU(a0, 0x28) != 0) {
                blendPose(a1, a2, D_global_asm_80747478, D_global_asm_80747040, LHU(a0, 0x28));
            }
            applyPoseOffsets(a0, D_global_asm_80747040);
            a1 = LP(a0, 0);
            fs4 = F(a1, 8);
            goto blend;
        }
    }
    /* second layer (slot +8; slot +0 decoded as a null pose when slot +8 is empty) */
    ft3 = fs1;
    ft3f = fs1f;
    fa0 = fs2;
    decodePose(a1, a2, D_global_asm_80747478, D_global_asm_80747040, 0, tr);
    fs1 = tr[0];
    fs1f = tr[1];
    fs2 = tr[2];
    a1 = LP(a0, 0xC);
    a2 = LP(a1, 0);
    if (a2 != NULL && LHU(a0, 0x2A) != 0) {
        blendPose(a1, a2, D_global_asm_80747478, D_global_asm_80747040, LHU(a0, 0x2A));
    }
    applyPoseOffsets(a0, D_global_asm_80747040);
    fs4 = F(a0, 0x10);

blend: /* func_806197B8 */
    {
        u8 *a2a = (u8 *)D_global_asm_80746E20;
        QuatTerms o;
        u32 t9off;

        fs5f = 1.0f;
        fa0f = ft3 - fs1;
        fs4f = 2.0f;
        fs3f = fs5f - fs4;
        a1 = LP(a2a, 0);
        fa0f = fa0f * fs3f;
        fa1 = ft3f - fs1f;
        fa1 = fa1 * fs3f;
        fa1f = fa0 - fs2;
        n = LBU(a1, 0x20);
        fs1 = fa0f + fs1;
        fa1f = fa1f * fs3f;
        fa0f = 1024.0f;
        fs1f = fa1 + fs1f;
        fa0f = fa0f * fs4;
        fs2 = fa1f + fs2;
        t6 = cvtws(fa0f);
        a3 = LP(a2a, 8);
        t0p = LP(a1, 8);

        /* blend scale arrays: B (D_global_asm_80747478) into A (D_global_asm_8074725C); 0 means 0x8000 unless both are 0 */
        for (i = 0; i < n * 3; i++) {
            u32 t2 = LHU(D_global_asm_80747478, 2 * i);
            t7 = LHU(D_global_asm_8074725C, 2 * i);
            if (t2 == 0) {
                if (t7 == 0) {
                    continue;
                }
                t2 = 0x8000;
            } else if (t7 == 0) {
                t7 = 0x8000;
            }
            t2 = t2 - t7;
            t2 = (u32)((s32)mulLo(t2, t6) >> 10);
            t2 = t2 + t7;
            SH(D_global_asm_8074725C, 2 * i, t2);
        }

        /* per bone: Euler -> quaternion for both poses, normalized lerp, quaternion -> matrix */
        t5 = n;
        do {
            u8 *t7p;
            u32 s0w, s3w;

            s1 = LBU(t0p, 2) * 6;
            t9off = s1;
            halfAngleQuatTerms(D_global_asm_80746E24 + s1, fs5, &o);
            fa1 = o.ft1f * o.ft5;
            fs0 = o.ft3 + o.ft3f;
            fa1f = o.ft2 * o.ft5f;
            fs0f = o.fa0 - o.fa0f;
            ft4 = o.ft1 * o.ft5f;
            fs2f = fa1 + fa1f;
            ft4f = o.ft2f * o.ft5;
            fs3 = ft4 - ft4f;
            halfAngleQuatTerms(D_global_asm_80747040 + s1, fs5, &o);
            fa1 = o.ft1f * o.ft5;
            ft0 = o.ft3 + o.ft3f;
            fa1f = o.ft2 * o.ft5f;
            ft0f = o.fa0 - o.fa0f;
            ft4 = o.ft1 * o.ft5f;
            ft1 = fa1 + fa1f;
            ft4f = o.ft2f * o.ft5;
            ft1f = ft4 - ft4f;
            ft3 = fs0 * ft0;
            ft3f = fs0f * ft0f;
            fa0 = fs2f * ft1;
            ft3 = ft3 + ft3f;
            fa0f = fs3 * ft1f;
            ft3 = ft3 + fa0;
            fs0 = fs0 * fs3f;
            ft3 = ft3 + fa0f;
            fs0f = fs0f * fs3f;
            if (ft3 < fs5) {
                ft0 = fs5 - ft0;
                ft0f = fs5 - ft0f;
                ft1 = fs5 - ft1;
                ft1f = fs5 - ft1f;
            }
            ft0 = ft0 * fs4;
            ft0f = ft0f * fs4;
            ft3 = fs0 + ft0;
            fs2f = fs2f * fs3f;
            ft3f = fs0f + ft0f;
            ft1 = ft1 * fs4;
            fs3 = fs3 * fs3f;
            fa0 = fs2f + ft1;
            ft1f = ft1f * fs4;
            fs4f = 2.0f;
            fv0 = ft3 * ft3;
            fa0f = fs3 + ft1f;
            fv0f = ft3f * ft3f;
            fv1 = fa0 * fa0;
            fv0 = fv0 + fv0f;
            fv0f = fa0f * fa0f;
            fv0 = fv0 + fv1;
            fv0 = fv0 + fv0f;
            fs4f = fs4f / fv0;
            fv0f = fa0 * fs4f;
            t7p = a3 + (LBU(t0p, 1) << 6);
            fv1 = fa0f * fs4f;
            t6 = LW(t0p, 4);
            ft0 = ft3 * fv0f;
            s0w = LW(t0p, 8);
            ft2 = ft3f * fv1;
            s3w = LW(t0p, 0xC);
            ft1f = ft3f * fv0f;
            fs0f = ft2 - ft0;
            ft0f = ft3 * fv1;
            fs2f = ft2 + ft0;
            fa1f = fa0 * fv0f;
            fs0 = ft1f + ft0f;
            ft4f = fa0f * fv1;
            fv0f = 1.0f / 32768.0f; /* 0x38000000 */
            ft4 = fa0 * fv1;
            ft5f = fa1f + ft4f;
            fv0 = ft3f * fs4f;
            ft5f = fs5f - ft5f;
            fv1f = ft3 * fv0;
            fv1 = ft1f - ft0f;
            ft1 = ft3f * fv0;
            fs3 = ft4 - fv1f;
            ft3 = ft1 + fa1f;
            ft3 = fs5f - ft3;
            ft0 = ft4 + fv1f;
            fv1f = ft1 + ft4f;
            fv1f = fs5f - fv1f;

            /* rows, each scaled by scale/32768 when the blended scale channel is nonzero */
            {
                u8 *t9p = D_global_asm_8074725C + t9off;
                u32 t2 = LHU(t9p, 0);
                if (t2 != 0) {
                    fv0 = (f32)(s32)t2;
                    fv0 = fv0 * fv0f;
                    ft5f = ft5f * fv0;
                    fs0 = fs0 * fv0;
                    fs0f = fs0f * fv0;
                }
                SF(t7p, 0x0, ft5f);
                SF(t7p, 0x4, fs0);
                SF(t7p, 0x8, fs0f);
                t2 = LHU(t9p, 2);
                if (t2 != 0) {
                    fv0 = (f32)(s32)t2;
                    fv0 = fv0 * fv0f;
                    fv1 = fv1 * fv0;
                    fv1f = fv1f * fv0;
                    ft0 = ft0 * fv0;
                }
                SF(t7p, 0x10, fv1);
                SF(t7p, 0x14, fv1f);
                SF(t7p, 0x18, ft0);
                t2 = LHU(t9p, 4);
                if (t2 != 0) {
                    fv0 = (f32)(s32)t2;
                    fv0 = fv0 * fv0f;
                    fs2f = fs2f * fv0;
                    fs3 = fs3 * fv0;
                    ft3 = ft3 * fv0;
                }
                SF(t7p, 0x20, fs2f);
                SF(t7p, 0x24, fs3);
                SF(t7p, 0x28, ft3);
            }
            /* func_80619A88 */
            t0p += 0x10;
            SW(t7p, 0x30, t6);
            t5--;
            SW(t7p, 0x34, s0w);
            SW(t7p, 0x38, s3w);
        } while (t5 != 0);
    }
    goto adjust;

direct: /* L8061A2A8: single layer, Euler angles straight to a matrix */
    {
        u8 *actorp = (u8 *)D_global_asm_80746E20;
        u8 *s5end;
        u8 *mtx;
        u8 *t1p;
        u8 *s7p;
        u32 sc;
        u32 w4, w8, wC;

        a1 = LP(actorp, 0);
        a3 = LP(actorp, 8);
        t0p = LP(a1, 8);
        s5end = t0p + (LBU(a1, 0x20) << 4);
        fs0f = 1.0f / 32768.0f; /* 0x38000000 */
        do {
            mtx = a3 + (LBU(t0p, 1) << 6);
            t1p = D_global_asm_80746E24 + LBU(t0p, 2) * 6;
            s7p = D_global_asm_8074725C + LBU(t0p, 2) * 6;
            fullSinCos(LHU(t1p, 0), fs5, &fv0f, &fv0);
            fullSinCos(LHU(t1p, 4), fs5, &ft0f, &ft0);
            ft1 = fv0f * ft0f;
            ft1f = fv0 * ft0f;
            ft2 = fv0f * ft0;
            w4 = LW(t0p, 4);
            w8 = LW(t0p, 8);
            SW(mtx, 0x30, w4);
            ft2f = fv0 * ft0;
            wC = LW(t0p, 0xC);
            fullSinCos(LHU(t1p, 2), fs5, &fv1f, &fv1);
            fa0 = fv1 * ft0;
            SW(mtx, 0x38, wC);
            fa0f = fv1 * ft0f;
            SW(mtx, 0x34, w8);

            fa1 = fs5 - fv1f;
            sc = LHU(s7p, 0);
            if (sc != 0) {
                ft3 = (f32)(s32)sc;
                ft3 = ft3 * fs0f;
                fa0 = fa0 * ft3;
                fa0f = fa0f * ft3;
                fa1 = fa1 * ft3;
            }
            SF(mtx, 0x0, fa0);
            SF(mtx, 0x4, fa0f);
            SF(mtx, 0x8, fa1);

            fa1f = ft2 * fv1f;
            fa1f = fa1f - ft1f;
            ft4 = ft1 * fv1f;
            ft4 = ft4 + ft2f;
            ft4f = fv0f * fv1;
            sc = LHU(s7p, 2);
            if (sc != 0) {
                ft3 = (f32)(s32)sc;
                ft3 = ft3 * fs0f;
                fa1f = fa1f * ft3;
                ft4 = ft4 * ft3;
                ft4f = ft4f * ft3;
            }
            SF(mtx, 0x10, fa1f);
            SF(mtx, 0x14, ft4);
            SF(mtx, 0x18, ft4f);

            ft5 = ft2f * fv1f;
            ft5 = ft5 + ft1;
            ft5f = ft1f * fv1f;
            ft5f = ft5f - ft2;
            fs0 = fv0 * fv1;
            sc = LHU(s7p, 4);
            if (sc != 0) {
                ft3 = (f32)(s32)sc;
                ft3 = ft3 * fs0f;
                ft5 = ft5 * ft3;
                ft5f = ft5f * ft3;
                fs0 = fs0 * ft3;
            }
            SF(mtx, 0x20, ft5);
            SF(mtx, 0x24, ft5f);
            SF(mtx, 0x28, fs0);
            t0p += 0x10;
        } while (t0p != s5end);
    }

adjust: /* func_8061A61C: per-bone scale list (anim+0x20), 16-byte records */
    {
        u8 *actorp = (u8 *)D_global_asm_80746E20;
        u8 *list = LP(LP(actorp, 4), 0x20);
        u8 *m;
        u32 t2;

        if (list != NULL) {
            s0p = LP(actorp, 8);
            for (;;) { /* func_8061A638 */
                t2 = LBU(list, 0);
                if (t2 == 0xFF) {
                    break;
                }
                fv0 = F(list, 4);
                fv0f = F(list, 8);
                fv1 = F(list, 0xC);
                m = s0p + (t2 << 6);
                F(m, 0x0) = F(m, 0x0) * fv0;
                F(m, 0x4) = F(m, 0x4) * fv0;
                F(m, 0x8) = F(m, 0x8) * fv0;
                F(m, 0x10) = F(m, 0x10) * fv0f;
                F(m, 0x14) = F(m, 0x14) * fv0f;
                F(m, 0x18) = F(m, 0x18) * fv0f;
                F(m, 0x20) = F(m, 0x20) * fv1;
                F(m, 0x24) = F(m, 0x24) * fv1;
                F(m, 0x28) = F(m, 0x28) * fv1;
                t2 = LBU(list, 1);
                if (t2 != 0xFF) {
                    /* second bone gets the inverse scale */
                    fv1f = 1.0f;
                    fv0 = fv1f / fv0;
                    fv0f = fv1f / fv0f;
                    fv1 = fv1f / fv1;
                    m = s0p + (t2 << 6);
                    F(m, 0x0) = F(m, 0x0) * fv0;
                    F(m, 0x4) = F(m, 0x4) * fv0;
                    F(m, 0x8) = F(m, 0x8) * fv0;
                    F(m, 0x10) = F(m, 0x10) * fv0f;
                    F(m, 0x14) = F(m, 0x14) * fv0f;
                    F(m, 0x18) = F(m, 0x18) * fv0f;
                    F(m, 0x20) = F(m, 0x20) * fv1;
                    F(m, 0x24) = F(m, 0x24) * fv1;
                    F(m, 0x28) = F(m, 0x28) * fv1;
                }
                list += 0x10;
            }
        }

        /* L8061A758 / func_8061A774: per-bone translation list (anim+0x24) */
        list = LP(LP(actorp, 4), 0x24);
        if (list != NULL) {
            s0p = LP(actorp, 8);
            for (;;) {
                t2 = LBU(list, 0);
                if (t2 == 0xFF) {
                    break;
                }
                fv0 = F(list, 4);
                fv0f = F(list, 8);
                fv1 = F(list, 0xC);
                m = s0p + (t2 << 6);
                F(m, 0x30) = F(m, 0x30) + fv0;
                F(m, 0x34) = F(m, 0x34) + fv0f;
                F(m, 0x38) = F(m, 0x38) + fv1;
                t2 = LBU(list, 1);
                if (t2 != 0xFF) {
                    m = s0p + (t2 << 6);
                    F(m, 0x30) = F(m, 0x30) - fv0;
                    F(m, 0x34) = F(m, 0x34) - fv0f;
                    F(m, 0x38) = F(m, 0x38) - fv1;
                }
                list += 0x10;
            }
        }
    }

    /* L8061A7F0: root = world matrix with the scaled root translation added */
    a0 = (u8 *)D_global_asm_80746E20;
    a1 = a0 + 0xC;
    a2 = LP(a0, 0);
    fv0 = F(a1, 0x0);
    s0p = LP(a0, 8);
    fv0f = F(a1, 0x4);
    t2p = LP(a2, 8);
    fv1 = F(a1, 0x8);
    t5 = LBU(a2, 0x20);
    fv1f = F(a1, 0x10);
    fa0 = D_global_asm_80757490;
    ft0 = F(a1, 0x14);
    fs1 = fs1 * fa0;
    ft0f = F(a1, 0x18);
    ft1 = F(a1, 0x20);
    fs1f = fs1f * fa0;
    ft1f = F(a1, 0x24);
    ft2 = F(a1, 0x28);
    fs2 = fs2 * fa0;
    ft2f = F(a1, 0x30);
    fa0 = fs1 * fv0;
    ft3 = F(a1, 0x34);
    fa1f = fs1f * fv1f;
    ft3f = F(a1, 0x38);
    fa0 = fa0 + fa1f;
    s1 = LBU(t2p, 1);
    fa1f = fs2 * ft1;
    a3 = s0p + (s1 << 6);
    fa0f = fs1 * fv0f;
    fa0 = fa0 + fa1f;
    fa1f = fs1f * ft0;
    ft2f = ft2f + fa0;
    fa0f = fa0f + fa1f;
    fa1f = fs2 * ft1f;
    fs0f = F(a3, 0x0);
    fa1 = fs1 * fv1;
    fa0f = fa0f + fa1f;
    fa1f = fs1f * ft0f;
    fa1 = fa1 + fa1f;
    fa1f = fs2 * ft2;
    ft3 = ft3 + fa0f;
    fa1 = fa1 + fa1f;
    ft3f = ft3f + fa1;

    /* hierarchy: bone = bone * parent, in bone-table order (func_8061A938 / func_8061A8AC) */
    for (;;) {
        fs1 = F(a3, 0x4);
        fs2 = fs0f * fv0;
        fs5 = F(a3, 0x8);
        fs3 = fs0f * fv0f;
        fs4 = F(a3, 0x10);
        fs2f = fs1 * fv1f;
        fs4f = F(a3, 0x14);
        fs3f = fs1 * ft0;
        fa0 = fs2 + fs2f;
        fs2 = fs5 * ft1;
        fs2f = fs5 * ft1f;
        fa0 = fa0 + fs2;
        fs2 = fs0f * fv1;
        F(a3, 0x0) = fa0;
        fa0f = fs2f + fs3;
        fs2f = fs1 * ft0f;
        fa0f = fa0f + fs3f;
        fa1 = fs2 + fs2f;
        fs2f = fs5 * ft2;
        fa1 = fa1 + fs2f;
        F(a3, 0x4) = fa0f;
        fs2 = fs4 * fv0;
        fs5 = F(a3, 0x18);
        fs3 = fs4 * fv0f;
        fs0f = F(a3, 0x20);
        fs2f = fs4f * fv1f;
        fs1 = F(a3, 0x24);
        fs3f = fs4f * ft0;
        fa1f = fs2 + fs2f;
        fs2 = fs5 * ft1;
        F(a3, 0x8) = fa1;
        fs2f = fs5 * ft1f;
        fa1f = fa1f + fs2;
        fs2 = fs4 * fv1;
        F(a3, 0x10) = fa1f;
        ft4 = fs2f + fs3;
        fs2f = fs4f * ft0f;
        ft4 = ft4 + fs3f;
        ft4f = fs2 + fs2f;
        fs2f = fs5 * ft2;
        ft4f = ft4f + fs2f;
        F(a3, 0x14) = ft4;
        fs2 = fs0f * fv0;
        fs5 = F(a3, 0x28);
        fs3 = fs0f * fv0f;
        fs4 = F(a3, 0x30);
        fs2f = fs1 * fv1f;
        fs4f = F(a3, 0x34);
        fs3f = fs1 * ft0;
        ft5 = fs2 + fs2f;
        fs2 = fs5 * ft1;
        F(a3, 0x18) = ft4f;
        fs2f = fs5 * ft1f;
        ft5 = ft5 + fs2;
        fs2 = fs0f * fv1;
        ft5f = fs2f + fs3;
        fs2f = fs1 * ft0f;
        ft5f = ft5f + fs3f;
        F(a3, 0x20) = ft5;
        fs0 = fs2 + fs2f;
        fs2f = fs5 * ft2;
        fs0 = fs0 + fs2f;
        F(a3, 0x24) = ft5f;
        fs2 = fs4 * fv0;
        fs5 = F(a3, 0x38);
        fs3 = fs4 * fv0f;
        fs2 = fs2 + ft2f;
        fs2f = fs4f * fv1f;
        fs3 = fs3 + ft3;
        fs3f = fs4f * ft0;
        fs0f = fs2 + fs2f;
        fs1 = fs3 + fs3f;
        fs2 = fs5 * ft1;
        F(a3, 0x28) = fs0;
        fs2f = fs5 * ft1f;
        fs0f = fs0f + fs2;
        fs2 = fs4 * fv1;
        F(a3, 0x30) = fs0f;
        fs1 = fs1 + fs2f;
        fs2 = fs2 + ft3f;
        fs2f = fs4f * ft0f;
        F(a3, 0x34) = fs1;
        fs1f = fs2 + fs2f;
        fs2f = fs5 * ft2;
        fs1f = fs1f + fs2f;
        F(a3, 0x38) = fs1f;
        t5--;
        t2p += 0x10;
        if (t5 == 0) {
            break;
        }
        /* func_8061A8AC: next bone; parent is the previous bone (kept in registers) or reloaded */
        t6 = LBU(t2p, 1);
        a3 = s0p + (t6 << 6);
        t7 = LBU(t2p, 0);
        if (t7 == s1) {
            s1 = t6;
            fv0 = fa0;
            fv0f = fa0f;
            fv1 = fa1;
            fv1f = fa1f;
            ft0 = ft4;
            ft0f = ft4f;
            ft1 = ft5;
            ft1f = ft5f;
            ft2 = fs0;
            ft2f = fs0f;
            ft3 = fs1;
            fs0f = F(a3, 0x0);
            ft3f = fs1f;
        } else {
            s1 = t6;
            fs0f = F(a3, 0x0);
            a1 = s0p + (t7 << 6);
            fv0 = F(a1, 0x0);
            fv0f = F(a1, 0x4);
            fv1 = F(a1, 0x8);
            fv1f = F(a1, 0x10);
            ft0 = F(a1, 0x14);
            ft0f = F(a1, 0x18);
            ft1 = F(a1, 0x20);
            ft1f = F(a1, 0x24);
            ft2 = F(a1, 0x28);
            ft2f = F(a1, 0x30);
            ft3 = F(a1, 0x34);
            ft3f = F(a1, 0x38);
        }
    }

    /*
     * L8061AAB4: every bone matrix -> N64 Mtx in place (s15.16; integer halves in words 0..7, fraction
     * halves in words 8..15). The asm stores big-endian halfwords; Mtx words are native u32 on the port,
     * so each word is assembled with the same value the N64 word held. Column 3 is (0,0,0,1).
     */
    {
        u8 *m = LP(a0, 8);
        u32 cnt = LBU(a2, 0x20);

        do {
            u32 x[12];
            u32 r;

            for (r = 0; r < 4; r++) {
                x[r * 3 + 0] = cvtws(F(m, r * 0x10 + 0x0) * 65536.0f);
                x[r * 3 + 1] = cvtws(F(m, r * 0x10 + 0x4) * 65536.0f);
                x[r * 3 + 2] = cvtws(F(m, r * 0x10 + 0x8) * 65536.0f);
            }
            for (r = 0; r < 4; r++) {
                u32 c0 = x[r * 3 + 0];
                u32 c1 = x[r * 3 + 1];
                u32 c2 = x[r * 3 + 2];
                SW(m, r * 8 + 0x0, (c0 & 0xFFFF0000u) | (c1 >> 16));
                SW(m, r * 8 + 0x4, (c2 & 0xFFFF0000u) + (r == 3 ? 1u : 0u));
                SW(m, r * 8 + 0x20, (c0 << 16) | (c1 & 0xFFFFu));
                SW(m, r * 8 + 0x24, c2 << 16);
            }
            m += 0x40;
            cnt--;
        } while (cnt != 0);
    }
}

#endif
