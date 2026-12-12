//! ISO/IEC 29192-2 PRESENT 4-Bit S-Box & Inverse — 14 Gates, 4 ANDs
//!
//! 64-way constant-time bitsliced PRESENT S-box and inverse S-box (zero NOT gates, AD=2).
//!
//! Source: <https://github.com/verifyhash/present-boolean-circuits> (`doi:10.5281/zenodo.25115460`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const FWD_GATES: usize = 14;
pub const FWD_ANDS: usize = 4;
pub const FWD_GATE_DEPTH: usize = 7;
pub const FWD_AND_DEPTH: usize = 2;
pub const INV_GATES: usize = 14;
pub const INV_ANDS: usize = 4;
pub const INV_GATE_DEPTH: usize = 6;
pub const INV_AND_DEPTH: usize = 2;

/// 64-way parallel constant-time PRESENT forward 4-bit S-box.
///
/// Circuit stats: 14 gates (4 ANDs), gate depth 7, AND depth 2.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[3]` = bit 3).
#[inline]
pub fn present_sbox_bitslice64(inp: &[u64; 4]) -> [u64; 4] {
    let t0 = inp[1] ^ inp[2];
    let t1 = t0 & inp[2];
    let t2 = !(inp[0] ^ inp[3]);
    let t3 = !(t1 ^ t2);
    let t4 = t0 ^ inp[3];
    let t5 = inp[3] & t4;
    let t6 = t5 ^ inp[1];
    let t7 = t0 ^ t3;
    let t8 = !(t6 ^ t7);
    let t9 = t8 & inp[0];
    let t10 = t9 ^ t6;
    let t11 = t2 & t6;
    let t12 = !(t11 ^ t4);
    let t13 = !(t7 ^ t9);
    [t3, t10, t12, t13]
}

/// Constant-time single-nibble (4-bit) evaluation of [`present_sbox_bitslice64`].
#[inline]
pub fn present_sbox(x: u8) -> u8 {
    let inp = [
        (x & 1) as u64,
        ((x >> 1) & 1) as u64,
        ((x >> 2) & 1) as u64,
        ((x >> 3) & 1) as u64,
    ];
    let out = present_sbox_bitslice64(&inp);
    ((out[0] & 1) as u8)
        | (((out[1] & 1) as u8) << 1)
        | (((out[2] & 1) as u8) << 2)
        | (((out[3] & 1) as u8) << 3)
}

/// 64-way parallel constant-time PRESENT inverse 4-bit S-box.
///
/// Circuit stats: 14 gates (4 ANDs), gate depth 6, AND depth 2.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[3]` = bit 3).
#[inline]
pub fn present_invsbox_bitslice64(inp: &[u64; 4]) -> [u64; 4] {
    let t0 = inp[0] ^ inp[2];
    let t1 = inp[1] ^ inp[3];
    let t2 = inp[1] & inp[3];
    let t3 = t0 & t1;
    let t4 = !(inp[0] ^ t1);
    let t5 = !(inp[3] ^ t3);
    let t6 = inp[2] ^ t2;
    let t7 = t4 ^ t5;
    let t8 = t4 & t5;
    let t9 = t6 & t7;
    let t10 = !(t0 ^ t2);
    let t11 = !(t4 ^ t9);
    let t12 = t5 ^ t9;
    let t13 = !(t6 ^ t8);
    [t10, t11, t12, t13]
}

/// Constant-time single-nibble (4-bit) evaluation of [`present_invsbox_bitslice64`].
#[inline]
pub fn present_invsbox(x: u8) -> u8 {
    let inp = [
        (x & 1) as u64,
        ((x >> 1) & 1) as u64,
        ((x >> 2) & 1) as u64,
        ((x >> 3) & 1) as u64,
    ];
    let out = present_invsbox_bitslice64(&inp);
    ((out[0] & 1) as u8)
        | (((out[1] & 1) as u8) << 1)
        | (((out[2] & 1) as u8) << 2)
        | (((out[3] & 1) as u8) << 3)
}
