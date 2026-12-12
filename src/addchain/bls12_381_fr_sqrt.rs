//! BLS12-381 Scalar Field Fr Tonelli-Shanks Exponent ((r - 1) / 2^33)
//!
//! Fixed constant-time addition chain for the BLS12-381 Fr Tonelli-Shanks exponent (255 ops).
//! Operations: 220 squarings + 35 multiplications = 255 total ops.
//! Exponent: `0x39f6d3a994cebea4199cec0404d0ec02a9ded2017fff2dff7fffffff`
//!
//! Source: <https://github.com/verifyhash/bls12-381-addition-chains> (`doi:10.5281/zenodo.25039706`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 220;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 35;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 255;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0x39f6d3a994cebea4199cec0404d0ec02a9ded2017fff2dff7fffffff";

/// Constant-time fixed addition-chain exponentiation for BLS12-381 Scalar Field Fr Tonelli-Shanks Exponent ((r - 1) / 2^33).
#[inline]
pub fn bls12_381_fr_sqrt<F: FieldOps>(x: &F) -> F {
    let t1 = x.square().mul(&x);
    let t2 = t1.square().mul(&t1);
    let t3 = t2.square();
    let t4 = t3.square_n(3).mul(&t2);
    let t5 = t4.square();
    let t6 = x.mul(&t5);
    let t7 = t1.mul(&t5);
    let t8 = t7.square().mul(&t6);
    let t9 = t8.square_n(7).mul(&t6);
    let t10 = t9.square();
    let t11 = t2.mul(&t5);
    let t12 = t10.mul(&t4);
    let a1 = t10.square_n(7).mul(&t8);
    let a2 = a1.square_n(9).mul(&t4);
    let a3 = a2.square_n(4).mul(&t1);
    let a4 = a3.square_n(9).mul(&t8);
    let a5 = a4.square_n(11).mul(&t8);
    let a6 = a5.square_n(2).mul(&t7);
    let a7 = a6.square_n(6).mul(&x);
    let a8 = a7.square_n(9).mul(&t6);
    let a9 = a8.square_n(9).mul(&t11);
    let a10 = a9.square_n(8).mul(&x);
    let a11 = a10.square_n(16).mul(&t6);
    let a12 = a11.square_n(8).mul(&t11);
    let a13 = a12.square_n(15).mul(&t1);
    let a14 = a13.square().mul(&t4);
    let a15 = a14.square_n(5).mul(&t7);
    let a16 = a15.square_n(11).mul(&t9);
    let a17 = a16.square().mul(&t1);
    let a18 = a17.square_n(17).mul(&t6);
    let a19 = a18.square().mul(&t4);
    let a20 = a19.square_n(5).mul(&x);
    let a21 = a20.square_n(12).mul(&t9);
    let a22 = a21.square_n(5).mul(&t12);
    let a23 = a22.square().mul(&t6);
    let a24 = a23.square_n(14).mul(&t12);
    let a25 = a24.square_n(5).mul(&t1);
    let a26 = a25.square_n(13).mul(&t12);
    a26
}
