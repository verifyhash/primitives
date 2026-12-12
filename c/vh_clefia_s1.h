/*
 * RFC 6114 CLEFIA S1 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
 * Zero-table 64-way bitsliced CLEFIA S1 S-box immune to cache-timing side channels.
 *
 * Source: https://github.com/verifyhash/clefia-s1-sbox-circuits (doi:10.5281/zenodo.25097451)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_CLEFIA_S1_H
#define VH_CLEFIA_S1_H

#include <stdint.h>

#define VH_CLEFIA_S1_GATES      106u
#define VH_CLEFIA_S1_ANDS       32u
#define VH_CLEFIA_S1_GATE_DEPTH 23u
#define VH_CLEFIA_S1_AND_DEPTH  7u

/* 64-way parallel constant-time CLEFIA S1 S-box. (106 gates, 32 ANDs, GD=23, AD=7) */
static inline void vh_clefia_s1_bitslice64(uint64_t out[8], const uint64_t inp[8]) {
    uint64_t t0 = ~(inp[0] ^ inp[4]);
    uint64_t t1 = ~(inp[0] ^ inp[1]);
    uint64_t t2 = inp[1] ^ inp[4];
    uint64_t t3 = inp[0] ^ t2;
    uint64_t t4 = ~(inp[6] ^ t2);
    uint64_t t5 = inp[2] ^ t4;
    uint64_t t6 = inp[2] ^ inp[3];
    uint64_t t7 = ~(t1 ^ t6);
    uint64_t t8 = inp[1] ^ t6;
    uint64_t t9 = ~(t2 ^ t6);
    uint64_t t10 = ~(inp[0] ^ t6);
    uint64_t t11 = inp[5] ^ t9;
    uint64_t t12 = t5 ^ t11;
    uint64_t t13 = inp[3] ^ inp[7];
    uint64_t t14 = ~(t4 ^ t13);
    uint64_t t15 = inp[2] ^ t14;
    uint64_t t16 = ~(t11 ^ t13);
    uint64_t t17 = t11 ^ t14;
    uint64_t t18 = t11 & t3;
    uint64_t t19 = t15 & t7;
    uint64_t t20 = t14 & inp[0];
    uint64_t t21 = t16 & t0;
    uint64_t t22 = t17 & t2;
    uint64_t t23 = inp[2] & t8;
    uint64_t t24 = t12 & t9;
    uint64_t t25 = t5 & t10;
    uint64_t t26 = t4 & t1;
    uint64_t t27 = ~(t19 ^ t26);
    uint64_t t28 = ~(t22 ^ t25);
    uint64_t t29 = ~(t20 ^ t27);
    uint64_t t30 = ~(t3 ^ t26);
    uint64_t t31 = t15 ^ t30;
    uint64_t t32 = t24 ^ t31;
    uint64_t t33 = t28 ^ t32;
    uint64_t t34 = t13 ^ t0;
    uint64_t t35 = t34 ^ t23;
    uint64_t t36 = t35 ^ t22;
    uint64_t t37 = t27 ^ t36;
    uint64_t t38 = t6 ^ t18;
    uint64_t t39 = t16 ^ t38;
    uint64_t t40 = t28 ^ t39;
    uint64_t t41 = t29 ^ t40;
    uint64_t t42 = inp[5] ^ inp[7];
    uint64_t t43 = t42 ^ t21;
    uint64_t t44 = t43 ^ t29;
    uint64_t t45 = t33 & t37;
    uint64_t t46 = t41 ^ t45;
    uint64_t t47 = ~(t33 ^ t46);
    uint64_t t48 = t44 & t46;
    uint64_t t49 = t37 ^ t48;
    uint64_t t50 = ~(t45 ^ t48);
    uint64_t t51 = ~(t49 ^ t47);
    uint64_t t52 = t47 & t50;
    uint64_t t53 = ~(t44 ^ t52);
    uint64_t t54 = t53 & t51;
    uint64_t t55 = t33 ^ t54;
    uint64_t t56 = t49 & t55;
    uint64_t t57 = ~(t47 ^ t56);
    uint64_t t58 = t49 ^ t55;
    uint64_t t59 = t53 ^ t55;
    uint64_t t60 = t53 ^ t57;
    uint64_t t61 = t49 ^ t60;
    uint64_t t62 = t58 ^ t57;
    uint64_t t63 = t49 & t11;
    uint64_t t64 = t53 & t15;
    uint64_t t65 = t55 & t14;
    uint64_t t66 = t57 & t16;
    uint64_t t67 = t58 & t17;
    uint64_t t68 = t59 & inp[2];
    uint64_t t69 = t60 & t12;
    uint64_t t70 = t61 & t5;
    uint64_t t71 = t62 & t4;
    uint64_t t72 = t49 & t3;
    uint64_t t73 = t53 & t7;
    uint64_t t74 = t55 & inp[0];
    uint64_t t75 = t57 & t0;
    uint64_t t76 = t58 & t2;
    uint64_t t77 = t59 & t8;
    uint64_t t78 = t60 & t9;
    uint64_t t79 = t61 & t10;
    uint64_t t80 = t62 & t1;
    uint64_t t81 = t76 ^ t79;
    uint64_t t82 = ~(t78 ^ t80);
    uint64_t t83 = t82 ^ t81;
    uint64_t t84 = ~(t67 ^ t68);
    uint64_t t85 = t64 ^ t84;
    uint64_t t86 = t71 ^ t85;
    uint64_t t87 = t74 ^ t75;
    uint64_t t88 = t72 ^ t75;
    uint64_t t89 = t88 ^ t81;
    uint64_t t90 = t63 ^ t66;
    uint64_t t91 = t76 ^ t77;
    uint64_t t92 = t91 ^ t87;
    uint64_t t93 = t86 ^ t92;
    uint64_t t94 = ~(t67 ^ t90);
    uint64_t t95 = t70 ^ t94;
    uint64_t t96 = t93 ^ t95;
    uint64_t t97 = t73 ^ t80;
    uint64_t t98 = t87 ^ t97;
    uint64_t t99 = t69 ^ t71;
    uint64_t t100 = t90 ^ t99;
    uint64_t t101 = t100 ^ t83;
    uint64_t t102 = t65 ^ t66;
    uint64_t t103 = t84 ^ t102;
    uint64_t t104 = t103 ^ t89;
    uint64_t t105 = t86 ^ t83;
    out[0] = t83;
    out[1] = t89;
    out[2] = t96;
    out[3] = t93;
    out[4] = t98;
    out[5] = t101;
    out[6] = t104;
    out[7] = t105;
}

static inline uint8_t vh_clefia_s1(uint8_t x) {
    uint64_t inp[8], out[8];
    for (unsigned int i = 0; i < 8u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_clefia_s1_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 8u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_CLEFIA_S1_H */
