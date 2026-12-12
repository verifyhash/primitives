/*
 * BN254 / alt_bn128 Base Field Fp Square Root ((p + 1) / 4)
 * Fixed constant-time addition chain for BN254 base field Fp square root (291 ops).
 * Operations: 250 squarings + 41 multiplications = 291 total ops.
 * Exponent: 0xc19139cb84c680a6e14116da060561765e05aa45a1c72a34f082305b61f3f52
 *
 * Source: https://github.com/verifyhash/bn254-addition-chains (doi:10.5281/zenodo.25039920)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_BN254_FP_SQRT(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_BN254_FP_SQRT_H
#define VH_BN254_FP_SQRT_H

#define VH_BN254_FP_SQRT_SQUARINGS       250u
#define VH_BN254_FP_SQRT_MULTIPLICATIONS 41u
#define VH_BN254_FP_SQRT_TOTAL_OPS       291u

#define VH_DEFINE_BN254_FP_SQRT(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, a1, a2, a3; \
        TYPE a4, a5, a6, a7, a8, a9, a10, a11; \
        TYPE a12, a13, a14, a15, a16, a17, a18, a19; \
        TYPE a20, a21, a22, a23, a24, a25, a26, a27; \
        TYPE a28, a29, a30, a31, a32, out; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&t1, (x)); \
        SQR(&t2, &t1); \
        MUL(&t3, (x), &t1); \
        MUL(&t4, &t3, &t2); \
        MUL(&t5, &t1, &t4); \
        SQR(&t6, &t5); \
        SQR(&t7, &t6); \
        MUL(&t8, &t7, &t5); \
        SQR(&_vh_tmp, &t8); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&t9, &_vh_tmp, (x)); \
        MUL(&t10, &t7, &t9); \
        MUL(&t11, &t10, &t2); \
        MUL(&t12, &t2, &t11); \
        MUL(&t13, &t7, &t11); \
        SQR(&_vh_tmp, &t10); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a4); \
        MUL(&a5, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a8); \
        MUL(&a9, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 15u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a13); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a14, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t4); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 12u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a21); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a22, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a22); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a23, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a24); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a25, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a25); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a26, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a26); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a27, &_vh_tmp, &t3); \
        SQR(&_vh_tmp, &a27); \
        for (_vh_i = 1; _vh_i < 17u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a28, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a28); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a29, &_vh_tmp, &t13); \
        SQR(&_vh_tmp, &a29); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a30, &_vh_tmp, &t10); \
        SQR(&_vh_tmp, &a30); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a31, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a31); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a32, &_vh_tmp, &t5); \
        SQR(&out, &a32); \
        *(_vh_out) = *(&out); \
    }

#endif /* VH_BN254_FP_SQRT_H */
