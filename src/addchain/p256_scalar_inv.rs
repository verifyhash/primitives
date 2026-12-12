//! NIST P-256 (secp256r1) Scalar Inversion (n - 2)
//!
//! Fixed constant-time addition chain for modular inversion modulo the NIST P-256 group order n (281 ops vs 292 in OpenSSL/Go/AWS-LC).
//! Operations: 253 squarings + 28 multiplications = 281 total ops.
//! Exponent: `0xffffffff00000000ffffffffffffffffbce6faada7179e84f3b9cac2fc63254f`
//!
//! Source: <https://github.com/verifyhash/p256-scalar-inv-281> (`doi:10.5281/zenodo.25049167`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 253;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 28;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 281;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0xffffffff00000000ffffffffffffffffbce6faada7179e84f3b9cac2fc63254f";

/// Constant-time fixed addition-chain exponentiation for NIST P-256 (secp256r1) Scalar Inversion (n - 2).
#[inline]
pub fn p256_scalar_inv<F: FieldOps>(x: &F) -> F {
    let t1 = x.square();
    let t2 = t1.square();
    let t3 = t2.mul(&x);
    let t4 = t3.square();
    let t5 = t4.square();
    let t6 = t5.mul(&t3);
    let t7 = t6.square();
    let t8 = t7.square();
    let t9 = t8.mul(&x);
    let t10 = t9.mul(&t7);
    let t11 = t10.square();
    let t12 = t11.square();
    let t13 = t12.mul(&t10);
    let t14 = t13.mul(&t5);
    let t15 = t13.mul(&t12);
    let t16 = t15.square();
    let t17 = t16.square();
    let t18 = t17.square();
    let t19 = t18.square();
    let t20 = t19.mul(&t9);
    let t21 = t19.mul(&t13);
    let t22 = t20.square();
    let t23 = t22.mul(&t20);
    let sp1 = t23.square_n(16).mul(&t23);
    let sp2 = sp1.square_n(64).mul(&sp1);
    let sp_top = sp2.square_n(32).mul(&sp1);
    let a0 = sp_top.square_n(11).mul(&t15);
    let a1 = a0.square_n(5).mul(&t14);
    let a2 = a1.square_n(4).mul(&t23);
    let a3 = a2.square_n(15).mul(&t20);
    let a4 = a3.square_n(5).mul(&t14);
    let a5 = a4.square_n(13).mul(&t13);
    let a6 = a5.square_n(7).mul(&t9);
    let a7 = a6.square_n(4).mul(&t7);
    let a8 = a7.square_n(8).mul(&t13);
    let a9 = a8.square_n(9).mul(&t5);
    let a10 = a9.square_n(6).mul(&t21);
    let a11 = a10.square_n(6).mul(&t10);
    let a12 = a11.square_n(14).mul(&t21);
    let a13 = a12.square_n(8).mul(&t6);
    let a14 = a13.square_n(13).mul(&t15);
    a14
}
