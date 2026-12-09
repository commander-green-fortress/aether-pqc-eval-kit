#ifndef AETHER_WRAITH_API_H
#define AETHER_WRAITH_API_H

#include "aether_support.h"

#ifdef __cplusplus
extern "C" {
#endif

#define AETHER_WRAITH_VECTOR_BYTES 128u  /* 1024-bit raw binary vector */
#define AETHER_WRAITH_MAX_DOMAINS  8u

/* Domain Selection (0..7) */
aether_status_t aether_wraith_set_domain(aether_ctx_t *ctx, uint8_t domain_id);
aether_status_t aether_wraith_get_domain(aether_ctx_t *ctx, uint8_t *out_domain_id);

/* 1024-bit Raw Binary Dataflow (BAR4 512-bit AXI4 PCIS Burst) */
aether_status_t aether_wraith_push_1024b(aether_ctx_t *ctx,
                                         const uint8_t in_vec[AETHER_WRAITH_VECTOR_BYTES]);
aether_status_t aether_wraith_pull_1024b(aether_ctx_t *ctx,
                                         uint8_t out_vec[AETHER_WRAITH_VECTOR_BYTES]);
aether_status_t aether_wraith_process_1024b(aether_ctx_t *ctx,
                                            const uint8_t in_vec[AETHER_WRAITH_VECTOR_BYTES],
                                            uint8_t out_vec[AETHER_WRAITH_VECTOR_BYTES]);

#ifdef __cplusplus
}
#endif
#endif /* AETHER_WRAITH_API_H */
