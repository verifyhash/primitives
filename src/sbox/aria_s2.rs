//! RFC 5794 ARIA S2 S-Box — 109 Gates, 33 ANDs, AD=4 (64-Way Constant-Time)
//!
//! Zero-table 64-way bitsliced ARIA Type-2 S-box (low AND depth 4 for masked/bitsliced implementations).
//!
//! Source: <https://github.com/verifyhash/aria-s2-sbox-circuits> (`doi:10.5281/zenodo.25097538`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 109;
pub const ANDS: usize = 33;
pub const GATE_DEPTH: usize = 19;
pub const AND_DEPTH: usize = 4;

/// 64-way parallel constant-time ARIA S2 S-box.
///
/// Circuit stats: 109 gates (33 ANDs), gate depth 19, AND depth 4.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[7]` = bit 7).
#[inline]
pub fn aria_s2_bitslice64(inp: &[u64; 8]) -> [u64; 8] {
    let t0 = inp[2] ^ inp[5];
    let t1 = inp[4] ^ inp[5];
    let t2 = inp[0] ^ inp[5];
    let t3 = inp[0] ^ inp[2];
    let t4 = inp[3] ^ t2;
    let t5 = inp[7] ^ t1;
    let t6 = inp[3] ^ inp[6];
    let t7 = t3 ^ t6;
    let t8 = inp[7] ^ t7;
    let t9 = inp[1] ^ t6;
    let t10 = inp[7] ^ t9;
    let t11 = inp[4] ^ t9;
    let t12 = inp[5] ^ t9;
    let t13 = t7 ^ t11;
    let t14 = inp[3] ^ t10;
    let t15 = t0 ^ t10;
    let t16 = t8 ^ t12;
    let t17 = t3 ^ t14;
    let t18 = t3 & t8;
    let t19 = t2 & t12;
    let t20 = t0 & t16;
    let t21 = t17 & t7;
    let t22 = t4 & t11;
    let t23 = t15 & t13;
    let t24 = t14 & inp[7];
    let t25 = inp[3] & t1;
    let t26 = t10 & t5;
    let t27 = inp[0] ^ t7;
    let t28 = t25 ^ inp[1];
    let t29 = t26 ^ inp[6];
    let t30 = t22 ^ t15;
    let t31 = t18 ^ t1;
    let t32 = t29 ^ t30;
    let t33 = t19 ^ t23;
    let t34 = t24 ^ t27;
    let t35 = t23 ^ t31;
    let t36 = t20 ^ t28;
    let t37 = t21 ^ t29;
    let t38 = t20 ^ t34;
    let t39 = t35 ^ t37;
    let t40 = t32 ^ t33;
    let t41 = t35 ^ t38;
    let t42 = t33 ^ t36;
    let t43 = t37 ^ t38;
    let t44 = t32 ^ t36;
    let t45 = t41 & t42;
    let t46 = t39 & t40;
    let t47 = t45 ^ t39;
    let t48 = t45 ^ t40;
    let t49 = !(t45 ^ t46);
    let t50 = t44 & t47;
    let t51 = t43 & t48;
    let t52 = t44 & t49;
    let t53 = t43 & t49;
    let t54 = t50 ^ t40;
    let t55 = t51 ^ t39;
    let t56 = t52 ^ t48;
    let t57 = t53 ^ t47;
    let t58 = t56 ^ t57;
    let t59 = t54 ^ t55;
    let t60 = t56 ^ t54;
    let t61 = t57 ^ t55;
    let t62 = t58 ^ t59;
    let t63 = t56 & t3;
    let t64 = t57 & t2;
    let t65 = t58 & t0;
    let t66 = t54 & t17;
    let t67 = t55 & t4;
    let t68 = t59 & t15;
    let t69 = t60 & t14;
    let t70 = t61 & inp[3];
    let t71 = t62 & t10;
    let t72 = t56 & t8;
    let t73 = t57 & t12;
    let t74 = t58 & t16;
    let t75 = t54 & t7;
    let t76 = t55 & t11;
    let t77 = t59 & t13;
    let t78 = t60 & inp[7];
    let t79 = t61 & t1;
    let t80 = t62 & t5;
    let t81 = t76 ^ t80;
    let t82 = t65 ^ t70;
    let t83 = t67 ^ t71;
    let t84 = t82 ^ t83;
    let t85 = !(t81 ^ t84);
    let t86 = !(t74 ^ t79);
    let t87 = t72 ^ t77;
    let t88 = t75 ^ t87;
    let t89 = t63 ^ t68;
    let t90 = t86 ^ t89;
    let t91 = t64 ^ t76;
    let t92 = t68 ^ t91;
    let t93 = t82 ^ t92;
    let t94 = t88 ^ t93;
    let t95 = t78 ^ t79;
    let t96 = t87 ^ t95;
    let t97 = t66 ^ t71;
    let t98 = t90 ^ t97;
    let t99 = t94 ^ t98;
    let t100 = t73 ^ t77;
    let t101 = t100 ^ t94;
    let t102 = t86 ^ t85;
    let t103 = t80 ^ t88;
    let t104 = t65 ^ t69;
    let t105 = t104 ^ t81;
    let t106 = t90 ^ t105;
    let t107 = t96 ^ t85;
    let t108 = t96 ^ t98;
    [t84, t99, t101, t102, t103, t106, t107, t108]
}

/// Constant-time single-byte scalar evaluation of [`aria_s2_bitslice64`].
#[inline]
pub fn aria_s2(x: u8) -> u8 {
    let mut inp = [0u64; 8];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = aria_s2_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
