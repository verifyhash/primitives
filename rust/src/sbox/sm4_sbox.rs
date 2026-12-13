//! RFC 8998 / GB/T 32907 SM4 S-Box — 106 Gates, 32 ANDs (64-Way Constant-Time)
//!
//! Zero-table 64-way bitsliced SM4 S-box immune to cache-timing side channels.
//!
//! Source: <https://github.com/verifyhash/sm4-sbox-circuits> (`doi:10.5281/zenodo.25095484`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 106;
pub const ANDS: usize = 32;
pub const GATE_DEPTH: usize = 30;
pub const AND_DEPTH: usize = 7;

/// 64-way parallel constant-time SM4 S-box.
///
/// Circuit stats: 106 gates (32 ANDs), gate depth 30, AND depth 7.
/// Bit convention: LSB-first (`inp[0]` = bit 0, `inp[7]` = bit 7).
#[inline]
pub fn sm4_sbox_bitslice64(inp: &[u64; 8]) -> [u64; 8] {
    let t0 = inp[2] ^ inp[6];
    let t1 = inp[5] ^ inp[6];
    let t2 = inp[1] ^ t0;
    let t3 = inp[1] ^ inp[3];
    let t4 = inp[0] ^ t3;
    let t5 = !(inp[5] ^ t3);
    let t6 = !(inp[4] ^ t3);
    let t7 = inp[7] ^ t5;
    let t8 = !(inp[0] ^ t5);
    let t9 = t6 ^ t7;
    let t10 = inp[1] ^ t8;
    let t11 = t2 ^ t9;
    let t12 = t9 ^ t10;
    let t13 = !(inp[2] ^ t10);
    let t14 = t0 ^ t12;
    let t15 = inp[3] ^ t14;
    let t16 = t13 ^ t15;
    let t17 = t5 ^ t15;
    let t18 = t6 ^ t17;
    let t19 = t6 ^ t16;
    let t20 = t5 ^ t19;
    let t21 = t20 & t8;
    let t22 = t17 & t12;
    let t23 = t5 & t10;
    let t24 = t6 & t0;
    let t25 = t19 & inp[1];
    let t26 = t15 & t9;
    let t27 = t18 & t14;
    let t28 = t13 & t11;
    let t29 = t16 & t2;
    let t30 = t25 ^ t26;
    let t31 = !(t21 ^ t24);
    let t32 = !(t22 ^ t30);
    let t33 = t4 ^ t28;
    let t34 = t33 ^ t25;
    let t35 = t34 ^ t31;
    let t36 = t1 ^ t24;
    let t37 = t36 ^ t23;
    let t38 = t37 ^ t30;
    let t39 = t7 ^ t27;
    let t40 = t39 ^ t31;
    let t41 = t32 ^ t40;
    let t42 = inp[4] ^ t29;
    let t43 = t42 ^ t32;
    let t44 = t35 & t38;
    let t45 = t41 ^ t44;
    let t46 = !(t35 ^ t45);
    let t47 = t43 & t45;
    let t48 = t38 ^ t47;
    let t49 = !(t44 ^ t47);
    let t50 = !(t48 ^ t46);
    let t51 = t46 & t49;
    let t52 = !(t43 ^ t51);
    let t53 = t52 & t50;
    let t54 = t35 ^ t53;
    let t55 = t48 & t54;
    let t56 = !(t46 ^ t55);
    let t57 = t48 ^ t54;
    let t58 = t52 ^ t54;
    let t59 = t52 ^ t56;
    let t60 = t48 ^ t59;
    let t61 = t57 ^ t56;
    let t62 = t48 & t20;
    let t63 = t52 & t17;
    let t64 = t54 & t5;
    let t65 = t56 & t6;
    let t66 = t57 & t19;
    let t67 = t58 & t15;
    let t68 = t59 & t18;
    let t69 = t60 & t13;
    let t70 = t61 & t16;
    let t71 = t48 & t8;
    let t72 = t52 & t12;
    let t73 = t54 & t10;
    let t74 = t56 & t0;
    let t75 = t57 & inp[1];
    let t76 = t58 & t9;
    let t77 = t59 & t14;
    let t78 = t60 & t11;
    let t79 = t61 & t2;
    let t80 = t72 ^ t76;
    let t81 = !(t75 ^ t79);
    let t82 = t80 ^ t81;
    let t83 = t62 ^ t65;
    let t84 = t63 ^ t68;
    let t85 = t66 ^ t83;
    let t86 = t71 ^ t78;
    let t87 = !(t67 ^ t84);
    let t88 = t85 ^ t87;
    let t89 = t68 ^ t70;
    let t90 = t83 ^ t81;
    let t91 = t89 ^ t90;
    let t92 = t75 ^ t74;
    let t93 = t92 ^ t86;
    let t94 = t88 ^ t93;
    let t95 = t73 ^ t76;
    let t96 = t95 ^ t86;
    let t97 = t77 ^ t78;
    let t98 = t97 ^ t91;
    let t99 = t80 ^ t91;
    let t100 = t94 ^ t99;
    let t101 = t62 ^ t64;
    let t102 = t101 ^ t84;
    let t103 = t102 ^ t96;
    let t104 = t69 ^ t85;
    let t105 = t82 ^ t104;
    [t98, t94, t100, t96, t88, t103, t105, t82]
}

/// Constant-time single-byte scalar evaluation of [`sm4_sbox_bitslice64`].
#[inline]
pub fn sm4_sbox(x: u8) -> u8 {
    let mut inp = [0u64; 8];
    let mut i = 0;
    while i < 8 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = sm4_sbox_bitslice64(&inp);
    let mut y = 0u8;
    let mut i = 0;
    while i < 8 {
        y |= ((out[i] & 1) as u8) << i;
        i += 1;
    }
    y
}
