# EAC Detection of Intel VT-x Hypervisors — Detection-Vector Research (Nov 26 2026)

**Question:** what can EAC actually detect about a VT-x hypervisor, per UnknownCheats evidence from the last 12 months (replies included)?

**Method:** primary thread 782008 read in full (all 11 posts); the EAC/EOS internals thread 772181 read in full (77 posts, 4 pages); supporting threads 762004 (42 posts), 775827 (13), 779291 (12), 770515 (6), 769727 (4), 764732 (14), 628562 (27, 2024–2025 historical); hvdetecc and VMAware researched from source (GitHub) + the Blindage Research writeup. Cross-referenced against our hypervisor design (runtime-loaded type-2 VT-x, EPT hooks on driver image/SMBIOS/dispatch, TSC-offset budget, CR4.VMXE read-shadow).

**Credibility shorthand:** rep scores are UC reputation. lukiuz0x (rep **-4**, trust 5/100) made the "read shadow the VMX MSRs" claim — the highest-visibility claim in the primary thread is also the least credible poster in it. Aquatius (rep 2992), papasuffix (rep 11687), vectless (rep 22517), lolz5465az (rep 21109), hitome55 (rep 1959), alexanderyy (rep 7941), ApexCV (rep 14877) are high-credibility. The EAC internals thread (lauralex, rep 7037) is an emulation-based reconstruction (KEVLAR sandbox), not disassembly of a live EAC build — lauralex says so explicitly; treat as strong but modeled evidence.

**Coverage disclosure:**
- 772181 OP hits the 20,000-char crawl cap; its sections continue in follow-up posts 4806980/4806985 (both read in full). The thread has 384 code blocks; only 20 were retrievable per crawl call — the full EAC probe-list block was captured, individual per-probe snippets (exact CPUID leaf list, MSR indices, timing constants) were not.
- 782201 "[Release] list of hypervisor detections" (Nov 18 2026) attempted to upload a sourced detection list; the attachment (file id 59677) is dead/invalid and the author could not re-post (Cloudflare blocks) — **content unavailable**.
- UC native forum search requires login; searches used the local index (partial: ~2,435 threads indexed as of 2026-11-26).
- Threads 771520, 780252 and hyper-reV (709634) pages 7/10 were not crawled (rate limiting) — covered via index excerpts only, marked as such.
- 628562 is from 2024–2025 (outside the 12-month window; included as historical EAC-vs-HV evidence, clearly dated).

---

## 0. Executive scorecard for our design

| # | Detection vector | Source | Our verdict | Fix needed |
|---|---|---|---|---|
| 1 | CPUID hypervisor bit / 0x40000000 vendor leaves | 782008, 772181, VMAware | **PASS** | — |
| 2 | EAC single-core RDTSC/CPUID pair timing (IRQL-raised, 2×100-loop) | 772181 + 762004 | **PASS w/ caveat** | charge must equal *measured* exit cost, not a constant |
| 3 | EAC *real* timing: randomized RDTSC counts, virtualized routines | 762004 post 4743846 (lolz5465az, legend) | **UNKNOWN→RISK** | per-exit measured charge; keep total under cross-clock drift thresholds |
| 4 | Cross-core / IPI progress measurement (KeIpiGenericCall + KeCapturePersistentThreadState in EOS) | 772181 probe list + code blocks | **FAIL (architectural)** | minimize exit cost, EPT-hook the checker, or nest under Hyper-V — see §4 |
| 5 | VMAware TIMER cross-core software counter (proxy, not EAC) | 762004, VMAware releases | **FAIL→UNKNOWN** (2.8.2 relaxed thresholds; ApexCV patch passes ≤2.8.2 on ≤10th gen) | same as #4 |
| 6 | RDMSR(0x10) vs RDTSC coherence (Vanguard-class) | 762004 post 4739582; hvdetecc | **PASS by design** | keep RDMSR(0x10) exit round-trip **< 1500 cycles** (hvdetecc threshold) |
| 7 | MSR sweep: #GP on invalid MSRs, PMC write/readback | 772181; hvdetecc | **PASS** (untrapped → native) | — |
| 8 | VMX capability MSRs 0x480–0x48F / 0x3A guest reads | 782008 post 4866699; Blindage | **PASS** (untrapped = native values = bare-metal values) | only fake them if you fake something else — we don't |
| 9 | CR4.VMXE read-shadow | 782008; hvdetecc SMSW-class checks | **PASS** (shadow clear, GUEST_CR4 set) | — |
| 10 | VMREAD / VMX-instruction probe → expects #UD (VMX inactive) | 772181 post 4806980 | **UNKNOWN — must verify** | inject #UD on VMX-instruction exits; VMXON → #GP (guest VMXE=0) |
| 11 | TF/BTF/MOV-SS/#DB/interrupt-shadow semantics (VMAware TRAP/UD/BLOCKSTEP/SINGLE_STEP/INTERRUPT_SHADOW; EAC TF/BTF probes, MSR 0x1D9) | 772181; VMAware 2.8.0 | **PASS** (empty exception bitmap, nothing intercepted) | don't clobber VMCS interruptibility/pending-debug state in handlers |
| 12 | EAC NMI callback / NMI-exiting freeze | 628562 (2024, historical) | **PASS** (pin-based 0: NMI + ext-interrupt exiting off) | keep it that way; never swallow NMIs ("disable NMI = ban") |
| 13 | Alternate-CR3 + PTE-redirect + INVLPG translation-consistency experiment | 772181 posts 4802603/4806980 | **PASS→UNKNOWN** (CR3/INVLPG/descriptor exiting all off = native) | verify INVLPG-exiting & descriptor-table-exiting controls are actually 0 |
| 14 | EPT hook on our own driver image (read-as-zero) | hvdetecc env checks; 772181 module snapshot ~1s; 764732 | **FAIL (allocations, not pages)** | hide pool allocations + MmPfnDatabase + big-pool records (see §10) |
| 15 | SMBIOS firmware-table shadow | 772181 (registry vs firmware-table SMBIOS tracked as separate sources) | **FAIL (cross-source mismatch)** | sync registry copy (HKLM\HARDWARE\DESCRIPTION\System\BIOS) to shadow values |
| 16 | EPT hook on driver dispatch routines (partmgr etc.) | hvdetecc img.dispatchHijacked; 769727 (BE import integrity since 2024) | **PASS if exec-split w/ read=original**; FAIL if read-as-zero | keep read view = original bytes |
| 17 | NtQuerySystemInformation(0xC5) hypervisor shared page | Blindage; phnt class 197 | **PASS** (pointer stays NULL — Windows never saw a hypervisor) | — |
| 18 | LBR stack leak (host branches visible to guest) | 782008 post 4874670 (papasuffix) | **FAIL/RISK** | clear LBR/IA32_DEBUGCTL on transitions or virtualize LBR MSRs |
| 19 | Intel PT trace of host across exits (EAC requests PT: OS+ToPA+BranchEn) | 772181 post 4806980; Blindage PT section | **FAIL/RISK** | set VM_EXIT_CLEAR_RTIT_CTL (or save/restore IA32_RTIT_CTL) |
| 20 | APERF/MPERF emulation coherence vs other clocks | hvdetecc vm.hiddenClocks + benchmark multi-clock | **RISK** | derive emulated values from real TSC; keep MPERF:APERF ratio plausible |
| 21 | Loader chain (EneIo/physmeme manual map) visible to module/PiDDB/pool scans | 772181 loader inspection; 764732 | **FAIL (artifacts)** | unload chain, hide allocations, or UEFI boot (own tradeoffs, §11) |
| 22 | Windows boot-policy query (DMA-guard, isolated UM, enlightenments) | 772181 §4 | **PASS** (answers are genuinely "none" — no Hyper-V/VBS on target machine) | — |
| 23 | TPM (EAC reads EK/SRK + own NV 0x810EAC00, measured boot) | 772181; 779291 | **OUT OF SCOPE here** (see existing TPM research) — abyzzar: "your main challenge will be the TPM" | — |

Biggest open risks, in order: **#4 cross-core timing**, **#10 VMX-instruction exits**, **#18/#19 LBR+PT host-state leaks**, **#14/#15/#21 memory/loading artifacts**, **#3 randomized RDTSC charging**.

---

## 1. Primary thread: [782008] "is it possible to be undetected on intel hypervisors"

https://www.unknowncheats.me/forum/anti-cheat-research/782008-undetected-intel-hypervisors.html — OP saramagex, 17 Nov 2026. 11 posts, all read.

### Claim 1 — "Read shadow the VMX MSRs (0x480–0x48F, 0x3A, 0x485/486) and CR4.VMXE, or you're caught immediately"

