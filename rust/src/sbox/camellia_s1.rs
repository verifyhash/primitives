//! RFC 3713 Camellia S1 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
//!
//! Zero-table 64-way bitsliced Camellia S1 S-box (S2, S3, S4 follow directly by 1-bit rotations).
//!
//! Source: <https://github.com/verifyhash/camellia-sbox-circuits> (`doi:10.5281/zenodo.25095209`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 106;
pub const ANDS: usize = 32;
pub const GATE_DEPTH: usize = 25;
pub const AND_DEPTH: usize = 7;

/// 64-way parallel constant-time Camellia S1 S-box.
///
/// Circuit stats: 106 gates (32 ANDs), gate depth 25, AND depth 7.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[7]` = bit 7).
#[inline]
pub fn camellia_s1_bitslice64(inp: &[u64; 8]) -> [u64; 8] {
    let t0 = !(inp[1] ^ inp[2]);
    let t1 = inp[0] ^ inp[7];
    let t2 = inp[1] ^ inp[4];
    let t3 = t1 ^ t2;
    let t4 = inp[3] ^ t1;
    let t5 = !(inp[6] ^ t4);
    let t6 = t0 ^ t3;
    let t7 = t2 ^ t5;
    let t8 = t5 ^ t6;
    let t9 = inp[5] ^ t7;
    let t10 = t0 ^ t7;
    let t11 = inp[4] ^ inp[5];
    let t12 = !(inp[7] ^ t11);
    let t13 = t4 ^ t12;
    let t14 = t8 ^ t11;
    let t15 = t4 ^ t14;
    let t16 = t9 ^ t13;
    let t17 = t9 ^ t15;
    let t18 = t14 ^ t16;
    let t19 = t18 & t10;
    let t20 = t4 & t3;
    let t21 = t12 & t0;
    let t22 = t15 & t2;
    let t23 = t17 & t7;
    let t24 = t13 & t6;
    let t25 = t14 & t1;
    let t26 = t16 & t8;
    let t27 = t9 & t5;
    let t28 = t23 ^ t24;
    let t29 = !(t19 ^ t22);
    let t30 = !(t20 ^ t28);
    let t31 = !(t0 ^ t13);
    let t32 = t31 ^ t26;
    let t33 = t23 ^ t32;
    let t34 = t29 ^ t33;
    let t35 = inp[4] ^ t21;
    let t36 = t35 ^ t22;
    let t37 = t36 ^ t28;
    let t38 = inp[5] ^ t25;
    let t39 = t38 ^ t29;
    let t40 = t30 ^ t39;
    let t41 = inp[1] ^ inp[0];
    let t42 = t41 ^ t27;
    let t43 = t42 ^ t30;
    let t44 = t34 & t37;
    let t45 = t40 ^ t44;
    let t46 = !(t34 ^ t45);
    let t47 = t43 & t45;
    let t48 = t37 ^ t47;
    let t49 = !(t44 ^ t47);
    let t50 = !(t48 ^ t46);
    let t51 = t46 & t49;
    let t52 = !(t43 ^ t51);
    let t53 = t52 & t50;
    let t54 = t34 ^ t53;
    let t55 = t48 & t54;
    let t56 = !(t46 ^ t55);
    let t57 = t48 ^ t54;
    let t58 = t52 ^ t54;
    let t59 = t52 ^ t56;
    let t60 = t48 ^ t59;
    let t61 = t57 ^ t56;
    let t62 = t48 & t18;
    let t63 = t52 & t4;
    let t64 = t54 & t12;
    let t65 = t56 & t15;
    let t66 = t57 & t17;
    let t67 = t58 & t13;
    let t68 = t59 & t14;
    let t69 = t60 & t16;
    let t70 = t61 & t9;
    let t71 = t48 & t10;
    let t72 = t52 & t3;
    let t73 = t54 & t0;
    let t74 = t56 & t2;
    let t75 = t57 & t7;
    let t76 = t58 & t6;
    let t77 = t59 & t1;
    let t78 = t60 & t8;
    let t79 = t61 & t5;
    let t80 = t75 ^ t74;
    let t81 = !(t71 ^ t77);
    let t82 = t72 ^ t76;
    let t83 = t82 ^ t80;
    let t84 = t81 ^ t83;
    let t85 = t66 ^ t67;
    let t86 = t62 ^ t64;
    let t87 = !(t64 ^ t65);
    let t88 = t85 ^ t87;
    let t89 = !(t71 ^ t78);
    let t90 = t72 ^ t73;
    let t91 = t67 ^ t86;
    let t92 = t90 ^ t91;
    let t93 = t92 ^ t69;
    let t94 = t74 ^ t79;
    let t95 = t94 ^ t93;
    let t96 = t73 ^ t76;
    let t97 = t96 ^ t89;
    let t98 = t63 ^ t85;
    let t99 = t70 ^ t98;
    let t100 = t99 ^ t84;
    let t101 = t80 ^ t89;
    let t102 = t81 ^ t88;
    let t103 = t93 ^ t102;
    let t104 = t63 ^ t86;
    let t105 = t104 ^ t68;
    [t95, t97, t100, t101, t103, t88, t84, t105]
}

/// Constant-time single-byte scalar evaluation of [`camellia_s1_bitslice64`].
#[inline]
pub fn camellia_s1(x: u8) -> u8 {
    let mut inp = [0u64; 8];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = camellia_s1_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
