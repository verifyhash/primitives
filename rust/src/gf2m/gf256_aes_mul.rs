//! GF(2^8) AES Field Multiplier — 107 Gates, 36 ANDs, AD=1
//!
//! 64-way constant-time multiplier in GF(2)[x]/(x^8 + x^4 + x^3 + x + 1) (zero tables, AD=1).
//!
//! Source: <https://github.com/verifyhash/gf2m-multipliers> (`doi:10.5281/zenodo.25080639`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 107;
pub const ANDS: usize = 36;
pub const GATE_DEPTH: usize = 9;
pub const AND_DEPTH: usize = 1;

/// 64-way parallel constant-time GF(2^8) AES multiplier (`inp[0..8]` = a, `inp[8..16]` = b, LSB-first).
///
/// Circuit stats: 107 gates (36 ANDs), gate depth 9, AND depth 1.
/// Bit convention: LSB-first (`inp[0..8]` = a, `inp[8..16]` = b).
#[inline]
pub fn gf256_aes_mul_bitslice64(inp: &[u64; 16]) -> [u64; 8] {
    let t0 = inp[1] ^ inp[3];
    let t1 = inp[5] ^ inp[7];
    let t2 = inp[2] ^ inp[6];
    let t3 = inp[0] ^ inp[4];
    let t4 = inp[0] ^ inp[2];
    let t5 = inp[4] ^ inp[6];
    let t6 = inp[3] ^ inp[7];
    let t7 = inp[1] ^ inp[5];
    let t8 = t0 ^ t1;
    let t9 = t2 ^ t3;
    let t10 = inp[8] ^ inp[10];
    let t11 = inp[9] ^ inp[11];
    let t12 = inp[12] ^ inp[14];
    let t13 = inp[13] ^ inp[15];
    let t14 = inp[11] ^ inp[15];
    let t15 = inp[10] ^ inp[14];
    let t16 = inp[8] ^ inp[12];
    let t17 = inp[9] ^ inp[13];
    let t18 = t11 ^ t13;
    let t19 = t10 ^ t12;
    let t20 = inp[0] & inp[8];
    let t21 = inp[0] & inp[9];
    let t22 = inp[1] & inp[8];
    let t23 = inp[1] & inp[9];
    let t24 = inp[2] & inp[10];
    let t25 = inp[2] & inp[11];
    let t26 = t4 & t10;
    let t27 = t4 & t11;
    let t28 = inp[3] & inp[10];
    let t29 = inp[3] & inp[11];
    let t30 = t0 & t10;
    let t31 = t0 & t11;
    let t32 = inp[4] & inp[12];
    let t33 = inp[4] & inp[13];
    let t34 = t3 & t16;
    let t35 = t3 & t17;
    let t36 = inp[5] & inp[12];
    let t37 = inp[5] & inp[13];
    let t38 = t7 & t16;
    let t39 = t7 & t17;
    let t40 = inp[6] & inp[14];
    let t41 = inp[6] & inp[15];
    let t42 = t2 & t15;
    let t43 = t2 & t14;
    let t44 = t5 & t12;
    let t45 = t5 & t13;
    let t46 = t9 & t19;
    let t47 = t9 & t18;
    let t48 = inp[7] & inp[14];
    let t49 = inp[7] & inp[15];
    let t50 = t6 & t15;
    let t51 = t6 & t14;
    let t52 = t1 & t12;
    let t53 = t1 & t13;
    let t54 = t8 & t19;
    let t55 = t8 & t18;
    let t56 = t23 ^ t24;
    let t57 = t20 ^ t51;
    let t58 = t33 ^ t36;
    let t59 = t39 ^ t42;
    let t60 = t55 ^ t59;
    let t61 = t49 ^ t58;
    let t62 = t43 ^ t50;
    let t63 = t25 ^ t28;
    let t64 = t62 ^ t63;
    let t65 = t37 ^ t40;
    let t66 = t64 ^ t65;
    let t67 = t21 ^ t22;
    let t68 = t45 ^ t52;
    let t69 = t32 ^ t57;
    let t70 = t29 ^ t69;
    let t71 = t53 ^ t66;
    let t72 = t31 ^ t56;
    let t73 = t60 ^ t72;
    let t74 = t70 ^ t73;
    let t75 = t41 ^ t48;
    let t76 = t74 ^ t75;
    let t77 = t44 ^ t66;
    let t78 = t70 ^ t77;
    let t79 = t57 ^ t68;
    let t80 = t34 ^ t79;
    let t81 = t56 ^ t61;
    let t82 = t26 ^ t81;
    let t83 = t35 ^ t38;
    let t84 = t71 ^ t83;
    let t85 = t20 ^ t67;
    let t86 = t76 ^ t85;
    let t87 = t62 ^ t73;
    let t88 = t77 ^ t87;
    let t89 = t84 ^ t88;
    let t90 = t86 ^ t89;
    let t91 = t27 ^ t67;
    let t92 = t30 ^ t91;
    let t93 = t47 ^ t84;
    let t94 = t54 ^ t92;
    let t95 = t93 ^ t94;
    let t96 = t80 ^ t82;
    let t97 = t46 ^ t96;
    let t98 = t59 ^ t97;
    let t99 = t61 ^ t64;
    let t100 = t86 ^ t99;
    let t101 = t78 ^ t82;
    let t102 = t60 ^ t71;
    let t103 = t80 ^ t102;
    let t104 = t58 ^ t68;
    let t105 = t92 ^ t104;
    let t106 = t88 ^ t105;
    [t76, t100, t101, t106, t103, t90, t98, t95]
}

/// Constant-time scalar multiplication in GF(2^8) mod `x^8 + x^4 + x^3 + x + 1`.
#[inline]
pub fn gf256_aes_mul(a: u8, b: u8) -> u8 {
    let mut inp = [0u64; 16];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((a >> i) & 1) as u64;
        inp[8 + i] = ((b >> i) & 1) as u64;
        i += 1;
    }
    let out = gf256_aes_mul_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
