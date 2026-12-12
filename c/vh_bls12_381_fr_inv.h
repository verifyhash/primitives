/*
 * BLS12-381 Scalar Field Fr Inversion (r - 2)
 * Fixed constant-time addition chain for BLS12-381 scalar field Fr inversion (292 ops).
 * Operations: 253 squarings + 39 multiplications = 292 total ops.
 * Exponent: 0x73eda753299d7d483339d80809a1d80553bda402fffe5bfefffffffeffffffff
 *
 * Source: https://github.com/verifyhash/bls12-381-addition-chains (doi:10.5281/zenodo.25039706)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_BLS12_381_FR_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_BLS12_381_FR_INV_H
#define VH_BLS12_381_FR_INV_H

#define VH_BLS12_381_FR_INV_SQUARINGS       253u
#define VH_BLS12_381_FR_INV_MULTIPLICATIONS 39u
#define VH_BLS12_381_FR_INV_TOTAL_OPS       292u

#define VH_DEFINE_BLS12_381_FR_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, t14, a1, a2; \
        TYPE a3, a4, a5, a6, a7, a8, a9, a10; \
        TYPE a11, a12, a13, a14, a15, a16, a17, a18; \
        TYPE a19, a20, a21, a22, a23, a24, a25, a26; \
        TYPE a27, a28, a29; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&_vh_tmp, (x)); \
        MUL(&t1, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &t1); \
        MUL(&t2, &_vh_tmp, &t1); \
        SQR(&t3, &t2); \
        SQR(&_vh_tmp, &t3); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t4, &_vh_tmp, &t2); \
        SQR(&t5, &t4); \
        MUL(&t6, (x), &t5); \
        MUL(&t7, &t5, &t1); \
        SQR(&_vh_tmp, &t7); \
        MUL(&t8, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &t8); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t9, &_vh_tmp, &t6); \
        SQR(&t10, &t9); \
        MUL(&t11, &t5, &t2); \
        SQR(&t12, &t10); \
        MUL(&t13, &t6, &t12); \
        MUL(&t14, &t8, &t10); \
        SQR(&_vh_tmp, &t12); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 16u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a6); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a7, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 16u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 17u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a21); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a22, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a22); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a23, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a24); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a25, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a25); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a26, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a26); \
        for (_vh_i = 1; _vh_i < 18u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a27, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a27); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a28, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a28); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a29, &_vh_tmp, &t13); \
        *(_vh_out) = *(&a29); \
    }

#endif /* VH_BLS12_381_FR_INV_H */
