//! GIFT-64 / GIFT-128 4-Bit S-Box & Inverse — 14/11 Gates, 5/4 ANDs
//!
//! 64-way constant-time bitsliced GIFT forward S-box (AD=2) and inverse S-box (11 gates, 4 ANDs).
//!
//! Source: <https://github.com/verifyhash/gift-128-boolean-circuits> (`doi:10.5281/zenodo.25119171`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const FWD_GATES: usize = 14;
pub const FWD_ANDS: usize = 5;
pub const FWD_GATE_DEPTH: usize = 4;
pub const FWD_AND_DEPTH: usize = 2;
pub const INV_GATES: usize = 11;
pub const INV_ANDS: usize = 4;
pub const INV_GATE_DEPTH: usize = 6;
pub const INV_AND_DEPTH: usize = 3;

/// 64-way parallel constant-time GIFT forward 4-bit S-box (AND depth 2).
///
/// Circuit stats: 14 gates (5 ANDs), gate depth 4, AND depth 2.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[3]` = bit 3).
#[inline]
pub fn gift_sbox_bitslice64(inp: &[u64; 4]) -> [u64; 4] {
    let t0 = inp[0] & inp[2];
    let t1 = inp[1] ^ t0;
    let t2 = inp[3] & t1;
    let t3 = inp[0] ^ t2;
    let t4 = inp[1] & inp[2];
    let t5 = inp[0] ^ inp[1];
    let t6 = t5 ^ t4;
    let t7 = inp[3] & t6;
    let t8 = !(inp[1] ^ inp[2]);
    let t9 = !(t7 ^ t8);
    let t10 = inp[0] & t8;
    let t11 = inp[2] ^ inp[3];
    let t12 = t10 ^ t11;
    let t13 = !(t12 ^ t1);
    [t13, t12, t9, t3]
}

/// Constant-time single-nibble (4-bit) evaluation of [`gift_sbox_bitslice64`].
#[inline]
pub fn gift_sbox(x: u8) -> u8 {
    let inp = [
        (x & 1) as u64,
        ((x >> 1) & 1) as u64,
        ((x >> 2) & 1) as u64,
        ((x >> 3) & 1) as u64,
    ];
    let out = gift_sbox_bitslice64(&inp);
    ((out[0] & 1) as u8)
        | (((out[1] & 1) as u8) << 1)
        | (((out[2] & 1) as u8) << 2)
        | (((out[3] & 1) as u8) << 3)
}

/// 64-way parallel constant-time GIFT inverse 4-bit S-box (11 gates, 4 ANDs).
///
/// Circuit stats: 11 gates (4 ANDs), gate depth 6, AND depth 3.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[3]` = bit 3).
#[inline]
pub fn gift_invsbox_bitslice64(inp: &[u64; 4]) -> [u64; 4] {
    let t0 = inp[1] & inp[3];
    let t1 = inp[0] ^ inp[2];
    let t2 = !(t1 ^ t0);
    let t3 = inp[0] & inp[3];
    let t4 = inp[1] ^ t1;
    let t5 = !(t4 ^ t3);
    let t6 = !(inp[0] ^ inp[1]);
    let t7 = t6 & t2;
    let t8 = inp[3] ^ t7;
    let t9 = t8 & t5;
    let t10 = t6 ^ t9;
    [t8, t10, t5, t2]
}

/// Constant-time single-nibble (4-bit) evaluation of [`gift_invsbox_bitslice64`].
#[inline]
pub fn gift_invsbox(x: u8) -> u8 {
    let inp = [
        (x & 1) as u64,
        ((x >> 1) & 1) as u64,
        ((x >> 2) & 1) as u64,
        ((x >> 3) & 1) as u64,
    ];
    let out = gift_invsbox_bitslice64(&inp);
    ((out[0] & 1) as u8)
        | (((out[1] & 1) as u8) << 1)
        | (((out[2] & 1) as u8) << 2)
        | (((out[3] & 1) as u8) << 3)
}
