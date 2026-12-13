//! Zero-table 64-way constant-time bitsliced cryptographic S-boxes.

#[cfg(feature = "aes-sbox")]
pub mod aes_sbox_sel;

#[cfg(feature = "sm4")]
pub mod sm4_sbox;

#[cfg(feature = "camellia")]
pub mod camellia_s1;

#[cfg(feature = "clefia")]
pub mod clefia_s1;

#[cfg(feature = "aria")]
pub mod aria_s2;

#[cfg(feature = "present")]
pub mod present_sbox;

#[cfg(feature = "gift")]
pub mod gift_sbox;
