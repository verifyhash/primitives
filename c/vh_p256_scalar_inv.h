/*
 * NIST P-256 (secp256r1) Scalar Inversion (n - 2)
 * Fixed constant-time addition chain for modular inversion modulo the NIST P-256 group order n (281 ops vs 292 in OpenSSL/Go/AWS-LC).
 * Operations: 253 squarings + 28 multiplications = 281 total ops.
 * Exponent: 0xffffffff00000000ffffffffffffffffbce6faada7179e84f3b9cac2fc63254f
 *
 * Source: https://github.com/verifyhash/p256-scalar-inv-281 (doi:10.5281/zenodo.25049167)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_P256_SCALAR_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_P256_SCALAR_INV_H
#define VH_P256_SCALAR_INV_H

#define VH_P256_SCALAR_INV_SQUARINGS       253u
#define VH_P256_SCALAR_INV_MULTIPLICATIONS 28u
#define VH_P256_SCALAR_INV_TOTAL_OPS       281u

#define VH_DEFINE_P256_SCALAR_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, t14, t15, t16; \
        TYPE t17, t18, t19, t20, t21, t22, t23, sp1; \
        TYPE sp2, sp_top, a0, a1, a2, a3, a4, a5; \
        TYPE a6, a7, a8, a9, a10, a11, a12, a13; \
        TYPE a14; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&t1, (x)); \
        SQR(&t2, &t1); \
        MUL(&t3, &t2, (x)); \
        SQR(&t4, &t3); \
        SQR(&t5, &t4); \
        MUL(&t6, &t5, &t3); \
        SQR(&t7, &t6); \
        SQR(&t8, &t7); \
        MUL(&t9, &t8, (x)); \
        MUL(&t10, &t9, &t7); \
        SQR(&t11, &t10); \
        SQR(&t12, &t11); \
        MUL(&t13, &t12, &t10); \
        MUL(&t14, &t13, &t5); \
        MUL(&t15, &t13, &t12); \
        SQR(&t16, &t15); \
        SQR(&t17, &t16); \
        SQR(&t18, &t17); \
        SQR(&t19, &t18); \
        MUL(&t20, &t19, &t9); \
        MUL(&t21, &t19, &t13); \
        SQR(&t22, &t20); \
        MUL(&t23, &t22, &t20); \
        SQR(&_vh_tmp, &t23); \
        for (_vh_i = 1; _vh_i < 16u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp1, &_vh_tmp, &t23); \
        SQR(&_vh_tmp, &sp1); \
        for (_vh_i = 1; _vh_i < 64u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp2, &_vh_tmp, &sp1); \
        SQR(&_vh_tmp, &sp2); \
        for (_vh_i = 1; _vh_i < 32u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp_top, &_vh_tmp, &sp1); \
        SQR(&_vh_tmp, &sp_top); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a0, &_vh_tmp, &t15); \
        SQR(&_vh_tmp, &a0); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t23); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 15u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t20); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, &t21); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t21); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t15); \
        *(_vh_out) = *(&a14); \
    }

#endif /* VH_P256_SCALAR_INV_H */
