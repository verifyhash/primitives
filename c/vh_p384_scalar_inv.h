/*
 * NIST P-384 (secp384r1) Scalar Inversion (n - 2)
 * Fixed constant-time addition chain for modular inversion modulo the NIST P-384 group order n (418 ops vs 439 in Botan/ring/wolfSSL).
 * Operations: 379 squarings + 39 multiplications = 418 total ops.
 * Exponent: 0xffffffffffffffffffffffffffffffffffffffffffffffffc7634d81f4372ddf581a0db248b0a77aecec196accc52971
 *
 * Source: https://github.com/verifyhash/p384-scalar-inv-418 (doi:10.5281/zenodo.25073707)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_P384_SCALAR_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_P384_SCALAR_INV_H
#define VH_P384_SCALAR_INV_H

#define VH_P384_SCALAR_INV_SQUARINGS       379u
#define VH_P384_SCALAR_INV_MULTIPLICATIONS 39u
#define VH_P384_SCALAR_INV_TOTAL_OPS       418u

#define VH_DEFINE_P384_SCALAR_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, t14, t15, t16; \
        TYPE t17, t18, t19, t20, t21, t22, t23, t24; \
        TYPE t25, t26, t27, t28, t29, t30, t31, t32; \
        TYPE t33, t34, sp1, sp2, sp_top, a0, a1, a2; \
        TYPE a3, a4, a5, a6, a7, a8, a9, a10; \
        TYPE a11, a12, a13, a14, a15, a16, a17, a18; \
        TYPE a19, a20; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&t1, (x)); \
        MUL(&t2, &t1, (x)); \
        SQR(&t3, &t2); \
        SQR(&t4, &t3); \
        MUL(&t5, &t4, (x)); \
        MUL(&t6, &t5, &t4); \
        SQR(&t7, &t6); \
        MUL(&t8, &t7, &t6); \
        MUL(&t9, &t8, &t7); \
        SQR(&t10, &t8); \
        SQR(&t11, &t10); \
        MUL(&t12, &t11, (x)); \
        SQR(&t13, &t12); \
        SQR(&t14, &t13); \
        SQR(&t15, &t14); \
        MUL(&t16, &t15, &t13); \
        MUL(&t17, &t16, &t9); \
        SQR(&t18, &t17); \
        MUL(&t19, &t18, &t15); \
        SQR(&t20, &t19); \
        SQR(&t21, &t20); \
        MUL(&t22, &t21, &t17); \
        MUL(&t23, &t22, &t21); \
        SQR(&t24, &t22); \
        SQR(&t25, &t24); \
        MUL(&t26, &t25, &t23); \
        SQR(&t27, &t26); \
        SQR(&t28, &t27); \
        MUL(&t29, &t28, &t23); \
        MUL(&t30, &t29, &t28); \
        SQR(&t31, &t30); \
        SQR(&t32, &t31); \
        SQR(&t33, &t32); \
        MUL(&t34, &t33, &t30); \
        SQR(&_vh_tmp, &t34); \
        for (_vh_i = 1; _vh_i < 24u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp1, &_vh_tmp, &t34); \
        SQR(&_vh_tmp, &sp1); \
        for (_vh_i = 1; _vh_i < 48u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp2, &_vh_tmp, &sp1); \
        SQR(&_vh_tmp, &sp2); \
        for (_vh_i = 1; _vh_i < 96u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp_top, &_vh_tmp, &sp2); \
        SQR(&_vh_tmp, &sp_top); \
        SQR(&_vh_tmp, &_vh_tmp); \
        MUL(&a0, &_vh_tmp, &t2); \
        SQR(&_vh_tmp, &a0); \
        for (_vh_i = 1; _vh_i < 23u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t29); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 12u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t27); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t12); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 24u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t27); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 10u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t9); \
        SQR(&_vh_tmp, &a9); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a10, &_vh_tmp, &t33); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 12u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t22); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t29); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t23); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t15); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 15u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t26); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t34); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t5); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t30); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, (x)); \
        *(_vh_out) = *(&a20); \
    }

#endif /* VH_P384_SCALAR_INV_H */
