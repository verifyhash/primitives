/*
 * Native C99 (-O3) benchmark harness for VerifyHash single-header primitives.
 */
#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#include "vh_aria_diffusion.h"
#include "vh_aes_sbox_sel.h"
#include "vh_sm4_sbox.h"
#include "vh_gf256_aes_mul.h"
#include "vh_gf16_mul.h"
#include "vh_mceliece_gf12.h"
#include "vh_present_sbox.h"
#include "vh_fp64_i2f.h"
#include "vh_fp32_sqrt.h"

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static uint64_t fold_words(const uint64_t *v, size_t n) {
    uint64_t acc = 0;
    for (size_t i = 0; i < n; ++i) acc ^= v[i];
    return acc;
}

static void init_words(uint64_t *v, size_t n, uint64_t seed) {
    uint64_t x = seed;
    for (size_t i = 0; i < n; ++i) {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        v[i] = x;
    }
}

static void aria_ref(uint8_t z[16]) {
    uint8_t x[16];
    for (int i = 0; i < 16; ++i) x[i] = z[i];
    z[0] = (uint8_t)(x[3] ^ x[4] ^ x[6] ^ x[8] ^ x[9] ^ x[13] ^ x[14]);
    z[1] = (uint8_t)(x[2] ^ x[5] ^ x[7] ^ x[8] ^ x[9] ^ x[12] ^ x[15]);
    z[2] = (uint8_t)(x[1] ^ x[4] ^ x[6] ^ x[10] ^ x[11] ^ x[12] ^ x[15]);
    z[3] = (uint8_t)(x[0] ^ x[5] ^ x[7] ^ x[10] ^ x[11] ^ x[13] ^ x[14]);
    z[4] = (uint8_t)(x[0] ^ x[2] ^ x[5] ^ x[8] ^ x[11] ^ x[14] ^ x[15]);
    z[5] = (uint8_t)(x[1] ^ x[3] ^ x[4] ^ x[9] ^ x[10] ^ x[14] ^ x[15]);
    z[6] = (uint8_t)(x[0] ^ x[2] ^ x[7] ^ x[9] ^ x[10] ^ x[12] ^ x[13]);
    z[7] = (uint8_t)(x[1] ^ x[3] ^ x[6] ^ x[8] ^ x[11] ^ x[12] ^ x[13]);
    z[8] = (uint8_t)(x[0] ^ x[1] ^ x[4] ^ x[7] ^ x[10] ^ x[13] ^ x[15]);
    z[9] = (uint8_t)(x[0] ^ x[1] ^ x[5] ^ x[6] ^ x[11] ^ x[12] ^ x[14]);
    z[10] = (uint8_t)(x[2] ^ x[3] ^ x[5] ^ x[6] ^ x[8] ^ x[13] ^ x[15]);
    z[11] = (uint8_t)(x[2] ^ x[3] ^ x[4] ^ x[7] ^ x[9] ^ x[12] ^ x[14]);
    z[12] = (uint8_t)(x[1] ^ x[2] ^ x[6] ^ x[7] ^ x[9] ^ x[11] ^ x[12]);
    z[13] = (uint8_t)(x[0] ^ x[3] ^ x[6] ^ x[7] ^ x[8] ^ x[10] ^ x[13]);
    z[14] = (uint8_t)(x[0] ^ x[3] ^ x[4] ^ x[5] ^ x[9] ^ x[11] ^ x[14]);
    z[15] = (uint8_t)(x[1] ^ x[2] ^ x[4] ^ x[5] ^ x[8] ^ x[10] ^ x[15]);
}

