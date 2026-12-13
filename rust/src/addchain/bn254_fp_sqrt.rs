//! BN254 / alt_bn128 Base Field Fp Square Root ((p + 1) / 4)
//!
//! Fixed constant-time addition chain for BN254 base field Fp square root (291 ops).
//! Operations: 250 squarings + 41 multiplications = 291 total ops.
//! Exponent: `0xc19139cb84c680a6e14116da060561765e05aa45a1c72a34f082305b61f3f52`
//!
//! Source: <https://github.com/verifyhash/bn254-addition-chains> (`doi:10.5281/zenodo.25039920`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 250;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 41;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 291;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0xc19139cb84c680a6e14116da060561765e05aa45a1c72a34f082305b61f3f52";

/// Constant-time fixed addition-chain exponentiation for BN254 / alt_bn128 Base Field Fp Square Root ((p + 1) / 4).
#[inline]
pub fn bn254_fp_sqrt<F: FieldOps>(x: &F) -> F {
    let t1 = x.square();
    let t2 = t1.square();
    let t3 = x.mul(&t1);
    let t4 = t3.mul(&t2);
    let t5 = t1.mul(&t4);
    let t6 = t5.square();
    let t7 = t6.square();
    let t8 = t7.mul(&t5);
    let t9 = t8.square_n(6).mul(&x);
    let t10 = t7.mul(&t9);
    let t11 = t10.mul(&t2);
    let t12 = t2.mul(&t11);
    let t13 = t7.mul(&t11);
    let a1 = t10.square_n(4).mul(&t9);
    let a2 = a1.square_n(5).mul(&t4);
    let a3 = a2.square_n(5).mul(&t4);
    let a4 = a3.square_n(13).mul(&t5);
    let a5 = a4.square().mul(&t12);
    let a6 = a5.square_n(9).mul(&t13);
    let a7 = a6.square_n(11).mul(&t5);
    let a8 = a7.square_n(10).mul(&t3);
    let a9 = a8.square().mul(&t10);
    let a10 = a9.square_n(9).mul(&t9);
    let a11 = a10.square_n(15).mul(&t12);
    let a12 = a11.square_n(8).mul(&t3);
    let a13 = a12.square_n(10).mul(&t5);
    let a14 = a13.square_n(2).mul(&t4);
    let a15 = a14.square_n(7).mul(&t3);
    let a16 = a15.square_n(10).mul(&t10);
    let a17 = a16.square_n(3).mul(&t4);
    let a18 = a17.square_n(13).mul(&t8);
    let a19 = a18.square_n(6).mul(&t11);
    let a20 = a19.square_n(9).mul(&t8);
    let a21 = a20.square_n(12).mul(&t8);
    let a22 = a21.square_n(4).mul(&t11);
    let a23 = a22.square_n(6).mul(&t5);
    let a24 = a23.square_n(8).mul(&t11);
    let a25 = a24.square_n(6).mul(&t8);
    let a26 = a25.square_n(8).mul(&t9);
    let a27 = a26.square_n(5).mul(&t3);
    let a28 = a27.square_n(17).mul(&t11);
    let a29 = a28.square_n(10).mul(&t13);
    let a30 = a29.square_n(3).mul(&t10);
    let a31 = a30.square_n(4).mul(&t8);
    let a32 = a31.square_n(5).mul(&t5);
    let out = a32.square();
    out
}
