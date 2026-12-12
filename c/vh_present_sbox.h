/*
 * ISO/IEC 29192-2 PRESENT 4-Bit S-Box & Inverse — 14 Gates, 4 ANDs
 * 64-way constant-time bitsliced PRESENT S-box and inverse S-box (zero NOT gates, AD=2).
 *
 * Source: https://github.com/verifyhash/present-boolean-circuits (doi:10.5281/zenodo.25115460)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in (requires only <stdint.h>).
 */
#ifndef VH_PRESENT_SBOX_H
#define VH_PRESENT_SBOX_H

#include <stdint.h>

#define VH_PRESENT_SBOX_FWD_GATES      14u
#define VH_PRESENT_SBOX_FWD_ANDS       4u
#define VH_PRESENT_SBOX_FWD_GATE_DEPTH 7u
#define VH_PRESENT_SBOX_FWD_AND_DEPTH  2u
#define VH_PRESENT_SBOX_INV_GATES      14u
#define VH_PRESENT_SBOX_INV_ANDS       4u
#define VH_PRESENT_SBOX_INV_GATE_DEPTH 6u
#define VH_PRESENT_SBOX_INV_AND_DEPTH  2u

/* 64-way parallel constant-time PRESENT forward 4-bit S-box. (14 gates, 4 ANDs, GD=7, AD=2) */
static inline void vh_present_sbox_bitslice64(uint64_t out[4], const uint64_t inp[4]) {
    uint64_t t0 = inp[1] ^ inp[2];
    uint64_t t1 = t0 & inp[2];
    uint64_t t2 = ~(inp[0] ^ inp[3]);
    uint64_t t3 = ~(t1 ^ t2);
    uint64_t t4 = t0 ^ inp[3];
    uint64_t t5 = inp[3] & t4;
    uint64_t t6 = t5 ^ inp[1];
    uint64_t t7 = t0 ^ t3;
    uint64_t t8 = ~(t6 ^ t7);
    uint64_t t9 = t8 & inp[0];
    uint64_t t10 = t9 ^ t6;
    uint64_t t11 = t2 & t6;
    uint64_t t12 = ~(t11 ^ t4);
    uint64_t t13 = ~(t7 ^ t9);
    out[0] = t3;
    out[1] = t10;
    out[2] = t12;
    out[3] = t13;
}

static inline uint8_t vh_present_sbox(uint8_t x) {
    uint64_t inp[4], out[4];
    for (unsigned int i = 0; i < 4u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_present_sbox_bitslice64(out, inp);
    return (uint8_t)((out[0] & 1u) | ((out[1] & 1u) << 1) | ((out[2] & 1u) << 2) | ((out[3] & 1u) << 3));
}

/* 64-way parallel constant-time PRESENT inverse 4-bit S-box. (14 gates, 4 ANDs, GD=6, AD=2) */
static inline void vh_present_invsbox_bitslice64(uint64_t out[4], const uint64_t inp[4]) {
    uint64_t t0 = inp[0] ^ inp[2];
    uint64_t t1 = inp[1] ^ inp[3];
    uint64_t t2 = inp[1] & inp[3];
    uint64_t t3 = t0 & t1;
    uint64_t t4 = ~(inp[0] ^ t1);
    uint64_t t5 = ~(inp[3] ^ t3);
    uint64_t t6 = inp[2] ^ t2;
    uint64_t t7 = t4 ^ t5;
    uint64_t t8 = t4 & t5;
    uint64_t t9 = t6 & t7;
    uint64_t t10 = ~(t0 ^ t2);
    uint64_t t11 = ~(t4 ^ t9);
    uint64_t t12 = t5 ^ t9;
    uint64_t t13 = ~(t6 ^ t8);
    out[0] = t10;
    out[1] = t11;
    out[2] = t12;
    out[3] = t13;
}

static inline uint8_t vh_present_invsbox(uint8_t x) {
    uint64_t inp[4], out[4];
    for (unsigned int i = 0; i < 4u; ++i) {
        inp[i] = (uint64_t)((x >> i) & 1u);
    }
    vh_present_invsbox_bitslice64(out, inp);
    return (uint8_t)((out[0] & 1u) | ((out[1] & 1u) << 1) | ((out[2] & 1u) << 2) | ((out[3] & 1u) << 3));
}

#endif /* VH_PRESENT_SBOX_H */
