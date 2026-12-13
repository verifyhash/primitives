# VerifyHash Primitives

**Zero-dependency `#![no_std]` Rust + single-header C99 drop-in cryptographic and mathematical primitives.**

Every primitive in this repository lives in its own small, self-contained file — **28 standalone Rust modules** (`rust/src/`) and **28 matching single-header C99 files** (`c/`). Copy the single `.rs` or `.h` file you need directly into your codebase, or enable one Cargo feature flag (`default-features = false, features = ["p256"]`).

- **Zero runtime dependencies** (`#![no_std]`, `#![forbid(unsafe_code)]` in Rust; pure C99 requiring only `<stdint.h>`).
- **Constant-time by construction:** fixed straight-line addition chains and zero-table 64-way bitsliced circuits (no secret-dependent branches or lookup tables).
- **Independently verified:** every primitive is verified against official standards (FIPS/RFC/ISO/IEEE-754) and backed by a permanently archived Zenodo DOI.

---

## Quick Start

### Option 1: Copy a single C99 header (`c/vh_*.h`)

No build system required — drop one `.h` file into your project:

```c
#include "vh_aria_diffusion.h"

uint8_t state[16] = { /* ... */ };
vh_aria_diffusion_in_place(state); // 48 byte-XORs, depth 4 (vs 96 XORs in RFC 5794)
```

For any curve addition chain, instantiate the macro with your own field type:

```c
#include "vh_p256_scalar_inv.h"

// Generates `static inline void p256_inv(fe_t *out, const fe_t *x)` (253 sqr + 28 mul = 281 ops)
VH_DEFINE_P256_SCALAR_INV(p256_inv, fe_t, fe_mul, fe_sqr)
```

### Option 2: Rust `#![no_std]` crate (enable only the feature you want)

```toml
[dependencies]
verifyhash-primitives = { git = "https://github.com/verifyhash/primitives", default-features = false, features = ["p256", "aria", "aes-sbox"] }
```

```rust
use verifyhash_primitives::addchain::{FieldOps, p256_scalar_inv::p256_scalar_inv};
use verifyhash_primitives::linear::aria_diffusion::aria_diffusion_in_place;
use verifyhash_primitives::sbox::aes_sbox_sel::aes_sbox_sel_bitslice64;
```

Or simply copy any single file under `rust/src/` directly into your own Rust module.

---

## Included Primitives (28 Standalone Modules)

### 1. Constant-Time Addition Chains (`rust/src/addchain/` & `c/vh_*_inv.h`, `vh_*_sqrt.h`)

Generic over any field representation (`FieldOps` trait in Rust; `VH_DEFINE_*` macro in C99).

| Module | Curve / Field | Exponent | Ops (`S + M = Total`) | Rust Feature | C99 Header | DOI |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `p256_scalar_inv` | NIST P-256 (`secp256r1`) | $n - 2$ | `253 S + 28 M = 281` | `p256` | `c/vh_p256_scalar_inv.h` | `10.5281/zenodo.25049167` |
| `p384_scalar_inv` | NIST P-384 (`secp384r1`) | $n - 2$ | `379 S + 39 M = 418` | `p384` | `c/vh_p384_scalar_inv.h` | `10.5281/zenodo.25073707` |
| `secp256k1_scalar_inv` | `secp256k1` | $n - 2$ | `252 S + 30 M = 282` | `secp256k1` | `c/vh_secp256k1_scalar_inv.h` | `10.5281/zenodo.25049165` |
| `ed25519_scalar_inv` | Ed25519 / Curve25519 | $\ell - 2$ | `249 S + 26 M = 275` | `ed25519` | `c/vh_ed25519_scalar_inv.h` | `10.5281/zenodo.25033597` |
| `ed448_scalar_inv` | Ed448-Goldilocks | $\ell - 2$ | `439 S + 46 M = 485` | `ed448` | `c/vh_ed448_scalar_inv.h` | `10.5281/zenodo.25074433` |
| `bls12_381_fp_inv` | BLS12-381 $\mathbb{F}_p$ | $p - 2$ | `378 S + 62 M = 440` | `bls12-381` | `c/vh_bls12_381_fp_inv.h` | `10.5281/zenodo.25039706` |
| `bls12_381_fp_sqrt` | BLS12-381 $\mathbb{F}_p$ | $(p + 1)/4$ | `375 S + 62 M = 437` | `bls12-381` | `c/vh_bls12_381_fp_sqrt.h` | `10.5281/zenodo.25039706` |
| `bls12_381_fp_invsqrt` | BLS12-381 $\mathbb{F}_p$ | $(p - 3)/4$ | `375 S + 62 M = 437` | `bls12-381` | `c/vh_bls12_381_fp_invsqrt.h` | `10.5281/zenodo.25039706` |
| `bls12_381_fr_inv` | BLS12-381 $\mathbb{F}_r$ | $r - 2$ | `253 S + 39 M = 292` | `bls12-381` | `c/vh_bls12_381_fr_inv.h` | `10.5281/zenodo.25039706` |
| `bls12_381_fr_sqrt` | BLS12-381 $\mathbb{F}_r$ | $(r - 1)/2^{33}$ | `220 S + 35 M = 255` | `bls12-381` | `c/vh_bls12_381_fr_sqrt.h` | `10.5281/zenodo.25039706` |
| `bn254_fp_sqrt` | BN254 / `alt_bn128` $\mathbb{F}_p$ | $(p + 1)/4$ | `250 S + 41 M = 291` | `bn254` | `c/vh_bn254_fp_sqrt.h` | `10.5281/zenodo.25039920` |

