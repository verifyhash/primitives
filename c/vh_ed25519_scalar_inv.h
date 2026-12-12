/*
 * Ed25519 / Curve25519 Scalar Inversion (l - 2)
 * Fixed constant-time addition chain for modular inversion modulo the Ed25519 scalar order l (275 ops vs 283 in edwards25519/sodium_compat).
 * Operations: 249 squarings + 26 multiplications = 275 total ops.
 * Exponent: 0x1000000000000000000000000000000014def9dea2f79cd65812631a5cf5d3eb
 *
 * Source: https://github.com/verifyhash/curve25519-scalar-inv-275 (doi:10.5281/zenodo.25033597)
 * License: MIT (VerifyHash)
 *
 * Standalone single-header C99 drop-in. Instantiate with your own field type:
 *   VH_DEFINE_ED25519_SCALAR_INV(my_fn, my_fe_t, my_fe_mul, my_fe_sqr)
 * where:
 *   void my_fe_mul(my_fe_t *out, const my_fe_t *a, const my_fe_t *b);
 *   void my_fe_sqr(my_fe_t *out, const my_fe_t *a);
 * Both `my_fe_mul` and `my_fe_sqr` must tolerate `out == a` or `out == b` (in-place aliasing).
 */
#ifndef VH_ED25519_SCALAR_INV_H
#define VH_ED25519_SCALAR_INV_H

#define VH_ED25519_SCALAR_INV_SQUARINGS       249u
#define VH_ED25519_SCALAR_INV_MULTIPLICATIONS 26u
#define VH_ED25519_SCALAR_INV_TOTAL_OPS       275u

#define VH_DEFINE_ED25519_SCALAR_INV(FN_NAME, TYPE, MUL, SQR) \
    static inline void FN_NAME(TYPE *_vh_out, const TYPE *x) { \
        TYPE p1, p2, p3, p4, p5, v33, v65, v130; \
        TYPE v73, v203, v333, v463, v479, p9, p10, v1487; \
        TYPE v1999, acc, _res; \
        TYPE _vh_tmp; \
        unsigned int _vh_i; \
        SQR(&p1, (x)); \
        SQR(&p2, &p1); \
        SQR(&p3, &p2); \
        SQR(&p4, &p3); \
        SQR(&p5, &p4); \
        MUL(&v33, &p5, (x)); \
        MUL(&v65, &p5, &v33); \
        SQR(&v130, &v65); \
        MUL(&v73, &v65, &p3); \
        MUL(&v203, &v73, &v130); \
        MUL(&v333, &v130, &v203); \
        MUL(&v463, &v130, &v333); \
        MUL(&v479, &p4, &v463); \
        MUL(&p9, &v33, &v479); \
        SQR(&p10, &p9); \
        MUL(&v1487, &p10, &v463); \
        MUL(&v1999, &p9, &v1487); \
        SQR(&acc, &p10); \
        for (_vh_i = 1; _vh_i < 117u; ++_vh_i) { SQR(&acc, &acc); } \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v333); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v479); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 11u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v463); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v1999); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v33); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v1487); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 4u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, (x)); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v333); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 9u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v203); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v73); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 7u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v65); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 6u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v333); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 13u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v1487); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 12u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v1487); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 3u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&acc, &_vh_tmp, &v33); \
        SQR(&_vh_tmp, &acc); \
        for (_vh_i = 1; _vh_i < 5u; ++_vh_i) { SQR(&_vh_tmp, &_vh_tmp); } \
        MUL(&_res, &_vh_tmp, &v203); \
        *(_vh_out) = *(&_res); \
    }

#endif /* VH_ED25519_SCALAR_INV_H */
