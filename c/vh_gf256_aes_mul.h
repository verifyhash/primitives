/*
 * GF(2^8) AES Field Multiplier — 107 Gates, 36 ANDs, AD=1
 * 64-way constant-time multiplier in GF(2)[x]/(x^8 + x^4 + x^3 + x + 1) (zero tables, AD=1).
 *
 * Source: https://github.com/verifyhash/gf2m-multipliers (doi:10.5281/zenodo.25080639)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_GF256_AES_MUL_H
#define VH_GF256_AES_MUL_H

#include <stdint.h>

#define VH_GF256_AES_MUL_GATES      107u
#define VH_GF256_AES_MUL_ANDS       36u
#define VH_GF256_AES_MUL_GATE_DEPTH 9u
#define VH_GF256_AES_MUL_AND_DEPTH  1u

/* 64-way parallel constant-time GF(2^8) AES multiplier (`inp[0..8]` = a, `inp[8..16]` = b, LSB-first). (107 gates, 36 ANDs, GD=9, AD=1) */
static inline void vh_gf256_aes_mul_bitslice64(uint64_t out[8], const uint64_t inp[16]) {
    uint64_t t0 = inp[1] ^ inp[3];
    uint64_t t1 = inp[5] ^ inp[7];
    uint64_t t2 = inp[2] ^ inp[6];
    uint64_t t3 = inp[0] ^ inp[4];
    uint64_t t4 = inp[0] ^ inp[2];
    uint64_t t5 = inp[4] ^ inp[6];
    uint64_t t6 = inp[3] ^ inp[7];
    uint64_t t7 = inp[1] ^ inp[5];
    uint64_t t8 = t0 ^ t1;
    uint64_t t9 = t2 ^ t3;
    uint64_t t10 = inp[8] ^ inp[10];
    uint64_t t11 = inp[9] ^ inp[11];
    uint64_t t12 = inp[12] ^ inp[14];
    uint64_t t13 = inp[13] ^ inp[15];
    uint64_t t14 = inp[11] ^ inp[15];
    uint64_t t15 = inp[10] ^ inp[14];
    uint64_t t16 = inp[8] ^ inp[12];
    uint64_t t17 = inp[9] ^ inp[13];
    uint64_t t18 = t11 ^ t13;
    uint64_t t19 = t10 ^ t12;
    uint64_t t20 = inp[0] & inp[8];
    uint64_t t21 = inp[0] & inp[9];
    uint64_t t22 = inp[1] & inp[8];
    uint64_t t23 = inp[1] & inp[9];
    uint64_t t24 = inp[2] & inp[10];
    uint64_t t25 = inp[2] & inp[11];
    uint64_t t26 = t4 & t10;
    uint64_t t27 = t4 & t11;
    uint64_t t28 = inp[3] & inp[10];
    uint64_t t29 = inp[3] & inp[11];
    uint64_t t30 = t0 & t10;
    uint64_t t31 = t0 & t11;
    uint64_t t32 = inp[4] & inp[12];
    uint64_t t33 = inp[4] & inp[13];
    uint64_t t34 = t3 & t16;
    uint64_t t35 = t3 & t17;
    uint64_t t36 = inp[5] & inp[12];
    uint64_t t37 = inp[5] & inp[13];
    uint64_t t38 = t7 & t16;
    uint64_t t39 = t7 & t17;
    uint64_t t40 = inp[6] & inp[14];
    uint64_t t41 = inp[6] & inp[15];
    uint64_t t42 = t2 & t15;
    uint64_t t43 = t2 & t14;
    uint64_t t44 = t5 & t12;
    uint64_t t45 = t5 & t13;
    uint64_t t46 = t9 & t19;
    uint64_t t47 = t9 & t18;
    uint64_t t48 = inp[7] & inp[14];
    uint64_t t49 = inp[7] & inp[15];
    uint64_t t50 = t6 & t15;
    uint64_t t51 = t6 & t14;
    uint64_t t52 = t1 & t12;
    uint64_t t53 = t1 & t13;
    uint64_t t54 = t8 & t19;
    uint64_t t55 = t8 & t18;
    uint64_t t56 = t23 ^ t24;
    uint64_t t57 = t20 ^ t51;
    uint64_t t58 = t33 ^ t36;
    uint64_t t59 = t39 ^ t42;
    uint64_t t60 = t55 ^ t59;
    uint64_t t61 = t49 ^ t58;
    uint64_t t62 = t43 ^ t50;
    uint64_t t63 = t25 ^ t28;
    uint64_t t64 = t62 ^ t63;
    uint64_t t65 = t37 ^ t40;
    uint64_t t66 = t64 ^ t65;
    uint64_t t67 = t21 ^ t22;
    uint64_t t68 = t45 ^ t52;
    uint64_t t69 = t32 ^ t57;
    uint64_t t70 = t29 ^ t69;
    uint64_t t71 = t53 ^ t66;
    uint64_t t72 = t31 ^ t56;
    uint64_t t73 = t60 ^ t72;
    uint64_t t74 = t70 ^ t73;
    uint64_t t75 = t41 ^ t48;
    uint64_t t76 = t74 ^ t75;
    uint64_t t77 = t44 ^ t66;
    uint64_t t78 = t70 ^ t77;
    uint64_t t79 = t57 ^ t68;
    uint64_t t80 = t34 ^ t79;
    uint64_t t81 = t56 ^ t61;
    uint64_t t82 = t26 ^ t81;
    uint64_t t83 = t35 ^ t38;
    uint64_t t84 = t71 ^ t83;
    uint64_t t85 = t20 ^ t67;
    uint64_t t86 = t76 ^ t85;
    uint64_t t87 = t62 ^ t73;
    uint64_t t88 = t77 ^ t87;
    uint64_t t89 = t84 ^ t88;
    uint64_t t90 = t86 ^ t89;
    uint64_t t91 = t27 ^ t67;
    uint64_t t92 = t30 ^ t91;
    uint64_t t93 = t47 ^ t84;
    uint64_t t94 = t54 ^ t92;
    uint64_t t95 = t93 ^ t94;
    uint64_t t96 = t80 ^ t82;
    uint64_t t97 = t46 ^ t96;
    uint64_t t98 = t59 ^ t97;
    uint64_t t99 = t61 ^ t64;
    uint64_t t100 = t86 ^ t99;
    uint64_t t101 = t78 ^ t82;
    uint64_t t102 = t60 ^ t71;
    uint64_t t103 = t80 ^ t102;
    uint64_t t104 = t58 ^ t68;
    uint64_t t105 = t92 ^ t104;
    uint64_t t106 = t88 ^ t105;
    out[0] = t76;
    out[1] = t100;
    out[2] = t101;
    out[3] = t106;
    out[4] = t103;
    out[5] = t90;
    out[6] = t98;
    out[7] = t95;
}

static inline uint8_t vh_gf256_aes_mul(uint8_t a, uint8_t b) {
    uint64_t inp[16], out[8];
    for (unsigned int i = 0; i < 8u; ++i) {
        inp[i] = (uint64_t)((a >> i) & 1u);
        inp[8u + i] = (uint64_t)((b >> i) & 1u);
    }
    vh_gf256_aes_mul_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 8u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_GF256_AES_MUL_H */