int main(void) {
    printf("%-34s | %13s | %16s\n", "Primitive (C99 gcc -O3)", "Latency", "Throughput");
    printf("-----------------------------------+---------------+-----------------\n");

    volatile uint8_t sink8 = 0;
    volatile uint64_t sink64 = 0;
    double t0, dt;

    uint8_t blk[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    const uint64_t N_ARIA = 20000000ULL;
    t0 = now_sec();
    for (uint64_t i = 0; i < N_ARIA; ++i) { aria_ref(blk); blk[0] ^= (uint8_t)i; }
    dt = now_sec() - t0; sink8 ^= blk[0];
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "ARIA diffusion baseline (96 XOR)", dt*1e9/N_ARIA, N_ARIA/(dt*1e6));

    t0 = now_sec();
    for (uint64_t i = 0; i < N_ARIA; ++i) { vh_aria_diffusion_in_place(blk); blk[0] ^= (uint8_t)i; }
    dt = now_sec() - t0; sink8 ^= blk[0];
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "ARIA diffusion VerifyHash (48 XOR)", dt*1e9/N_ARIA, N_ARIA/(dt*1e6));

    uint64_t s9[9], out8[8];
    init_words(s9, 9, 0x123456789abcdef1ULL);
    const uint64_t N_SB = 5000000ULL;
    t0 = now_sec();
    for (uint64_t i = 0; i < N_SB; ++i) {
        vh_aes_sbox_sel_bitslice64(out8, s9);
        for (int k = 0; k < 8; ++k) s9[k] = out8[k];
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s9, 9);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "AES S-box+Inv sel (64-way)", dt*1e9/(N_SB*64.0), (N_SB*64.0)/(dt*1e6));

    uint64_t s8[8];
    init_words(s8, 8, 0x223456789abcdef1ULL);
    t0 = now_sec();
    for (uint64_t i = 0; i < N_SB; ++i) {
        vh_sm4_sbox_bitslice64(out8, s8);
        for (int k = 0; k < 8; ++k) s8[k] = out8[k];
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s8, 8);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "SM4 S-box (64-way, 106g)", dt*1e9/(N_SB*64.0), (N_SB*64.0)/(dt*1e6));

    uint64_t s16[16];
    init_words(s16, 16, 0x323456789abcdef1ULL);
    t0 = now_sec();
    for (uint64_t i = 0; i < N_SB; ++i) {
        vh_gf256_aes_mul_bitslice64(out8, s16);
        for (int k = 0; k < 8; ++k) { s16[k] = out8[k]; s16[8 + k] ^= out8[k]; }
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s16, 16);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "GF(2^8) AES mul (64-way, 107g)", dt*1e9/(N_SB*64.0), (N_SB*64.0)/(dt*1e6));

    uint64_t s12[12], out12[12];
    init_words(s12, 12, 0x423456789abcdef1ULL);
    const uint64_t N_MC = 2000000ULL;
    t0 = now_sec();
    for (uint64_t i = 0; i < N_MC; ++i) {
        vh_mceliece_gf12_inv_bitslice64(out12, s12);
        for (int k = 0; k < 12; ++k) s12[k] = out12[k] ^ i;
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s12, 12);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "McEliece GF(2^12) inv (64-way)", dt*1e9/(N_MC*64.0), (N_MC*64.0)/(dt*1e6));

    uint64_t s64[64], out64[64];
    init_words(s64, 64, 0x523456789abcdef1ULL);
    const uint64_t N_FP = 200000ULL;
    t0 = now_sec();
    for (uint64_t i = 0; i < N_FP; ++i) {
        vh_fp64_i2f_bitslice64(out64, s64);
        for (int k = 0; k < 64; ++k) s64[k] = out64[k] ^ i;
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s64, 64);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "CT IEEE-754 i64->f64 (64-way)", dt*1e9/(N_FP*64.0), (N_FP*64.0)/(dt*1e6));

    uint64_t s32[32], out32[32];
    init_words(s32, 32, 0x623456789abcdef1ULL);
    const uint64_t N_SQ = 150000ULL;
    t0 = now_sec();
    for (uint64_t i = 0; i < N_SQ; ++i) {
        vh_fp32_sqrt_bitslice64(out32, s32);
        for (int k = 0; k < 32; ++k) s32[k] = out32[k] ^ i;
    }
    dt = now_sec() - t0; sink64 ^= fold_words(s32, 32);
    printf("%-34s | %7.2f ns/op | %9.1f MOps/s\n", "CT IEEE-754 sqrt(f32) (64-way)", dt*1e9/(N_SQ*64.0), (N_SQ*64.0)/(dt*1e6));

    (void)sink8; (void)sink64;
    return 0;
}
