/*
 * CLEFIA M1 32-Bit Involutory MDS Layer — 101 XORs, Depth 7
 * 32-bit involutory Hadamard MDS diffusion over GF(2^8) mod 0x11d (matrix [0x01, 0x08, 0x02, 0x0a]).
 *
 * Source: https://github.com/verifyhash/cipher-linear-xor-circuits (doi:10.5281/zenodo.25088654)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_CLEFIA_M1_H
#define VH_CLEFIA_M1_H

#include <stdint.h>

#define VH_CLEFIA_M1_GATES      101u
#define VH_CLEFIA_M1_ANDS       0u
#define VH_CLEFIA_M1_GATE_DEPTH 7u
#define VH_CLEFIA_M1_AND_DEPTH  0u

/* 64-way parallel CLEFIA M1 32-bit MDS layer. (101 gates, 0 ANDs, GD=7, AD=0) */
static inline void vh_clefia_m1_bitslice64(uint64_t out[32], const uint64_t inp[32]) {
    uint64_t t0 = inp[4] ^ inp[20];
    uint64_t t1 = inp[12] ^ t0;
    uint64_t t2 = inp[2] ^ t1;
    uint64_t t3 = inp[14] ^ inp[30];
    uint64_t t4 = inp[3] ^ inp[8];
    uint64_t t5 = inp[7] ^ inp[23];
    uint64_t t6 = inp[6] ^ inp[22];
    uint64_t t7 = t3 ^ t6;
    uint64_t t8 = t5 ^ t7;
    uint64_t t9 = inp[28] ^ t1;
    uint64_t t10 = inp[13] ^ inp[29];
    uint64_t t11 = inp[3] ^ inp[19];
    uint64_t t12 = inp[1] ^ inp[16];
    uint64_t t13 = inp[6] ^ inp[31];
    uint64_t t14 = inp[21] ^ inp[29];
    uint64_t t15 = inp[11] ^ inp[27];
    uint64_t t16 = inp[3] ^ inp[25];
    uint64_t t17 = inp[0] ^ t16;
    uint64_t t18 = inp[23] ^ t10;
    uint64_t t19 = inp[14] ^ t11;
    uint64_t t20 = inp[5] ^ inp[21];
    uint64_t t21 = t10 ^ t20;
    uint64_t t22 = t6 ^ t21;
    uint64_t t23 = inp[15] ^ t18;
    uint64_t t24 = inp[2] ^ t23;
    uint64_t t25 = t5 ^ t23;
    uint64_t t26 = inp[10] ^ t24;
    uint64_t t27 = t5 ^ t26;
    uint64_t t28 = t21 ^ t25;
    uint64_t t29 = t8 ^ t14;
    uint64_t t30 = t19 ^ t29;
    uint64_t t31 = inp[17] ^ inp[25];
    uint64_t t32 = t24 ^ t31;
    uint64_t t33 = inp[18] ^ inp[20];
    uint64_t t34 = t3 ^ t33;
    uint64_t t35 = inp[31] ^ t18;
    uint64_t t36 = inp[18] ^ inp[26];
    uint64_t t37 = t35 ^ t36;
    uint64_t t38 = inp[1] ^ inp[9];
    uint64_t t39 = inp[26] ^ t38;
    uint64_t t40 = t5 ^ t39;
    uint64_t t41 = t37 ^ t40;
    uint64_t t42 = t21 ^ t35;
    uint64_t t43 = inp[24] ^ t3;
    uint64_t t44 = t12 ^ t43;
    uint64_t t45 = t4 ^ t43;
    uint64_t t46 = t13 ^ t15;
    uint64_t t47 = inp[15] ^ t14;
    uint64_t t48 = t46 ^ t47;
    uint64_t t49 = inp[21] ^ t34;
    uint64_t t50 = t2 ^ t49;
    uint64_t t51 = t29 ^ t50;
    uint64_t t52 = t9 ^ t10;
    uint64_t t53 = inp[14] ^ t13;
    uint64_t t54 = t0 ^ t53;
    uint64_t t55 = t35 ^ t54;
    uint64_t t56 = t52 ^ t55;
    uint64_t t57 = t4 ^ t17;
    uint64_t t58 = t37 ^ t50;
    uint64_t t59 = t26 ^ t58;
    uint64_t t60 = t25 ^ t55;
    uint64_t t61 = t19 ^ t46;
    uint64_t t62 = t60 ^ t61;
    uint64_t t63 = inp[1] ^ inp[11];
    uint64_t t64 = t16 ^ t63;
    uint64_t t65 = t34 ^ t64;
    uint64_t t66 = t41 ^ t65;
    uint64_t t67 = t22 ^ t64;
    uint64_t t68 = t12 ^ t17;
    uint64_t t69 = t67 ^ t68;
    uint64_t t70 = t2 ^ t67;
    uint64_t t71 = t32 ^ t70;
    uint64_t t72 = t22 ^ t30;
    uint64_t t73 = t9 ^ t71;
    uint64_t t74 = t15 ^ t69;
    uint64_t t75 = t27 ^ t74;
    uint64_t t76 = t28 ^ t40;
    uint64_t t77 = t6 ^ t57;
    uint64_t t78 = inp[24] ^ t28;
    uint64_t t79 = t22 ^ t48;
    uint64_t t80 = t11 ^ t45;
    uint64_t t81 = t27 ^ t80;
    uint64_t t82 = t3 ^ t31;
    uint64_t t83 = t57 ^ t82;
    uint64_t t84 = inp[16] ^ t25;
    uint64_t t85 = t8 ^ t60;
    uint64_t t86 = t7 ^ t30;
    uint64_t t87 = t51 ^ t52;
    uint64_t t88 = t62 ^ t71;
    uint64_t t89 = t37 ^ t69;
    uint64_t t90 = t32 ^ t42;
    uint64_t t91 = t27 ^ t90;
    uint64_t t92 = t7 ^ t38;
    uint64_t t93 = t44 ^ t92;
    uint64_t t94 = inp[8] ^ t42;
    uint64_t t95 = t8 ^ t56;
    uint64_t t96 = t21 ^ t52;
    uint64_t t97 = t59 ^ t96;
    uint64_t t98 = t62 ^ t66;
    uint64_t t99 = t37 ^ t45;
    uint64_t t100 = inp[0] ^ t35;
    out[0] = t100;
    out[1] = t44;
    out[2] = t32;
    out[3] = t99;
    out[4] = t98;
    out[5] = t97;
    out[6] = t48;
    out[7] = t95;
    out[8] = t94;
    out[9] = t93;
    out[10] = t91;
    out[11] = t89;
    out[12] = t88;
    out[13] = t87;
    out[14] = t86;
    out[15] = t85;
    out[16] = t84;
    out[17] = t83;
    out[18] = t41;
    out[19] = t81;
    out[20] = t66;
    out[21] = t59;
    out[22] = t79;
    out[23] = t56;
    out[24] = t78;
    out[25] = t77;
    out[26] = t76;
    out[27] = t75;
    out[28] = t73;
    out[29] = t51;
    out[30] = t72;
    out[31] = t54;
}

static inline uint32_t vh_clefia_m1(uint32_t x) {
    uint64_t inp[32], out[32];
    for (unsigned int i = 0; i < 32u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_clefia_m1_bitslice64(out, inp);
    uint32_t y = 0u;
    for (unsigned int i = 0; i < 32u; ++i) {
        y |= (uint32_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_CLEFIA_M1_H */
