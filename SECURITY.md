# Security Policy & Black Box Boundary

**Green Fortress Technologies LLC**  
**Security & Support Contact:** support@green-fortress.org  
**Corporate & Licensing:** petros.daras@green-fortress.org

## Architecture & Quarantine
- **Zero RTL Exposure:** SystemVerilog RTL, Vivado build scripts, and internal register maps are strictly quarantined and are not published in this repository.
- **Air-Gapped Runtime:** Stripped host runtime libraries (`libaether_*.so`) communicate exclusively with local AWS F2 / PCIe hardware via `fpga_pci` / `fpga_mgmt` and initiate zero outbound network connections.
- **Verification:** Always validate delivered tarballs and stripped binaries against `manifests/SHA256SUMS.txt`.

## Vulnerability Reporting
To report a security issue in the public C ABI headers, host runtime SDK, or evaluation tooling, email `support@green-fortress.org` with reproduction details.
