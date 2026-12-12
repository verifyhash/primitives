//! NIST P-384 (secp384r1) Scalar Inversion (n - 2)
//!
//! Fixed constant-time addition chain for modular inversion modulo the NIST P-384 group order n (418 ops vs 439 in Botan/ring/wolfSSL).
//! Operations: 379 squarings + 39 multiplications = 418 total ops.
//! Exponent: `0xffffffffffffffffffffffffffffffffffffffffffffffffc7634d81f4372ddf581a0db248b0a77aecec196accc52971`
//!
//! Source: <https://github.com/verifyhash/p384-scalar-inv-418> (`doi:10.5281/zenodo.25073707`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 379;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 39;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 418;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0xffffffffffffffffffffffffffffffffffffffffffffffffc7634d81f4372ddf581a0db248b0a77aecec196accc52971";

/// Constant-time fixed addition-chain exponentiation for NIST P-384 (secp384r1) Scalar Inversion (n - 2).
#[inline]
pub fn p384_scalar_inv<F: FieldOps>(x: &F) -> F {
    let t1 = x.square();
    let t2 = t1.mul(&x);
    let t3 = t2.square();
    let t4 = t3.square();
    let t5 = t4.mul(&x);
    let t6 = t5.mul(&t4);
    let t7 = t6.square();
    let t8 = t7.mul(&t6);
    let t9 = t8.mul(&t7);
    let t10 = t8.square();
    let t11 = t10.square();
    let t12 = t11.mul(&x);
    let t13 = t12.square();
    let t14 = t13.square();
    let t15 = t14.square();
    let t16 = t15.mul(&t13);
    let t17 = t16.mul(&t9);
    let t18 = t17.square();
    let t19 = t18.mul(&t15);
    let t20 = t19.square();
    let t21 = t20.square();
    let t22 = t21.mul(&t17);
    let t23 = t22.mul(&t21);
    let t24 = t22.square();
    let t25 = t24.square();
    let t26 = t25.mul(&t23);
    let t27 = t26.square();
    let t28 = t27.square();
    let t29 = t28.mul(&t23);
    let t30 = t29.mul(&t28);
    let t31 = t30.square();
    let t32 = t31.square();
    let t33 = t32.square();
    let t34 = t33.mul(&t30);
    let sp1 = t34.square_n(24).mul(&t34);
    let sp2 = sp1.square_n(48).mul(&sp1);
    let sp_top = sp2.square_n(96).mul(&sp2);
    let a0 = sp_top.square_n(2).mul(&t2);
    let a1 = a0.square_n(23).mul(&t29);
    let a2 = a1.square_n(13).mul(&t9);
    let a3 = a2.square_n(12).mul(&t1);
    let a4 = a3.square_n(11).mul(&t27);
    let a5 = a4.square_n(3).mul(&t12);
    let a6 = a5.square_n(5).mul(&t8);
    let a7 = a6.square_n(10).mul(&t5);
    let a8 = a7.square_n(24).mul(&t27);
    let a9 = a8.square_n(10).mul(&t9);
    let a10 = a9.square_n(4).mul(&t33);
    let a11 = a10.square_n(12).mul(&t22);
    let a12 = a11.square_n(6).mul(&t29);
    let a13 = a12.square_n(8).mul(&t23);
    let a14 = a13.square_n(4).mul(&t8);
    let a15 = a14.square_n(6).mul(&t15);
    let a16 = a15.square_n(15).mul(&t26);
    let a17 = a16.square_n(7).mul(&t34);
    let a18 = a17.square_n(9).mul(&t5);
    let a19 = a18.square_n(4).mul(&t30);
    let a20 = a19.square_n(4).mul(&x);
    a20
}
