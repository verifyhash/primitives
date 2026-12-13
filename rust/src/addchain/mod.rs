//! Shortest fixed constant-time addition chains for modular inversion and square root.
//!
//! Each submodule is generic over [`FieldOps`] and has zero runtime dependencies.

/// Minimal field-arithmetic interface required by all VerifyHash addition chains.
pub trait FieldOps: Clone {
    /// Returns `self * rhs`.
    fn mul(&self, rhs: &Self) -> Self;

    /// Returns `self * self`.
    fn square(&self) -> Self;

    /// Returns `self^(2^n)` by repeated squaring.
    #[inline]
    fn square_n(&self, n: usize) -> Self {
        let mut acc = self.square();
        let mut i = 1;
        while i < n {
            acc = acc.square();
            i += 1;
        }
        acc
    }
}

#[cfg(feature = "p256")]
pub mod p256_scalar_inv;

#[cfg(feature = "p384")]
pub mod p384_scalar_inv;

#[cfg(feature = "secp256k1")]
pub mod secp256k1_scalar_inv;

#[cfg(feature = "ed25519")]
pub mod ed25519_scalar_inv;

#[cfg(feature = "ed448")]
pub mod ed448_scalar_inv;

#[cfg(feature = "bls12-381")]
pub mod bls12_381_fp_inv;

#[cfg(feature = "bls12-381")]
pub mod bls12_381_fp_sqrt;

#[cfg(feature = "bls12-381")]
pub mod bls12_381_fp_invsqrt;

#[cfg(feature = "bls12-381")]
pub mod bls12_381_fr_inv;

#[cfg(feature = "bls12-381")]
pub mod bls12_381_fr_sqrt;

#[cfg(feature = "bn254")]
pub mod bn254_fp_sqrt;
