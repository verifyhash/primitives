/*
 * RFC 5794 ARIA S2 S-Box — 109 Gates, 33 ANDs, AD=4 (64-Way Constant-Time)
 * Zero-table 64-way bitsliced ARIA Type-2 S-box (low AND depth 4 for masked/bitsliced implementations).
 *
 * Source: https://github.com/verifyhash/aria-s2-sbox-circuits (doi:10.5281/zenodo.25097538)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_ARIA_S2_H
#define VH_ARIA_S2_H

#include <stdint.h>

#define VH_ARIA_S2_GATES      109u
#define VH_ARIA_S2_ANDS       33u
#define VH_ARIA_S2_GATE_DEPTH 19u
#define VH_ARIA_S2_AND_DEPTH  4u

/* 64-way parallel constant-time ARIA S2 S-box. (109 gates, 33 ANDs, GD=19, AD=4) */
static inline void vh_aria_s2_bitslice64(uint64_t out[8], const uint64_t inp[8]) {
    uint64_t t0 = inp[2] ^ inp[5];
    uint64_t t1 = inp[4] ^ inp[5];
    uint64_t t2 = inp[0] ^ inp[5];
    uint64_t t3 = inp[0] ^ inp[2];
    uint64_t t4 = inp[3] ^ t2;
    uint64_t t5 = inp[7] ^ t1;
    uint64_t t6 = inp[3] ^ inp[6];
    uint64_t t7 = t3 ^ t6;
    uint64_t t8 = inp[7] ^ t7;
    uint64_t t9 = inp[1] ^ t6;
    uint64_t t10 = inp[7] ^ t9;
    uint64_t t11 = inp[4] ^ t9;
    uint64_t t12 = inp[5] ^ t9;
    uint64_t t13 = t7 ^ t11;
    uint64_t t14 = inp[3] ^ t10;
    uint64_t t15 = t0 ^ t10;
    uint64_t t16 = t8 ^ t12;
    uint64_t t17 = t3 ^ t14;
    uint64_t t18 = t3 & t8;
    uint64_t t19 = t2 & t12;
    uint64_t t20 = t0 & t16;
    uint64_t t21 = t17 & t7;
    uint64_t t22 = t4 & t11;
    uint64_t t23 = t15 & t13;
    uint64_t t24 = t14 & inp[7];
    uint64_t t25 = inp[3] & t1;
    uint64_t t26 = t10 & t5;
    uint64_t t27 = inp[0] ^ t7;
    uint64_t t28 = t25 ^ inp[1];
    uint64_t t29 = t26 ^ inp[6];
    uint64_t t30 = t22 ^ t15;
    uint64_t t31 = t18 ^ t1;
    uint64_t t32 = t29 ^ t30;
    uint64_t t33 = t19 ^ t23;
    uint64_t t34 = t24 ^ t27;
    uint64_t t35 = t23 ^ t31;
    uint64_t t36 = t20 ^ t28;
    uint64_t t37 = t21 ^ t29;
    uint64_t t38 = t20 ^ t34;
    uint64_t t39 = t35 ^ t37;
    uint64_t t40 = t32 ^ t33;
    uint64_t t41 = t35 ^ t38;
    uint64_t t42 = t33 ^ t36;
    uint64_t t43 = t37 ^ t38;
    uint64_t t44 = t32 ^ t36;
    uint64_t t45 = t41 & t42;
    uint64_t t46 = t39 & t40;
    uint64_t t47 = t45 ^ t39;
    uint64_t t48 = t45 ^ t40;
    uint64_t t49 = ~(t45 ^ t46);
    uint64_t t50 = t44 & t47;
    uint64_t t51 = t43 & t48;
    uint64_t t52 = t44 & t49;
    uint64_t t53 = t43 & t49;
    uint64_t t54 = t50 ^ t40;
    uint64_t t55 = t51 ^ t39;
    uint64_t t56 = t52 ^ t48;
    uint64_t t57 = t53 ^ t47;
    uint64_t t58 = t56 ^ t57;
    uint64_t t59 = t54 ^ t55;
    uint64_t t60 = t56 ^ t54;
    uint64_t t61 = t57 ^ t55;
    uint64_t t62 = t58 ^ t59;
    uint64_t t63 = t56 & t3;
    uint64_t t64 = t57 & t2;
    uint64_t t65 = t58 & t0;
    uint64_t t66 = t54 & t17;
    uint64_t t67 = t55 & t4;
    uint64_t t68 = t59 & t15;
    uint64_t t69 = t60 & t14;
    uint64_t t70 = t61 & inp[3];
    uint64_t t71 = t62 & t10;
    uint64_t t72 = t56 & t8;
    uint64_t t73 = t57 & t12;
    uint64_t t74 = t58 & t16;
    uint64_t t75 = t54 & t7;
    uint64_t t76 = t55 & t11;
    uint64_t t77 = t59 & t13;
    uint64_t t78 = t60 & inp[7];
    uint64_t t79 = t61 & t1;
    uint64_t t80 = t62 & t5;
    uint64_t t81 = t76 ^ t80;
    uint64_t t82 = t65 ^ t70;
    uint64_t t83 = t67 ^ t71;
    uint64_t t84 = t82 ^ t83;
    uint64_t t85 = ~(t81 ^ t84);
    uint64_t t86 = ~(t74 ^ t79);
    uint64_t t87 = t72 ^ t77;
    uint64_t t88 = t75 ^ t87;
    uint64_t t89 = t63 ^ t68;
    uint64_t t90 = t86 ^ t89;
    uint64_t t91 = t64 ^ t76;
    uint64_t t92 = t68 ^ t91;
    uint64_t t93 = t82 ^ t92;
    uint64_t t94 = t88 ^ t93;
    uint64_t t95 = t78 ^ t79;
    uint64_t t96 = t87 ^ t95;
    uint64_t t97 = t66 ^ t71;
    uint64_t t98 = t90 ^ t97;
    uint64_t t99 = t94 ^ t98;
    uint64_t t100 = t73 ^ t77;
    uint64_t t101 = t100 ^ t94;
    uint64_t t102 = t86 ^ t85;
    uint64_t t103 = t80 ^ t88;
    uint64_t t104 = t65 ^ t69;
    uint64_t t105 = t104 ^ t81;
    uint64_t t106 = t90 ^ t105;
    uint64_t t107 = t96 ^ t85;
    uint64_t t108 = t96 ^ t98;
    out[0] = t84;
    out[1] = t99;
    out[2] = t101;
    out[3] = t102;
    out[4] = t103;
    out[5] = t106;
    out[6] = t107;
    out[7] = t108;
}

static inline uint8_t vh_aria_s2(uint8_t x) {
    uint64_t inp[8], out[8];
    for (unsigned int i = 0; i < 8u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_aria_s2_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 8u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_ARIA_S2_H */
