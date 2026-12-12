/*
 * GF(2^4) Symmetric Rank-9 Multiplier (MAYO / UOV PQC) — 31 Gates, 9 ANDs, AD=1
 * 64-way constant-time multiplier in GF(2)[x]/(x^4 + x + 1) (0x13) for NIST PQC MAYO/UOV/SNOVA masking.
 *
 * Source: https://github.com/verifyhash/pqc-mayo-uov-masked-boolean-circuits (doi:10.5281/zenodo.25131901)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_GF16_MUL_H
#define VH_GF16_MUL_H

#include <stdint.h>

#define VH_GF16_MUL_GATES      31u
#define VH_GF16_MUL_ANDS       9u
#define VH_GF16_MUL_GATE_DEPTH 6u
#define VH_GF16_MUL_AND_DEPTH  1u

/* 64-way parallel constant-time GF(16) multiplier (`inp[0..4]` = a, `inp[4..8]` = b, LSB-first). (31 gates, 9 ANDs, GD=6, AD=1) */
static inline void vh_gf16_mul_bitslice64(uint64_t out[4], const uint64_t inp[8]) {
    uint64_t t0 = inp[0] ^ inp[1];
    uint64_t t1 = inp[0] ^ inp[2];
    uint64_t t2 = inp[1] ^ inp[3];
    uint64_t t3 = inp[2] ^ inp[3];
    uint64_t t4 = t0 ^ t3;
    uint64_t t5 = inp[4] ^ inp[5];
    uint64_t t6 = inp[4] ^ inp[6];
    uint64_t t7 = inp[5] ^ inp[7];
    uint64_t t8 = inp[6] ^ inp[7];
    uint64_t t9 = t5 ^ t8;
    uint64_t t10 = inp[0] & inp[4];
    uint64_t t11 = inp[1] & inp[5];
    uint64_t t12 = t0 & t5;
    uint64_t t13 = inp[2] & inp[6];
    uint64_t t14 = inp[3] & inp[7];
    uint64_t t15 = t3 & t8;
    uint64_t t16 = t1 & t6;
    uint64_t t17 = t2 & t7;
    uint64_t t18 = t4 & t9;
    uint64_t t19 = t10 ^ t15;
    uint64_t t20 = t11 ^ t16;
    uint64_t t21 = t19 ^ t20;
    uint64_t t22 = t12 ^ t17;
    uint64_t t23 = t19 ^ t22;
    uint64_t t24 = t13 ^ t18;
    uint64_t t25 = t20 ^ t24;
    uint64_t t26 = t23 ^ t25;
    uint64_t t27 = t10 ^ t11;
    uint64_t t28 = t13 ^ t14;
    uint64_t t29 = t17 ^ t27;
    uint64_t t30 = t28 ^ t29;
    out[0] = t30;
    out[1] = t23;
    out[2] = t21;
    out[3] = t26;
}

static inline uint8_t vh_gf16_mul(uint8_t a, uint8_t b) {
    uint64_t inp[8], out[4];
    for (unsigned int i = 0; i < 4u; ++i) {
        inp[i] = (uint64_t)((a >> i) & 1u);
        inp[4u + i] = (uint64_t)((b >> i) & 1u);
    }
    vh_gf16_mul_bitslice64(out, inp);
    uint8_t y = 0u;
    for (unsigned int i = 0; i < 4u; ++i) {
        y |= (uint8_t)((out[i] & 1u) << i);
    }
    return y;
}

#endif /* VH_GF16_MUL_H */
