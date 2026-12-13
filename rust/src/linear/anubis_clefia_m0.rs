//! Anubis / CLEFIA M0 32-Bit Involutory MDS Layer — 91 XORs, Depth 6
//!
//! 32-bit involutory Hadamard MDS diffusion over GF(2^8) mod 0x11d (matrix [0x01, 0x02, 0x04, 0x06]).
//!
//! Source: <https://github.com/verifyhash/cipher-linear-xor-circuits> (`doi:10.5281/zenodo.25088654`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 91;
pub const ANDS: usize = 0;
pub const GATE_DEPTH: usize = 6;
pub const AND_DEPTH: usize = 0;

/// 64-way parallel Anubis / CLEFIA M0 32-bit MDS layer.
///
/// Circuit stats: 91 gates (0 ANDs), gate depth 6, AND depth 0.
/// Bit convention: LSB-first within each byte (inp[8*byte + bit]).
#[inline]
pub fn anubis_clefia_m0_bitslice64(inp: &[u64; 32]) -> [u64; 32] {
    let t0 = inp[23] ^ inp[31];
    let t1 = inp[7] ^ inp[15];
    let t2 = inp[17] ^ t1;
    let t3 = inp[25] ^ t2;
    let t4 = inp[1] ^ t0;
    let t5 = inp[9] ^ t4;
    let t6 = inp[5] ^ inp[13];
    let t7 = inp[15] ^ inp[22];
    let t8 = inp[0] ^ inp[16];
    let t9 = inp[9] ^ t8;
    let t10 = inp[24] ^ t2;
    let t11 = t9 ^ t10;
    let t12 = inp[21] ^ inp[29];
    let t13 = inp[21] ^ inp[28];
    let t14 = inp[13] ^ inp[20];
    let t15 = t13 ^ t14;
    let t16 = inp[3] ^ inp[10];
    let t17 = inp[7] ^ inp[14];
    let t18 = inp[4] ^ inp[29];
    let t19 = inp[2] ^ t3;
    let t20 = inp[19] ^ inp[26];
    let t21 = inp[6] ^ t12;
    let t22 = inp[23] ^ inp[30];
    let t23 = inp[25] ^ t8;
    let t24 = inp[22] ^ t6;
    let t25 = inp[5] ^ inp[12];
    let t26 = inp[10] ^ t5;
    let t27 = inp[14] ^ t6;
    let t28 = inp[8] ^ t4;
    let t29 = inp[2] ^ inp[27];
    let t30 = inp[30] ^ t12;
    let t31 = t7 ^ t22;
    let t32 = t1 ^ t31;
    let t33 = inp[19] ^ inp[27];
    let t34 = t0 ^ t33;
    let t35 = inp[4] ^ t34;
    let t36 = inp[28] ^ t34;
    let t37 = inp[3] ^ inp[11];
    let t38 = t1 ^ t37;
    let t39 = inp[20] ^ t38;
    let t40 = inp[12] ^ t38;
    let t41 = t18 ^ t25;
    let t42 = inp[11] ^ inp[18];
    let t43 = t30 ^ t41;
    let t44 = t18 ^ t39;
    let t45 = t1 ^ t23;
    let t46 = t22 ^ t27;
    let t47 = t24 ^ t41;
    let t48 = t13 ^ t40;
    let t49 = t7 ^ t21;
    let t50 = t15 ^ t27;
    let t51 = t14 ^ t35;
    let t52 = t0 ^ t9;
    let t53 = inp[8] ^ t32;
    let t54 = t17 ^ t30;
    let t55 = t15 ^ t21;
    let t56 = t25 ^ t36;
    let t57 = t16 ^ t32;
    let t58 = inp[24] ^ t28;
    let t59 = inp[18] ^ t5;
    let t60 = inp[8] ^ t10;
    let t61 = t0 ^ t31;
    let t62 = inp[0] ^ t61;
    let t63 = t42 ^ t61;
    let t64 = t19 ^ t63;
    let t65 = inp[6] ^ inp[31];
    let t66 = t24 ^ t65;
    let t67 = t17 ^ t65;
    let t68 = t1 ^ t67;
    let t69 = inp[16] ^ t68;
    let t70 = t29 ^ t68;
    let t71 = t59 ^ t70;
    let t72 = t23 ^ t28;
    let t73 = t0 ^ t67;
    let t74 = inp[24] ^ t73;
    let t75 = t11 ^ t62;
    let t76 = t19 ^ t75;
    let t77 = t26 ^ t75;
    let t78 = t20 ^ t63;
    let t79 = t35 ^ t78;
    let t80 = t40 ^ t78;
    let t81 = t16 ^ t70;
    let t82 = t39 ^ t81;
    let t83 = t36 ^ t81;
    let t84 = inp[26] ^ t3;
    let t85 = t57 ^ t84;
    let t86 = t69 ^ t72;
    let t87 = t59 ^ t86;
    let t88 = t84 ^ t86;
    let t89 = t20 ^ t26;
    let t90 = t73 ^ t89;
    [
        t62, t58, t76, t85, t79, t56, t55, t54,
        t53, t52, t77, t64, t80, t51, t50, t49,
        t69, t60, t87, t90, t82, t48, t47, t46,
        t74, t45, t88, t71, t83, t44, t43, t66,
    ]
}

/// Constant-time single 32-bit word evaluation of [`anubis_clefia_m0_bitslice64`].
#[inline]
pub fn anubis_clefia_m0(x: u32) -> u32 {
    let mut inp = [0u64; 32];
    let mut i = 0;
    while i < 32 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = anubis_clefia_m0_bitslice64(&inp);
    let mut y = 0u32;
    let mut i = 0;
    while i < 32 {
        y |= ((out[i] & 1) as u32) << i;
        i += 1;
    }
    y
}
