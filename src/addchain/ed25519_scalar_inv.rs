//! Ed25519 / Curve25519 Scalar Inversion (l - 2)
//!
//! Fixed constant-time addition chain for modular inversion modulo the Ed25519 scalar order l (275 ops vs 283 in edwards25519/sodium_compat).
//! Operations: 249 squarings + 26 multiplications = 275 total ops.
//! Exponent: `0x1000000000000000000000000000000014def9dea2f79cd65812631a5cf5d3eb`
//!
//! Source: <https://github.com/verifyhash/curve25519-scalar-inv-275> (`doi:10.5281/zenodo.25033597`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 249;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 26;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 275;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0x1000000000000000000000000000000014def9dea2f79cd65812631a5cf5d3eb";

/// Constant-time fixed addition-chain exponentiation for Ed25519 / Curve25519 Scalar Inversion (l - 2).
#[inline]
pub fn ed25519_scalar_inv<F: FieldOps>(x: &F) -> F {
    let p1 = x.square();
    let p2 = p1.square();
    let p3 = p2.square();
    let p4 = p3.square();
    let p5 = p4.square();
    let v33 = p5.mul(&x);
    let v65 = p5.mul(&v33);
    let v130 = v65.square();
    let v73 = v65.mul(&p3);
    let v203 = v73.mul(&v130);
    let v333 = v130.mul(&v203);
    let v463 = v130.mul(&v333);
    let v479 = p4.mul(&v463);
    let p9 = v33.mul(&v479);
    let p10 = p9.square();
    let v1487 = p10.mul(&v463);
    let v1999 = p9.mul(&v1487);
    let mut acc = p10.square_n(117);
    acc = acc.square_n(9).mul(&v333);
    acc = acc.square_n(9).mul(&v479);
    acc = acc.square_n(11).mul(&v463);
    acc = acc.square_n(7).mul(&v1999);
    acc = acc.square_n(5).mul(&v33);
    acc = acc.square_n(5).mul(&v1487);
    acc = acc.square_n(4).mul(&x);
    acc = acc.square_n(7).mul(&v333);
    acc = acc.square_n(9).mul(&v203);
    acc = acc.square_n(13).mul(&v73);
    acc = acc.square_n(7).mul(&v65);
    acc = acc.square_n(6).mul(&v333);
    acc = acc.square_n(13).mul(&v1487);
    acc = acc.square_n(12).mul(&v1487);
    acc = acc.square_n(3).mul(&v33);
    let _res = acc.square_n(5).mul(&v203);
    _res
}
