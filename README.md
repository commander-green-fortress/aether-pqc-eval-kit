# AETHER PQC & Cryptographic Silicon IP — Public Evaluation Kit

**Green Fortress Technologies LLC** (Wyoming, USA)  
**Portal & Gated AFI Evaluation:** https://green-fortress.org | **LinkedIn:** https://www.linkedin.com/company/green-fortress-technologies-llc  
**Licensing & Engineering:** petros.daras@green-fortress.org | **Support:** support@green-fortress.org

This repository contains the public host ABI headers (`include/`), release integrity manifests (`manifests/SHA256SUMS.txt`), and verified post-route silicon specifications for the **AETHER** FPGA accelerator portfolio targeting **AWS EC2 F2 (`xcvu47p`)** and **AMD Alveo U250 (`xcu250`)**.

All core SystemVerilog RTL, custom arithmetic pipelines, and internal register maps remain strictly quarantined under our Black Box delivery model. Customers integrate exclusively via encrypted AWS AFIs (`agfi-*`) or device-locked bitstreams and stripped host runtime libraries (`libaether_*.so`).

---

## 1. Verified Post-Route Portfolio (Vivado v2025.2 @ 250 MHz)

All AWS F2 utilization metrics below are **full-chip post-route** (AWS F2 `small_shell` + PCIe/AXI4/OCL wrapper + Custom Logic combined).

| Core | Standard / Function | Target Silicon & Shell | PCI Device ID | Post-Route Timing (250 MHz) | Full-Chip Utilization & Routing |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **AETHER V14-TURBO** | 36x NIST FIPS 204 ML-DSA-87 | AWS F2 (`xcvu47p`, `small_shell 0x10212415`) | `0x1D0F:0xF014` | WNS `+0.016 ns` / WHS `+0.010 ns` / WPWS `0.000 ns` | `50.42%` LUTs (`656,275`), `11.87%` FFs, `14.29%` BRAM, `15.00%` URAM, `3.19%` DSP · `891,463` routed nets (`0` errors) · `36.344 W` (`40.7 °C`) |
| **AETHER V13-APEX** | 48x NIST FIPS 203 ML-KEM-1024 + 96x URAM288 Vault | AWS F2 (`xcvu47p`, `small_shell`) | `0x1D0F:0xF013` | WNS `+0.045 ns` / WHS `+0.001 ns` (`0` DFX DRC) | `37.23%` LUTs (`484,624`), `8.44%` FFs, `20.24%` BRAM, `10.00%` URAM, `8.51%` DSP · `664,938` routed nets (`0` errors) |
| **AETHER V13-CORE** | 1x NIST FIPS 203 ML-KEM-1024 (Compact) | AMD Alveo U250 (`xcu250`) | On-Premise / XRT | WNS `+0.401 ns` / WHS `+0.046 ns` | `11,364` LUTs (`0.66%`), `2,614` FFs (`0.08%`), `4.5` BRAM, `0` URAM, `9` DSP48E2 |
| **AETHER WRAITH V11** | High-Throughput HBM Core | AWS F2 (`xcvu47p` HBM, `small_shell 0x10212415`) | `0x1D0F:0xF010` | WNS `+0.017 ns` / WHS `+0.007 ns` | `44.65%` LUTs (`581,117`), `19.86%` FFs, `0` BRAM/URAM/DSP · `860,437` routed nets (`0` errors) · `52.245 W` (`47.6 °C`) |

---

## 2. AETHER V14-TURBO Verified Latency & Throughput (Pure Silicon @ 250 MHz)

Verified against **9/9 official NIST FIPS 204 ACVP test vectors** (0 deviations). Numbers reflect pure silicon execution excluding host PCIe DMA overhead (end-to-end PCIe DMA throughput will be published from live `f2.6xlarge` bring-up):

| ML-DSA-87 Operation | Cycles / Latency per Core @ 250 MHz | Aggregate Cluster Throughput (36 Cores) |
| :--- | :--- | :--- |
| **KeyGen** | `50,843` cycles (`203.37 µs`) | `~177,015 ops/sec` |
| **Verify** | `50,892` cycles (`203.57 µs`) | `~176,845 ops/sec` |
| **Sign (Deterministic, 4 iters)** | `175,428` cycles (`701.71 µs`) | `~51,303 ops/sec` |
| **Sign (Heavy, 9 iters — tcId=151)** | `~322,523` cycles (`~1.29 ms`) | `~27,905 ops/sec` |

---

## 3. Repository Contents

- `include/aether_support.h` — Unified Black Box Host Support & Health ABI (`GFT-API-03 V1.3`, ABI `1.0.0`): device discovery, health telemetry, Silicon DNA Gatekeeper, Key Firewall, and synchronous Emergency Zeroize.
- `include/aether_v14_api.h` — Public C API for AETHER V14-TURBO raw binary ML-DSA-87 KeyGen, Sign, Verify, and asynchronous multi-core batch dispatch.
- `include/aether_pqc_api.h` — Public C API for AETHER V13-APEX raw binary ML-KEM-1024 KeyGen, Encaps, Decaps, and on-chip 96x URAM288 Key Vault commands.
- `include/aether_wraith_api.h` — Public C API for AETHER WRAITH V11 domain selection and 1024-bit raw binary PCIS burst dataflow.
- `manifests/SHA256SUMS.txt` — Cryptographic SHA-256 digests for sealed AWS F2 hardware release bundles and stripped host runtime SDK artifacts.
- `SECURITY.md` — Black Box security boundary, air-gapped operation policy, and explicit SCA/TVLA scope.
- `docs/Green_Fortress_AETHER_Silicon_IP_Portfolio_V2.pdf` — Public 10-slide AETHER Silicon IP Portfolio Overview (250 MHz post-route summary, licensing tracks, and 14-day evaluation workflow).

---

## 4. Security Boundary & Honest SCA Scope

- **Cloud FPGA Isolation (v1.0):** AETHER V14-TURBO and V13-APEX v1.0 target physically isolated cloud FPGA deployments (AWS EC2 F2) with architectural isolation: zero external DDR/HBM traffic, on-chip key storage, hardware Gatekeeper, Key Firewall, synchronous Emergency Zeroize, and air-gapped runtime execution (zero outbound network calls or license servers).
- **Physical SCA / TVLA Scope:** We do not claim Boolean/arithmetic DPA/SPA masking or laboratory TVLA certification on these high-density v1.0 cloud builds. Masked SCA-hardened variants for physical on-premise HSM / FIPS 140-3 threat models are scoped separately under custom NRE.

---

## 5. Requesting a 14-Day Private AFI Evaluation

Evaluations are provisioned to verified institutional and corporate domains under our Hardware Mutual NDA and 14-day Eval EULA:

1. Submit an evaluation request at **https://green-fortress.org** (or email **petros.daras@green-fortress.org** from a corporate domain).
2. Receive private AWS F2 AFI access (`agfi-*`), the stripped Host Runtime SDK tarball (`libaether_*.so` + `aether_*_selftest`), and the Customer Quickstart Runbook.
3. Verify release integrity against `manifests/SHA256SUMS.txt` and run `aether_v14_selftest --kat --security-audit --json`.
