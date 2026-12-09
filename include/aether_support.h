#ifndef AETHER_SUPPORT_H
#define AETHER_SUPPORT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AETHER_ABI_MAJOR 1u
#define AETHER_ABI_MINOR 0u
#define AETHER_ABI_PATCH 0u

#define AETHER_MAX_CORE_MASK_WORDS 2u

typedef struct aether_ctx aether_ctx_t;
typedef int32_t aether_status_t;

#define AETHER_OK                         0
#define AETHER_ERR_INVALID_ARG           (-101)
#define AETHER_ERR_NULL_PTR              (-102)
#define AETHER_ERR_BUFFER_TOO_SMALL      (-103)
#define AETHER_ERR_ABI_MISMATCH          (-104)
#define AETHER_ERR_UNSUPPORTED           (-105)
#define AETHER_ERR_OUT_OF_MEMORY         (-106)
#define AETHER_ERR_SLOT_NOT_FOUND        (-201)
#define AETHER_ERR_AFI_NOT_LOADED        (-202)
#define AETHER_ERR_PCI_ID_MISMATCH       (-203)
#define AETHER_ERR_MAGIC_MISMATCH        (-204)
#define AETHER_ERR_CLOCK_UNLOCKED        (-205)
#define AETHER_ERR_DMA_TIMEOUT           (-206)
#define AETHER_ERR_BAR_ACCESS_DENIED     (-207)
#define AETHER_ERR_DEVICE_BUSY           (-208)
#define AETHER_ERR_GATE_LOCKED           (-301)
#define AETHER_ERR_GATE_AUTH_FAILED      (-302)
#define AETHER_ERR_GATE_LOCKOUT_ACTIVE   (-303)
#define AETHER_ERR_FIREWALL_LOCKED       (-304)
#define AETHER_ERR_ZEROIZE_IN_PROGRESS   (-305)
#define AETHER_ERR_ZEROIZE_VERIFY_FAIL   (-306)
#define AETHER_ERR_THERMAL_WARNING       (-401)
#define AETHER_ERR_THERMAL_CRITICAL      (-402)
#define AETHER_ERR_POWER_EXCEEDED        (-403)
#define AETHER_ERR_CORE_FAULT            (-404)
#define AETHER_ERR_VAULT_FAULT           (-405)
#define AETHER_ERR_CRYPTO_VERIFY_FAIL    (-501)
#define AETHER_ERR_KAT_MISMATCH          (-502)
#define AETHER_ERR_REJECTION_LIMIT       (-503)

typedef enum {
    AETHER_FAMILY_UNKNOWN    = 0,
    AETHER_FAMILY_WRAITH_V11 = 1,
    AETHER_FAMILY_V13_APEX   = 2,
    AETHER_FAMILY_V13_CORE   = 3,
    AETHER_FAMILY_V14_TURBO  = 4
} aether_family_t;

typedef enum {
    AETHER_GATE_UNKNOWN  = 0,
    AETHER_GATE_LOCKED   = 1,
    AETHER_GATE_UNLOCKED = 2,
    AETHER_GATE_LOCKOUT  = 3
} aether_gate_state_t;

#define AETHER_CAP_ML_KEM_1024      (1ULL << 0)
#define AETHER_CAP_ML_DSA_87        (1ULL << 1)
#define AETHER_CAP_HBM_STREAM       (1ULL << 2)
#define AETHER_CAP_URAM_KEY_VAULT   (1ULL << 3)
#define AETHER_CAP_GATEKEEPER       (1ULL << 4)
#define AETHER_CAP_KEY_FIREWALL     (1ULL << 5)
#define AETHER_CAP_EMERG_ZEROIZE    (1ULL << 6)
#define AETHER_CAP_MULTI_CORE_BATCH (1ULL << 7)

#define AETHER_OPEN_DEFAULT             0x00000000u
#define AETHER_OPEN_ZEROIZE_ON_CLOSE    0x00000001u
#define AETHER_OPEN_STRICT_HEALTH_CHECK 0x00000002u

#define AETHER_ZEROIZE_WORK_REGS   0x00000001u
#define AETHER_ZEROIZE_KEY_VAULT   0x00000002u
#define AETHER_ZEROIZE_FULL_CHIP   0x00000003u

typedef struct {
    uint32_t struct_size;
    int32_t  slot_id;
    uint16_t pci_vendor_id;
    uint16_t pci_device_id;
    uint16_t pci_subsys_vendor_id;
    uint16_t pci_subsys_id;
    uint32_t family;
    uint32_t afi_loaded;
    char     agfi_id[64];
} aether_device_desc_t;

typedef struct {
    uint32_t struct_size;
    int32_t  slot_id;
    uint32_t family;
    uint32_t hw_magic;
    uint32_t hw_cap_raw;
    uint32_t reserved0;
    uint64_t cap_flags;
    uint32_t total_cores;
    uint32_t nominal_clk_mhz;
    uint32_t vault_slot_count;
    uint32_t shell_version;
    char     product_name[48];
    char     runtime_build_id[68];
} aether_device_info_t;

typedef struct {
    uint32_t struct_size;
    uint32_t shell_locked;
    uint32_t clock_locked;
    uint32_t measured_clk_mhz;
    int32_t  temp_millicelsius;
    uint32_t power_milliwatts;
    uint32_t thermal_state;
    uint32_t total_cores;
    uint32_t busy_cores;
    uint32_t idle_cores;
    uint32_t faulted_cores;
    uint32_t reserved0;
    uint64_t core_busy_mask[AETHER_MAX_CORE_MASK_WORDS];
    uint64_t core_fault_mask[AETHER_MAX_CORE_MASK_WORDS];
    uint64_t heartbeat_cycles;
    uint32_t gatekeeper_state;
    uint32_t firewall_sticky_lock;
    uint32_t last_zeroize_verified;
    uint32_t vault_slots_used;
} aether_health_t;

void            aether_api_version(uint32_t *major, uint32_t *minor, uint32_t *patch);
const char     *aether_strerror(aether_status_t code);
aether_status_t aether_discover(aether_device_desc_t *out_list, size_t max_count, size_t desc_size, size_t *out_found);

aether_status_t aether_open(int32_t slot_id, uint32_t open_flags, aether_ctx_t **out_ctx);
aether_status_t aether_close(aether_ctx_t *ctx);
aether_status_t aether_get_device_info(aether_ctx_t *ctx, aether_device_info_t *out_info);

aether_status_t aether_health_check(aether_ctx_t *ctx, aether_health_t *out_health);
aether_status_t aether_get_core_status(aether_ctx_t *ctx, uint64_t out_busy_mask[AETHER_MAX_CORE_MASK_WORDS], uint64_t out_fault_mask[AETHER_MAX_CORE_MASK_WORDS]);

aether_status_t aether_gatekeeper_unlock(aether_ctx_t *ctx, const uint8_t *token, size_t token_len);
aether_status_t aether_gatekeeper_status(aether_ctx_t *ctx, aether_gate_state_t *out_state);
aether_status_t aether_firewall_lock(aether_ctx_t *ctx, uint32_t lock_mask);
aether_status_t aether_emergency_zeroize(aether_ctx_t *ctx, uint32_t scope_flags);

#ifdef __cplusplus
}
#endif
#endif /* AETHER_SUPPORT_H */
