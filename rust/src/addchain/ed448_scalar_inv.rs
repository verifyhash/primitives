//! Ed448-Goldilocks Scalar Inversion (l - 2)
//!
//! Fixed constant-time addition chain for modular inversion modulo the Ed448 scalar order l (485 ops).
//! Operations: 439 squarings + 46 multiplications = 485 total ops.
//! Exponent: `0x3fffffffffffffffffffffffffffffffffffffffffffffffffffffff7cca23e9c44edb49aed63690216cc2728dc58f552378c292ab5844f1`
//!
//! Source: <https://github.com/verifyhash/ed448-scalar-inv-485> (`doi:10.5281/zenodo.25074433`)
//!
//! This file is self-contained and `#![no_std]` compatible. To vendor just this
//! primitive into your own Rust codebase, copy this file along with the 6-line
//! [`FieldOps`] trait from `src/addchain/mod.rs`.

use super::FieldOps;

/// Total squarings in this fixed addition chain.
pub const SQUARINGS: usize = 439;
/// Total multiplications in this fixed addition chain.
pub const MULTIPLICATIONS: usize = 46;
/// Total field operations (`SQUARINGS + MULTIPLICATIONS`).
pub const TOTAL_OPS: usize = 485;
/// Target exponent in lowercase hexadecimal.
pub const EXPONENT_HEX: &str = "0x3fffffffffffffffffffffffffffffffffffffffffffffffffffffff7cca23e9c44edb49aed63690216cc2728dc58f552378c292ab5844f1";

/// Constant-time fixed addition-chain exponentiation for Ed448-Goldilocks Scalar Inversion (l - 2).
#[inline]
pub fn ed448_scalar_inv<F: FieldOps>(x: &F) -> F {
    let t1 = x.square();
    let t2 = t1.square();
    let t3 = t2.square();
    let t4 = t3.square();
    let t5 = t4.mul(&x);
    let t6 = t5.mul(&t4);
    let t7 = t6.square();
    let t8 = t7.mul(&t6);
    let t9 = t8.mul(&t4);
    let t10 = t9.square();
    let t11 = t10.mul(&t8);
    let t12 = t11.mul(&t8);
    let t13 = t12.square();
    let t14 = t13.square();
    let t15 = t14.square();
    let t16 = t15.mul(&x);
    let t17 = t16.mul(&t11);
    let t18 = t17.mul(&t5);
    let t19 = t18.mul(&t15);
    let t20 = t19.mul(&t18);
    let t21 = t20.mul(&t19);
    let t22 = t21.mul(&t20);
    let t23 = t22.square();
    let t24 = t23.mul(&t22);
    let t25 = t24.square();
    let t26 = t25.square();
    let t27 = t26.mul(&t25);
    let t28 = t27.mul(&x);
    let t29 = t27.square();
    let t30 = t29.square();
    let t31 = t30.square();
    let t32 = t31.square();
    let t33 = t32.square();
    let t34 = t33.square();
    let t35 = t34.square();
    let t36 = t35.square();
    let t37 = t36.square();
    let t38 = t37.square();
    let t39 = t38.square();
    let t40 = t39.square();
    let t41 = t40.square();
    let t42 = t41.square();
    let t43 = t24.mul(&t15);
    let t44 = t42.square();
    let t45 = t44.square();
    let t46 = t45.square();
    let t47 = t46.square();
    let t48 = t47.mul(&t28);
    let sp1 = t48.square_n(37).mul(&t48);
    let sp2 = sp1.square_n(74).mul(&sp1);
    let sp_top = sp2.square_n(74).mul(&sp1);
    let a0 = sp_top.square_n(13).mul(&t16);
    let a1 = a0.square_n(7).mul(&t19);
    let a2 = a1.square_n(3).mul(&t28);
    let a3 = a2.square_n(6).mul(&t18);
    let a4 = a3.square_n(13).mul(&t21);
    let a5 = a4.square_n(7).mul(&t18);
    let a6 = a5.square_n(8).mul(&t43);
    let a7 = a6.square_n(6).mul(&t8);
    let a8 = a7.square_n(11).mul(&t18);
    let a9 = a8.square_n(18).mul(&t7);
    let a10 = a9.mul(&t43);
    let a11 = a10.square_n(8).mul(&t22);
    let a12 = a11.square_n(6).mul(&t18);
    let a13 = a12.square_n(5).mul(&t11);
    let a14 = a13.square_n(8).mul(&t16);
    let a15 = a14.square_n(18).mul(&t23);
    let a16 = a15.square_n(7).mul(&t19);
    let a17 = a16.square_n(3).mul(&t26);
    let a18 = a17.square_n(3).mul(&t1);
    let a19 = a18.square_n(11).mul(&t17);
    let a20 = a19.square_n(16).mul(&t21);
    let a21 = a20.square_n(14).mul(&t11);
    let a22 = a21.square_n(15).mul(&t20);
    let a23 = a22.square_n(9).mul(&t48);
    let a24 = a23.square_n(9).mul(&t21);
    a24
}
