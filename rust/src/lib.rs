//! # VerifyHash Primitives
//!
//! Zero-dependency, `#![no_std]` cryptographic and mathematical primitives derived
//! directly from VerifyHash's published, algebraically verified releases.
//!
//! Every primitive lives in its own small, self-contained file — enable just the
//! Cargo feature you need, or copy any single `.rs` module (or single-header C99
//! `.h` file from `c/`) directly into your codebase.

#![no_std]
#![forbid(unsafe_code)]

pub mod addchain;
pub mod fp;
pub mod gf2m;
pub mod linear;
pub mod sbox;
