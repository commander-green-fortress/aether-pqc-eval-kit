#ifndef AETHER_V14_API_H
#define AETHER_V14_API_H

#include "aether_support.h"

#ifdef __cplusplus
extern "C" {
#endif

/* NIST FIPS 204 ML-DSA-87 Raw Binary Sizes (Bytes) */
#define AETHER_MLDSA87_SEED_BYTES 32u
#define AETHER_MLDSA87_MU_BYTES   64u
#define AETHER_MLDSA87_RND_BYTES  32u
#define AETHER_MLDSA87_PK_BYTES   2592u
#define AETHER_MLDSA87_SK_BYTES   4896u
#define AETHER_MLDSA87_SIG_BYTES  4627u
#define AETHER_V14_MAX_CORES      36u

aether_status_t aether_dsa_keygen(
    aether_ctx_t *ctx,
    uint32_t core_id,
    const uint8_t xi[AETHER_MLDSA87_SEED_BYTES],
    uint8_t out_pk[AETHER_MLDSA87_PK_BYTES],
    uint8_t out_sk[AETHER_MLDSA87_SK_BYTES]);

aether_status_t aether_dsa_sign(
    aether_ctx_t *ctx,
    uint32_t core_id,
    const uint8_t sk[AETHER_MLDSA87_SK_BYTES],
    const uint8_t mu[AETHER_MLDSA87_MU_BYTES],
    const uint8_t rnd[AETHER_MLDSA87_RND_BYTES],
    uint8_t out_sig[AETHER_MLDSA87_SIG_BYTES],
    uint32_t *out_iters);

aether_status_t aether_dsa_verify(
    aether_ctx_t *ctx,
    uint32_t core_id,
    const uint8_t pk[AETHER_MLDSA87_PK_BYTES],
    const uint8_t mu[AETHER_MLDSA87_MU_BYTES],
    const uint8_t sig[AETHER_MLDSA87_SIG_BYTES]);

aether_status_t aether_dsa_batch_submit(
    aether_ctx_t *ctx,
    uint32_t core_id,
    uint32_t op_mode,
    const uint8_t *in_a, size_t in_a_len,
    const uint8_t *in_b, size_t in_b_len,
    const uint8_t *in_c, size_t in_c_len);

aether_status_t aether_dsa_batch_wait(
    aether_ctx_t *ctx,
    uint32_t core_id,
    uint32_t *out_verify_ok);

#ifdef __cplusplus
}
#endif
#endif /* AETHER_V14_API_H */
