//! RFC 5794 ARIA Diffusion Layer `A` — 48 Byte-XORs, Depth 4.
//!
//! Involutory 16-byte binary linear diffusion layer (`A(A(z)) == z`).
//! Reduces the standard 96 byte-XOR (depth 6) RFC 5794 Section 2.4.3 equations
//! to **48 byte-XORs** at depth 4 (-50% XORs, -576 byte-XORs per ARIA-128 block).
//!
//! Source: <https://github.com/verifyhash/cipher-linear-xor-circuits> (`doi:10.5281/zenodo.25088654`)
//!
//! Standalone `#![no_std]` drop-in: copy this file directly into any Rust project.

/// Number of 2-input byte XOR operations per `aria_diffusion` call.
pub const BYTE_XORS: usize = 48;
/// Multiplicative/XOR circuit depth.
pub const DEPTH: usize = 4;

/// Applies the RFC 5794 ARIA diffusion layer `A` in place on a 16-byte block.
#[inline]
pub fn aria_diffusion_in_place(z: &mut [u8; 16]) {
    let x0 = z[0];
    let x1 = z[1];
    let x2 = z[2];
    let x3 = z[3];
    let x4 = z[4];
    let x5 = z[5];
    let x6 = z[6];
    let x7 = z[7];
    let x8 = z[8];
    let x9 = z[9];
    let x10 = z[10];
    let x11 = z[11];
    let x12 = z[12];
    let x13 = z[13];
    let x14 = z[14];
    let x15 = z[15];
    let t0 = x0 ^ x11;
    let t1 = x3 ^ x13;
    let t2 = x4 ^ x9;
    let t3 = x2 ^ x12;
    let t4 = x8 ^ t1;
    let t5 = x1 ^ x6;
    let t6 = x7 ^ t3;
    let t7 = x5 ^ t0;
    let t8 = x14 ^ t2;
    let t9 = x10 ^ x15;
    let t10 = x11 ^ t5;
    let t11 = x9 ^ t6;
    let t12 = t10 ^ t11;
    let t13 = x6 ^ t4;
    let t14 = t8 ^ t13;
    let t15 = x14 ^ t7;
    let t16 = x4 ^ t9;
    let t17 = x3 ^ t8;
    let t18 = t6 ^ t17;
    let t19 = t7 ^ t17;
    let t20 = x12 ^ t10;
    let t21 = t16 ^ t20;
    let t22 = t4 ^ t20;
    let t23 = x2 ^ x15;
    let t24 = x7 ^ x10;
    let t25 = x5 ^ x8;
    let t26 = x0 ^ x13;
    let t27 = x1 ^ t16;
    let t28 = x15 ^ t25;
    let t29 = t11 ^ t28;
    let t30 = x13 ^ t24;
    let t31 = t15 ^ t30;
    let t32 = x8 ^ t23;
    let t33 = t15 ^ t32;
    let t34 = x1 ^ t9;
    let t35 = t17 ^ t34;
    let t36 = x10 ^ t26;
    let t37 = t11 ^ t36;
    let t38 = x7 ^ t26;
    let t39 = t27 ^ t38;
    let t40 = x12 ^ t5;
    let t41 = t15 ^ t40;
    let t42 = x5 ^ t23;
    let t43 = t13 ^ t42;
    let t44 = x0 ^ t24;
    let t45 = t13 ^ t44;
    let t46 = x2 ^ t25;
    let t47 = t27 ^ t46;
    z[0] = t14;
    z[1] = t29;
    z[2] = t21;
    z[3] = t31;
    z[4] = t33;
    z[5] = t35;
    z[6] = t37;
    z[7] = t22;
    z[8] = t39;
    z[9] = t41;
    z[10] = t43;
    z[11] = t18;
    z[12] = t12;
    z[13] = t45;
    z[14] = t19;
    z[15] = t47;
}

/// Returns `A(input)` for a 16-byte ARIA state block.
#[inline]
pub fn aria_diffusion(mut block: [u8; 16]) -> [u8; 16] {
    aria_diffusion_in_place(&mut block);
    block
}