- **Source:** post #4866699, lukiuz0x, 18 Nov 2026 (rep -4, trust 5/100, flagged author — lowest-credibility poster in the thread).
- **What the check actually detects:** on Intel, a guest can RDMSR the VMX capability MSRs (0x480 = IA32_VMX_BASIC … 0x48F+, range extends to 0x493 per Blindage), IA32_FEATURE_CONTROL (0x3A), IA32_VMX_MISC (0x485), IA32_VMX_CR0_FIXED0 (0x486). These are readable in ring 0 on any VT-x-capable CPU **regardless of CR4.VMXE** and regardless of whether a hypervisor is loaded. The detection is a **coherence check**: a hypervisor that *fakes* CPUID or feature state but leaves the VMX MSRs native (or vice-versa) exposes the inconsistency. Blindage (2026-05-02): "A hypervisor that virtualizes MSRs must also virtualize the VMX capability MSRs (0x480–0x493) to maintain coherence. If IA32_VMX_BASIC reports revision ID X but the actual VMCS in use has revision Y, the discrepancy exposes the hypervisor" — i.e., the failure mode is *inconsistent virtualization*, not *leaving them native*. vectless (post #4877497, rep 22517) frames it the same way: hook RDMSR on them "if you want to be ultra undetected" — an option for HVs that virtualize other state.
- **Verdict for us: PASS.** We fake *nothing*: CPUID is native-passthrough, VMX MSRs are untrapped (RDMSR executes against real hardware), CR4.VMXE is read-shadowed clear while GUEST_CR4 carries it. A guest reading 0x480–0x48F or 0x3A gets exactly the bare-metal values, which is the *coherent* answer for "no hypervisor". WRMSR probes to 0x3A also behave natively (locked → #GP). Note the one real sub-risk: **never** return a VMCS revision from a *faked* 0x480 that differs from the VMCSes actually in flight — we don't fake it, so N/A.
- **Corrections to the claim:** the "0x485/486" mention is redundant (they're inside 0x480–0x48F); the real Intel-side "more readable state than SVM" leaks are elsewhere — LBR (§7), PT (§7), and the unconditional VMX-instruction exits (§3.10).

### Claim 2 — "Boot bare metal from UEFI instead of running as a guest under Windows"

- **Source:** same post #4866699 (low-credibility).
- **What it actually buys:** removes loader artifacts (manual-mapped driver, exploited-driver chain, pool allocations, MmPfnDatabase entries, executable memory outside any module — papasuffix's whole thread 764732 is about eliminating these as a *type-2*). Aquatius (post #4867798, rep 2992) explicitly counters: "Someone above mentioned launching from UEFI. That removes launch artifacts, **but it does not make the hypervisor invisible**." icebp (post #4868983) notes the UEFI approach's own artifact: truncating e820/memory vs what DIMMs/SMBIOS advertise.
- **Verdict for us: mixed → FAIL on artifacts is fixable without UEFI.** We load at runtime via EneIo/physmeme. EAC's module snapshot refreshes ~every second, walks PsLoadedModuleResource/PiDDB, does big-pool inventory and pool-tag queries (772181 §3). The *image pages* are EPT-hidden, but the **allocations** (VMCS per core, EPT hierarchy, host stacks) are still in kernel bookkeeping. Fix list in §10. A UEFI port buys artifact-free loading at the cost of e820-vs-SMBIOS coherence work and losing the ability to load/unload per-session; hyper-reV evidence (709634, index excerpts) shows UEFI-based HVs are still caught by timing anyway ("two detection risks after looking at the code — UEFI memory map analysis to reveal hidden hypervisor regions — RDTSC-based timing checks to detect EPT page swaps", page 7 post 4557474, 2026).

### Claim 3 — "keep exits rare with TSC offsetting, and clear the CPUID hypervisor bit"

- **Source:** same post #4866699; independently corroborated by papasuffix (post #4874670, 23 Nov 2026, rep 11687): TSC Ratio ≠ 1.0 on SVM is a giveaway; and by the whole timing discussion (§4).
- **What it actually detects:** per-exit overhead measured through the guest TSC (defeatable by TSC offsetting — obby1234, 762004 post #4746058: "for EAC you just can do TSC offseting method like in ophion or in apex kvm") *vs.* progress measured on another logical processor (TSC offsetting does nothing — §4). "Clear the CPUID hypervisor bit" is necessary but nowhere near sufficient (EAC "continues probing anyway" past a clear bit — 772181 post 4806980).
- **Verdict: PASS on the letter of the claim** (our exits: CPUID, VMCALL, RDMSR 0x10/0xE7/0xE8, EPT violations on 3 hooked regions only; RDTSC/RDTSCP/CR3/interrupts/NMI all non-exiting). **FAIL on the spirit** — "rare exits" does not survive cross-core measurement; see §4.

### Claim 4 — "U can Test with hvdetecc not after" (i.e., test with hvdetecc, before you go into a game, not after you're banned)

- **Source:** same post #4866699. "hvdetecc" appears exactly **once** in the indexed UC corpus (this thread) — it is not a UC project; it's an external GitHub tool.
- **What it is:** **github.com/can1357/hvdetecc** — "Collection of hypervisor detections", by Can Bölük (can1357), created 2024-09-24, MIT, C++ kernel driver, 3 commits, 322 stars. Full breakdown in §5.
- **Verdict for us: actionable.** Run it locally before/after loading our HV and diff the detection set. Build instructions in §5.

### Claim 5 — "keep your timings under 300, otherwise you will most likely have a relatively bad time"

- **Source:** post #4867798, Aquatius, 19 Nov 2026 (rep 2992 — credible poster, but **units unspecified**).
- **What "300" is:** Aquatius never says. The verifiable numbers in the ecosystem:
  - VMAware technique-score thresholds: 150 = detected (default), **300 = detected with `VM::HIGH_THRESHOLD`** (vmaware.hpp: `threshold_score = 150; high_threshold_score = 300`) — a *score*, not a timing value.
  - VMAware TIMER ratio thresholds: 2.5 (default Intel), 17.5 (Intel under Hyper-V), 45.0 (non-Intel under Hyper-V) — 762004 post #4738372. TIMER alone contributes 150 points, enough to trip the default 150 threshold on its own — "under 300" in score terms means "don't let TIMER fire".
  - peyyix (775827 post #4824001, 8 Oct 2026, rep -146): VMAware 1/84 with only timing failing, "my score is between 900–950" — a raw timer metric in the hundreds-to-thousands range (units undefined in the thread; users on AMD with CPUID passthrough show debug values like "RDTSC -> 389, QIT -> 409, VMEXIT latency -> 148", post #4827312).
  - hvdetecc `vm.tscMsrEmulFail`: RDMSR(0x10)-vs-RDTSC delta **> 1500 cycles** = detected.
  - Blindage: bare-metal CPUID ≈ **80–200 cycles**; virtualized ≈ 1000–5000 even with TSC compensation.
  - Best reading: keep measured instruction/exit latency in the bare-metal noise band (~sub-300 cycles is the strictest reading; ~sub-300 *score* is the looser one). Either way the engineering goal is identical: **exit round-trip cost as close to the bare-metal cost of the instruction as possible.**
- **Verdict for us: measurable goal, UNKNOWN status.** We must measure our CPUID and RDMSR(0x10) exit round-trips on the i7-11800H and drive them under the hvdetecc/VMAware thresholds. ApexCV (762004 post #4848387, 1 Nov 2026, rep 14877): a CPUID-exit cache patch ("study my intel patch, it's a 100% pass on VMAware v2.6.0 v2.7.0 v2.8.0 v2.8.1 v2.8.2"), with the caveat that it was tuned on an i5-6600K and "valid at least until 10th gen" and doesn't address LBR. abyzzar (post #4830834, 15 Oct 2026): achievable ratio "1.6–2.0 on intel but there are issues"; people stuck at 3–5 = topology/scheduling problems, not handler code.

### Claim 6 — "Intel leaves far more readable state than SVM. Your VM semantics, CR/MSR behavior, AP startup, EPT invalidation, timing, interrupt handling, and teardown paths all need to be correct"

- **Source:** composites: lukiuz0x post #4866699 ("Intel leaves far more readable state than SVM") + Aquatius post #4867798 (the correctness list). Both 18–19 Nov 2026.
- **Corroboration (high-cred):** papasuffix post #4874670 (23 Nov, rep 11687): SVM leaks via VM_CR/VM_HSAVE_PA/TSC-Ratio MSRs and SVM-instruction fault semantics, **but Intel is "lucky in regards to MTF and EPT, supporting X-only nested perms is a massive advantage"** for SLAT cloaks — and flags **LBR virtualization** as an Intel-side leak. vectless post #4877497 (24 Nov, rep 22517): type-2 vs type-1 performance gap is scheduling/IRQ/memory-management, not exit cost. ecco271k post #4867705 is a joke ("take it up with Intel's vt-x department"), don't cite it as a claim.
- **What it means for EAC specifically:** the EAC/EOS probe set (§3) is precisely a "state coherence" battery — VMREAD fault semantics, TF/BTF/MOV-SS, exception delivery, MSR sweep fault behavior, CR3 experiments, interrupt masking. A passthrough HV with an empty exception bitmap passes most of it by construction; a hooking HV passes only if every emulated path is architecturally exact.
- **Verdict: this is the correct framing.** Our per-vector verdicts are the scorecard in §0.

---

## 2. What EAC (EOS driver) actually does — the authoritative list

Thread: https://www.unknowncheats.me/forum/anti-cheat-research/772181-inside-eac-eos-driver-hardware-identity-collection-kernel-telemetry-cpu-probes.html — "Inside EAC/EOS driver: hardware identity collection, kernel telemetry and CPU probes", lauralex, 15 Sep 2026 (revised 22 Sep). Analysis target: root `eos.sys` SHA-256 `020d5da6b881408ced33be09b92dc45e12e641b8b3c91f3a327429e5027fef74`, emulated in the KEVLAR sandbox (30 virtual minutes of steady state). **Caveat repeated by the author:** the EAC logic is a reconstruction under emulation; "any claim about EAC's exact thresholds or current implementation should be tied to a specific analyzed build."

Section 12 of the writeup ("Anti-virtualization and hypervisor checks", post #4806980, 22 Sep 2026) enumerates the full probe list (confirmed verbatim from the thread's code blocks, post #4806985):

```
Hypervisor CPUID leaves
Windows hypervisor query
CPUID timing with baseline
TF/BTF exception placement
MOV SS interaction
Synthetic MSR sweep
VMREAD
Debug-register access
Architectural exception probes
RTM execution probes
Mapped-return probes
PMU sampling
XCR access
RDTSC
Processor Trace
CR3 read/reload blocks
Alternate page-table-root experiment
APIC performance-interrupt masking
Cross-processor IPI execution and progress measurement
Persistent-thread-state acquisition
```

22,527 CPU/exception records were re-selected and verified against the source stream. Per-probe detail (all from post #4806980 unless noted):

1. **Hypervisor CPUID leaves** — EOS queries them; "Leaf 1 in the timing loop returns ECX 0x7FFAFBFF, with hypervisor-present bit 31 clear. **EOS continues probing anyway**." → clearing the bit is necessary, not sufficient. Native passthrough satisfies everything. **PASS.**
2. **Windows hypervisor query** — boot trust/virtualization context query; delivered state includes DMA-guard state, Isolated-user-mode state, **Enlightenment information** (post #4806985 identity-list code block). We hide from CPUID, no Hyper-V on the machine → answers are the true "none" values. **PASS.**
3. **CPUID timing against a baseline** — timing function at RVA 0x179CDC; "the code really performs the comparison experiment" (baseline vs observed; the 150-tick deltas in the writeup are the KEVLAR clock model's minimums, not EAC constants). Per 762004 (obby1234 post #4738372 + lolz5465az post #4743846): the *reconstructed* routine is two fixed 100-iteration loops (RDTSC-bracketed CPUID vs RDTSC-only baseline, IRQL raised), but **EAC's real timing is more sophisticated — randomized RDTSC counts (hundreds to tens of thousands) and the actual timing code is virtualized**. TSC-offset charging defeats the fixed-loop form (obby1234: ApexKVM/Ophion-style offsetting works against EAC); randomized counts demand the charge track *actual* overhead. **PASS w/ caveat → UNKNOWN on the randomized variant.**
4. **TF/BTF exception placement / MOV SS interaction** — TF mask 0x100 tested with IA32_DEBUGCTL (MSR 0x1D9) values 0 and 2 (BTF). ApexCV (post #4801078, 16 Sep 2026, rep 14877): "EAC already implements some stuff that is in VGK namely the MSR 0x1D9 BTF flag… the BTF functionality is actually being tested in EAC." Our design doesn't intercept exceptions, MOV SS, or MSR 0x1D9 → all native. **PASS** (handler must not disturb VMCS interruptibility/pending-debug state — hardware maintains it if we inject nothing).
5. **Synthetic MSR sweep** — "All 256 indices reach: [probe]. Fault and success converge on the same result path, so RAX after a fault must not be read as valid MSR data." I.e. EAC sweeps MSR indices and checks **fault semantics**: RDMSR on a nonexistent MSR must #GP, and the result path must not treat post-fault RAX as data. Untrapped → hardware faults natively. **PASS.**
6. **VMREAD probe** — "Normal completion would encode: […]. C317 instead records **VMX inactive, no current VMCS and architectural #UD** before reaching the EOS handler." On bare metal, VMREAD with VMX inactive → #UD. VMX instructions (VMREAD/VMWRITE/VMCLEAR/VMPTRLD/VMPTRST/VMLAUNCH/VMRESUME/VMXOFF/VMXON) **unconditionally VM-exit when executed in VMX non-root**. A hypervisor that doesn't inject the architecturally-correct exception here is caught (or crashes). **UNKNOWN — verify our handler injects #UD for the VMX-instruction exits and #GP for VMXON (guest CR4.VMXE reads clear → bare metal gives #GP for VMXON with VMXE=0).** VMCALL from EAC's context: bare-metal Windows → #UD; our VMCALL hypercall channel must distinguish "us" from "not us" and inject #UD for strangers.
7. **Debug-register access** — DR reads/writes present; 310 exception raises / 310 handler observations. Historical note (628562, 2024): the EAC "freeze" on hypervisors was a HW breakpoint on `KiDispatchException` causing an RIP loop — with empty exception bitmap and no MOV-DR exiting, all native. **PASS.**
8. **CR3 read/reload blocks** — same-value CR3 reloads are in the image; "the recovered local flow doesn't show a repeated timed CR3 loop." CR3 load/store exiting OFF in our design → native. **PASS.**
9. **Alternate page-table-root experiment** (posts #4802603 17 Sep + #4806980 22 Sep) — described in §6 below (this is the INVLPG/page-split vector). Central probe body (CPUID at 0x35FB6C + two RDTSC sites) **was not executed** in the captured lifecycle (666 CPUID events, none at that address) — evidence is original-code reconstruction + synthetic fragment tests, "no final hypervisor verdict or timing comparison has been recovered from this path." So: the capability exists in the binary; live use unproven. **PASS→UNKNOWN.**
10. **APIC performance-interrupt masking** — before the probe EOS masks the local APIC PMI (xAPIC offset 0x340 / x2APIC MSR 0x834 = IA32_X2APIC_LVT_PMI, bit 16) and restores after; NMI-storm remains a hypothesis (no generator found; 574 MSR events, no 0x830/0x834 accesses in the capture). Our MSR bitmap traps only 0x10/0xE7/0xE8 → 0x834 is native. **PASS.**
11. **PMU sampling** — programs PMU, retains samples; a related block reads IA32_FEATURE_CONTROL between reset and RDPMC (value overwritten by the counter read). RDPMC doesn't exit in our design (no RDPMC exiting control) → native counters. **PASS**, except APERF/MPERF emulation coherence (§0 #20).
12. **Processor Trace** — "EOS requests: [PT setup]. Decoded, that requests tracing with OS, ToPA and BranchEn enabled; user-mode tracing is not selected." See §7 for why this matters to us. **RISK.**
13. **Cross-processor IPI execution and progress measurement** — the code blocks (post #4806985) name `KeIpiGenericCall` and `KeCapturePersistentThreadState`; the probe-list block calls it "cross-processor IPI execution and progress measurement". This is the cross-core timing family (§4). **FAIL (architectural) — see §4.**
14. **RTM / XCR / RDTSC / mapped-return probes** — none of these exit under our configuration → native semantics. **PASS.**

Also from §3/§4 of the writeup (identity/telemetry — affects our EPT-hook choices):
- **Module snapshot every ~1 second** (query, resize on STATUS_INFO_LENGTH_MISMATCH, publish, retire) + PiDDBLock acquisition + populated PiDDB walk + **big-pool inventory + pool-tag information** + loader SectionPointer/backing-FILE_OBJECT inspection + image-load callbacks. → our runtime-loaded HV's allocations are enumerated even though the image is EPT-hidden. **FAIL (artifacts).**
- **SMBIOS from two separate paths** — firmware-table source (nonzero UUID) and registry source (all-zero UUID in the capture) are tracked as separate evidence sources; plus disk serial from ATA pass-through **and** cached STORAGE_DEVICE_DESCRIPTOR compared ("a consistency check between the pass-through data and cached storage state is the obvious reading"). → cross-source consistency is an explicit EOS behavior. Our SMBIOS physical-table shadow without a matching registry patch is a mismatch of exactly this kind. **FAIL.**
- Driver-name searches: "targeted presence searches" for virtualization software and debugging/inspection tools; a 10+ pass driver-name scan with ~4,674 RtlCompareString calls (Blindage's case study of the same class of scanners) blacklists VBoxGuest.sys, VBoxVideo.sys, vm3dmp.sys, prl_kmdd.sys, HyperVideo.sys, vrd.sys, viostor.sys, vioscsi.sys, Dbgv.sys, PROCMON23.sys, dbk64.sys. None of these exist on our box. **PASS.**
- 21 TPM submissions via Tbsip_Submit_Command (EK public, restricted-decryption + restricted-signing areas, Names verified SHA-256) — TPM identity is out of scope here but is "the main challenge" per abyzzar (775827 post #4824647, 9 Oct 2026).

**Reality check on how much EAC actually cares (2026):** m3tal_dragon (762004 post #4739588, 13 Jul 2026, rep 8767): "EAC doesn't give a rat's [ass] about virtualization anymore… they actually want it due to VBS and/or IOMMU… timings aren't really used anymore for detection or flagging due to the wide-spread usage of Hyper-V" (because every HVCI/VBS machine looks virtualized). hitome55 (779291 post #4847664, 1 Nov 2026, rep 1959): "as of right now it is very easy to just enable hyperv and be done… anticheats purposefully making timing checks super lax when hyperv is enabled… **At least for EAC/VGK you will be fine. ive been doing it on intel for over a year with no bans in either.**" xSquad (772181 post #4800709, 16 Sep 2026, rep 15558): EAC is doing the same TPM work for Rust and Fortnite. Counterweight: obby1234 (762004 post #4739599): EAC's TSC-offsetting bypass "will not work in the further next update when they know the tsc offseting still detectable. its just a matter of time." And ExFreePool (772181 post #4808207, 23 Sep 2026): "ive done alot of changes to my hypervisor from ur posts and now its very seemless and perfect for EAC… just had detection vectors what ur posts helped me get rid off" — i.e. the probe set above is treated by practitioners as real EAC detection vectors.

---

## 3. Timing detection — the full picture

### 3.1 The classes (762004, obby1234 post #4738372, 12 Jul 2026 — the definitive UC writeup)

- **RDTSC, CPUID, RDTSC** — single-core, virtualizable clock → **TSC offsetting defeats it**. EAC's reconstructed check is this class: raise IRQL, measure CPUID with RDTSC, measure an RDTSC-only baseline, compare accumulated values (two fixed 100-iteration loops). "EAC also has own timing check… can be bypassed easily through offsetting the tsc, like in apexkvm did" (obby1234 post #4739582).
- **EAC's actual check (lolz5465az, post #4743846, 17 Jul 2026, rep 21109 — legend):** the fixed-loop function exists but "it is not the one they actually use for their main timing measurements. They rely on different (**virtualized**) functions instead… their actual timing checks are more sophisticated: they perform a **random number of RDTSC calls (ranging from a few hundred up to tens of thousands)** rather than using a certain fixed amount."
- **Mevasik (post #4746774, 20 Jul 2026, rep 3502):** "EAC used atomic instructions to change a variable, execute cpuid, and change the variable again. Something like **XCHG CPUID XCHG**. And if I'm not mistaken, this was done quite often." (A cross-instruction atomic+exit pattern, not plain RDTSC pairs.)
- **Cross-core shared counter** — a counter thread on a *different logical processor* increments a shared value; a trigger thread measures how many increments occur while executing CPUID. "Changing the measured logical processor's virtual TSC does not directly change a counter being updated by another logical processor" (obby1234). synqueue (775827 post #4824346, 9 Oct 2026, rep 418): "there is 0 way to bypass the current vmaware timing check on intel without using 2 hypervisors at once, this is just the reality of intel hardware." Mevasik (post #4827065, 11 Oct 2026, rep 3502): "It is simply impossible to fully compensate for timings on intel unless you **suspend the entire CPU for the duration of VMEXIT execution**."
- **TSC vs other clocks** — RDTSCP-around-intercept, TSC vs HPET/ACPI-PM timer, cross-core TSC sync. Vanguard-class RDMSR(0x10) trick (obby1234 post #4739582, quoting autovirt discord): "by only spoofing rdtsc you can simply rdmsr(0x10) which reveals the true TSC and it will not match rdtsc since rdtsc just reads the tsc." → **our design already handles this** (RDMSR(0x10) trapped, emulated coherently with the offset). hvdetecc's version: `vm.tscMsrEmulFail`, delta > **1500 cycles**.

### 3.2 VMAware's TIMER (the proxy everyone tests against)

From obby1234's source-backed breakdown (762004 post #4738372, VMAware 2.7.x `src/vmaware.hpp`, Windows x86 `VM::TIMER`):
- Counter thread + trigger thread, placed on different logical processors (avoids SMT siblings, same NUMA node; randomized trigger among valid candidates; refuses to run without ≥2 usable LPs).
- Reference = one SERIALIZE (if CPUID reports it) else **eight LFENCEs**; test op = CPUID leaf 0.
- 30,000–70,000 randomized samples/batch; SleepEx(0), ABOVE_NORMAL_PRIORITY, THREAD_PRIORITY_HIGHEST, VirtualLock attempt, 12M-iteration warm-up; variable arithmetic (64–2111 rounds) between samples; 3 trials; sorted, **lowest+highest quarters discarded, middle half averaged**; keeps lowest CPUID latency and lowest reference latency *independently* (they can come from different trials); ratio = selected CPUID / selected reference.
- **Thresholds: 2.5 default (Intel), 17.5 Intel-under-Hyper-V, 45.0 non-Intel-under-Hyper-V** (`util::hyper_x()` decides, not just CPUID bit 31). Also flags selected latencies **> 2000** or **== 1** (IPI-interference heuristic).
- Values are **software-counter ticks, not CPU cycles**.

Evolution (VMAware GitHub releases, NotRequiem/VMAware):
- **2.6.0:** latency thresholds from 100k+ tests, gap-based clustering, "new check capable of detecting every RDTSC/RDTSCP patch by cross-referencing kernel interrupt timers vs. TSC scaling."
- **2.7.0** (2026-04-05): "Bypassing by only using one hypervisor (having less than 2.5 threshold) is now considered **impossible** without attacking the detector code itself… Bypassing on Intel will only be possible on modern hardware using **two hypervisors at once**: L1 legitimate Hyper-V, L0 with static CPUID caching, security mitigations off, MBEC, not forwarding CPUID to L1."
- **2.8.0** (2026-07-06): accuracy +517%; immune to interrupt-based pausing (hardware ASRL of measurement); added HYPER_X (nested-in-Hyper-V detection), TPM, SINGLE_STEP, EIP_OVERFLOW, INTERRUPT_SHADOW, SVM_EXCEPTIONS.
- **2.8.1** (2026-08-09): fixed TIMER false flags, "reduced score to 45 and removed CPUID timing checks from running under Hyper-V."
- **2.8.2:** "EPT/NPT vmexit timing checks in VM::TIMER: they were not testing true nested vmexit (reflection) latency… The ratios are still experimental, so **by caching and optimizing specific leaf paths, a hypervisor could make it below the adjusted threshold for this release**. Timing thresholds were relaxed… **Optimized Intel hypervisors have a greater chance of bypassing**." Planned: exception-delivery timing of #AC and #DB ("exception bitmaps determined by dumping VMCB/VMCS structures across several systems running HVCI").

**Contradiction to resolve by testing, not by argument:** synqueue/Mevasik/VMAware-2.8.0 say single-HV Intel timing is impossible; ApexCV (762004 post #4848387, 1 Nov 2026, rep 14877) has a public Intel patch passing VMAware 2.6.0–2.8.2 (i5-6600K, ≤10th gen, no LBR); abyzzar (post #4852130, 6 Nov 2026) confirms people reach instruction-timing ratio under 2.1 with it; R3QUAL1X (770515 post #4790254, 4 Sep 2026) reached 0/85 on KVM with **guest-CPU-0 affinity pinning** alone (VMAware's own placement logic being the weak point); ApexCV (post #4790263): VMAware 2.8.1 false-positives the timing test on **bare-metal AMD** — "you should test VMAware for false positives instead of just considering it 'the truth'."

### 3.3 Cross-core / IPI in EAC specifically

obby1234 (post #4746058, 19 Jul 2026): "the cross-core counter technique is a separate timing method, **this isnt being used by EAC yet**." But the Sept 2026 EOS probe list includes "**Cross-processor IPI execution and progress measurement**" with `KeIpiGenericCall`/`KeCapturePersistentThreadState` code blocks (772181 post #4806985), and imalechskid (762004 post #4745425, 18 Jul 2026, rep 880) alludes to a "per core dispatch where the cores are invoking cpuid across a flag while a 'leader' core waits for the other cores to complete" as a real EAC-side design he was trying to defeat. Read: by autumn 2026 EOS has IPI-based cross-processor progress measurement in the driver. **This is the vector our TSC budget cannot touch** — the leader's wall-clock observation of worker completion time includes our real exit cost.

**Mitigations (in order of practicality):**
1. **Minimize the exit itself.** VMAware 2.7.0's own recipe: static CPUID caching (cache results keyed by leaf/subleaf, exit only on cache miss), dispatch table in the entry path (ApexCV: ~700 → 500–600 cycles), mitigations off, MBEC. Note 775827 hitome55 (post #4824246, 9 Oct 2026, rep 1959): "only way to do it on intel that i know of is to optimize your hypervisor + cache cpuid + fix rdstc timing."
2. **Attack the checker:** hitome55 (same post): "or directly patch the anticheat function responsible for the timing checks, which is the easiest way; especially if you have implemented any form of slat hooking (ept for intel) as you can directly patch the function and have any reads there show the original function/bytes." Our EPT hook infrastructure can do exactly this (execute-view patch on EAC's timing routine, read-view original) — with the §6 caveats about split-view detection.
3. **Nest under Hyper-V** (VMAware threshold 17.5, EAC "super lax when hyperv is enabled" — hitome55 779291 post #4847664). Costs: qwnd1 (post #4847082, 31 Oct 2026, rep 7329): nested exit path L2→L0→L1 is worse, Hyper-V exposes nested bits, feature-exposure differences are detectable; hitome55 counters that ACs compensate for the Hyper-V baseline and it nets out positive. On our machine Hyper-V is currently OFF — this is a strategic choice, not a quick fix.

### 3.4 Our TSC budget analysis

- The 25M cycles/sec/core charge cap bounds cross-clock drift: at 3.9 GHz reference that's ≤0.64%/sec of TSC-vs-HPET/QPC/InterruptTime divergence *if fully consumed* — under checkhv_um's ±10% (KUSER_SHARED_DATA.InterruptTime) and ±5% (crystal-clock) thresholds, and VMAware CLOCK-class checks. Good design margin, but it also caps how much overhead we can hide: sustained CPUID-heavy workloads that exceed 25M cycles/sec of real exit cost will leak the difference into measured timing.
- The charge must equal *measured* per-exit overhead (rdtsc-pair before/after in the handler, or cycle-accurate fixed cost calibrated per CPU), because EAC's real checks use randomized RDTSC counts — a constant charge is detectable as drift between low-count and high-count runs.
- RDTSC/RDTSCP don't exit; RDMSR(0x10) is trapped and coherent — correct against the Vanguard-class check, but the RDMSR(0x10) round-trip must stay **< 1500 cycles** (hvdetecc) which is tight for a full VM-exit+entry (~1000+ cycles on many CPUs). Lean, assembly-level fast path for the 0x10 emulation, dispatched from the MSR-bitmap exit before any generic save/restore.

---

## 4. hvdetecc — what it is, what it checks, how to run it locally

**Repo:** https://github.com/can1357/hvdetecc (Can Bölük / can1357). Created 2024-09-24, MIT, C++, 3 commits, 322 stars, 29 forks. One UC mention total (782008 post #4866699, 18 Nov 2026): "U can Test with hvdetecc not after."

**README (key features):** processor behavior tests, PMC-based anomaly detection, memory/TLB discrepancy checks, **timing analysis across multiple time sources (plus side-channels like DRAM power utilization and software clocks) to reveal VMEXIT virtualization overhead**, MSR behavior tests, interrupt handling tests, and Type-1 hypervisor detection via SMBIOS/ACPI/PCI.

**Files:** `main.cpp` (thin entry), `hypervisor_detection.cpp` (the battery), `environment.cpp` (Windows integrity), `benchmark.hpp` (multi-clock), `hwid.cpp`, `os.cpp`, `interrupt_guard.hpp`, `upause.hpp`, `hwid/`.

**Full check list** (from source analysis by Blindage Research, 2026-05-02, https://blindage.group/research/hypervisors-slat-ept-npt/ — treat the table as second-hand transcription of the source; verify in code when building):

| Check | What it flags | Our design |
|---|---|---|
| `vm.hvFlagSet` | CPUID.1.ECX bit 31 | PASS (native clear) |
| `vm.vmwareIo` | VMware backdoor port 0x5658 | PASS |
| `vm.smiSuppressed` | PMU `smi_received` count doesn't increase after port 0xB2 writes (random 1–8) | PASS (no SMM interception) |
| `vm.strEmulFail` / `vm.sldtEmulFail` | STR/SLDT emulation inconsistencies | PASS (native) |
| `vm.dbSuppressed` | #DB not delivered (DR0 write, Dr7, INT2, count deliveries) | PASS (no exception interception) |
| `vm.turboSuppressed` | IA32_MISC_ENABLE bit 38 write doesn't stick | PASS (untrapped) |
| `vm.pmcMsrMismatch` / `vm.rdpmcMismatch` / `vm.pmcDead` | PMC write/readback/rdpmc/counter-increment disagree | PASS (PMU native) |
| `vm.pebsSuppressed` | PEBS enable bit not retained | PASS |
| `vm.xgetbvEmulFail` | XGETBV with high bits trashed doesn't mask | PASS (native) |
| `vm.xsetbvLeafEmulFail` | XSETBV with invalid ECX doesn't fault | PASS |
| `vm.smswEmulFail` | SMSW ≠ CR0 | PASS (CR0 untouched) |
| `vm.cpuidEcxSuppressed` | CPUID 0xD.0 and 0xD.1 identical (ECX ignored) | PASS (native CPUID) |
| `vm.lbrSuppressed` | LBR enable bit not retained | PASS on the bit — **but the LBR *content* leak is ours to fix (§7)** |
| `vm.btsOsFault` / `vm.btfSuppressed` | BTS OS-bit fault / BTF+TF interaction | PASS |
| `vm.ptSuppressed` | Intel PT TraceEn bit discarded | PASS on the bit — **PT *content* leak is ours to fix (§7)** |
| `vm.msrDefaultInvalid` | RDMSR on invalid MSR doesn't #GP | PASS (untrapped → hardware) |
| `vm.hvMsrs` | Reads of 0x4B564D01 / 0x40000000 don't #GP (VMware/HV synthetic MSRs present) | PASS (they don't exist on this HW → #GP) |
| `vm.tscMsrEmulFail` | **TSC MSR (0x10) delta > 1500 cycles** vs RDTSC | **AT RISK** — RDMSR(0x10) round-trip must be lean |
| `vm.hiddenClocks` | MPERF or APERF missing | PASS on presence — **emulated values must be coherent (§0 #20)** |
| `vm.tscWarped` | TSC_ADJUST write makes TSC regress | PASS (untrapped) |
| `vm.eferNxDiscard` | EFER.NX disable + execute NX page should fault | PASS |
| `pg.noPgBoot` | PatchGuard context never ran (context pointer NULL in ntoskrnl .data) | PASS (PatchGuard alive on this system) |
| `img.patch.*` | Loaded-module on-disk vs in-memory checksum/hash mismatch | PASS for our image (manual-mapped, **not in the module list**) — but see allocation artifacts (§10) |
| `img.dispatchHijacked.*` | \Driver MajorFunction entries whose PTE/page-table index lands outside kernel space | **PASS for EPT hooks** (EPT hooks don't move the pointer) — catches pointer-redirect hooks, not ours |
| `hal.hook.*` | HalDispatchTable (0xA8/20 entries) / HalPrivateDispatchTable (0x300/95 entries) non-kernel targets | PASS (untouched) |

**Benchmark (benchmark.hpp):** measures instruction execution time simultaneously across **seven clocks** — TSC, MPERF, APERF, PPERF, fixed PMC0 (instructions), PMC1 (core cycles), PMC2 (ref cycles), plus HPET, multi-processor clock, TLB persistence, DRAM/package energy. "Any hypervisor that virtualizes TSC but leaves one of these other counters unvirtualized creates a timing discrepancy. The ratio of MPERF:APERF reveals actual P-state residency; if it disagrees with TSC-derived timing, the hypervisor is manipulating TSC. HPET vs TSC divergence over long intervals cannot be explained by interrupt jitter."

**Environment/entry behavior worth copying:** runs at IRQL 2 (DPC) for steadier timing; `entry_point()` zeroes the ETW Threat-Intelligence provider registration handle and `perf::global_group_mask` so its own probing isn't noisy/observable.

**Running it locally (documented so we can do it):**
1. `git clone https://github.com/can1357/hvdetecc` — note `main.cpp` includes `mcrt/interface.hpp`, `sdk/obp/api.hpp`, `sdk/etw/api.hpp`, `sdk/perf/api.hpp` — **can1357's private driver SDK is not in this repo**; pull it from his other repos/ forks (check the repo's forks for one with vendored deps, or substitute the includes). WDK + MSVC required.
2. Build as a kernel driver, test-sign (`bcdedit /set testsigning on` on a snapshot/test boot — do NOT do this on the live EAC machine), load via `sc create` / OSR Driver Loader.
3. Output goes through the framework's console/DbgPrint path (`os.cpp`) — capture with DebugView or WinDbg (`ed Kd_DEFAULT_Mask 0xf`).
4. **Procedure:** run once with our HV unloaded (baseline — expect all clean on the i7-11800H), run again with the HV loaded and the EPT hooks armed, diff the detection dictionaries. Anything that flips is a real vector on *our* silicon. That is the entire meaning of "test with hvdetecc not after": iterate against the detector offline instead of discovering the vectors via EAC's ban queue.

---

## 5. VMAware — the checks that matter for a VT-x HV hiding under Windows

Repo: https://github.com/NotRequiem/VMAware (formerly kernelwernel/VMAware; the task's github.com/notrequiem/vmaware resolves here). ~90 techniques, scoring: each detection adds 0–150 points; **≥150 total = VM; ≥300 = VM with HIGH_THRESHOLD** (this is where "300" appears in the source). Relevant Windows/x86 techniques and our status:

| Technique | Score | Method | Ours |
|---|---|---|---|
| `TIMER` | 150 | cross-core software counter vs SERIALIZE/8×LFENCE, 3 trials, trimmed stats (§3.2) | **FAIL→UNKNOWN** (the one real threat; 2.8.2 relaxed) |
| `HYPERVISOR_BIT` / `VMID` / `HYPERVISOR_STR` | 100 | CPUID leaf 1 bit 31 / 0x40000000 vendor / signature | PASS (native) |
| `CPU_BRAND` / `CPUID_SIGNATURE` / `BOCHS_CPU` / `KGT_SIGNATURE` | 80–95 | brand string, APIC-ID ABA (leaves 0xB/0x1F/0xB), Bochs quirks, "EVMMEVMMEVMM" | PASS (native CPUID) |
| `THREAD_MISMATCH` / `THREAD_COUNT` | 35–50 | CPUID threads vs CPU-model DB; ≤2 threads | PASS (real 8C/16T) |
| `HYPERVISOR_QUERY` | 100 | NtQuerySystemInformation(SystemHypervisorDetailInformation) | PASS (no Hyper-V → empty) |
| `TRAP` / `UD` / `BLOCKSTEP` | 100 | TF delivery via __try/__except, UD2, interruptibility restore | PASS (native exceptions) |
| `SINGLE_STEP` (2.8.0) | 100 | TF via PUSHFQ/POPFQ + vmexiting instruction; expects #DB immediately, else fallthrough to 0xC7 0xB2 → #UD | PASS (native; don't clobber interruptibility) |
| `INTERRUPT_SHADOW` (2.8.0) | 100 | PUSHF TF + MOV SS before vmexit; #DB must be suppressed during shadow, fire after | PASS (MOV SS native) |
| `EIP_OVERFLOW` (2.8.0) | 100 | compat-mode IRETQ + CPUID at 0xFFFFFFFE; RIP must wrap to 0 | PASS (no emulation) |
| `DBVM_HYPERCALL` | 150 | Dark Byte VM CPUID hypercall interface | PASS (native) |
| `CPU_HEURISTIC` | 90 | CPUID leaf genuineness analysis | PASS |
| `CLOCK` / `SYSTEM_REGISTERS` | 45–50 | bare-metal must-have timers (PIT, HPET PNP0103); STR/SLDT/LAR | PASS (real HW) |
| `FIRMWARE` / `ACPI_SIGNATURE` / `NVRAM` / `EDID` / `SMBIOS_VM_BIT`(Linux) | 50–100 | firmware tables, ACPI sigs, EDID | PASS on real firmware — **our SMBIOS shadow must stay VM-signature-free and source-consistent (§6.3)** |
| `DRIVERS` / `HANDLES` / `MUTEX` / `DLL` / `KERNEL_OBJECTS` | 100 | VM driver/device names | PASS (bare metal) |
| `MSR` (Windows) | 100 (admin) | AMD-SEV MSR 0xC0010131 | N/A on Intel |
| `TPM` (2.8.0) | — | measured-boot log analysis (OVMF SEC/PEI bounds, PCR0 CPU/GUID sanity) | PASS-ish (real TPM, real boot; our runtime HV doesn't touch measured boot) |
| `VMWARE_BACKDOOR` / `VPC_INVALID` / `VMWARE_STR` | 100 | port 0x5658, VPC illegal op, STR IDT base | PASS |
| `HYPER_X` (2.8.0) | — | hypervisor nested inside a Hyper-V partition | N/A (no Hyper-V here) |

**Beatable vs not (forum consensus, 770515/775827/779291):** everything except TIMER is "easy" for a passthrough HV under Windows on real hardware — that's why KVM-stealth users converge to 1/84-style results with only the timing row red (peyyix, 775827 post #4824001, 8 Oct 2026). TIMER is the gate; VMAware's own 2.8.2 notes concede an optimized Intel HV can dip below the relaxed threshold. hitome55 (779291 post #4846947, 31 Oct 2026): "**once you pass vmaware + swtpm-dtc then you are more than fine for EAC/Battleye class anticheats** (VGK has a few more detection vectors)."

---

## 6. EPT page-split detection via INVLPG — who does it, and our three hooks

### 6.1 The technique

Split-view EPT hooking: hook page's EPT entry maps the *shadow* page X-only (or read-only) while the original page stays mapped R/W — instruction fetches see the hook, data reads see the original. Detection approaches (Blindage, 2026-05-02; momo5502/ept-hook-detection; Bloodhound; ermsb-meme):
- **Timing:** execute-vs-read latency on the same address — `ept_hook_timing_check`: find a RET, measure 20 reads vs 20 alternating read+exec; `reads * 4 < execs` = hooked (each execute crossing a split view faults/swaps).
- **Write check:** overwrite 0xCC→0xC3; if execution still throws, EPT is re-mapping the view under you.
- **Thread check:** secondary thread as software clock (TSC-independent, cross-core).
- **VPGATHERQQ/Bloodhound:** probe accessibility without faulting; RET execution forces the violation.
- **ERMSB + DR0:** REP MOVSB bulk-read with a debug breakpoint — #DB must fire mid-copy on bare metal; suppressed/misordered #DB = EPT.
- **TLB pressure:** EPT/NPT raises page-walk cost >10x over TLB-hit latency (checkhv_um `CheckTLBEPTPressure`).

### 6.2 Which anti-cheats do it (forum evidence)

- **EAC (EOS): yes — the "alternate page-table-root experiment"** (772181 posts #4802603 17 Sep 2026 + #4806980 22 Sep 2026): "EOS saves the current CR3, copies and modifies paging entries, redirects selected page-table entries, executes **INVLPG**, constructs and loads an alternate CR3, executes **RDTSC, CPUID, SIDT and SGDT** while the altered mappings are active, then restores. This supports a translation/execution-consistency interpretation… The recovered local flow demonstrates that EOS can construct a **controlled translation inconsistency** and execute CPUID, SIDT and SGDT under that alternate root." (Central probe body not executed in the captured run — capability present, live use unproven.) The mechanics: EAC builds its own CR3 aliasing physical pages; INVLPG forces fresh walks; any environment whose second-level translation is not view-consistent (PTE-hooked *or* EPT-split) shows divergent behavior between the two translation paths. 764873 (per the earlier compiled report, July 2026) matches this as "PML4-copy + cleared system PML4 + forced VM-exit probe".
- **BattlEye: adjacent** — periodic IAT/.data import integrity checks since 2024 (alexanderyy, 769727 post #4785962, 30 Aug 2026, rep 7941: "Patching actual IAT or imports in the .data section does get you flagged"). Not EPT-specific, but same split-view principle: what executes must match what a data read sees.
- **Vanguard (VGK): timing + #GP/exception latency** (znob 775827 post #4824792: "The VGK timing check is [real]"; abyzzar post #4824823: "it's actually a big trap for intel only"; obby1234: VGK rdmsr(0x10) check). VMAware 2.8.2 plans #AC/#DB delivery-timing checks. No direct VGK INVLPG-split evidence in the corpus.
- **Hyper-reV community (Hyper-V hijacks):** "RDTSC-based timing checks to detect **EPT page swaps**" listed as a live detection risk (709634 page 7, post #4557474 — index excerpt, page not crawled); DanLesMans (770515 post #4809805, 25 Sep 2026): hyper-reV's EPT ghost pages + hypercall-key CPUID interception add measurable latency, "I believe these detection vectors are real things ACs check for". jajaymot (762004 post #4742240, 16 Jul 2026): "This extra overhead on CPUID is not really detectable. **The NPT heavy swapping is though.**"
- **Not "quad-check with CPUID calibration":** no UC evidence found for that exact phrasing. Closest verified analogs: VMAware's 3-trial selection + 8×LFENCE/SERIALIZE reference; hvdetecc's multi-clock benchmark. (Absence may be coverage — index is partial.)

### 6.3 Our three EPT hooks vs this evidence

1. **Own driver image, read-as-zero hiding.** Read view = zero page, execute view = real code. Any EAC data-read of those pages sees zeros — a page of zeros inside what the page tables claim is a valid allocation is itself an artifact, but the module list doesn't contain us (manual-mapped). Real exposure is the **allocation records** (big-pool inventory, pool tags, MmPfnDatabase) — §10. The read-as-zero view is also exactly what Bloodhound/ermsb-style probes look for *if pointed at our pages* — they find pages by scanning, and a zero-read page that executes is a bullseye. Preferred hardening (Hattie8491, 764732 post #4755451): keep a **physically contiguous carve-out remapped to a zero page**, so all HV memory hides behind one NPT/EPT region; or papasuffix's ghost-mapping (hijack a legit driver's PTEs to cover the HV .text/.data; EPT maps our physical pages back). Zeitz0 (post #4755506) warns a large read-as-zero contiguous region "doesn't add up" on a system claiming no virtualization — acceptable residual.
2. **Physical SMBIOS firmware-table shadow.** EOS acquires SMBIOS through **two separate paths** (firmware-table source and registry source) and tracks them as distinct evidence sources; it also cross-compares disk serial from pass-through vs cached descriptor (772181 §4). The registry copy was snapshotted from the *real* table at boot — before we loaded. Our shadow shows the fake; the registry shows the original → **mismatch of exactly the kind EOS compares for**. **Fix:** write the same spoofed values into `HKLM\HARDWARE\DESCRIPTION\System\BIOS` (and `...\SystemInformation`), and any kernel-cached copies, so all SMBIOS sources agree. (The get-SystemFirmwareTable path reads the physical table — that's what the shadow covers; the registry path is separate.)
3. **Driver dispatch routines (partmgr etc.), execute/read split.** The dispatch *pointer* is unchanged (EPT hooks don't move pointers), so hvdetecc's `img.dispatchHijacked` PXE-index check and BE's IAT/integrity pointer checks see nothing. The split must be **execute=hooked, read=original bytes** — then EAC's data-read integrity checks of driver .text see the original code and pass. If any of these hooks is read-as-zero instead, integrity scanning fails. Also keep the split **static** (no per-access view swapping) — swapping is what generates EPT-violation traffic and the "NPT heavy swapping" timing signature. The 2MB→4KB splits only affect walk cost for those few regions — under the 10x TLB-pressure heuristics on a 2MB-page identity map.

**The INVLPG/alternate-CR3 experiment vs us:** EAC's own CR3 switch executes natively (CR3 exiting off), INVLPG executes natively (INVLPG-exiting must be 0 — verify in secondary controls), SIDT/SGDT native (descriptor-table exiting off). EAC's alias pages are its own; our EPT hooks don't touch them, so both translation views of EAC's probe pages are consistent. Residual: if EAC ever aliases *our hooked physical pages* into its alternate root, the read view through the alias is the original (EPT read mapping applies per-GPA, so the alias GPA is a *different* GPA → unhooked → behavior differs from the original GPA's hooked view → detectable). Low probability with current EOS code (its probe buffers are its own); treat as UNKNOWN.

---

## 7. Host-state leaks: LBR, Intel PT, RSB, cache — the "Intel leaves more readable state" specifics

- **LBR (papasuffix, 782008 post #4874670, 23 Nov 2026, rep 11687):** "You also need to use things like **LBR virtualisation** for performance and also so that **host LBR doesn't leak through which could be another detection vector**." Guest sets IA32_DEBUGCTL.LBR=1 → the LBR stack records branches; when our exit handler runs in VMX root, *its* branches land in the LBR stack the guest can read (MSRs 0x680–0x6FF / LBR_FROM/TO). Reading the LBR stack after a CPUID burst reveals non-guest RIPs. **Fix:** trap IA32_DEBUGCTL + LBR stack MSRs (or clear the LBR enable/stack on VM exit and restore on entry); ApexCV notes the public Intel timing patches don't cover LBR (762004 post #4849091).
- **Intel PT (EAC requests PT with OS+ToPA+BranchEn — 772181 post #4806980):** if the guest enables PT and our exits don't clear it, hardware keeps generating packets in root mode into the guest's ToPA buffer — host control flow written into guest-readable memory, plus trace gaps at exit boundaries (Blindage: "the guest can read its own trace data and observe VM-exit boundaries as gaps"). **Fix:** set `VM_EXIT_CLEAR_RTIT_CTL` / save-restore IA32_RTIT_CTL in the exit path (or emulate the RTIT MSRs); hvdetecc's `vm.ptSuppressed` (bit must be *retained*) still passes because the guest-visible enable bit is honored across the round trip.
- **RSB pollution (Blindage, "Hyper-channel"):** train RSB, trigger CPUID exit, time RETs — hypervisor exit handlers use the stack and pollute the RSB (~15-cycle penalty per miss). Statistical, needs many iterations. Mitigation only by keeping handlers small / not using call-heavy paths (or RSB stuffing on exit — at the cost of more cycles).
- **Cache contention (Blindage):** prime+probe across the exit boundary; "one of the hardest signals to mask because the hypervisor must use the cache to run its exit handler." Mitigation: small handler footprint, cache-line-aligned hot path.
- **EPT Accessed-bit transitions** (Blindage): a monitor sampling EPT structures can count A-bit churn — another reason for static splits rather than view swapping.

---

## 8. VMX MSR / CR4 detection surface (the "can a guest read 0x480–0x48F and notice anything" answer)

- On **bare metal Windows**: RDMSR 0x480–0x48F/0x3A succeeds with real hardware values (VMX capability MSRs are readable with CR4.VMXE clear — only the VMX *instructions* require VMXE).
- **Under our type-2 HV (untrapped):** RDMSR executes against real hardware → identical values. WRMSR probes fault identically (0x3A locked → #GP; VMX MSRs reserved → #GP). There is **nothing a guest can read from 0x480–0x48F that differs**, because we never virtualize them or anything they'd need to stay consistent with. That is the *coherent* configuration.
- The detection exists only for **incoherent** designs: HVs that hook CPUID but not the VMX MSRs (or vice versa), HVs that fake 0x3A as "VMX locked off" while CR4 behavior says otherwise, or UEFI type-1s presenting a virtual VMX feature set where "IA32_VMX_BASIC reports revision X but the actual VMCS in use has revision Y" (Blindage). lukiuz0x's "or you're caught immediately" is wrong for a fully-passthrough design — and it comes from the thread's red-rep poster.
- **CR4.VMXE is the one that's real:** hardware CR4 has VMXE=1 while we run; guest `MOV CR4` reads are served from CR4_READ_SHADOW (VMXE clear — ours is correct), guest writes to VMXE exit and are emulated as no-ops/cleared. Related leak checks in the wild: SMSW vs CR0 (hvdetecc — we don't touch CR0), STR/SLDT (native).
- **The adjacent real vector is the VMX instructions themselves** (§3.10): VMREAD/VMWRITE/etc. unconditionally exit in non-root; on bare metal they #UD (VMX inactive) / #GP (VMXON w/ VMXE=0). We must inject exactly those exceptions. This is a concrete EAC probe (772181).

---

## 9. NtQuerySystemInformation(0xC5) and friends

- **Class 0xC5 (197) = `SystemHypervisorSharedPageInformation`** (Windows 10 1803+; phnt/geoffchappell/ReactOS all agree; Wine patch adds the same). Returns `SYSTEM_HYPERVISOR_SHARED_PAGE_INFORMATION { PSYSTEM_HYPERVISOR_USER_SHARED_DATA HypervisorSharedUserVa; }`.
- **What it detects:** `HypervisorSharedUserVa != NULL` → a hypervisor (Hyper-V) mapped its shared user page (timing lock/multiplier/bias for QPC) into user space — i.e., **Windows detected a hypervisor at boot and enlisted it**. `== NULL` → bare metal or a hiding hypervisor. Blindage rates it High reliability as a *presence* check; it's really a Hyper-V detector.
- **VMAware's `HYPERVISOR_QUERY` (score 100)** uses the sibling class `SystemHypervisorDetailInformation` (0x9F/159); `SystemHypervisorInformation` is 0x5B/91. All three read Windows' own hypervisor bookkeeping, populated at boot from CPUID/ACPI — **not** live VT-x state.
- **Our verdict: PASS.** Windows booted with the CPUID hypervisor bit clear (native passthrough — the bit is genuinely clear on this CPU), never populated `ExpHypervisorSharedUserVa`, and the HV loads after boot. All three queries return the bare-metal answers. (If we ever coexist with Hyper-V/VBS, these queries would legitimately report Hyper-V — which VMAware/EAC tolerate; hiding-in-Hyper-V is the hitome55 strategy, not ours.)

---

## 10. Runtime loading (EneIo/physmeme) vs UEFI — artifact exposure

What EOS actually enumerates (772181 §3/§20): module snapshot refresh ~every 1s; `\Driver` namespace enumeration; PsLoadedModuleResource; PiDDBLock acquisition + populated PiDDB walk + name conversion + module comparison; twenty-record count gate; loader SectionPointer inspection + backing FILE_OBJECT path/name query; **big-pool inventory; pool-tag information**; image-load callbacks; targeted driver-name searches; RtlPcToFileHeader attribution.

Our runtime chain leaves, in EAC-visible bookkeeping:
1. **The loader chain itself** (EneIo driver load/unload, physmeme's physical-memory mapping activity) — image-load callbacks and the module snapshot see it, even if brief.
2. **Pool allocations** for VMCS (per core), EPT hierarchies, host stacks, our image — big-pool inventory + pool-tag queries list them; EPT-hiding the *pages* doesn't remove the *records*.
3. **MmPfnDatabase entries** marking our physical pages as in-use (papasuffix explicitly calls out "inconsistencies within the MmPfnDatabase which need to be (and can be) cleaned up", 764732 post #4755422).
4. **Executable memory outside any module** in guest page tables — Hattie8491 (post #4755381): "literally no anticheat is gonna ban your [ass] for having some executable memory… there's plenty of 'unsigned' memory in the kernel address space anyway", but papasuffix's counter (post #4755402): "theres no justifiable reason to leave easily detectable artefacts like this… it WILL at the very least damage the trust scores of my system/session."

**Fixes ranked (from 764732, 29 Jul 2026):**
- Physically contiguous carve-out (e.g. `MmAllocateContiguousMemorySpecifyCache`, ~4MB) holding everything (image, VMCS, EPT, stacks, host CR3) and remapped read-as-zero in EPT — hide one region instead of N allocations (Hattie8491 post #4755451). Caveat (zeitz0 post #4755506): a fat contiguous zero-read region is itself patternable.
- Ghost mapping: hijack a legitimate driver's executable PTEs to point at our .text/.data; EPT maps our physical pages back to the original driver's pages — guest sees no out-of-module executable region (papasuffix posts #4755249/#4755422). Requires the MmPfnDatabase cleanup.
- Unlink the big-pool records / spoof pool tags / zero the allocation headers for what can't be contiguous.
- Unload the loader chain completely before game launch (EneIo unload, unmap physmeme) so the ~1s module snapshots and PiDDB walk only ever see a clean system mid-session.
- UEFI boot eliminates all of the above but introduces its own artifacts (e820 truncation vs DIMM/SMBIOS advertised memory — icebp post #4868983; "UEFI memory map analysis to reveal hidden hypervisor regions" — hyper-reV p7 excerpt) and measured-boot/TPM implications. Aquatius's verdict stands: launch artifacts are the *easy* half; the machine still has to be state-coherent.

---

## 11. 2025–2026 status: hypervisors vs EAC in live games

- **hitome55 (779291 post #4847664, 1 Nov 2026, rep 1959):** "At least for EAC/VGK you will be fine. **ive been doing it on intel for over a year with no bans in either**" — with Hyper-V enabled and the Windows HV handling the two remaining timing detections.
- **ApexCV / DanLesMans (770515, Sep 2026):** ApexCV's public QEMU/KVM **Apex** cheat has been working 2+ years at "EAC/Javelin level"; DanLesMans (post #4809805): KVM masked as plain Hyper-V gives R/W while passing Secure Boot + TPM attestation "all while the guest thinks its just running Hyper-V".
- **Rust specifically:** 771520 (Sep 2026, index excerpt only — not crawled) reports an AMD HV external cheat reading Rust (view matrix, players) successfully; design problem was thread stalling, not detection. lolz5465az's EAC timing findings were from a Rust build ("a version right after my iat fix post"). ExFreePool (772181 post #4808207, 23 Sep 2026): his HV is "very seemless and perfect for EAC" after fixing vectors from the EOS writeup. m3tal_dragon (762004, 13 Jul 2026): EAC effectively stopped caring about virtualization presence because VBS/Hyper-V normalized it; the live battleground is TPM attestation and (per obby1234) increasingly timing-with-Hyper-V-compensation.
- **BattlEye (769727, 30 Aug 2026):** HVs widely used in BE games; BE does periodic import/.data integrity checks since 2024; a shared Hyper-V-based bypass circulates for P2Cs.
- **Vanguard (VGK):** strictest — hitome55: "a few more detection vectors" beyond VMAware+swtpm; znob/abyzzar: VGK's timing check is an "intel-only trap"; obby1234: VGK rdmsr(0x10) check. Not our target, but the design pressure is the same direction as EAC's.

**Bottom line for EAC/Rust in Nov 2026:** presence-level checks (CPUID/MSR/0xC5/module/driver) are passable by our design as-is; the credible ban paths are (a) cross-core timing (EOS has IPI progress measurement; VMAware proves the concept), (b) randomized RDTSC counts vs our charge model, (c) TPM/attestation (separate research), (d) artifacts from the loader chain and allocations, (e) host-state leaks (LBR/PT) if we ever execute with guest LBR/PT armed.

---

## 12. Priority fix list (from the FAIL/UNKNOWN rows)

1. **Cross-core timing (architectural, EAC present):** CPUID-leaf cache (exit only on miss), leanest possible exit path, consider EPT-hooking EAC's timing routine (execute-split, read=original) — hitome55's recommended play given we already have SLAT hooks.
2. **VMX-instruction exits:** inject #UD (VMREAD/VMWRITE/VMCLEAR/VMPTRLD/VMPTRST/VMLAUNCH/VMRESUME/VMXOFF) and #GP (VMXON with guest VMXE=0; VMCALL from non-self contexts → #UD). Verify with a usermode `__try { asm vmread }` probe — it must #UD exactly like bare metal.
3. **RDMSR(0x10) fast path under 1500 cycles** (hvdetecc `vm.tscMsrEmulFail`) and coherent APERF/MPERF emulation (derive from TSC; keep MPERF:APERF ratio consistent with P-state).
4. **LBR + Intel PT host-state:** clear/restore IA32_DEBUGCTL+LBR stack and IA32_RTIT_CTL across exits (VM_EXIT_CLEAR_RTIT_CTL), or trap those MSRs.
5. **SMBIOS registry sync:** patch `HKLM\HARDWARE\DESCRIPTION\System\BIOS` to match the shadow table.
6. **Allocation hiding:** contiguous carve-out or ghost-mapping + big-pool/PiDDB/MmPfnDatabase cleanup; unload EneIo/physmeme chain pre-launch.
7. **Measure, then argue:** build hvdetecc, run pre/post-load on the 11800H; run VMAware 2.8.2 CLI; measure actual CPUID/RDMSR(0x10) round-trips. Targets: VMAware TIMER ratio < 2.5 (ideally < 2.1), hvdetecc 0 new detections, RDMSR(0x10) delta < 1500 cycles.

---

## Sources

**UnknownCheats (read in full):**
- 782008 "is it possible to be undetected on intel hypervisors" (anti-cheat-research), 17–25 Nov 2026 — posts 4864952, 4866699 (lukiuz0x), 4867705, 4867798 (Aquatius), 4868983 (icebp), 4874670/4874952/4878701 (papasuffix), 4877497 (vectless). https://www.unknowncheats.me/forum/anti-cheat-research/782008-undetected-intel-hypervisors.html
- 772181 "Inside EAC/EOS driver: hardware identity collection, kernel telemetry and CPU probes" — lauralex, 15–30 Sep 2026, 77 posts/4 pages; probe sections in posts 4802603, 4806980, 4806985. https://www.unknowncheats.me/forum/anti-cheat-research/772181-inside-eac-eos-driver-hardware-identity-collection-kernel-telemetry-cpu-probes.html
- 762004 "Detection in Virtualization" — obby1234, 12 Jul–6 Nov 2026, 42 posts (VMAware TIMER internals; EAC-attributed RDTSC check; lolz5465az on EAC's real randomized timing; ApexCV/abyzzar ratio data). https://www.unknowncheats.me/forum/anti-cheat-research/762004-detection-virtualization.html
- 775827 "Need Suggestions For Hypervisor Timing" — 8–13 Oct 2026, 13 posts. https://www.unknowncheats.me/forum/anti-cheat-research/775827-suggestions-hypervisor-timing.html
- 779291 "QEMU+KVM SVM + KVM detection help" — 31 Oct–15 Nov 2026, 12 posts (hitome55 EAC/VGK-on-Intel-for-a-year; qwnd1 nested caveats). https://www.unknowncheats.me/forum/anti-cheat-research/779291-qemu-kvm-svm-kvm-detection-help.html
- 770515 "Got VMAware to 0/85 on KVM" — 4–25 Sep 2026, 6 posts. https://www.unknowncheats.me/forum/anti-cheat-research/770515-vmaware-0-85-kvm.html
- 769727 "Use of hypervisors for Battleye protected games?" — 30 Aug 2026, 4 posts. https://www.unknowncheats.me/forum/anti-cheat-research/769727-hypervisors-battleye-protected-games.html
- 764732 "How I load my Type 2 SVM Hypervisor" (ghost mapping) — 29 Jul 2026, 14 posts. https://www.unknowncheats.me/forum/anti-cheat-research/764732-load-type-2-svm-hypervisor.html
- 628562 "Did EAC add extra hypervisor detect vectors?" — 2024–2026 (historical; NMI callback, VPID/TLB, host IDT/CR3/TSS). https://www.unknowncheats.me/forum/anti-cheat-research/628562-eac-add-extra-hypervisor-detect-vectors.html
- 782201 "list of hypervisor detections" — 18–22 Nov 2026 (attachment dead; content unavailable). https://www.unknowncheats.me/forum/anti-cheat-research/782201-list-hypervisor-detections.html

**UnknownCheats (index excerpts only, not crawled — rate limits):** 709634 hyper-reV (p7 post 4557474, p10 post 4860254), 771520 (Rust AMD HV external read), 780252 (totovisor).

**External:**
- hvdetecc — https://github.com/can1357/hvdetecc (source files, README, main.cpp raw).
- Blindage Research Group, "Hypervisors, SLAT, and EPT/NPT Detection", 2026-05-02 — https://blindage.group/research/hypervisors-slat-ept-npt/ (hvdetecc check table, EPT-split detection taxonomy, 0xC5 semantics, PT/LBR/RSB/cache material, tool analyses: Bloodhound, checkhv_um, momo5502/ept-hook-detection, ermsb-meme).
- VMAware — https://github.com/NotRequiem/VMAware (+ releases 2.6.0→2.8.2, DeepWiki technique reference; thresholds 150/300; TIMER history; SVM_EXCEPTIONS/SINGLE_STEP/INTERRUPT_SHADOW/HYPER_X/TPM).
- SYSTEM_INFORMATION_CLASS — phnt / geoffchappell.com / ReactOS extypes.h: 91 (0x5B) SystemHypervisorInformation, 159 (0x9F) SystemHypervisorDetailInformation, 197 (0xC5) SystemHypervisorSharedPageInformation (1803+).
- Intel SDM Vol. 3C/3D (VMX: unconditional CPUID/VMX-instruction exits in non-root, CR4 read shadows, TSC offsetting, RTIT_CTL exit controls) — referenced via the UC writeups above.

---

## CORRECTIONS & FIX STATUS (post-research implementation pass, 26 Nov 2026)

Items in the scorecard that changed after cross-checking against our actual source (the agent only had forum evidence):

| # | Item | Agent verdict | Actual status |
|---|------|---------------|---------------|
| 2 | charge must equal measured exit cost | PASS w/ caveat | IMPROVED: TSC concealment now calibrates native CPUID cost on the real CPU at init (min-of-272); persistent offset removed entirely |
| 6 | RDMSR(0x10) < 1500 cycles | PASS by design | RISK REDUCED: concealment value computed once at exit entry; round-trip still full-path (~2000) - fast-path is a possible future optimization; Ophion passes hvdetecc with a similarly heavy asm handler, suggesting the check is value-coherence |
| 10 | VMX-instruction #UD | UNKNOWN | **PASS** - VTx.cpp injects #UD on VMPTRLD/VMPTRST/VMREAD/VMRESUME/VMWRITE/VMLAUNCH/INVEPT exits (lines 978-1014) |
| 15 | SMBIOS registry-vs-shadow mismatch | FAIL | **FIXED** - smbiosspoof.cpp now mirrors spoofed serials into HKLM\HARDWARE\DESCRIPTION\System\BIOS + rewrites mssmbios SMBiosData (implemented 26 Nov) |
| 18 | LBR stack leak | FAIL/RISK | **FIXED** - VM_EXIT_SAVE_DEBUG_CONTROLS + VM_ENTRY_LOAD_DEBUG_CONTROLS + HOST_IA32_DEBUGCTL=0 (built 16:15): guest LBR settings survive natively, host never records branches |
| 20 | APERF/MPERF coherence | RISK | **PASS** - we never trap them (FAKE_COUNTERS-only in the bitmap); with TSC_OFFSET permanently 0 there is no cross-clock divergence at all |
| 16 | dispatch-hook read view | conditional | our EPT::HookExec splits use execute=shadow/read=original - the passing configuration; the read-as-zero style is only used on OUR OWN hidden image pages |

Remaining genuinely-open items (accept or fix later):
1. **#4 cross-core IPI timing** - architectural on Intel without nesting under Hyper-V; EAC-EOS probe list includes it (772181, Sep 2026); no field evidence found of it producing bans alone
2. **#19 Intel PT** - EAC requests PT (OS+ToPA+BranchEn); pending fix: trap WRMSR(IA32_RTIT_CTL 0x570) via MSR bitmap, let the write stick (passes hvdetecc ptSuppressed), track TraceEn per core, clear on exit-entry / restore on exit-exit. Leak window reduced to the asm stub + early handler
3. **#14/#21 loader/pool/MmPfnDatabase artifacts** - the manual-mapped image's pool allocations have PFN ownership metadata; mitigation is significant engineering (fake ownership or legit-path allocation); M5 session evidence shows it surviving at least one EAC session
4. **#3 randomized-RDTSC variance (IET statistics)** - inherent to any exit-dispatch design; no EAC-current evidence of deployment
