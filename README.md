# ☀️ libsolanapqc

<p align="center">
  <strong>Post-Quantum Cryptography for Solana</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Solana-Post--Quantum-9945FF?style=for-the-badge&logo=solana&logoColor=white" />
  <img src="https://img.shields.io/badge/C99-Library-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/NIST-FIPS%20204%20%7C%20205-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" />
</p>

<p align="center">
  <em>Building the cryptographic foundations for a quantum-resistant Solana ecosystem.</em>
</p>

---

## ⚡ Overview

**libsolanapqc** is a C library implementing post-quantum cryptographic (PQC) signature algorithms for applications targeting the Solana ecosystem.

As quantum computing advances, the cryptographic assumptions underlying today's blockchain networks face an entirely new category of threats. Solana currently relies primarily on Ed25519 elliptic-curve signatures for transaction authorization, alongside elliptic-curve cryptography in validator consensus.

A sufficiently powerful fault-tolerant quantum computer running Shor's algorithm could threaten these classical cryptographic systems.

libsolanapqc explores the cryptographic building blocks needed to address this challenge through two NIST-standardized post-quantum signature algorithms, alongside BIP 340 Schnorr primitives:

1. **ML-DSA-44 (FIPS 204)** — Formerly CRYSTALS-Dilithium. A structured lattice-based digital signature scheme.
2. **SLH-DSA-SHA2-128s (FIPS 205)** — Formerly SPHINCS+. A stateless hash-based digital signature scheme with conservative security assumptions, using SHA-256.
3. **secp256k1 Schnorr (BIP 340)** — A classical elliptic-curve signature implementation included as an additional cryptographic primitive.

The objective is to provide a unified, lightweight C interface for experimenting with post-quantum signatures and developing applications that can participate in Solana's transition toward quantum-resistant cryptography.

## 🛡️ SIP-360: Toward Quantum-Resistant Solana

The long-term objective is to contribute to the broader **SIP-360** post-quantum security initiative: preparing Solana infrastructure, applications, and asset authorization mechanisms for a future in which classical elliptic-curve cryptography may no longer be sufficient.

This effort addresses a fundamentally different security model from conventional blockchain cryptography.

A post-quantum Solana ecosystem needs to consider:

- **Quantum-resistant signatures:** Replacing vulnerable elliptic-curve signature dependencies with algorithms designed to resist quantum attacks.
- **Wallet security:** Enabling accounts to register and transition to post-quantum authorization mechanisms.
- **Asset protection:** Providing migration and recovery mechanisms that preserve control over existing on-chain assets.
- **Validator security:** Addressing the cryptographic assumptions behind validator communication, voting, and consensus.
- **Application compatibility:** Making post-quantum primitives accessible to developers building Solana programs and infrastructure.

SIP-360 is used here as a project-level designation, not a claim that an official Solana protocol standard has been ratified under that identifier. Solana's official protocol improvement documents use the SIMD designation.

### The Solana Quantum Transition

Solana's broader post-quantum roadmap involves multiple independent layers of cryptographic security.

| Security Layer | Current Cryptography | Post-Quantum Direction |
|---|---|---|
| Transaction authorization | Ed25519 | ML-DSA, SLH-DSA, Falcon |
| Wallet security | Ed25519 keypairs | Registered recovery keys and PQ signatures |
| Validator consensus | BLS12-381 / elliptic curves | Hash-based consensus signatures |
| On-chain applications | Classical signature verification | Post-quantum verification primitives |
| Asset recovery | Classical key authorization | Post-quantum recovery mechanisms |

The Solana Foundation has outlined two major directions for its post-quantum transition:

1. **Recovery Keys:** Allowing users to pre-register alternative post-quantum authorization keys to protect assets against future cryptographic breaks.
2. **Quantumglow:** A proposed hash-based adaptation of Solana consensus designed to replace vulnerable elliptic-curve signature dependencies.

These are broader ecosystem initiatives, not features implemented automatically by this library.

