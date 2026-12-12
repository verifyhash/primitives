/*
 * RFC 8998 / GB/T 32907 SM4 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
 * Zero-table 64-way bitsliced SM4 S-box immune to cache-timing side channels.
 *
 * Source: https://github.com/verifyhash/sm4-sbox-circuits (doi:10.5281/zenodo.25095484)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_SM4_SBOX_H
#define VH_SM4_SBOX_H

#include <stdint.h>

#define VH_SM4_SBOX_GATES      106u
#define VH_SM4_SBOX_ANDS       32u
#define VH_SM4_SBOX_GATE_DEPTH 30u
#define VH_SM4_SBOX_AND_DEPTH  7u

/* 64-way parallel constant-time SM4 S-box. (106 gates, 32 ANDs, GD=30, AD=7) */
static inline void vh_sm4_sbox_bitslice64(uint64_t out[8], const uint64_t inp[8]) {
    uint64_t t0 = inp[2] ^ inp[6];
    uint64_t t1 = inp[5] ^ inp[6];
    uint64_t t2 = inp[1] ^ t0;
    uint64_t t3 = inp[1] ^ inp[3];
    uint64_t t4 = inp[0] ^ t3;
    uint64_t t5 = ~(inp[5] ^ t3);
    uint64_t t6 = ~(inp[4] ^ t3);
    uint64_t t7 = inp[7] ^ t5;
    uint64_t t8 = ~(inp[0] ^ t5);
    uint64_t t9 = t6 ^ t7;
    uint64_t t10 = inp[1] ^ t8;
    uint64_t t11 = t2 ^ t9;
    uint64_t t12 = t9 ^ t10;
    uint64_t t13 = ~(inp[2] ^ t10);
    uint64_t t14 = t0 ^ t12;
    uint64_t t15 = inp[3] ^ t14;
    uint64_t t16 = t13 ^ t15;
    uint64_t t17 = t5 ^ t15;
    uint64_t t18 = t6 ^ t17;
    uint64_t t19 = t6 ^ t16;
    uint64_t t20 = t5 ^ t19;
    uint64_t t21 = t20 & t8;
    uint64_t t22 = t17 & t12;
    uint64_t t23 = t5 & t10;
    uint64_t t24 = t6 & t0;
    uint64_t t25 = t19 & inp[1];
    uint64_t t26 = t15 & t9;
    uint64_t t27 = t18 & t14;
    uint64_t t28 = t13 & t11;
    uint64_t t29 = t16 & t2;
    uint64_t t30 = t25 ^ t26;
    uint64_t t31 = ~(t21 ^ t24);
    uint64_t t32 = ~(t22 ^ t30);
    uint64_t t33 = t4 ^ t28;
    uint64_t t34 = t33 ^ t25;
    uint64_t t35 = t34 ^ t31;
    uint64_t t36 = t1 ^ t24;
    uint64_t t37 = t36 ^ t23;
    uint64_t t38 = t37 ^ t30;
    uint64_t t39 = t7 ^ t27;
    uint64_t t40 = t39 ^ t31;
    uint64_t t41 = t32 ^ t40;
    uint64_t t42 = inp[4] ^ t29;
    uint64_t t43 = t42 ^ t32;
    uint64_t t44 = t35 & t38;
    uint64_t t45 = t41 ^ t44;
    uint64_t t46 = ~(t35 ^ t45);
    uint64_t t47 = t43 & t45;
    uint64_t t48 = t38 ^ t47;
    uint64_t t49 = ~(t44 ^ t47);
    uint64_t t50 = ~(t48 ^ t46);
    uint64_t t51 = t46 & t49;
    uint64_t t52 = ~(t43 ^ t51);
    uint64_t t53 = t52 & t50;
    uint64_t t54 = t35 ^ t53;
    uint64_t t55 = t48 & t54;
    uint64_t t56 = ~(t46 ^ t55);
    uint64_t t57 = t48 ^ t54;
    uint64_t t58 = t52 ^ t54;
    uint64_t t59 = t52 ^ t56;
    uint64_t t60 = t48 ^ t59;
    uint64_t t61 = t57 ^ t56;
    uint64_t t62 = t48 & t20;
    uint64_t t63 = t52 & t17;
    uint64_t t64 = t54 & t5;
    uint64_t t65 = t56 & t6;
    uint64_t t66 = t57 & t19;
    uint64_t t67 = t58 & t15;
    uint64_t t68 = t59 & t18;
    uint64_t t69 = t60 & t13;
    uint64_t t70 = t61 & t16;
    uint64_t t71 = t48 & t8;
    uint64_t t72 = t52 & t12;
    uint64_t t73 = t54 & t10;
    uint64_t t74 = t56 & t0;
    uint64_t t75 = t57 & inp[1];
    uint64_t t76 = t58 & t9;
    uint64_t t77 = t59 & t14;
    uint64_t t78 = t60 & t11;
    uint64_t t79 = t61 & t2;
    uint64_t t80 = t72 ^ t76;
    uint64_t t81 = ~(t75 ^ t79);
    uint64_t t82 = t80 ^ t81;
    uint64_t t83 = t62 ^ t65;
    uint64_t t84 = t63 ^ t68;
    uint64_t t85 = t66 ^ t83;
    uint64_t t86 = t71 ^ t78;
    uint64_t t87 = ~(t67 ^ t84);
    uint64_t t88 = t85 ^ t87;
    uint64_t t89 = t68 ^ t70;
    uint64_t t90 = t83 ^ t81;
    uint64_t t91 = t89 ^ t90;
    uint64_t t92 = t75 ^ t74;
    uint64_t t93 = t92 ^ t86;
    uint64_t t94 = t88 ^ t93;
    uint64_t t95 = t73 ^ t76;
    uint64_t t96 = t95 ^ t86;
    uint64_t t97 = t77 ^ t78;
    uint64_t t98 = t97 ^ t91;
    uint64_t t99 = t80 ^ t91;
    uint64_t t100 = t94 ^ t99;
    uint64_t t101 = t62 ^ t64;
    uint64_t t102 = t101 ^ t84;
    uint64_t t103 = t102 ^ t96;
    uint64_t t104 = t69 ^ t85;
    uint64_t t105 = t82 ^ t104;
    out[0] = t98;
    out[1] = t94;
    out[2] = t100;
    out[3] = t96;
    out[4] = t88;
    out[5] = t103;
    out[6] = t105;
    out[7] = t82;
}

static inline uint8_t vh_sm4_sbox(uint8_t x) {
    uint64_t inp[8], out[8];
    for (unsigned int i = 0; i < 8u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_sm4_sbox_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 8u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_SM4_SBOX_H */
