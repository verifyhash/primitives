/*
 * GIFT-64 / GIFT-128 4-Bit S-Box & Inverse — 14/11 Gates, 5/4 ANDs
 * 64-way constant-time bitsliced GIFT forward S-box (AD=2) and inverse S-box (11 gates, 4 ANDs).
 *
 * Source: https://github.com/verifyhash/gift-128-boolean-circuits (doi:10.5281/zenodo.25119171)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_GIFT_SBOX_H
#define VH_GIFT_SBOX_H

#include <stdint.h>

#define VH_GIFT_SBOX_FWD_GATES      14u
#define VH_GIFT_SBOX_FWD_ANDS       5u
#define VH_GIFT_SBOX_FWD_GATE_DEPTH 4u
#define VH_GIFT_SBOX_FWD_AND_DEPTH  2u
#define VH_GIFT_SBOX_INV_GATES      11u
#define VH_GIFT_SBOX_INV_ANDS       4u
#define VH_GIFT_SBOX_INV_GATE_DEPTH 6u
#define VH_GIFT_SBOX_INV_AND_DEPTH  3u

/* 64-way parallel constant-time GIFT forward 4-bit S-box (AND depth 2). (14 gates, 5 ANDs, GD=4, AD=2) */
static inline void vh_gift_sbox_bitslice64(uint64_t out[4], const uint64_t inp[4]) {
    uint64_t t0 = inp[0] & inp[2];
    uint64_t t1 = inp[1] ^ t0;
    uint64_t t2 = inp[3] & t1;
    uint64_t t3 = inp[0] ^ t2;
    uint64_t t4 = inp[1] & inp[2];
    uint64_t t5 = inp[0] ^ inp[1];
    uint64_t t6 = t5 ^ t4;
    uint64_t t7 = inp[3] & t6;
    uint64_t t8 = ~(inp[1] ^ inp[2]);
    uint64_t t9 = ~(t7 ^ t8);
    uint64_t t10 = inp[0] & t8;
    uint64_t t11 = inp[2] ^ inp[3];
    uint64_t t12 = t10 ^ t11;
    uint64_t t13 = ~(t12 ^ t1);
    out[0] = t13;
    out[1] = t12;
    out[2] = t9;
    out[3] = t3;
}

static inline uint8_t vh_gift_sbox(uint8_t x) {
    uint64_t inp[4], out[4];
    for (unsigned int i = 0; i < 4u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_gift_sbox_bitslice64(out, inp);
    return (uint8_t)((out[0] & 1u) | ((out[1] & 1u) << 1) | ((out[2] & 1u) << 2) | ((out[3] & 1u) << 3));
}

/* 64-way parallel constant-time GIFT inverse 4-bit S-box (11 gates, 4 ANDs). (11 gates, 4 ANDs, GD=6, AD=3) */
static inline void vh_gift_invsbox_bitslice64(uint64_t out[4], const uint64_t inp[4]) {
    uint64_t t0 = inp[1] & inp[3];
    uint64_t t1 = inp[0] ^ inp[2];
    uint64_t t2 = ~(t1 ^ t0);
    uint64_t t3 = inp[0] & inp[3];
    uint64_t t4 = inp[1] ^ t1;
    uint64_t t5 = ~(t4 ^ t3);
    uint64_t t6 = ~(inp[0] ^ inp[1]);
    uint64_t t7 = t6 & t2;
    uint64_t t8 = inp[3] ^ t7;
    uint64_t t9 = t8 & t5;
    uint64_t t10 = t6 ^ t9;
    out[0] = t8;
    out[1] = t10;
    out[2] = t5;
    out[3] = t2;
}

static inline uint8_t vh_gift_invsbox(uint8_t x) {
    uint64_t inp[4], out[4];
    for (unsigned int i = 0; i < 4u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_gift_invsbox_bitslice64(out, inp);
    return (uint8_t)((out[0] & 1u) | ((out[1] & 1u) << 1) | ((out[2] & 1u) << 2) | ((out[3] & 1u) << 3));
}

#endif /* VH_GIFT_SBOX_H */