### 2. Low-XOR Linear Diffusion & MDS Layers (`rust/src/linear/` & `c/vh_*`)

| Module | Primitive | Cost | Rust Feature | C99 Header | DOI |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `aria_diffusion` | RFC 5794 ARIA diffusion $A$ (`[u8; 16]`) | `48` byte-XORs, depth `4` (vs `96` / depth `6`) | `aria` | `c/vh_aria_diffusion.h` | `10.5281/zenodo.25088654` |
| `anubis_clefia_m0` | Anubis / CLEFIA $M_0$ 32-bit MDS | `91` XORs, depth `6` | `anubis-clefia` | `c/vh_anubis_clefia_m0.h` | `10.5281/zenodo.25088654` |
| `clefia_m1` | CLEFIA $M_1$ 32-bit MDS | `101` XORs, depth `7` | `anubis-clefia` | `c/vh_clefia_m1.h` | `10.5281/zenodo.25088654` |

### 3. Zero-Table 64-Way Constant-Time S-Boxes (`rust/src/sbox/` & `c/vh_*`)

Each module provides both a 64-way parallel `*_bitslice64` function and a single-value scalar wrapper.

| Module | Cipher | Gates / ANDs | Gate / AND Depth | Rust Feature | C99 Header | DOI |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `aes_sbox_sel` | AES unified fwd + inv S-box | `148` / `41` | `28` / `6` | `aes-sbox` | `c/vh_aes_sbox_sel.h` | `10.5281/zenodo.25093723` |
| `sm4_sbox` | SM4 (RFC 8998) | `106` / `32` | `30` / `7` | `sm4` | `c/vh_sm4_sbox.h` | `10.5281/zenodo.25095484` |
| `camellia_s1` | Camellia $S_1$ (RFC 3713) | `106` / `32` | `25` / `7` | `camellia` | `c/vh_camellia_s1.h` | `10.5281/zenodo.25095209` |
| `clefia_s1` | CLEFIA $S_1$ (RFC 6114) | `106` / `32` | `23` / `7` | `clefia` | `c/vh_clefia_s1.h` | `10.5281/zenodo.25097451` |
| `aria_s2` | ARIA $S_2$ (RFC 5794) | `109` / `33` | `19` / `4` | `aria` | `c/vh_aria_s2.h` | `10.5281/zenodo.25097538` |
| `present_sbox` | PRESENT fwd + inv 4-bit S-box | `14` / `4` each | `7` / `2` (`6` / `2` inv) | `present` | `c/vh_present_sbox.h` | `10.5281/zenodo.25115460` |
| `gift_sbox` | GIFT fwd + inv 4-bit S-box | `14` / `5` fwd · `11` / `4` inv | `4` / `2` fwd · `6` / `3` inv | `gift` | `c/vh_gift_sbox.h` | `10.5281/zenodo.25119171` |

### 4. Zero-Table 64-Way Binary Field Arithmetic (`rust/src/gf2m/` & `c/vh_*`)

| Module | Field & Polynomial | Gates / ANDs | AD | Rust Feature | C99 Header | DOI |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `gf256_aes_mul` | $\mathbb{F}_{2^8} / (x^8+x^4+x^3+x+1)$ | `107` / `36` | `1` | `gf256` | `c/vh_gf256_aes_mul.h` | `10.5281/zenodo.25080639` |
| `gf16_mul` | $\mathbb{F}_{2^4} / (x^4+x+1)$ (MAYO / UOV PQC) | `31` / `9` | `1` | `gf16` | `c/vh_gf16_mul.h` | `10.5281/zenodo.25131901` |
| `mceliece_gf12` | Classic McEliece $\mathbb{F}_{2^{12}} / (x^{12}+x^3+1)$ mul & inv | `277` / `42` mul · `267` / `66` inv | `1` · `5` | `mceliece` | `c/vh_mceliece_gf12.h` | `10.5281/zenodo.25122977` |
| `mceliece_gf13` | Classic McEliece $\mathbb{F}_{2^{13}} / (x^{13}+x^4+x^3+x+1)$ inv | `1,362` / `189` | `4` | `mceliece` | `c/vh_mceliece_gf13.h` | `10.5281/zenodo.25122977` |

### 5. Constant-Time 64-Way IEEE-754 Primitives (`rust/src/fp/` & `c/vh_*`)

Data-oblivious, branch-free IEEE-754 (`roundTiesToEven`) operations for oblivious compute, masked execution, and bitsliced evaluation.

