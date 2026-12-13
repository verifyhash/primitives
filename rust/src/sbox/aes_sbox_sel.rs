//! Unified Forward + Inverse AES S-Box — 148 Gates, 41 ANDs (64-Way Constant-Time)
//!
//! Zero-table, cache-timing-immune 64-way bitsliced AES S-box with selector bit (`inp[8] = 0` forward, `inp[8] = !0` inverse).
//!
//! Source: <https://github.com/verifyhash/aes-sbox-sel-148g> (`doi:10.5281/zenodo.25093723`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 148;
pub const ANDS: usize = 41;
pub const GATE_DEPTH: usize = 28;
pub const AND_DEPTH: usize = 6;

/// 64-way parallel unified AES S-box / inverse S-box (`inp[0..8]` LSB-first byte planes, `inp[8]` selector mask: `0` = forward, `!0` = inverse).
///
/// Circuit stats: 148 gates (41 ANDs), gate depth 28, AND depth 6.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[7]` = bit 7, `inp[8]` = selector).
#[inline]
pub fn aes_sbox_sel_bitslice64(inp: &[u64; 9]) -> [u64; 8] {
    let mut w = [0u64; 29];
    w[0] = inp[1] ^ inp[4];
    w[1] = inp[2] ^ inp[5];
    w[2] = inp[0] ^ inp[3];
    w[3] = w[2] ^ inp[6];
    w[4] = inp[8] & inp[7];
    w[5] = inp[8] & w[0];
    w[1] = inp[8] & w[1];
    w[6] = inp[8] & w[3];
    w[7] = inp[0] ^ inp[2];
    w[0] = w[0] ^ w[7];
    w[7] = inp[1] ^ w[7];
    w[3] = w[3] ^ w[7];
    w[8] = inp[5] ^ inp[8];
    w[8] = w[7] ^ w[8];
    w[7] = inp[0] ^ w[1];
    w[7] = w[6] ^ w[7];
    w[6] = w[3] ^ w[7];
    w[9] = inp[1] ^ w[5];
    w[9] = w[6] ^ w[9];
    w[1] = w[4] ^ w[1];
    w[10] = w[8] ^ w[1];
    w[10] = w[2] ^ w[10];
    w[2] = w[6] ^ w[10];
    w[5] = inp[7] ^ w[5];
    w[5] = w[1] ^ w[5];
    w[1] = w[8] ^ w[5];
    w[11] = w[0] ^ w[1];
    w[12] = w[9] ^ w[5];
    w[13] = w[9] ^ w[11];
    w[14] = w[0] ^ w[12];
    w[4] = inp[2] ^ w[4];
    w[4] = w[11] ^ w[4];
    w[15] = w[3] ^ w[4];
    w[16] = w[10] ^ w[4];
    w[17] = w[7] ^ w[16];
    w[18] = w[11] & w[6];
    w[19] = w[9] & w[7];
    w[20] = w[13] & w[3];
    w[21] = w[1] & w[10];
    w[22] = w[5] & w[16];
    w[23] = w[8] & w[4];
    w[24] = w[0] & w[2];
    w[25] = w[12] & w[17];
    w[26] = w[14] & w[15];
    w[27] = w[12] ^ w[7];
    w[18] = w[18] ^ w[8];
    w[24] = w[24] ^ w[3];
    w[18] = w[15] ^ w[18];
    w[28] = w[23] ^ w[9];
    w[24] = w[23] ^ w[24];
    w[27] = w[19] ^ w[27];
    w[21] = w[20] ^ w[21];
    w[24] = w[14] ^ w[24];
    w[27] = w[26] ^ w[27];
    w[28] = w[16] ^ w[28];
    w[22] = w[20] ^ w[22];
    w[18] = w[26] ^ w[18];
    w[28] = w[25] ^ w[28];
    w[25] = w[21] ^ w[24];
    w[26] = w[22] ^ w[28];
    w[21] = w[21] ^ w[18];
    w[22] = w[27] ^ w[22];
    w[18] = w[24] ^ w[18];
    w[28] = w[27] ^ w[28];
    w[26] = w[25] & w[26];
    w[25] = w[21] & w[22];
    w[27] = w[26] ^ w[21];
    w[24] = w[26] ^ w[22];
    w[25] = !(w[26] ^ w[25]);
    w[26] = w[28] & w[27];
    w[20] = w[18] & w[24];
    w[28] = w[28] & w[25];
    w[25] = w[18] & w[25];
    w[22] = w[26] ^ w[22];
    w[21] = w[20] ^ w[21];
    w[24] = w[28] ^ w[24];
    w[27] = w[25] ^ w[27];
    w[25] = w[22] ^ w[21];
    w[28] = w[24] ^ w[27];
    w[20] = w[25] ^ w[28];
    w[26] = w[22] ^ w[24];
    w[18] = w[21] ^ w[27];
    w[11] = w[22] & w[11];
    w[9] = w[21] & w[9];
    w[13] = w[25] & w[13];
    w[1] = w[24] & w[1];
    w[5] = w[27] & w[5];
    w[8] = w[28] & w[8];
    w[0] = w[26] & w[0];
    w[12] = w[18] & w[12];
    w[14] = w[20] & w[14];
    w[6] = w[22] & w[6];
    w[7] = w[21] & w[7];
    w[3] = w[25] & w[3];
    w[10] = w[24] & w[10];
    w[16] = w[27] & w[16];
    w[4] = w[28] & w[4];
    w[2] = w[26] & w[2];
    w[17] = w[18] & w[17];
    w[15] = w[20] & w[15];
    w[6] = !(w[6] ^ w[7]);
    w[20] = w[2] ^ w[17];
    w[20] = w[6] ^ w[20];
    w[13] = !(w[13] ^ w[8]);
    w[5] = w[5] ^ w[12];
    w[5] = w[13] ^ w[5];
    w[13] = w[1] ^ w[13];
    w[4] = w[4] ^ w[5];
    w[11] = !(w[11] ^ w[13]);
    w[2] = w[10] ^ w[2];
    w[13] = w[0] ^ w[13];
    w[15] = !(w[7] ^ w[15]);
    w[15] = w[15] ^ w[4];
    w[7] = !(w[20] ^ w[13]);
    w[12] = w[9] ^ w[12];
    w[12] = w[12] ^ w[11];
    w[16] = w[16] ^ w[2];
    w[16] = w[16] ^ w[15];
    w[5] = w[20] ^ w[5];
    w[14] = w[8] ^ w[14];
    w[14] = w[20] ^ w[14];
    w[14] = w[11] ^ w[14];
    w[2] = w[3] ^ w[2];
    w[4] = w[2] ^ w[4];
    w[15] = w[17] ^ w[15];
    w[17] = w[13] ^ w[5];
    w[2] = w[12] ^ w[14];
    w[3] = w[7] ^ w[4];
    w[3] = w[3] ^ w[16];
    w[11] = inp[8] & w[15];
    w[17] = inp[8] & w[17];
    w[2] = inp[8] & w[2];
    w[3] = inp[8] & w[3];
    w[20] = w[11] ^ w[17];
    w[8] = w[2] ^ w[3];
    w[9] = w[11] ^ w[3];
    w[3] = w[17] ^ w[3];
    w[2] = w[20] ^ w[2];
    w[20] = w[20] ^ w[8];
    w[8] = w[7] ^ w[8];
    w[17] = w[13] ^ w[17];
    w[11] = w[12] ^ w[11];
    w[9] = w[16] ^ w[9];
    w[5] = w[5] ^ w[20];
    w[14] = w[14] ^ inp[8];
    w[20] = w[14] ^ w[20];
    w[3] = w[4] ^ w[3];
    w[2] = w[15] ^ w[2];
    [w[8], w[17], w[11], w[9], w[5], w[20], w[3], w[2]]
}

/// Constant-time single-byte AES S-box (`inverse = false`) or inverse S-box (`inverse = true`).
#[inline]
pub fn aes_sbox_sel(x: u8, inverse: bool) -> u8 {
    let mut inp = [0u64; 9];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    inp[8] = if inverse { 1 } else { 0 };
    let out = aes_sbox_sel_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
