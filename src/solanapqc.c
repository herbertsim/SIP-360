/**
 * @file solanapqc.h
 * @brief Main header file for the Solana PQC library
 *
 * Post-quantum signature primitives for Solana quantum-resistance research.
 *
 * Algorithms:
 * - ML-DSA-44 (CRYSTALS-Dilithium, FIPS 204) — NIST Level 2
 * - SLH-DSA-SHA2-128s (SPHINCS+, FIPS 205) — NIST Level 1
 * - secp256k1 Schnorr (BIP 340)
 *
 * NOTE: Solana's native transaction signature scheme is Ed25519.
 * The secp256k1 Schnorr implementation is an additional classical
 * cryptographic primitive and is not Solana's native signature scheme.
 */

#ifndef SOLANA_PQC_H
#define SOLANA_PQC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

/* Algorithm identifiers */
typedef enum {
    SOLANA_PQC_SECP256K1_SCHNORR = 0,  /* BIP 340 Schnorr + X-Only */
    SOLANA_PQC_ML_DSA_44 = 1,          /* FIPS 204 - CRYSTALS-Dilithium Level 2 */
    SOLANA_PQC_SLH_DSA_SHA2_128S = 2   /* FIPS 205 - SLH-DSA-SHA2-128s Level 1 */
} solana_pqc_algorithm_t;

/* Common error codes */
typedef enum {
    SOLANA_PQC_OK = 0,
    SOLANA_PQC_ERROR_BAD_ARG = -1,
    SOLANA_PQC_ERROR_BAD_KEY = -2,
    SOLANA_PQC_ERROR_BAD_SIGNATURE = -3,
    SOLANA_PQC_ERROR_NOT_IMPLEMENTED = -4
} solana_pqc_error_t;

/**
 * @brief Key pair structure
 */
typedef struct {
    solana_pqc_algorithm_t algorithm;
    void *public_key;
    void *secret_key;
    size_t public_key_size;
    size_t secret_key_size;
} solana_pqc_keypair_t;

/**
 * @brief Signature structure
 */
typedef struct {
    solana_pqc_algorithm_t algorithm;
    uint8_t *signature;
    size_t signature_size;
} solana_pqc_signature_t;

/**
 * @brief Get the public key size for an algorithm
 *
 * @param algorithm The algorithm identifier
 * @return The size in bytes, or 0 if the algorithm is not supported
 */
size_t solana_pqc_public_key_size(solana_pqc_algorithm_t algorithm);

/**
 * @brief Get the secret key size for an algorithm
 *
 * @param algorithm The algorithm identifier
 * @return The size in bytes, or 0 if the algorithm is not supported
 */
size_t solana_pqc_secret_key_size(solana_pqc_algorithm_t algorithm);

/**
 * @brief Get the signature size for an algorithm
 *
 * @param algorithm The algorithm identifier
 * @return The size in bytes, or 0 if the algorithm is not supported
 */
size_t solana_pqc_signature_size(solana_pqc_algorithm_t algorithm);

/**
 * @brief Generate a key pair
 *
 * @param algorithm The algorithm to use
 * @param keypair Pointer to keypair structure to populate
 * @param random_data User-provided random data (entropy)
 * @param random_data_size Size of random data:
 *     - SOLANA_PQC_SECP256K1_SCHNORR: must be >= 32 bytes
 *     - PQC algorithms: must be >= 128 bytes
 * @return SOLANA_PQC_OK on success, error code otherwise
 */
solana_pqc_error_t solana_pqc_keygen(
    solana_pqc_algorithm_t algorithm,
    solana_pqc_keypair_t *keypair,
    const uint8_t *random_data,
    size_t random_data_size
);

/**
 * @brief Free resources associated with a keypair
 *
 * @param keypair The keypair to free
 */
void solana_pqc_keypair_free(solana_pqc_keypair_t *keypair);

/**
 * @brief Sign a message
 *
 * @param algorithm The algorithm to use
 * @param secret_key The secret key to sign with
 * @param secret_key_size Size of the secret key
 * @param message The message to sign
 * @param message_size Size of the message:
 *     - SOLANA_PQC_SECP256K1_SCHNORR: must be >= 32 bytes;
 *       first 32 bytes used as pre-hashed message (BIP 340)
 *     - PQC algorithms: raw message of any length
 * @param signature Pointer to signature structure to populate
 * @return SOLANA_PQC_OK on success, error code otherwise
 */
solana_pqc_error_t solana_pqc_sign(
    solana_pqc_algorithm_t algorithm,
    const uint8_t *secret_key,
    size_t secret_key_size,
    const uint8_t *message,
    size_t message_size,
    solana_pqc_signature_t *signature
);

/**
 * @brief Free resources associated with a signature
 *
 * @param signature The signature to free
 */
void solana_pqc_signature_free(solana_pqc_signature_t *signature);

/**
 * @brief Verify a signature
 *
 * @param algorithm The algorithm to use
 * @param public_key The public key to verify with
 * @param public_key_size Size of the public key
 * @param message The message to verify
 * @param message_size Size of the message:
 *     - SOLANA_PQC_SECP256K1_SCHNORR: must be >= 32 bytes;
 *       first 32 bytes used as pre-hashed message (BIP 340)
 *     - PQC algorithms: raw message of any length
 * @param signature The signature to verify
 * @param signature_size Size of the signature
 * @return SOLANA_PQC_OK if signature is valid, error code otherwise
 */
solana_pqc_error_t solana_pqc_verify(
    solana_pqc_algorithm_t algorithm,
    const uint8_t *public_key,
    size_t public_key_size,
    const uint8_t *message,
    size_t message_size,
    const uint8_t *signature,
    size_t signature_size
);

/* Algorithm-specific header includes */
#include "ml_dsa.h"
#include "slh_dsa.h"

#ifdef __cplusplus
}
#endif

#endif /* SOLANA_PQC_H */
