/*
 * BLS12-381 Base Field Fp Inversion (p - 2)
 * Fixed constant-time addition chain for BLS12-381 base field Fp inversion (440 ops).
 * Operations: 378 squarings + 62 multiplications = 440 total ops.
 * Exponent: 0x1a0111ea397fe69a4b1ba7b6434bacd764774b84f38512bf6730d2a0f6b0f6241eabfffeb153ffffb9feffffffffaaa9
 *
 * Source: https://github.com/verifyhash/bls12-381-addition-chains (doi:10.5281/zenodo.25039706)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_BLS12_381_FP_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_BLS12_381_FP_INV_H
#define VH_BLS12_381_FP_INV_H

#define VH_BLS12_381_FP_INV_SQUARINGS       378u
#define VH_BLS12_381_FP_INV_MULTIPLICATIONS 62u
#define VH_BLS12_381_FP_INV_TOTAL_OPS       440u

#define VH_DEFINE_BLS12_381_FP_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, t14, t15, t16; \
        TYPE a1, a2, a3, a4, a5, a6, a7, a8; \
        TYPE a9, a10, a11, a12, a13, a14, a15, a16; \
        TYPE a17, a18, a19, a20, a21, a22, a23, a24; \
        TYPE a25, a26, a27, a28, a29, a30, a31, a32; \
        TYPE a33, a34, a35, a36, a37, a38, a39, a40; \
        TYPE a41, a42, a43, a44, a45, a46, a47, a48; \
        TYPE a49; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&_vh_tmp, (x)); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t1, &_vh_tmp, (x)); \
        SQR(&t2, &t1); \
        MUL(&t3, &t1, &t2); \
        MUL(&t4, &t3, &t2); \
        SQR(&t5, &t4); \
        MUL(&t6, &t5, &t3); \
        MUL(&t7, &t5, &t6); \
        SQR(&_vh_tmp, &t7); \
        MUL(&t8, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &t8); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t9, &_vh_tmp, (x)); \
        MUL(&t10, (x), &t5); \
        MUL(&t11, &t9, &t5); \
        MUL(&t12, &t6, &t2); \
        SQR(&t13, &t9); \
        MUL(&t14, &t13, &t7); \
        MUL(&t15, &t11, &t13); \
        MUL(&t16, &t8, &t5); \
        SQR(&_vh_tmp, &t14); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a21); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a22, &_vh_tmp, &t15); \
        SQR(&_vh_tmp, &a22); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a23, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a24); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a25, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a25); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a26, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a26); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a27, &_vh_tmp, &t14); \
        SQR(&_vh_tmp, &a27); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a28, &_vh_tmp, &t15); \
        SQR(&_vh_tmp, &a28); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a29, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a29); \
        MUL(&a30, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a30); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a31, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a31); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a32, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a32); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a33, &_vh_tmp, &t7); \
        SQR(&_vh_tmp, &a33); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a34, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a34); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a35, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a35); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a36, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a36); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a37, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a37); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a38, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a38); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a39, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a39); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a40, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a40); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a41, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a41); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a42, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a42); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a43, &_vh_tmp, &t6); \
        SQR(&_vh_tmp, &a43); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a44, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a44); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a45, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a45); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a46, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a46); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a47, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a47); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a48, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a48); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a49, &_vh_tmp, &t9); \
        *(_vh_out) = *(&a49); \
    }

#endif /* VH_BLS12_381_FP_INV_H */
