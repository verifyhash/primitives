/*
 * RFC 5794 ARIA Diffusion Layer A — 48 Byte-XORs, Depth 4
 * Involutory 16-byte linear diffusion layer (A(A(z)) == z).
 * Reduces RFC 5794 Section 2.4.3 (96 byte-XORs, depth 6) to 48 byte-XORs, depth 4.
 *
 * Source: https://github.com/verifyhash/cipher-linear-xor-circuits (doi:10.5281/zenodo.25088654)
 * License: MIT (VerifyHash)
 */
#ifndef VH_ARIA_DIFFUSION_H
#define VH_ARIA_DIFFUSION_H

#include <stdint.h>

#define VH_ARIA_DIFFUSION_XORS  48u
#define VH_ARIA_DIFFUSION_DEPTH 4u

static inline void vh_aria_diffusion_in_place(uint8_t z[16]) {
    uint8_t x0 = z[0];
    uint8_t x1 = z[1];
    uint8_t x2 = z[2];
    uint8_t x3 = z[3];
    uint8_t x4 = z[4];
    uint8_t x5 = z[5];
    uint8_t x6 = z[6];
    uint8_t x7 = z[7];
    uint8_t x8 = z[8];
    uint8_t x9 = z[9];
    uint8_t x10 = z[10];
    uint8_t x11 = z[11];
    uint8_t x12 = z[12];
    uint8_t x13 = z[13];
    uint8_t x14 = z[14];
    uint8_t x15 = z[15];
    uint8_t t0 = (uint8_t)(x0 ^ x11);
    uint8_t t1 = (uint8_t)(x3 ^ x13);
    uint8_t t2 = (uint8_t)(x4 ^ x9);
    uint8_t t3 = (uint8_t)(x2 ^ x12);
    uint8_t t4 = (uint8_t)(x8 ^ t1);
    uint8_t t5 = (uint8_t)(x1 ^ x6);
    uint8_t t6 = (uint8_t)(x7 ^ t3);
    uint8_t t7 = (uint8_t)(x5 ^ t0);
    uint8_t t8 = (uint8_t)(x14 ^ t2);
    uint8_t t9 = (uint8_t)(x10 ^ x15);
    uint8_t t10 = (uint8_t)(x11 ^ t5);
    uint8_t t11 = (uint8_t)(x9 ^ t6);
    uint8_t t12 = (uint8_t)(t10 ^ t11);
    uint8_t t13 = (uint8_t)(x6 ^ t4);
    uint8_t t14 = (uint8_t)(t8 ^ t13);
    uint8_t t15 = (uint8_t)(x14 ^ t7);
    uint8_t t16 = (uint8_t)(x4 ^ t9);
    uint8_t t17 = (uint8_t)(x3 ^ t8);
    uint8_t t18 = (uint8_t)(t6 ^ t17);
    uint8_t t19 = (uint8_t)(t7 ^ t17);
    uint8_t t20 = (uint8_t)(x12 ^ t10);
    uint8_t t21 = (uint8_t)(t16 ^ t20);
    uint8_t t22 = (uint8_t)(t4 ^ t20);
    uint8_t t23 = (uint8_t)(x2 ^ x15);
    uint8_t t24 = (uint8_t)(x7 ^ x10);
    uint8_t t25 = (uint8_t)(x5 ^ x8);
    uint8_t t26 = (uint8_t)(x0 ^ x13);
    uint8_t t27 = (uint8_t)(x1 ^ t16);
    uint8_t t28 = (uint8_t)(x15 ^ t25);
    uint8_t t29 = (uint8_t)(t11 ^ t28);
    uint8_t t30 = (uint8_t)(x13 ^ t24);
    uint8_t t31 = (uint8_t)(t15 ^ t30);
    uint8_t t32 = (uint8_t)(x8 ^ t23);
    uint8_t t33 = (uint8_t)(t15 ^ t32);
    uint8_t t34 = (uint8_t)(x1 ^ t9);
    uint8_t t35 = (uint8_t)(t17 ^ t34);
    uint8_t t36 = (uint8_t)(x10 ^ t26);
    uint8_t t37 = (uint8_t)(t11 ^ t36);
    uint8_t t38 = (uint8_t)(x7 ^ t26);
    uint8_t t39 = (uint8_t)(t27 ^ t38);
    uint8_t t40 = (uint8_t)(x12 ^ t5);
    uint8_t t41 = (uint8_t)(t15 ^ t40);
    uint8_t t42 = (uint8_t)(x5 ^ t23);
    uint8_t t43 = (uint8_t)(t13 ^ t42);
    uint8_t t44 = (uint8_t)(x0 ^ t24);
    uint8_t t45 = (uint8_t)(t13 ^ t44);
    uint8_t t46 = (uint8_t)(x2 ^ t25);
    uint8_t t47 = (uint8_t)(t27 ^ t46);
    z[0] = t14;
    z[1] = t29;
    z[2] = t21;
    z[3] = t31;
    z[4] = t33;
    z[5] = t35;
    z[6] = t37;
    z[7] = t22;
    z[8] = t39;
    z[9] = t41;
    z[10] = t43;
    z[11] = t18;
    z[12] = t12;
    z[13] = t45;
    z[14] = t19;
    z[15] = t47;
}

#endif /* VH_ARIA_DIFFUSION_H */
