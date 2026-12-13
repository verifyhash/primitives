//! RFC 6114 CLEFIA S1 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
//!
//! Zero-table 64-way bitsliced CLEFIA S1 S-box immune to cache-timing side channels.
//!
//! Source: <https://github.com/verifyhash/clefia-s1-sbox-circuits> (`doi:10.5281/zenodo.25097451`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 106;
pub const ANDS: usize = 32;
pub const GATE_DEPTH: usize = 23;
pub const AND_DEPTH: usize = 7;

/// 64-way parallel constant-time CLEFIA S1 S-box.
///
/// Circuit stats: 106 gates (32 ANDs), gate depth 23, AND depth 7.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[7]` = bit 7).
#[inline]
pub fn clefia_s1_bitslice64(inp: &[u64; 8]) -> [u64; 8] {
    let t0 = !(inp[0] ^ inp[4]);
    let t1 = !(inp[0] ^ inp[1]);
    let t2 = inp[1] ^ inp[4];
    let t3 = inp[0] ^ t2;
    let t4 = !(inp[6] ^ t2);
    let t5 = inp[2] ^ t4;
    let t6 = inp[2] ^ inp[3];
    let t7 = !(t1 ^ t6);
    let t8 = inp[1] ^ t6;
    let t9 = !(t2 ^ t6);
    let t10 = !(inp[0] ^ t6);
    let t11 = inp[5] ^ t9;
    let t12 = t5 ^ t11;
    let t13 = inp[3] ^ inp[7];
    let t14 = !(t4 ^ t13);
    let t15 = inp[2] ^ t14;
    let t16 = !(t11 ^ t13);
    let t17 = t11 ^ t14;
    let t18 = t11 & t3;
    let t19 = t15 & t7;
    let t20 = t14 & inp[0];
    let t21 = t16 & t0;
    let t22 = t17 & t2;
    let t23 = inp[2] & t8;
    let t24 = t12 & t9;
    let t25 = t5 & t10;
    let t26 = t4 & t1;
    let t27 = !(t19 ^ t26);
    let t28 = !(t22 ^ t25);
    let t29 = !(t20 ^ t27);
    let t30 = !(t3 ^ t26);
    let t31 = t15 ^ t30;
    let t32 = t24 ^ t31;
    let t33 = t28 ^ t32;
    let t34 = t13 ^ t0;
    let t35 = t34 ^ t23;
    let t36 = t35 ^ t22;
    let t37 = t27 ^ t36;
    let t38 = t6 ^ t18;
    let t39 = t16 ^ t38;
    let t40 = t28 ^ t39;
    let t41 = t29 ^ t40;
    let t42 = inp[5] ^ inp[7];
    let t43 = t42 ^ t21;
    let t44 = t43 ^ t29;
    let t45 = t33 & t37;
    let t46 = t41 ^ t45;
    let t47 = !(t33 ^ t46);
    let t48 = t44 & t46;
    let t49 = t37 ^ t48;
    let t50 = !(t45 ^ t48);
    let t51 = !(t49 ^ t47);
    let t52 = t47 & t50;
    let t53 = !(t44 ^ t52);
    let t54 = t53 & t51;
    let t55 = t33 ^ t54;
    let t56 = t49 & t55;
    let t57 = !(t47 ^ t56);
    let t58 = t49 ^ t55;
    let t59 = t53 ^ t55;
    let t60 = t53 ^ t57;
    let t61 = t49 ^ t60;
    let t62 = t58 ^ t57;
    let t63 = t49 & t11;
    let t64 = t53 & t15;
    let t65 = t55 & t14;
    let t66 = t57 & t16;
    let t67 = t58 & t17;
    let t68 = t59 & inp[2];
    let t69 = t60 & t12;
    let t70 = t61 & t5;
    let t71 = t62 & t4;
    let t72 = t49 & t3;
    let t73 = t53 & t7;
    let t74 = t55 & inp[0];
    let t75 = t57 & t0;
    let t76 = t58 & t2;
    let t77 = t59 & t8;
    let t78 = t60 & t9;
    let t79 = t61 & t10;
    let t80 = t62 & t1;
    let t81 = t76 ^ t79;
    let t82 = !(t78 ^ t80);
    let t83 = t82 ^ t81;
    let t84 = !(t67 ^ t68);
    let t85 = t64 ^ t84;
    let t86 = t71 ^ t85;
    let t87 = t74 ^ t75;
    let t88 = t72 ^ t75;
    let t89 = t88 ^ t81;
    let t90 = t63 ^ t66;
    let t91 = t76 ^ t77;
    let t92 = t91 ^ t87;
    let t93 = t86 ^ t92;
    let t94 = !(t67 ^ t90);
    let t95 = t70 ^ t94;
    let t96 = t93 ^ t95;
    let t97 = t73 ^ t80;
    let t98 = t87 ^ t97;
    let t99 = t69 ^ t71;
    let t100 = t90 ^ t99;
    let t101 = t100 ^ t83;
    let t102 = t65 ^ t66;
    let t103 = t84 ^ t102;
    let t104 = t103 ^ t89;
    let t105 = t86 ^ t83;
    [t83, t89, t96, t93, t98, t101, t104, t105]
}

/// Constant-time single-byte scalar evaluation of [`clefia_s1_bitslice64`].
#[inline]
pub fn clefia_s1(x: u8) -> u8 {
    let mut inp = [0u64; 8];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = clefia_s1_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
