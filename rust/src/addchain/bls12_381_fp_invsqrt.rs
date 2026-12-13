//! BLS12-381 Base Field Fp Inverse Square Root ((p - 3) / 4)
//!
//! Fixed constant-time addition chain for BLS12-381 base field Fp inverse square root (437 ops).
//! Operations: 375 squarings + 62 multiplications = 437 total ops.
//! Exponent: `0x680447a8e5ff9a692c6e9ed90d2eb35d91dd2e13ce144afd9cc34a83dac3d8907aaffffac54ffffee7fbfffffffeaaa`
//!
//! Source: <https://github.com/verifyhash/bls12-381-addition-chains> (`doi:10.5281/zenodo.25039706`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 375;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 62;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 437;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0x680447a8e5ff9a692c6e9ed90d2eb35d91dd2e13ce144afd9cc34a83dac3d8907aaffffac54ffffee7fbfffffffeaaa";

/// Constant-time fixed addition-chain exponentiation for BLS12-381 Base Field Fp Inverse Square Root ((p - 3) / 4).
#[inline]
pub fn bls12_381_fp_invsqrt<F: FieldOps>(x: &F) -> F {
    let t1 = x.square().mul(&x);
    let t2 = t1.square();
    let t3 = x.mul(&t2);
    let t4 = t3.square();
    let t5 = t3.mul(&t4);
    let t6 = t5.square();
    let t7 = x.mul(&t6);
    let t8 = t6.mul(&t7);
    let t14 = t8.square();
    let t9 = t14.mul(&t8);
    let t10 = t2.mul(&t9);
    let t11 = t10.square().mul(&t10);
    let t12 = t11.square();
    let t13 = t12.square().mul(&t5);
    let t15 = t13.mul(&t14);
    let t16 = t6.mul(&t11);
    let t17 = t1.mul(&t14);
    let t18 = t12.mul(&t10);
    let a1 = t15.square_n(5).mul(&t17);
    let a2 = a1.square_n(6).mul(&t10);
    let a3 = a2.square_n(5).mul(&t8);
    let a4 = a3.square_n(14).mul(&t18);
    let a5 = a4.square_n(6).mul(&t16);
    let a6 = a5.square_n(9).mul(&t13);
    let a7 = a6.square_n(7).mul(&t13);
    let a8 = a7.square_n(4).mul(&t5);
    let a9 = a8.square_n(9).mul(&t9);
    let a10 = a9.square_n(6).mul(&t18);
    let a11 = a10.square_n(9).mul(&t13);
    let a12 = a11.square_n(3).mul(&t13);
    let a13 = a12.square_n(16).mul(&t13);
    let a14 = a13.square_n(4).mul(&t13);
    let a15 = a14.square_n(3).mul(&t13);
    let a16 = a15.square_n(8).mul(&t17);
    let a17 = a16.square_n(10).mul(&t18);
    let a18 = a17.square_n(7).mul(&t8);
    let a19 = a18.square_n(5).mul(&t10);
    let a20 = a19.square_n(7).mul(&t8);
    let a21 = a20.square_n(6).mul(&t11);
    let a22 = a21.square_n(8).mul(&t3);
    let a23 = a22.square_n(6).mul(&t13);
    let a24 = a23.square_n(10).mul(&t15);
    let a25 = a24.square_n(4).mul(&t11);
    let a26 = a25.square_n(11).mul(&t16);
    let a27 = a26.square_n(9).mul(&t10);
    let a28 = a27.square_n(5).mul(&t10);
    let a29 = a28.square_n(10).mul(&t10);
    let a30 = a29.square_n(6).mul(&t17);
    let a31 = a30.square_n(11).mul(&t11);
    let a32 = a31.square_n(11).mul(&t11);
    let a33 = a32.square_n(8).mul(&t11);
    let a34 = a33.square_n(6).mul(&t5);
    let a35 = a34.square_n(9).mul(&t9);
    let a36 = a35.square_n(8).mul(&t9);
    let a37 = a36.square_n(6).mul(&t7);
    let a38 = a37.square_n(8).mul(&t5);
    let a39 = a38.square_n(10).mul(&t9);
    let a40 = a39.square_n(3).mul(&t3);
    let a41 = a40.square_n(8).mul(&t9);
    let a42 = a41.square_n(4).mul(&t3);
    let a43 = a42.square_n(10).mul(&t9);
    let a44 = a43.square_n(9).mul(&t9);
    let a45 = a44.square_n(8).mul(&t9);
    let a46 = a45.square_n(8).mul(&t9);
    let a47 = a46.square_n(8).mul(&t9);
    let a48 = a47.square_n(5).mul(&t5);
    let a49 = a48.square_n(8).mul(&t8);
    let out = a49.square();
    out
}
