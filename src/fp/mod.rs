//! Data-oblivious 64-way constant-time IEEE-754 floating-point primitives.

#[cfg(feature = "fp64-i2f")]
pub mod fp64_i2f;

#[cfg(feature = "fp32-add")]
pub mod fp32_add;

#[cfg(feature = "fp32-sqrt")]
pub mod fp32_sqrt;
