//! secp256k1 Scalar Inversion (n - 2)
//!
//! Fixed constant-time addition chain for modular inversion modulo the secp256k1 group order n (282 ops vs 292 in Botan).
//! Operations: 252 squarings + 30 multiplications = 282 total ops.
//! Exponent: `0xfffffffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd036413f`
//!
//! Source: <https://github.com/verifyhash/secp256k1-scalar-inv-282> (`doi:10.5281/zenodo.25049165`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 252;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 30;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 282;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0xfffffffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd036413f";

/// Constant-time fixed addition-chain exponentiation for secp256k1 Scalar Inversion (n - 2).
#[inline]
pub fn secp256k1_scalar_inv<F: FieldOps>(x: &F) -> F {
    let t1 = x.square();
    let t2 = t1.square();
    let t3 = t2.mul(&x);
    let t4 = t3.square();
    let t5 = t4.mul(&t2);
    let t6 = t5.square();
    let t7 = t6.mul(&x);
    let t8 = t7.mul(&t6);
    let t9 = t8.mul(&t7);
    let t10 = t9.square();
    let t11 = t10.square();
    let t12 = t11.square();
    let t13 = t12.mul(&t4);
    let t14 = t12.mul(&t8);
    let t15 = t13.square();
    let t16 = t15.mul(&t14);
    let t17 = t16.square();
    let t18 = t17.mul(&t15);
    let t19 = t18.square();
    let t20 = t19.mul(&t14);
    let t21 = t20.mul(&t17);
    let sp1 = t21.square_n(14).mul(&t21);
    let sp2 = sp1.square_n(28).mul(&sp1);
    let sp_top = sp2.square_n(56).mul(&sp2);
    let a0 = sp_top.square_n(14).mul(&t21);
    let a1 = a0.square_n(11).mul(&t15);
    let a2 = a1.square_n(9).mul(&t13);
    let a3 = a2.square_n(12).mul(&t18);
    let a4 = a3.square_n(4).mul(&t17);
    let a5 = a4.square_n(14).mul(&t20);
    let a6 = a5.square_n(3).mul(&t7);
    let a7 = a6.square_n(13).mul(&t8);
    let a8 = a7.square_n(9).mul(&t15);
    let a9 = a8.square_n(6).mul(&t14);
    let a10 = a9.square_n(16).mul(&t20);
    let a11 = a10.square_n(10).mul(&t15);
    let a12 = a11.square_n(4).mul(&x);
    let a13 = a12.square_n(4).mul(&t19);
    let a14 = a13.square_n(10).mul(&t4);
    let a15 = a14.square_n(5).mul(&t21);
    a15
}
