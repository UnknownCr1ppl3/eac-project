# Research: hyper-reV (Hyper-V hijacking architecture) — time-documented
Collected: 26 Nov 2026

## Thread
[Release] hyper-reV - memory introspection + reverse engineering powered by leveraging Hyper-V
https://www.unknowncheats.me/forum/anti-cheat-research/709634-hyper-rev-memory-introspection-reverse-engineering-powered-leveraging-hyper.html
- OP by noahsx: **16 July 2025**
- 78 posts, 10 pages; replies through **April 2026** (active derivative development)
- Source: extracted to `eac\hyperrev\` (also github.com/noahware/hyper-reV)

## Architecture (OP, Jul 2025)
- Replaces bootmgfw.efi pre-boot (UEFI module), restores original + timestamps after
- Hooks the Hyper-V launch chain (winload.efi -> hvloader.dll -> HvlLaunchHypervisor)
- Injects "hyperv-attachment" INTO Hyper-V's address space at launch; hooks Hyper-V's
  VM-exit handler via a code cave detour
- **Rides the legitimate Hyper-V that Windows itself starts** — works under HVCI/VBS
- SLAT/EPT code hooks (--x permissions + shadow pages), NMI-based cross-core
  synchronization for hook installs, hides its own memory via SLAT (dummy pages)
- Detour holder reuses an existing ntoskrnl exec page (no new kernel exec page)
- Usermode kernel-debugger: read/write guest phys+virt, page hiding, kernel hooks
- Tested: Win10 21H2/22H2, Win11 22H2/23H2/24H2, Intel + AMD

## Avoiding detection (OP section 5, Jul 2025)
- Attachment allocated independently from the Hyper-V image -> evades detection of
  allocation shifts after the Hyper-V image
- Hooks only applied to the final SLAT-protected Hyper-V image (guest can find
  unprotected copies of hvix64/hvax64 and compare)
- bootmgfw.efi metadata restored
- **TPM caveat (OP, from Zepta's post, Jul 2025): with TPM enabled + a security tool
  doing boot attestation, the uefi-boot binary is visible via TPM PCRs / measured
  boot logs — not recommended for advanced security tool evasion**

## Key replies (time-documented)
- LabGuy94 (16 Jul 2025): "if IOMMU is enabled, Hyper-V will also hide itself via
  that, making it impenetrable to runtime DMA attacks"
- hvix (17 Jul 2025): "just an improved version of Voyager" (lineage: Voyager ->
  hyper-reV; Hyper-V hijacking is an established technique family)
- **Swiftik (17 Jul 2025): "Hyper-V is related to core Windows security features.
  That's why they won't block it."** — anti-cheats cannot blacklist Hyper-V itself;
  this is the core stealth argument of the architecture
- qazxsw159753201 (17 Jul 2025): asks whether hyperjacking is a reliable AC bypass
- runkmannen (10 Feb 2026), alexrtr2998 (11 Feb 2026): people actively running
  hyper-reV-based projects in 2026, debugging VM-exit crashes
- Ngala (25 Feb 2026): EPTP-swap CLOCK_WATCHDOG issues in derivatives — evidence of
  active cheat development on this base
- Ngala (9-10 Apr 2026): AMD/Win11 23H2 port with CR3 spoofing + cloned PML4[128]
  DLL injection + NPT hooks — full cheat platform development in progress
- Hattie8491 (10 Apr 2026): NRIP fixup guidance — active expert support ecosystem

## Relevance to our stack
- hyper-reV = the "opposite" stealth philosophy: instead of hiding a custom Type-1 HV
  under Windows (ours), it lets Windows launch its OWN Hyper-V and hijacks it. The
  machine legitimately reports virtualization (Hyper-V present = expected, tied to
  VBS/HVCI security features) so the "unexpected virtualization" anomaly class
  disappears entirely.
- Our design's exposure: a Type-1 HV below Windows with NO Hyper-V running is the
  "PARTIAL: MSR probe, RDTSC timing, no binary to hash" case in the EAC pilott docs.
  EAC-current (per the reversal) tolerates Hyper-V for VBS and does not flag
  virtualization by itself, but a future check could compare "Hyper-V should be
  running" vs VMX MSRs/CR4 state.
- Considered future option: Hyper-V hijack load model for our read/hook engine —
  requires Hyper-V enabled on the machine (VBS/HVCI on), boot-chain work, and
  reworking our EPT layer to nest under Hyper-V's. Big engineering lift; park as a
  Plan B if Type-1-under-Windows gets flagged in the future.
