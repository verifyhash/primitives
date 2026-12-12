/*
 * BLS12-381 Scalar Field Fr Tonelli-Shanks Exponent ((r - 1) / 2^33)
 * Fixed constant-time addition chain for the BLS12-381 Fr Tonelli-Shanks exponent (255 ops).
 * Operations: 220 squarings + 35 multiplications = 255 total ops.
 * Exponent: 0x39f6d3a994cebea4199cec0404d0ec02a9ded2017fff2dff7fffffff
 *
 * Source: https://github.com/verifyhash/bls12-381-addition-chains (doi:10.5281/zenodo.25039706)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_BLS12_381_FR_SQRT(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_BLS12_381_FR_SQRT_H
#define VH_BLS12_381_FR_SQRT_H

#define VH_BLS12_381_FR_SQRT_SQUARINGS       220u
#define VH_BLS12_381_FR_SQRT_MULTIPLICATIONS 35u
#define VH_BLS12_381_FR_SQRT_TOTAL_OPS       255u

#define VH_DEFINE_BLS12_381_FR_SQRT(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, a1, a2, a3, a4; \
        TYPE a5, a6, a7, a8, a9, a10, a11, a12; \
        TYPE a13, a14, a15, a16, a17, a18, a19, a20; \
        TYPE a21, a22, a23, a24, a25, a26; \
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
        MUL(&t7, &t1, &t5); \
        SQR(&_vh_tmp, &t7); \
        MUL(&t8, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &t8); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t9, &_vh_tmp, &t6); \
        SQR(&t10, &t9); \
        MUL(&t11, &t2, &t5); \
        MUL(&t12, &t10, &t4); \
        SQR(&_vh_tmp, &t10); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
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
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a5); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a6, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t6); \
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
        for (_vh_i = 1; _vh_i < 15u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a13); \
        MUL(&a14, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a16); \
        MUL(&a17, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 17u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a18); \
        MUL(&a19, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 12u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a21); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a22, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a22); \
        MUL(&a23, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a24); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a25, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a25); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a26, &_vh_tmp, &t12); \
        *(_vh_out) = *(&a26); \
    }

#endif /* VH_BLS12_381_FR_SQRT_H */
