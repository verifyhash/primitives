//! Record low-XOR symmetric-cipher linear diffusion and MDS layers.

#[cfg(feature = "aria")]
pub mod aria_diffusion;

#[cfg(feature = "anubis-clefia")]
pub mod anubis_clefia_m0;

#[cfg(feature = "anubis-clefia")]
pub mod clefia_m1;
