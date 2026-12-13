//! BLS12-381 Base Field Fp Inversion (p - 2)
//!
//! Fixed constant-time addition chain for BLS12-381 base field Fp inversion (440 ops).
//! Operations: 378 squarings + 62 multiplications = 440 total ops.
//! Exponent: `0x1a0111ea397fe69a4b1ba7b6434bacd764774b84f38512bf6730d2a0f6b0f6241eabfffeb153ffffb9feffffffffaaa9`
//!
//! Source: <https://github.com/verifyhash/bls12-381-addition-chains> (`doi:10.5281/zenodo.25039706`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 378;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 62;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 440;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0x1a0111ea397fe69a4b1ba7b6434bacd764774b84f38512bf6730d2a0f6b0f6241eabfffeb153ffffb9feffffffffaaa9";

/// Constant-time fixed addition-chain exponentiation for BLS12-381 Base Field Fp Inversion (p - 2).
#[inline]
pub fn bls12_381_fp_inv<F: FieldOps>(x: &F) -> F {
    let t1 = x.square_n(4).mul(&x);
    let t2 = t1.square();
    let t3 = t1.mul(&t2);
    let t4 = t3.mul(&t2);
    let t5 = t4.square();
    let t6 = t5.mul(&t3);
    let t7 = t5.mul(&t6);
    let t8 = t7.square().mul(&x);
    let t9 = t8.square_n(3).mul(&x);
    let t10 = x.mul(&t5);
    let t11 = t9.mul(&t5);
    let t12 = t6.mul(&t2);
    let t13 = t9.square();
    let t14 = t13.mul(&t7);
    let t15 = t11.mul(&t13);
    let t16 = t8.mul(&t5);
    let a1 = t14.square_n(4).mul(&t9);
    let a2 = a1.square_n(9).mul(&t14);
    let a3 = a2.square_n(9).mul(&t8);
    let a4 = a3.square_n(5).mul(&t7);
    let a5 = a4.square_n(7).mul(&t9);
    let a6 = a5.square_n(6).mul(&t7);
    let a7 = a6.square_n(7).mul(&t8);
    let a8 = a7.square_n(3).mul(&t4);
    let a9 = a8.square_n(5).mul(&t10);
    let a10 = a9.square_n(11).mul(&t6);
    let a11 = a10.square_n(10).mul(&t3);
    let a12 = a11.square_n(5).mul(&t9);
    let a13 = a12.square_n(10).mul(&t3);
    let a14 = a13.square_n(7).mul(&t6);
    let a15 = a14.square_n(7).mul(&t3);
    let a16 = a15.square_n(7).mul(&t1);
    let a17 = a16.square_n(5).mul(&t16);
    let a18 = a17.square_n(13).mul(&t16);
    let a19 = a18.square_n(7).mul(&t10);
    let a20 = a19.square_n(11).mul(&t9);
    let a21 = a20.square_n(7).mul(&t3);
    let a22 = a21.square_n(2).mul(&t15);
    let a23 = a22.square_n(6).mul(&t1);
    let a24 = a23.square_n(10).mul(&t10);
    let a25 = a24.square_n(6).mul(&t12);
    let a26 = a25.square_n(2).mul(&t6);
    let a27 = a26.square_n(14).mul(&t14);
    let a28 = a27.square_n(7).mul(&t15);
    let a29 = a28.square_n(13).mul(&t3);
    let a30 = a29.square().mul(&t7);
    let a31 = a30.square_n(11).mul(&t8);
    let a32 = a31.square_n(11).mul(&t8);
    let a33 = a32.square_n(7).mul(&t7);
    let a34 = a33.square_n(7).mul(&t4);
    let a35 = a34.square_n(9).mul(&t12);
    let a36 = a35.square_n(8).mul(&t12);
    let a37 = a36.square_n(8).mul(&t10);
    let a38 = a37.square_n(6).mul(&t4);
    let a39 = a38.square_n(10).mul(&t12);
    let a40 = a39.square_n(8).mul(&t12);
    let a41 = a40.square_n(9).mul(&t4);
    let a42 = a41.square_n(4).mul(&t9);
    let a43 = a42.square_n(5).mul(&t6);
    let a44 = a43.square_n(7).mul(&t12);
    let a45 = a44.square_n(8).mul(&t12);
    let a46 = a45.square_n(8).mul(&t12);
    let a47 = a46.square_n(8).mul(&t12);
    let a48 = a47.square_n(13).mul(&t11);
    let a49 = a48.square_n(4).mul(&t9);
    a49
}
