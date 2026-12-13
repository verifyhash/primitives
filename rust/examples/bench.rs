//! Native zero-dependency benchmark harness for `verifyhash-primitives`.
//! Run with: `cargo run --release --example bench`

use std::hint::black_box;
use std::time::Instant;
use verifyhash_primitives::fp::{fp32_add, fp32_sqrt, fp64_i2f};
use verifyhash_primitives::gf2m::{gf16_mul, gf256_aes_mul, mceliece_gf12, mceliece_gf13};
use verifyhash_primitives::linear::{anubis_clefia_m0, aria_diffusion, clefia_m1};
use verifyhash_primitives::sbox::{
    aes_sbox_sel, aria_s2, camellia_s1, clefia_s1, gift_sbox, present_sbox, sm4_sbox,
};

#[inline(never)]
fn aria_rfc5794_baseline(z: &mut [u8; 16]) {
    let x = *z;
    z[0] = x[3] ^ x[4] ^ x[6] ^ x[8] ^ x[9] ^ x[13] ^ x[14];
    z[1] = x[2] ^ x[5] ^ x[7] ^ x[8] ^ x[9] ^ x[12] ^ x[15];
    z[2] = x[1] ^ x[4] ^ x[6] ^ x[10] ^ x[11] ^ x[12] ^ x[15];
    z[3] = x[0] ^ x[5] ^ x[7] ^ x[10] ^ x[11] ^ x[13] ^ x[14];
    z[4] = x[0] ^ x[2] ^ x[5] ^ x[8] ^ x[11] ^ x[14] ^ x[15];
    z[5] = x[1] ^ x[3] ^ x[4] ^ x[9] ^ x[10] ^ x[14] ^ x[15];
    z[6] = x[0] ^ x[2] ^ x[7] ^ x[9] ^ x[10] ^ x[12] ^ x[13];
    z[7] = x[1] ^ x[3] ^ x[6] ^ x[8] ^ x[11] ^ x[12] ^ x[13];
    z[8] = x[0] ^ x[1] ^ x[4] ^ x[7] ^ x[10] ^ x[13] ^ x[15];
    z[9] = x[0] ^ x[1] ^ x[5] ^ x[6] ^ x[11] ^ x[12] ^ x[14];
    z[10] = x[2] ^ x[3] ^ x[5] ^ x[6] ^ x[8] ^ x[13] ^ x[15];
    z[11] = x[2] ^ x[3] ^ x[4] ^ x[7] ^ x[9] ^ x[12] ^ x[14];
    z[12] = x[1] ^ x[2] ^ x[6] ^ x[7] ^ x[9] ^ x[11] ^ x[12];
    z[13] = x[0] ^ x[3] ^ x[6] ^ x[7] ^ x[8] ^ x[10] ^ x[13];
    z[14] = x[0] ^ x[3] ^ x[4] ^ x[5] ^ x[9] ^ x[11] ^ x[14];
    z[15] = x[1] ^ x[2] ^ x[4] ^ x[5] ^ x[8] ^ x[10] ^ x[15];
}

fn init_words<const N: usize>(mut x: u64) -> [u64; N] {
    let mut a = [0u64; N];
    for slot in &mut a {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        *slot = x;
    }
    a
}

fn bench<F: FnMut()>(name: &str, iters: u64, ops_per_iter: u64, mut f: F) {
    for _ in 0..(iters / 10).max(100) {
        f();
    }
    let t0 = Instant::now();
    for _ in 0..iters {
        f();
    }
    let dt = t0.elapsed().as_secs_f64();
    let total_ops = (iters * ops_per_iter) as f64;
    let ns_per_op = (dt * 1e9) / total_ops;
    let mops = total_ops / (dt * 1e6);
    println!("{:<34} | {:7.2} ns/op | {:9.1} MOps/s", name, ns_per_op, mops);
}

