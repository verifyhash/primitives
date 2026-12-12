/*
 * Ed448-Goldilocks Scalar Inversion (l - 2)
 * Fixed constant-time addition chain for modular inversion modulo the Ed448 scalar order l (485 ops).
 * Operations: 439 squarings + 46 multiplications = 485 total ops.
 * Exponent: 0x3fffffffffffffffffffffffffffffffffffffffffffffffffffffff7cca23e9c44edb49aed63690216cc2728dc58f552378c292ab5844f1
 *
 * Source: https://github.com/verifyhash/ed448-scalar-inv-485 (doi:10.5281/zenodo.25074433)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_ED448_SCALAR_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_ED448_SCALAR_INV_H
#define VH_ED448_SCALAR_INV_H

#define VH_ED448_SCALAR_INV_SQUARINGS       439u
#define VH_ED448_SCALAR_INV_MULTIPLICATIONS 46u
#define VH_ED448_SCALAR_INV_TOTAL_OPS       485u

#define VH_DEFINE_ED448_SCALAR_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE t1, t2, t3, t4, t5, t6, t7, t8; \
        TYPE t9, t10, t11, t12, t13, t14, t15, t16; \
        TYPE t17, t18, t19, t20, t21, t22, t23, t24; \
        TYPE t25, t26, t27, t28, t29, t30, t31, t32; \
        TYPE t33, t34, t35, t36, t37, t38, t39, t40; \
        TYPE t41, t42, t43, t44, t45, t46, t47, t48; \
        TYPE sp1, sp2, sp_top, a0, a1, a2, a3, a4; \
        TYPE a5, a6, a7, a8, a9, a10, a11, a12; \
        TYPE a13, a14, a15, a16, a17, a18, a19, a20; \
        TYPE a21, a22, a23, a24; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&t1, (x)); \
        SQR(&t2, &t1); \
        SQR(&t3, &t2); \
        SQR(&t4, &t3); \
        MUL(&t5, &t4, (x)); \
        MUL(&t6, &t5, &t4); \
        SQR(&t7, &t6); \
        MUL(&t8, &t7, &t6); \
        MUL(&t9, &t8, &t4); \
        SQR(&t10, &t9); \
        MUL(&t11, &t10, &t8); \
        MUL(&t12, &t11, &t8); \
        SQR(&t13, &t12); \
        SQR(&t14, &t13); \
        SQR(&t15, &t14); \
        MUL(&t16, &t15, (x)); \
        MUL(&t17, &t16, &t11); \
        MUL(&t18, &t17, &t5); \
        MUL(&t19, &t18, &t15); \
        MUL(&t20, &t19, &t18); \
        MUL(&t21, &t20, &t19); \
        MUL(&t22, &t21, &t20); \
        SQR(&t23, &t22); \
        MUL(&t24, &t23, &t22); \
        SQR(&t25, &t24); \
        SQR(&t26, &t25); \
        MUL(&t27, &t26, &t25); \
        MUL(&t28, &t27, (x)); \
        SQR(&t29, &t27); \
        SQR(&t30, &t29); \
        SQR(&t31, &t30); \
        SQR(&t32, &t31); \
        SQR(&t33, &t32); \
        SQR(&t34, &t33); \
        SQR(&t35, &t34); \
        SQR(&t36, &t35); \
        SQR(&t37, &t36); \
        SQR(&t38, &t37); \
        SQR(&t39, &t38); \
        SQR(&t40, &t39); \
        SQR(&t41, &t40); \
        SQR(&t42, &t41); \
        MUL(&t43, &t24, &t15); \
        SQR(&t44, &t42); \
        SQR(&t45, &t44); \
        SQR(&t46, &t45); \
        SQR(&t47, &t46); \
        MUL(&t48, &t47, &t28); \
        SQR(&_vh_tmp, &t48); \
        for (_vh_i = 1; _vh_i < 37u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp1, &_vh_tmp, &t48); \
        SQR(&_vh_tmp, &sp1); \
        for (_vh_i = 1; _vh_i < 74u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp2, &_vh_tmp, &sp1); \
        SQR(&_vh_tmp, &sp2); \
        for (_vh_i = 1; _vh_i < 74u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&sp_top, &_vh_tmp, &sp1); \
        SQR(&_vh_tmp, &sp_top); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a0, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a0); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a1, &_vh_tmp, &t19); \
        SQR(&_vh_tmp, &a1); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a2, &_vh_tmp, &t28); \
        SQR(&_vh_tmp, &a2); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a3, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a3); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a4, &_vh_tmp, &t21); \
        SQR(&_vh_tmp, &a4); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a5, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a5); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a6, &_vh_tmp, &t43); \
        SQR(&_vh_tmp, &a6); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a7, &_vh_tmp, &t8); \
        SQR(&_vh_tmp, &a7); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a8, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a8); \
        for (_vh_i = 1; _vh_i < 18u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a9, &_vh_tmp, &t7); \
        MUL(&a10, &a9, &t43); \
        SQR(&_vh_tmp, &a10); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a11, &_vh_tmp, &t22); \
        SQR(&_vh_tmp, &a11); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a12, &_vh_tmp, &t18); \
        SQR(&_vh_tmp, &a12); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a13, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a13); \
        for (_vh_i = 1; _vh_i < 8u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a14, &_vh_tmp, &t16); \
        SQR(&_vh_tmp, &a14); \
        for (_vh_i = 1; _vh_i < 18u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a15, &_vh_tmp, &t23); \
        SQR(&_vh_tmp, &a15); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a16, &_vh_tmp, &t19); \
        SQR(&_vh_tmp, &a16); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a17, &_vh_tmp, &t26); \
        SQR(&_vh_tmp, &a17); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a18, &_vh_tmp, &t1); \
        SQR(&_vh_tmp, &a18); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a19, &_vh_tmp, &t17); \
        SQR(&_vh_tmp, &a19); \
        for (_vh_i = 1; _vh_i < 16u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a20, &_vh_tmp, &t21); \
        SQR(&_vh_tmp, &a20); \
        for (_vh_i = 1; _vh_i < 14u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a21, &_vh_tmp, &t11); \
        SQR(&_vh_tmp, &a21); \
        for (_vh_i = 1; _vh_i < 15u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a22, &_vh_tmp, &t20); \
        SQR(&_vh_tmp, &a22); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a23, &_vh_tmp, &t48); \
        SQR(&_vh_tmp, &a23); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&a24, &_vh_tmp, &t21); \
        *(_vh_out) = *(&a24); \
    }

#endif /* VH_ED448_SCALAR_INV_H */
