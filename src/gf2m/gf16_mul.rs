//! GF(2^4) Symmetric Rank-9 Multiplier (MAYO / UOV PQC) — 31 Gates, 9 ANDs, AD=1
//!
//! 64-way constant-time multiplier in GF(2)[x]/(x^4 + x + 1) (0x13) for NIST PQC MAYO/UOV/SNOVA masking.
//!
//! Source: <https://github.com/verifyhash/pqc-mayo-uov-masked-boolean-circuits> (`doi:10.5281/zenodo.25131901`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 31;
pub const ANDS: usize = 9;
pub const GATE_DEPTH: usize = 6;
pub const AND_DEPTH: usize = 1;

/// 64-way parallel constant-time GF(16) multiplier (`inp[0..4]` = a, `inp[4..8]` = b, LSB-first).
///
/// Circuit stats: 31 gates (9 ANDs), gate depth 6, AND depth 1.
/// Bit convention: LSB-first (`inp[0..4]` = a, `inp[4..8]` = b).
#[inline]
pub fn gf16_mul_bitslice64(inp: &[u64; 8]) -> [u64; 4] {
    let t0 = inp[0] ^ inp[1];
    let t1 = inp[0] ^ inp[2];
    let t2 = inp[1] ^ inp[3];
    let t3 = inp[2] ^ inp[3];
    let t4 = t0 ^ t3;
    let t5 = inp[4] ^ inp[5];
    let t6 = inp[4] ^ inp[6];
    let t7 = inp[5] ^ inp[7];
    let t8 = inp[6] ^ inp[7];
    let t9 = t5 ^ t8;
    let t10 = inp[0] & inp[4];
    let t11 = inp[1] & inp[5];
    let t12 = t0 & t5;
    let t13 = inp[2] & inp[6];
    let t14 = inp[3] & inp[7];
    let t15 = t3 & t8;
    let t16 = t1 & t6;
    let t17 = t2 & t7;
    let t18 = t4 & t9;
    let t19 = t10 ^ t15;
    let t20 = t11 ^ t16;
    let t21 = t19 ^ t20;
    let t22 = t12 ^ t17;
    let t23 = t19 ^ t22;
    let t24 = t13 ^ t18;
    let t25 = t20 ^ t24;
    let t26 = t23 ^ t25;
    let t27 = t10 ^ t11;
    let t28 = t13 ^ t14;
    let t29 = t17 ^ t27;
    let t30 = t28 ^ t29;
    [t30, t23, t21, t26]
}

/// Constant-time scalar multiplication in GF(2^4) mod `x^4 + x + 1` (0x13).
#[inline]
pub fn gf16_mul(a: u8, b: u8) -> u8 {
    let mut inp = [0u64; 8];
    let mut i = 0;
    while i < 4 {
        inp[i] = ((a >> i) & 1) as u64;
        inp[4 + i] = ((b >> i) & 1) as u64;
        i += 1;
    }
    let out = gf16_mul_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 4 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
