/*
 * Anubis / CLEFIA M0 32-Bit Involutory MDS Layer — 91 XORs, Depth 6
 * 32-bit involutory Hadamard MDS diffusion over GF(2^8) mod 0x11d (matrix [0x01, 0x02, 0x04, 0x06]).
 *
 * Source: https://github.com/verifyhash/cipher-linear-xor-circuits (doi:10.5281/zenodo.25088654)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_ANUBIS_CLEFIA_M0_H
#define VH_ANUBIS_CLEFIA_M0_H

#include <stdint.h>

#define VH_ANUBIS_CLEFIA_M0_GATES      91u
#define VH_ANUBIS_CLEFIA_M0_ANDS       0u
#define VH_ANUBIS_CLEFIA_M0_GATE_DEPTH 6u
#define VH_ANUBIS_CLEFIA_M0_AND_DEPTH  0u

/* 64-way parallel Anubis / CLEFIA M0 32-bit MDS layer. (91 gates, 0 ANDs, GD=6, AD=0) */
static inline void vh_anubis_clefia_m0_bitslice64(uint64_t out[32], const uint64_t inp[32]) {
    uint64_t t0 = inp[23] ^ inp[31];
    uint64_t t1 = inp[7] ^ inp[15];
    uint64_t t2 = inp[17] ^ t1;
    uint64_t t3 = inp[25] ^ t2;
    uint64_t t4 = inp[1] ^ t0;
    uint64_t t5 = inp[9] ^ t4;
    uint64_t t6 = inp[5] ^ inp[13];
    uint64_t t7 = inp[15] ^ inp[22];
    uint64_t t8 = inp[0] ^ inp[16];
    uint64_t t9 = inp[9] ^ t8;
    uint64_t t10 = inp[24] ^ t2;
    uint64_t t11 = t9 ^ t10;
    uint64_t t12 = inp[21] ^ inp[29];
    uint64_t t13 = inp[21] ^ inp[28];
    uint64_t t14 = inp[13] ^ inp[20];
    uint64_t t15 = t13 ^ t14;
    uint64_t t16 = inp[3] ^ inp[10];
    uint64_t t17 = inp[7] ^ inp[14];
    uint64_t t18 = inp[4] ^ inp[29];
    uint64_t t19 = inp[2] ^ t3;
    uint64_t t20 = inp[19] ^ inp[26];
    uint64_t t21 = inp[6] ^ t12;
    uint64_t t22 = inp[23] ^ inp[30];
    uint64_t t23 = inp[25] ^ t8;
    uint64_t t24 = inp[22] ^ t6;
    uint64_t t25 = inp[5] ^ inp[12];
    uint64_t t26 = inp[10] ^ t5;
    uint64_t t27 = inp[14] ^ t6;
    uint64_t t28 = inp[8] ^ t4;
    uint64_t t29 = inp[2] ^ inp[27];
    uint64_t t30 = inp[30] ^ t12;
    uint64_t t31 = t7 ^ t22;
    uint64_t t32 = t1 ^ t31;
    uint64_t t33 = inp[19] ^ inp[27];
    uint64_t t34 = t0 ^ t33;
    uint64_t t35 = inp[4] ^ t34;
    uint64_t t36 = inp[28] ^ t34;
    uint64_t t37 = inp[3] ^ inp[11];
    uint64_t t38 = t1 ^ t37;
    uint64_t t39 = inp[20] ^ t38;
    uint64_t t40 = inp[12] ^ t38;
    uint64_t t41 = t18 ^ t25;
    uint64_t t42 = inp[11] ^ inp[18];
    uint64_t t43 = t30 ^ t41;
    uint64_t t44 = t18 ^ t39;
    uint64_t t45 = t1 ^ t23;
    uint64_t t46 = t22 ^ t27;
    uint64_t t47 = t24 ^ t41;
    uint64_t t48 = t13 ^ t40;
    uint64_t t49 = t7 ^ t21;
    uint64_t t50 = t15 ^ t27;
    uint64_t t51 = t14 ^ t35;
    uint64_t t52 = t0 ^ t9;
    uint64_t t53 = inp[8] ^ t32;
    uint64_t t54 = t17 ^ t30;
    uint64_t t55 = t15 ^ t21;
    uint64_t t56 = t25 ^ t36;
    uint64_t t57 = t16 ^ t32;
    uint64_t t58 = inp[24] ^ t28;
    uint64_t t59 = inp[18] ^ t5;
    uint64_t t60 = inp[8] ^ t10;
    uint64_t t61 = t0 ^ t31;
    uint64_t t62 = inp[0] ^ t61;
    uint64_t t63 = t42 ^ t61;
    uint64_t t64 = t19 ^ t63;
    uint64_t t65 = inp[6] ^ inp[31];
    uint64_t t66 = t24 ^ t65;
    uint64_t t67 = t17 ^ t65;
    uint64_t t68 = t1 ^ t67;
    uint64_t t69 = inp[16] ^ t68;
    uint64_t t70 = t29 ^ t68;
    uint64_t t71 = t59 ^ t70;
    uint64_t t72 = t23 ^ t28;
    uint64_t t73 = t0 ^ t67;
    uint64_t t74 = inp[24] ^ t73;
    uint64_t t75 = t11 ^ t62;
    uint64_t t76 = t19 ^ t75;
    uint64_t t77 = t26 ^ t75;
    uint64_t t78 = t20 ^ t63;
    uint64_t t79 = t35 ^ t78;
    uint64_t t80 = t40 ^ t78;
    uint64_t t81 = t16 ^ t70;
    uint64_t t82 = t39 ^ t81;
    uint64_t t83 = t36 ^ t81;
    uint64_t t84 = inp[26] ^ t3;
    uint64_t t85 = t57 ^ t84;
    uint64_t t86 = t69 ^ t72;
    uint64_t t87 = t59 ^ t86;
    uint64_t t88 = t84 ^ t86;
    uint64_t t89 = t20 ^ t26;
    uint64_t t90 = t73 ^ t89;
    out[0] = t62;
    out[1] = t58;
    out[2] = t76;
    out[3] = t85;
    out[4] = t79;
    out[5] = t56;
    out[6] = t55;
    out[7] = t54;
    out[8] = t53;
    out[9] = t52;
    out[10] = t77;
    out[11] = t64;
    out[12] = t80;
    out[13] = t51;
    out[14] = t50;
    out[15] = t49;
    out[16] = t69;
    out[17] = t60;
    out[18] = t87;
    out[19] = t90;
    out[20] = t82;
    out[21] = t48;
    out[22] = t47;
    out[23] = t46;
    out[24] = t74;
    out[25] = t45;
    out[26] = t88;
    out[27] = t71;
    out[28] = t83;
    out[29] = t44;
    out[30] = t43;
    out[31] = t66;
}

static inline uint32_t vh_anubis_clefia_m0(uint32_t x) {
    uint64_t inp[32], out[32];
    for (unsigned int i = 0; i < 32u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_anubis_clefia_m0_bitslice64(out, inp);
    uint32_t y = 0u;
    for (unsigned int i = 0; i < 32u; ++i) {
        y |= (uint32_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_ANUBIS_CLEFIA_M0_H */
