/*
 * RFC 3713 Camellia S1 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
 * Zero-table 64-way bitsliced Camellia S1 S-box (S2, S3, S4 follow directly by 1-bit rotations).
 *
 * Source: https://github.com/verifyhash/camellia-sbox-circuits (doi:10.5281/zenodo.25095209)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_CAMELLIA_S1_H
#define VH_CAMELLIA_S1_H

#include <stdint.h>

#define VH_CAMELLIA_S1_GATES      106u
#define VH_CAMELLIA_S1_ANDS       32u
#define VH_CAMELLIA_S1_GATE_DEPTH 25u
#define VH_CAMELLIA_S1_AND_DEPTH  7u

/* 64-way parallel constant-time Camellia S1 S-box. (106 gates, 32 ANDs, GD=25, AD=7) */
static inline void vh_camellia_s1_bitslice64(uint64_t out[8], const uint64_t inp[8]) {
    uint64_t t0 = ~(inp[1] ^ inp[2]);
    uint64_t t1 = inp[0] ^ inp[7];
    uint64_t t2 = inp[1] ^ inp[4];
    uint64_t t3 = t1 ^ t2;
    uint64_t t4 = inp[3] ^ t1;
    uint64_t t5 = ~(inp[6] ^ t4);
    uint64_t t6 = t0 ^ t3;
    uint64_t t7 = t2 ^ t5;
    uint64_t t8 = t5 ^ t6;
    uint64_t t9 = inp[5] ^ t7;
    uint64_t t10 = t0 ^ t7;
    uint64_t t11 = inp[4] ^ inp[5];
    uint64_t t12 = ~(inp[7] ^ t11);
    uint64_t t13 = t4 ^ t12;
    uint64_t t14 = t8 ^ t11;
    uint64_t t15 = t4 ^ t14;
    uint64_t t16 = t9 ^ t13;
    uint64_t t17 = t9 ^ t15;
    uint64_t t18 = t14 ^ t16;
    uint64_t t19 = t18 & t10;
    uint64_t t20 = t4 & t3;
    uint64_t t21 = t12 & t0;
    uint64_t t22 = t15 & t2;
    uint64_t t23 = t17 & t7;
    uint64_t t24 = t13 & t6;
    uint64_t t25 = t14 & t1;
    uint64_t t26 = t16 & t8;
    uint64_t t27 = t9 & t5;
    uint64_t t28 = t23 ^ t24;
    uint64_t t29 = ~(t19 ^ t22);
    uint64_t t30 = ~(t20 ^ t28);
    uint64_t t31 = ~(t0 ^ t13);
    uint64_t t32 = t31 ^ t26;
    uint64_t t33 = t23 ^ t32;
    uint64_t t34 = t29 ^ t33;
    uint64_t t35 = inp[4] ^ t21;
    uint64_t t36 = t35 ^ t22;
    uint64_t t37 = t36 ^ t28;
    uint64_t t38 = inp[5] ^ t25;
    uint64_t t39 = t38 ^ t29;
    uint64_t t40 = t30 ^ t39;
    uint64_t t41 = inp[1] ^ inp[0];
    uint64_t t42 = t41 ^ t27;
    uint64_t t43 = t42 ^ t30;
    uint64_t t44 = t34 & t37;
    uint64_t t45 = t40 ^ t44;
    uint64_t t46 = ~(t34 ^ t45);
    uint64_t t47 = t43 & t45;
    uint64_t t48 = t37 ^ t47;
    uint64_t t49 = ~(t44 ^ t47);
    uint64_t t50 = ~(t48 ^ t46);
    uint64_t t51 = t46 & t49;
    uint64_t t52 = ~(t43 ^ t51);
    uint64_t t53 = t52 & t50;
    uint64_t t54 = t34 ^ t53;
    uint64_t t55 = t48 & t54;
    uint64_t t56 = ~(t46 ^ t55);
    uint64_t t57 = t48 ^ t54;
    uint64_t t58 = t52 ^ t54;
    uint64_t t59 = t52 ^ t56;
    uint64_t t60 = t48 ^ t59;
    uint64_t t61 = t57 ^ t56;
    uint64_t t62 = t48 & t18;
    uint64_t t63 = t52 & t4;
    uint64_t t64 = t54 & t12;
    uint64_t t65 = t56 & t15;
    uint64_t t66 = t57 & t17;
    uint64_t t67 = t58 & t13;
    uint64_t t68 = t59 & t14;
    uint64_t t69 = t60 & t16;
    uint64_t t70 = t61 & t9;
    uint64_t t71 = t48 & t10;
    uint64_t t72 = t52 & t3;
    uint64_t t73 = t54 & t0;
    uint64_t t74 = t56 & t2;
    uint64_t t75 = t57 & t7;
    uint64_t t76 = t58 & t6;
    uint64_t t77 = t59 & t1;
    uint64_t t78 = t60 & t8;
    uint64_t t79 = t61 & t5;
    uint64_t t80 = t75 ^ t74;
    uint64_t t81 = ~(t71 ^ t77);
    uint64_t t82 = t72 ^ t76;
    uint64_t t83 = t82 ^ t80;
    uint64_t t84 = t81 ^ t83;
    uint64_t t85 = t66 ^ t67;
    uint64_t t86 = t62 ^ t64;
    uint64_t t87 = ~(t64 ^ t65);
    uint64_t t88 = t85 ^ t87;
    uint64_t t89 = ~(t71 ^ t78);
    uint64_t t90 = t72 ^ t73;
    uint64_t t91 = t67 ^ t86;
    uint64_t t92 = t90 ^ t91;
    uint64_t t93 = t92 ^ t69;
    uint64_t t94 = t74 ^ t79;
    uint64_t t95 = t94 ^ t93;
    uint64_t t96 = t73 ^ t76;
    uint64_t t97 = t96 ^ t89;
    uint64_t t98 = t63 ^ t85;
    uint64_t t99 = t70 ^ t98;
    uint64_t t100 = t99 ^ t84;
    uint64_t t101 = t80 ^ t89;
    uint64_t t102 = t81 ^ t88;
    uint64_t t103 = t93 ^ t102;
    uint64_t t104 = t63 ^ t86;
    uint64_t t105 = t104 ^ t68;
    out[0] = t95;
    out[1] = t97;
    out[2] = t100;
    out[3] = t101;
    out[4] = t103;
    out[5] = t88;
    out[6] = t84;
    out[7] = t105;
}

static inline uint8_t vh_camellia_s1(uint8_t x) {
    uint64_t inp[8], out[8];
    for (unsigned int i = 0; i < 8u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_camellia_s1_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 8u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_CAMELLIA_S1_H */