See:
- [Solana: Post-Quantum Roadmap](https://solana.com/news/solana-is-going-post-quantum)
- [Solana Improvement Documents](https://github.com/solana-foundation/solana-improvement-documents)
- [Quantumglow Research](https://anza.xyz/)

## 🚀 Features

- Unified C API for three signature primitives.
- NIST-standardized ML-DSA-44 and SLH-DSA-SHA2-128s implementations.
- BIP 340 secp256k1 Schnorr support.
- User-provided entropy (bring your own randomness).
- Key generation, signing, and verification functions.
- Deterministic signature generation.
- Minimal external dependencies.
- Independent OpenSSL verification tests.
- NIST ACVP test-vector coverage.
- Explicit separation between production cryptographic paths and legacy randomness hooks.

## 🔐 Key Characteristics

| Algorithm | Public Key Size | Secret Key Size | Signature Size | Security Level |
|---|---:|---:|---:|---|
| secp256k1 Schnorr | 32 bytes | 32 bytes | 64 bytes | Classical |
| ML-DSA-44 | 1,312 bytes | 2,560 bytes | 2,420 bytes | NIST Level 2 |
| SLH-DSA-SHA2-128s | 32 bytes | 64 bytes | 7,856 bytes | NIST Level 1 |

**Important:** Solana's native transaction authorization currently uses Ed25519. The BIP 340 implementation in this library is not Solana's native signature scheme. Direct Solana integration requires appropriate Ed25519 compatibility, transaction-format support, and protocol-level implementation.

## 🧬 Security Architecture

### ML-DSA-44 — Lattice-Based Cryptography

ML-DSA-44 is standardized under FIPS 204 and derives its security from structured lattice problems.

Key characteristics:

- Module-lattice-based security.
- Relatively compact signatures compared with hash-based alternatives.
- Suitable for applications requiring frequent signing and verification.
- Designed to withstand known classical and quantum cryptanalytic approaches.

### SLH-DSA-SHA2-128s — Hash-Based Cryptography

SLH-DSA-SHA2-128s is standardized under FIPS 205 and derives its security from cryptographic hash functions.

Key characteristics:

- Stateless hash-based signatures.
- SHA-256-based construction.
- Minimal reliance on algebraic hardness assumptions.
- An alternative security foundation to lattice-based cryptography.

Using different mathematical foundations provides cryptographic diversity rather than relying on a single post-quantum security assumption.

## ⚙️ Security Notes

- This library does not provide its own random number generation. Users must supply entropy from a cryptographically secure source.
- The production library target does not read operating system entropy or link a `randombytes()` fallback.
- Seed and optional-randomness inputs are passed explicitly to the vendored reference implementations.
- Random data is required for key generation, but not for signing.
- All signatures are deterministic from the message and secret key.
- The implementations are based on reference code from the NIST PQC standardization process and are not production-hardened.
- Secret keys must be securely managed by the integrating application.

See [SECURITY.md](SECURITY.md) for vulnerability reporting and for the revisions that verify OpenSSL SLH-DSA signatures.

## 🎲 Entropy Length Requirements

The API requires a minimum of **128 bytes** of entropy for PQC key generation.

secp256k1 Schnorr key generation requires **32 bytes**:

```c
if (!keypair || !random_data)
    return SOLANA_PQC_ERROR_BAD_ARG;

if (algorithm == SOLANA_PQC_SECP256K1_SCHNORR) {
    if (random_data_size < 32)
        return SOLANA_PQC_ERROR_BAD_ARG;
} else if (random_data_size < 128) {
    return SOLANA_PQC_ERROR_BAD_ARG;
}
```

The actual entropy consumed by each algorithm is less than this minimum:

| Algorithm | Bytes Consumed | Source |
|---|---:|---|
| secp256k1 Schnorr | 32 bytes | BIP 340 secret scalar supplied directly to libsecp256k1 |
| ML-DSA-44 | 32 bytes | FIPS 204, one `SEEDBYTES`-wide explicit seed expanded using SHAKE-256 |
| SLH-DSA-SHA2-128s | 48 bytes | FIPS 205, three explicit 16-byte values |

Bytes beyond these amounts are accepted but **silently ignored** by the underlying reference implementations.

A caller reading the 128-byte PQC requirement should not infer that all 128 bytes contribute to key material. Only the first 32 or 48 bytes, depending on the algorithm, do.

The complete RNG inventory, including vendored standalone test sources excluded from the production library, is documented in [docs/user_provided_entropy.md](docs/user_provided_entropy.md#rng-isolation-audit).

The 128-byte PQC floor is a deliberate API policy rather than a per-algorithm technical requirement, motivated by:

- **Uniform API:** Callers do not need to know individual algorithm seed sizes.
- **Quality signal:** Encourages callers to provide a sufficiently large input from a secure entropy source.
- **Headroom:** Allows future algorithms with larger entropy requirements without breaking the interface contract.

## 🧪 Algorithms

| Algorithm | Standard | Role |
|---|---|---|
| secp256k1 Schnorr | BIP 340 | Additional classical signature primitive |
| ML-DSA-44 | FIPS 204 | Lattice-based post-quantum signatures |
| SLH-DSA-SHA2-128s | FIPS 205 | Hash-based post-quantum signatures |

SLH-DSA signing and verification implement pure mode with an empty context. Pre-hash mode and caller-supplied contexts are not offered.

## ☀️ Solana Integration Considerations

Post-quantum cryptography introduces practical integration challenges for high-throughput blockchain networks.

### Signature Size

Post-quantum signatures can be substantially larger than conventional Ed25519 signatures.

| Scheme | Signature Size |
|---|---:|
| Ed25519 | 64 bytes |
| ML-DSA-44 | 2,420 bytes |
| SLH-DSA-SHA2-128s | 7,856 bytes |

Larger signatures introduce additional considerations:

- Transaction packet size.
- Network bandwidth.
- Validator verification costs.
- Transaction throughput.
- On-chain storage requirements.
- Wallet and hardware compatibility.

Solana's transaction infrastructure and runtime must support the relevant signature formats and verification mechanisms before these primitives can secure native transactions.

### Cryptographic Migration

Transitioning an existing Solana account to post-quantum security is not simply a matter of generating a new keypair.

A complete migration strategy needs to address:

1. Registration of alternative public keys.
2. Proof of ownership of existing accounts.
3. Secure authorization of key transitions.
4. Compatibility with existing wallet infrastructure.
5. Recovery mechanisms if a cryptographic scheme becomes vulnerable.

This library focuses on signature primitives rather than implementing the complete account migration or consensus protocol.

## 📜 License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.

## 📦 Dependencies

Cryptographic dependencies included in this project:

- https://github.com/sphincs/sphincsplus — `7ec789ace6874d875f4bb84cb61b81155398167e`
- https://github.com/pq-crystals/dilithium — `d35ba3fe5449bee3e6d43e1f296c3ca818bd36be`

The sphincsplus pin remains `7ec789ace6874d875f4bb84cb61b81155398167e`.

Upstream master at this commit does not have the FIPS 205 FORS bit order. It still uses the SPHINCS+ 3.1 order `(offset & 0x7)` and `<< j`.

This tree retains `(~offset & 0x7)` and `<< (SPX_FORS_HEIGHT - 1 - j)` in `sphincsplus/ref/fors.c`.

Without that change, `slh_dsa_sha2_openssl` rejects a valid OpenSSL signature (`baseline valid signature: got -3 expected 0`) and exits 8.

## 🔄 Migrating from SHAKE-128s

SLH-DSA was switched from SHAKE-128s to SHA2-128s.

Update C symbol names as follows:

| Old (SHAKE-128s) | New (SHA2-128s) |
|---|---|
| `SOLANA_PQC_SLH_DSA_SHAKE_128S` | `SOLANA_PQC_SLH_DSA_SHA2_128S` |
| `SLH_DSA_SHAKE_128S_PUBLIC_KEY_SIZE` | `SLH_DSA_SHA2_128S_PUBLIC_KEY_SIZE` |
| `SLH_DSA_SHAKE_128S_SECRET_KEY_SIZE` | `SLH_DSA_SHA2_128S_SECRET_KEY_SIZE` |
| `SLH_DSA_SHAKE_128S_SIGNATURE_SIZE` | `SLH_DSA_SHA2_128S_SIGNATURE_SIZE` |
| `slh_dsa_shake_128s_keygen()` | `slh_dsa_sha2_128s_keygen()` |
| `slh_dsa_shake_128s_sign()` | `slh_dsa_sha2_128s_sign()` |
| `slh_dsa_shake_128s_verify()` | `slh_dsa_sha2_128s_verify()` |
| `void slh_dsa_derandomize(...)` | `int slh_dsa_derandomize(...)` |

The enum wire value `SOLANA_PQC_SLH_DSA_SHA2_128S = 2` remains unchanged.

Key and signature buffer sizes (32/64/7856 bytes) remain unchanged.

**Re-keying required:** Keys and signatures from SHAKE-128s are cryptographically incompatible with SHA2-128s. Generate new keypairs after upgrading.

## 🛠️ Building the Library

### Nix (Recommended)

A flake provides a hermetic toolchain, pinned `libsecp256k1` (v0.8.0), and CI-equivalent checks.

With [just](https://github.com/casey/just):

```bash
just                 # list recipes
just test            # full gate (what CI runs): flake checks + ctest + cmake path
just build           # nix build → ./result
just hermetic        # flake checks only (offline-friendly once cached)
just shell           # nix develop
just cmake-test      # host CMake configure/build/ctest/smoke
```

`just test` runs:

1. `nix flake check` — package build + ctest, alejandra fmt, naming scrub, install smoke, secp pin sync.
2. `nix build` — install layout under `./result`.
3. Worktree naming scrub.
4. Host CMake build + ctest + link smoke (via `nix develop` if CMake is not on `PATH`).

Equivalent raw Nix:

```bash
nix develop
nix build
nix flake check
```

With [direnv](https://direnv.net/), `use flake` in `.envrc` loads the development shell on `cd`.

### Prerequisites (Without Nix)

- CMake 3.14 or higher
- C99 compiler

### Building

From the repository root:

```bash
chmod +x build.sh
./build.sh
```

This produces:

- `build/lib/libsolanapqc.a` — static library.
- `build/lib/libsolanapqc.so` — shared library.

**Note:** The current build artifacts and C API retain their original `libsolanapqc` identifiers. Renaming the library and exported symbols to `libsolanapqc` requires corresponding source, CMake, header, and binding changes.

### Running Tests

Tests are enabled by default (`BUILD_TESTS=ON`):

```bash
cd build
ctest -V
```

Registered tests cover:

| Test | Coverage |
|---|---|
| `secp256k1_schnorr_e2e` | BIP 340 golden vectors, sign/verify, argument rejection |
| `ml_dsa_44_e2e` | Keygen, sign/verify, tamper rejection |
| `slh_dsa_sha2_api` | Golden vectors, determinism, verification/rejection paths, short entropy |
| `ml_dsa_44_openssl` | ML-DSA-44 verification vectors from an independent OpenSSL signer |
| `slh_dsa_sha2_openssl` | SLH-DSA-SHA2-128s pure-mode verification vectors from an independent OpenSSL signer |
| `slh_dsa_sha2_acvp` | Frozen NIST ACVP keyGen and external pure sigVer subset |
| `rng_isolation` | Public PQC paths do not call the legacy `randombytes()` hook |

The `slh_dsa_sha2_api` suite specifically checks:

- Golden 32-byte public key and 7,856-byte signature vectors.
- Signature determinism.
- Valid verification and tampered-signature rejection.
- Wrong-message rejection.
- NULL `secret_key` rejection at signing.
- Short signature and public-key rejection.
- 127-byte entropy rejection at key generation.

Regenerate SLH-DSA golden vectors after intentional cryptographic changes:

```bash
gcc -o /tmp/gen_slh_dsa_sha2_vectors scripts/gen_slh_dsa_sha2_vectors.c \
    -Iinclude -Itests build/lib/libsolanapqc.a -lm

/tmp/gen_slh_dsa_sha2_vectors
```

To build the entropy demo example:

```bash
cmake -S . -B build -DBUILD_EXAMPLES=ON
cmake --build build
./build/bin/entropy_demo < /path/to/128_bytes_entropy.bin
```

## 💻 C API Usage

## 💻 C API Usage

```c
#include <libsolanapqc/solanapqc.h>

// Generate random data using a cryptographically secure source.
uint8_t random_data[256];

// Fill random_data with secure entropy.

// Generate a post-quantum key pair.
solana_pqc_keypair_t keypair;

solana_pqc_keygen(
    SOLANA_PQC_ML_DSA_44,
    &keypair,
    random_data,
    sizeof(random_data)
);

// Sign a message.
const uint8_t message[] = "Solana Post-Quantum Security";

solana_pqc_signature_t signature;

solana_pqc_sign(
    SOLANA_PQC_ML_DSA_44,
    keypair.secret_key,
    keypair.secret_key_size,
    message,
    sizeof(message) - 1,
    &signature
);

// Verify the signature.
solana_pqc_error_t result = solana_pqc_verify(
    SOLANA_PQC_ML_DSA_44,
    keypair.public_key,
    keypair.public_key_size,
    message,
    sizeof(message) - 1,
    signature.signature,
    signature.signature_size
);

// Clean up resources.
solana_pqc_signature_free(&signature);
solana_pqc_keypair_free(&keypair);
```
```

## 👥 Authors

Developed by:

- [@wagmi97](https://github.com/wagmi97)
- [@kedrbit](https://github.com/kedrbit)
- [@herbertsim](https://github.com/herbertsim)

## 🙏 Acknowledgments

- The original NIST PQC competition teams for their reference implementations.
- NIST for standardizing ML-DSA and SLH-DSA.
- The Solana Foundation and ecosystem developers working toward post-quantum security.
- Anza for research into Quantumglow and quantum-resistant consensus.
- The broader open-source cryptography community.

---

<p align="center">
  <strong>THE QUANTUM ERA REQUIRES A NEW SECURITY MODEL.</strong>
  <br/>
  <em>Building the cryptographic foundations for a more resilient Solana.</em>
</p>
