//! Zero-table 64-way constant-time binary finite-field multipliers and inverters.

#[cfg(feature = "gf256")]
pub mod gf256_aes_mul;

#[cfg(feature = "gf16")]
pub mod gf16_mul;

#[cfg(feature = "mceliece")]
pub mod mceliece_gf12;

#[cfg(feature = "mceliece")]
pub mod mceliece_gf13;
