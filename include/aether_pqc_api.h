#ifndef AETHER_PQC_API_H
#define AETHER_PQC_API_H

#include "aether_support.h"

#ifdef __cplusplus
extern "C" {
#endif

#define AETHER_PQC_CORES        48u
#define AETHER_PQC_SLRS         3u
#define AETHER_PQC_VAULT_SLOTS  768u
#define AETHER_PQC_SEED_BYTES   32u
#define AETHER_PQC_SS_BYTES     32u
#define AETHER_PQC_EK_BYTES     1568u
#define AETHER_PQC_CT_BYTES     1568u
#define AETHER_PQC_DK_BYTES     3168u

typedef enum {
    AETHER_VAULT_SEAL         = 0,
    AETHER_VAULT_LOAD         = 1,
    AETHER_VAULT_ZEROIZE_SLOT = 2,
    AETHER_VAULT_ZEROIZE_ALL  = 3
} aether_vault_op_t;

/* ML-KEM-1024 (NIST FIPS 203) Raw Binary Operations */
aether_status_t aether_pqc_keygen(aether_ctx_t *ctx, uint32_t core_id,
                                  const uint8_t d[32], const uint8_t z[32],
                                  uint8_t ek_out[1568], uint8_t dk_out[3168]);

aether_status_t aether_pqc_encaps(aether_ctx_t *ctx, uint32_t core_id,
                                  const uint8_t ek[1568], const uint8_t m[32],
                                  uint8_t ct_out[1568], uint8_t ss_out[32]);

aether_status_t aether_pqc_decaps(aether_ctx_t *ctx, uint32_t core_id,
                                  const uint8_t dk[3168], const uint8_t ct[1568],
                                  uint8_t ss_out[32], uint32_t *out_implicit_reject);

/* On-Chip 96x URAM288 Key Vault Operations (768 slots across 3 SLRs) */
aether_status_t aether_pqc_vault_cmd(aether_ctx_t *ctx, aether_vault_op_t op,
                                     uint8_t slr_sel, uint8_t local_core_id, uint8_t slot_idx);

/* Decapsulation Key Firewall Status Query */
aether_status_t aether_pqc_firewall_status(aether_ctx_t *ctx,
                                           uint32_t *out_enabled, uint32_t *out_locked);

#ifdef __cplusplus
}
#endif
#endif /* AETHER_PQC_API_H */
