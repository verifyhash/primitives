//! CLEFIA M1 32-Bit Involutory MDS Layer — 101 XORs, Depth 7
//!
//! 32-bit involutory Hadamard MDS diffusion over GF(2^8) mod 0x11d (matrix [0x01, 0x08, 0x02, 0x0a]).
//!
//! Source: <https://github.com/verifyhash/cipher-linear-xor-circuits> (`doi:10.5281/zenodo.25088654`)
//!
//! Standalone `#![no_std]` drop-in: copy this single file directly into any Rust project.

pub const GATES: usize = 101;
pub const ANDS: usize = 0;
pub const GATE_DEPTH: usize = 7;
pub const AND_DEPTH: usize = 0;

/// 64-way parallel CLEFIA M1 32-bit MDS layer.
///
/// Circuit stats: 101 gates (0 ANDs), gate depth 7, AND depth 0.
/// Bit convention: LSB-first within each byte (inp[8*byte + bit]).
#[inline]
pub fn clefia_m1_bitslice64(inp: &[u64; 32]) -> [u64; 32] {
    let t0 = inp[4] ^ inp[20];
    let t1 = inp[12] ^ t0;
    let t2 = inp[2] ^ t1;
    let t3 = inp[14] ^ inp[30];
    let t4 = inp[3] ^ inp[8];
    let t5 = inp[7] ^ inp[23];
    let t6 = inp[6] ^ inp[22];
    let t7 = t3 ^ t6;
    let t8 = t5 ^ t7;
    let t9 = inp[28] ^ t1;
    let t10 = inp[13] ^ inp[29];
    let t11 = inp[3] ^ inp[19];
    let t12 = inp[1] ^ inp[16];
    let t13 = inp[6] ^ inp[31];
    let t14 = inp[21] ^ inp[29];
    let t15 = inp[11] ^ inp[27];
    let t16 = inp[3] ^ inp[25];
    let t17 = inp[0] ^ t16;
    let t18 = inp[23] ^ t10;
    let t19 = inp[14] ^ t11;
    let t20 = inp[5] ^ inp[21];
    let t21 = t10 ^ t20;
    let t22 = t6 ^ t21;
    let t23 = inp[15] ^ t18;
    let t24 = inp[2] ^ t23;
    let t25 = t5 ^ t23;
    let t26 = inp[10] ^ t24;
    let t27 = t5 ^ t26;
    let t28 = t21 ^ t25;
    let t29 = t8 ^ t14;
    let t30 = t19 ^ t29;
    let t31 = inp[17] ^ inp[25];
    let t32 = t24 ^ t31;
    let t33 = inp[18] ^ inp[20];
    let t34 = t3 ^ t33;
    let t35 = inp[31] ^ t18;
    let t36 = inp[18] ^ inp[26];
    let t37 = t35 ^ t36;
    let t38 = inp[1] ^ inp[9];
    let t39 = inp[26] ^ t38;
    let t40 = t5 ^ t39;
    let t41 = t37 ^ t40;
    let t42 = t21 ^ t35;
    let t43 = inp[24] ^ t3;
    let t44 = t12 ^ t43;
    let t45 = t4 ^ t43;
    let t46 = t13 ^ t15;
    let t47 = inp[15] ^ t14;
    let t48 = t46 ^ t47;
    let t49 = inp[21] ^ t34;
    let t50 = t2 ^ t49;
    let t51 = t29 ^ t50;
    let t52 = t9 ^ t10;
    let t53 = inp[14] ^ t13;
    let t54 = t0 ^ t53;
    let t55 = t35 ^ t54;
    let t56 = t52 ^ t55;
    let t57 = t4 ^ t17;
    let t58 = t37 ^ t50;
    let t59 = t26 ^ t58;
    let t60 = t25 ^ t55;
    let t61 = t19 ^ t46;
    let t62 = t60 ^ t61;
    let t63 = inp[1] ^ inp[11];
    let t64 = t16 ^ t63;
    let t65 = t34 ^ t64;
    let t66 = t41 ^ t65;
    let t67 = t22 ^ t64;
    let t68 = t12 ^ t17;
    let t69 = t67 ^ t68;
    let t70 = t2 ^ t67;
    let t71 = t32 ^ t70;
    let t72 = t22 ^ t30;
    let t73 = t9 ^ t71;
    let t74 = t15 ^ t69;
    let t75 = t27 ^ t74;
    let t76 = t28 ^ t40;
    let t77 = t6 ^ t57;
    let t78 = inp[24] ^ t28;
    let t79 = t22 ^ t48;
    let t80 = t11 ^ t45;
    let t81 = t27 ^ t80;
    let t82 = t3 ^ t31;
    let t83 = t57 ^ t82;
    let t84 = inp[16] ^ t25;
    let t85 = t8 ^ t60;
    let t86 = t7 ^ t30;
    let t87 = t51 ^ t52;
    let t88 = t62 ^ t71;
    let t89 = t37 ^ t69;
    let t90 = t32 ^ t42;
    let t91 = t27 ^ t90;
    let t92 = t7 ^ t38;
    let t93 = t44 ^ t92;
    let t94 = inp[8] ^ t42;
    let t95 = t8 ^ t56;
    let t96 = t21 ^ t52;
    let t97 = t59 ^ t96;
    let t98 = t62 ^ t66;
    let t99 = t37 ^ t45;
    let t100 = inp[0] ^ t35;
    [
        t100, t44, t32, t99, t98, t97, t48, t95,
        t94, t93, t91, t89, t88, t87, t86, t85,
        t84, t83, t41, t81, t66, t59, t79, t56,
        t78, t77, t76, t75, t73, t51, t72, t54,
    ]
}

/// Constant-time single 32-bit word evaluation of [`clefia_m1_bitslice64`].
#[inline]
pub fn clefia_m1(x: u32) -> u32 {
    let mut inp = [0u64; 32];
    let mut i = 0;
    while i < 32 {
        inp[i] = ((x >> i) & 1) as u64;
        i += 1;
    }
    let out = clefia_m1_bitslice64(&inp);
    let mut y = 0u32;
    let mut i = 0;
    while i < 32 {
        y |= ((out[i] & 1) as u32) << i;
        i += 1;
    }
    y
}