fn main() {
    println!("{:<34} | {:>13} | {:>16}", "Primitive (Rust --release)", "Latency", "Throughput");
    println!("{:-<34}-+-{:-<13}-+-{:-<16}", "", "", "");

    let mut blk_ref = [0x11u8, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01];
    let mut blk_vh = blk_ref;
    bench("ARIA diffusion baseline (96 XOR)", 20_000_000, 1, || {
        aria_rfc5794_baseline(black_box(&mut blk_ref));
    });
    bench("ARIA diffusion VerifyHash (48 XOR)", 20_000_000, 1, || {
        aria_diffusion::aria_diffusion_in_place(black_box(&mut blk_vh));
    });

    let mut s9 = init_words::<9>(0x1234_5678_9abc_def1);
    bench("AES S-box+Inv sel (64-way)", 5_000_000, 64, || {
        let out = aes_sbox_sel::aes_sbox_sel_bitslice64(black_box(&s9));
        s9[..8].copy_from_slice(&out);
    });

    let mut s8 = init_words::<8>(0x2234_5678_9abc_def1);
    bench("SM4 S-box (64-way, 106g)", 5_000_000, 64, || {
        s8 = sm4_sbox::sm4_sbox_bitslice64(black_box(&s8));
    });
    bench("Camellia S1 (64-way, 106g)", 5_000_000, 64, || {
        s8 = camellia_s1::camellia_s1_bitslice64(black_box(&s8));
    });
    bench("CLEFIA S1 (64-way, 106g)", 5_000_000, 64, || {
        s8 = clefia_s1::clefia_s1_bitslice64(black_box(&s8));
    });
    bench("ARIA S2 (64-way, 109g)", 5_000_000, 64, || {
        s8 = aria_s2::aria_s2_bitslice64(black_box(&s8));
    });

    let mut s4 = init_words::<4>(0x3234_5678_9abc_def1);
    bench("PRESENT S-box (64-way, 14g)", 20_000_000, 64, || {
        s4 = present_sbox::present_sbox_bitslice64(black_box(&s4));
    });
    bench("GIFT inv S-box (64-way, 11g)", 20_000_000, 64, || {
        s4 = gift_sbox::gift_invsbox_bitslice64(black_box(&s4));
    });

    let mut s16 = init_words::<16>(0x4234_5678_9abc_def1);
    bench("GF(2^8) AES mul (64-way, 107g)", 5_000_000, 64, || {
        let out = gf256_aes_mul::gf256_aes_mul_bitslice64(black_box(&s16));
        s16[..8].copy_from_slice(&out);
    });
    bench("GF(2^4) MAYO mul (64-way, 31g)", 15_000_000, 64, || {
        let out = gf16_mul::gf16_mul_bitslice64(black_box(&s8));
        s8[..4].copy_from_slice(&out);
    });

    let mut s24 = init_words::<24>(0x5234_5678_9abc_def1);
    bench("McEliece GF(2^12) mul (64-way)", 2_000_000, 64, || {
        let out = mceliece_gf12::mceliece_gf12_mul_bitslice64(black_box(&s24));
        s24[..12].copy_from_slice(&out);
    });
    let mut s12 = init_words::<12>(0x6234_5678_9abc_def1);
    bench("McEliece GF(2^12) inv (64-way)", 2_000_000, 64, || {
        s12 = mceliece_gf12::mceliece_gf12_inv_bitslice64(black_box(&s12));
    });
    let mut s13 = init_words::<13>(0x7234_5678_9abc_def1);
    bench("McEliece GF(2^13) inv (64-way)", 500_000, 64, || {
        s13 = mceliece_gf13::mceliece_gf13_inv_bitslice64(black_box(&s13));
    });

    let mut s32 = init_words::<32>(0x8234_5678_9abc_def1);
    bench("Anubis/CLEFIA M0 (64-way, 91 XOR)", 5_000_000, 64, || {
        s32 = anubis_clefia_m0::anubis_clefia_m0_bitslice64(black_box(&s32));
    });
    bench("CLEFIA M1 (64-way, 101 XOR)", 5_000_000, 64, || {
        s32 = clefia_m1::clefia_m1_bitslice64(black_box(&s32));
    });

    let mut s64 = init_words::<64>(0x9234_5678_9abc_def1);
    bench("CT IEEE-754 i64->f64 (64-way)", 200_000, 64, || {
        s64 = fp64_i2f::fp64_i2f_bitslice64(black_box(&s64));
    });
    bench("CT IEEE-754 f32+f32 (64-way)", 200_000, 64, || {
        let out = fp32_add::fp32_add_bitslice64(black_box(&s64));
        s64[..32].copy_from_slice(&out);
    });
    bench("CT IEEE-754 sqrt(f32) (64-way)", 150_000, 64, || {
        s32 = fp32_sqrt::fp32_sqrt_bitslice64(black_box(&s32));
    });

    black_box((blk_ref, blk_vh, s9, s8, s4, s16, s24, s12, s13, s32, s64));
}