| Module | Operation | Gates / ANDs | Rust Feature | C99 Header | DOI |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `fp64_i2f` | Signed `i64 -> f64` (`roundTiesToEven`) | `1,979` / `703` | `fp64-i2f` | `c/vh_fp64_i2f.h` | `10.5281/zenodo.25111496` |
| `fp32_add` | IEEE-754 `f32 + f32` (`roundTiesToEven`) | `2,269` / `856` | `fp32-add` | `c/vh_fp32_add.h` | `10.5281/zenodo.25109765` |
| `fp32_sqrt` | IEEE-754 `sqrt(f32)` (`roundTiesToEven`) | `3,284` / `948` | `fp32-sqrt` | `c/vh_fp32_sqrt.h` | `10.5281/zenodo.25109765` |

---

## Native Benchmarks

Measured single-threaded on `Intel Core i7-14650HX` (`x86_64`, `rustc 1.93.1 --release` and `gcc 15.2.0 -O3 -std=c99`). Bitsliced rows report amortized per-operation latency and throughput across 64 parallel lanes (`u64`).

| Primitive | Rust `--release` | C99 `gcc -O3` | Notes |
| :--- | :---: | :---: | :--- |
| ARIA diffusion baseline (RFC 5794, 96 XOR) | `8.99 ns/op` (`111.2 MOps/s`) | `6.92 ns/op` (`144.4 MOps/s`) | Reference 7-term equations |
| **ARIA diffusion VerifyHash (48 XOR, depth 4)** | **`6.15 ns/op` (`162.6 MOps/s`)** | **`4.79 ns/op` (`208.7 MOps/s`)** | **+44.5% to +46.2% faster** |
| AES unified S-box + Inv (64-way, 148 gates) | `0.20 ns/op` (`4,946.9 MOps/s`) | `0.20 ns/op` (`4,965.0 MOps/s`) | Zero lookup tables |
| SM4 S-box (64-way, 106 gates) | `0.18 ns/op` (`5,561.0 MOps/s`) | `0.16 ns/op` (`6,122.6 MOps/s`) | Zero lookup tables |
| Camellia S1 / CLEFIA S1 / ARIA S2 (64-way) | `0.16–0.17 ns/op` (`5.8–6.3 GOps/s`) | — | Zero lookup tables |
| PRESENT / GIFT inv S-box (64-way) | `0.03–0.04 ns/op` (`26–33 GOps/s`) | — | Zero lookup tables |
| $\mathbb{F}_{2^8}$ AES multiplier (64-way, 107 gates) | `0.18 ns/op` (`5,619.8 MOps/s`) | `0.17 ns/op` (`5,740.7 MOps/s`) | AD = 1 |
| $\mathbb{F}_{2^4}$ MAYO multiplier (64-way, 31 gates) | `0.04 ns/op` (`26,897.3 MOps/s`) | — | AD = 1 |
| Classic McEliece $\mathbb{F}_{2^{12}}$ inv (64-way, 66 ANDs) | `0.38 ns/op` (`2,647.6 MOps/s`) | `0.42 ns/op` (`2,406.3 MOps/s`) | Exact `inv(0) = 0` |
| Classic McEliece $\mathbb{F}_{2^{13}}$ inv (64-way, 189 ANDs) | `2.47 ns/op` (`405.3 MOps/s`) | — | Exact `inv(0) = 0` |
| Constant-time IEEE-754 `i64 -> f64` (64-way, 703 ANDs) | `2.38 ns/op` (`419.8 MOps/s`) | `2.96 ns/op` (`338.1 MOps/s`) | Branch-free `roundTiesToEven` |
| Constant-time IEEE-754 `f32 + f32` (64-way, 856 ANDs) | `2.74 ns/op` (`364.4 MOps/s`) | — | Branch-free `roundTiesToEven` |
| Constant-time IEEE-754 `sqrt(f32)` (64-way, 948 ANDs) | `4.94 ns/op` (`202.2 MOps/s`) | `4.92 ns/op` (`203.3 MOps/s`) | Branch-free `roundTiesToEven` |

---

## Reproducing Verification & Benchmarks

### Rust
```bash
cargo test --manifest-path rust/Cargo.toml --all-features
cargo run --manifest-path rust/Cargo.toml --release --example bench
```

### C99 (`-Wall -Wextra -Werror`)
```bash
make -C c test
make -C c bench
```

---

## Cryptographic Integrity & Bitcoin Mainnet Timestamp

Every file in this repository is covered by `SHA256SUMS` and independently timestamped on the **Bitcoin mainnet** via OpenTimestamps (`SHA256SUMS.ots`):

```bash
sha256sum -c SHA256SUMS
ots verify SHA256SUMS.ots
```

---

## Related VerifyHash Repositories

- **[verifyhash/circuits](https://github.com/verifyhash/circuits)** — Full catalog of 847 SHA-256-verified Boolean circuits across 59 releases with Bristol Fashion (`.txt`), ABY (`.aby`), Verilog-2001 (`.v`), C99, and Rust exporters.
- **[verifyhash.com](https://verifyhash.com)** — Full release index, verification artifacts, and Zenodo DOIs.

## License

MIT License — see [LICENSE](LICENSE).
