/*
 * BLS12-381 Base Field Fp Inverse Square Root ((p - 3) / 4)
 * Fixed constant-time addition chain for BLS12-381 base field Fp inverse square root (437 ops).
 * Operations: 375 squarings + 62 multiplications = 437 total ops.
 * Exponent: 0x680447a8e5ff9a692c6e9ed90d2eb35d91dd2e13ce144afd9cc34a83dac3d8907aaffffac54ffffee7fbfffffffeaaa
 *
 * Source: https://github.com/verifyhash/bls12-381-addition-chains (doi:10.5281/zenodo.25039706)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_BLS12_381_FP_INVSQRT(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_BLS12_381_FP_INVSQRT_H
#define VH_BLS12_381_FP_INVSQRT_H

#define VH_BLS12_381_FP_INVSQRT_SQUARINGS       375u
#define VH_BLS12_381_FP_INVSQRT_MULTIPLICATIONS 62u
#define VH_BLS12_381_FP_INVSQRT_TOTAL_OPS       437u

#define VH_DEFINE_BLS12_381_FP_INVSQRT(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t14, t9, t10, t11, t12, t13, t15, t16; \
        TYPE t17, t18, a1, a2, a3, a4, a5, a6; \
        TYPE a7, a8, a9, a10, a11, a12, a13, a14; \
        TYPE a15, a16, a17, a18, a19, a20, a21, a22; \
        TYPE a23, a24, a25, a26, a27, a28, a29, a30; \
        TYPE a31, a32, a33, a34, a35, a36, a37, a38; \
        TYPE a39, a40, a41, a42, a43, a44, a45, a46; \
        TYPE a47, a48, a49, out; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&_vh_tmp, (x)); \
        MUL(&t1, &_vh_tmp, (x)); \
        SQR(&t2, &t1); \
        MUL(&t3, (x), &t2); \
        SQR(&t4, &t3); \
        MUL(&t5, &t3, &t4); \
        SQR(&t6, &t5); \
        MUL(&t7, (x), &t6); \
        MUL(&t8, &t6, &t7); \
        SQR(&t14, &t8); \
        MUL(&t9, &t14, &t8); \
        MUL(&t10, &t2, &t9); \
        SQR(&_vh_tmp, &t10); \
        MUL(&t11, &_vh_tmp, &t10); \
        SQR(&t12, &t11); \
        SQR(&_vh_tmp, &t12); \
        MUL(&t13, &_vh_tmp, &t5); \
        MUL(&t15, &t13, &t14); \
        MUL(&t16, &t6, &t11); \
        MUL(&t17, &t1, &t14); \
        MUL(&t18, &t12, &t10); \
        SQR(&_vh_tmp, &t15); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t17); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 16u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t17); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a21); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a22, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a22); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a23, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t15); \
        SQR(&_vh_tmp, &a24); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a25, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a25); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a26, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a26); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a27, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a27); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a28, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a28); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a29, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a29); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a30, &_vh_tmp, &t17); \
        SQR(&_vh_tmp, &a30); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a31, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a31); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a32, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a32); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a33, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a33); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a34, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a34); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a35, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a35); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a36, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a36); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a37, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a37); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a38, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a38); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a39, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a39); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a40, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a40); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a41, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a41); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a42, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a42); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a43, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a43); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a44, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a44); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a45, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a45); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a46, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a46); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a47, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a47); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a48, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a48); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a49, &_vh_tmp, &t8); \
        SQR(&out, &a49); \
        *(_vh_out) = *(&out); \
    }

#endif /* VH_BLS12_381_FP_INVSQRT_H */
