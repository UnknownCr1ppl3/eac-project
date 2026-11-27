# UC Research: Devirtualizing / Analyzing the EAC (EOS) Kernel Driver

**Prepared:** 2026-11-24 · **Scope:** UnknownCheats Anti-Cheat Research + Anti-Cheat Bypass, threads 2026-01 → 2026-11, plus companion public GitHub research repos that cite and byte-verify those threads.
**Target of parent effort:** `EasyAntiCheat_EOS.sys` retail x64 kernel driver (~46 MB, 8 sections, ~41 MB obfuscated region at RVA 0x38C000, Nov-6/18/23 2026 builds), native-block obfuscated state machine, r12 ctx frames, hash idiom `fold(h,K) = (h XOR ((h>>32)>>(h>>60))) * K`, sentinel 0x8000000000000000, check-select (real-vs-garbage), fail path = ErrRpt registry writes → cleanup → `RtlDeleteRegistryValue` → DriverEntry returns 0xC000026C.

---

## 0. Access note & method (read this first — it bounds the evidence)

- The `unknowncheats` MCP browser session was **logged in but lost thread-view permission** mid-task (account `usernoob20000` now serves a vBulletin "you do not have permission to access this page" panel on every thread; the MCP's own index was built 2026-11-20 when reading still worked). Direct thread reads via `bulk_get_threads` therefore returned **0 posts for all threads, including known-good ones**.
- Content was recovered instead from: (a) **search-engine caches of the live thread pages** (full OP bodies of the major threads were cached), (b) the **MCP's local index excerpts** (threadId/postId + ~160-char post prefixes — this is the only source for KEVLAR page-4 posts), and (c) **four public GitHub repos** that quote, byte-verify, and attribute UC threads with dates (`jhon2f/fortnite-ac-reversal` — refreshed Nov 19–20 2026; `experienceds/eac-eos-research`; `BishopTopG/all-about-eac`; `vipmaycom/AntiCheat-detection` — refreshed Nov 11 2026).
- **Coverage boundary (things we could NOT read):** KEVLAR page 4 replies after the two indexed posts; full body of thread 772181 (`lauralex`) beyond its OP outline; full body of 774584 (distilled in `vipmaycom`'s files, which cite it); threads 772053, 767593, 782347, 770056 (only index snippets). Everything below states its source. Re-run the MCP reader when the account regains access to close these gaps.

---

## 1. Summary table

| # | Thread URL | Date | Topic | Relevance | Key takeaway |
|---|---|---|---|---|---|
| 1 | https://www.unknowncheats.me/forum/anti-cheat-research/772482-devirtualizing-eacs-kernel-vm-architecture-1-3-a.html | 2026-09-17 (ed. 09-26) | **Devirtualizing EAC's kernel VM: architecture (1/3)** — ehrkgjzehyfgghy | **HIGH** | Same VM ISA in kernel & usermode; r12 frame; operand staging +0x190..0x1A8; 3 dispatch forms; blob census; DriverEntry emulation tarpits ~140M insns **"needs a realistic r12 seed"** |
| 2 | https://www.unknowncheats.me/forum/anti-cheat-research/772859-devirtualizing-eacs-kernel-vm-driver-actually-2-3-a.html | 2026-09-19 (ed. 09-26) | **Part 2/3 — driver function surface** | **HIGH** | EOSBin 96 MB section + 0x1C handshake (view+0x10 PID, +0x14 result, +0x18 size, +0x1C driver image); no static IOCTL surface; ZwDeviceIoControlFile 0xE06B; "privileged auditor, not verdict engine" |
| 3 | https://www.unknowncheats.me/forum/anti-cheat-research/773899-eac-eos-usermode-detection-engine-part-3-3-a.html | 2026-09-26 | Part 3/3 — usermode detection engine (Fortnite dump) | MED-HIGH | Verdict engine is usermode; timed checks, 122 code-ptr integrity targets, 15-code violation table; registry/named-object census incl. TPM Attestation keys |
| 4 | https://www.unknowncheats.me/forum/anti-cheat-research/765226-kevlar-x64-kernel-driver-emulator-source-eac-vgk.html | 2026-08-01, 76 posts, active to 2026-11-19 | **KEVLAR — Unicorn x64 kernel-driver emulator (EAC/BE/VGK)** — lolz5465az | **HIGH** | Open-source Unicorn emulator built around EAC; maps at 0xFFFFF80100000000; **page 4: "October builds of Rust EAC abort under Kevlar with 0xC000026C after the designed access violation at +0x43C264 while September builds complete fine"** — our exact failure mode, publicly observed |
| 5 | https://www.unknowncheats.me/forum/anti-cheat-research/772181-inside-eac-driver-hardware-identity-collection-kernel-telemetry-cpu-probes.html | 2026-09-15 (rev.1, ed. 09-22) | Inside EAC/EOS driver: HW identity, telemetry, CPU probes — lauralex | **HIGH** | KEVLAR-based deep run (1 TB logs); "initialization timing" is a **closed research family** ("closed for the identified mechanism and its known protected contexts"); Unicorn fidelity patches list; GPU→XXTEA record chain |
| 6 | https://www.unknowncheats.me/forum/anti-cheat-research/781475-reversal-eac-detection-dma-driver-hwid-collection.html | 2026-11-14 | **Full Reversal of EAC** — MinaMeow | **HIGH** | v3.2.0.0 teardown: splitmix64 0x9E3779B185EBCA87 ×1071 sites; per-callsite hash-dispatch multipliers; 45/46-tag module manifest; 34 MB blob is **plain**, not compressed; record-walker magic 0xE7AECCAE / −0x5163F18C |
| 7 | https://www.unknowncheats.me/forum/anti-cheat-research/774584-eac-rust-reversal-update-detection-vectors-hwid-identifiers-traces-misc.html | ~2026-11 (index hit) | EAC Rust Reversal (Latest Update): vectors, HWID, traces | **HIGH** | Distilled in `vipmaycom/AntiCheat-detection` (see §3.8): INT1/INT3 SEH init gates, RDTSC quad-checks, NtQuerySystemInformation(0xC5) HV shared page, ban enforcement FUN_140149b2d |
| 8 | https://www.unknowncheats.me/forum/anti-cheat-bypass/749306-easyanticheat_eos-sys-startup.html | 2026-04-22 | What EasyAntiCheat_EOS.sys really does during startup — lolz5465az | HIGH (older build) | 37 MB build, DriverEntry RVA 0x173188, VM .sec7 @0x267000; "once it clears the **early exception-based checks** it fans out into module/cert/process/thread/memory monitoring"; NtQuerySystemInformation(0xC5) HV check |
| 9 | https://www.unknowncheats.me/forum/anti-cheat-research/756780-eac-usermode-module.html | 2026-06-10 (deployed late Oct 2025) | EAC new usermode module — Francisidk | **HIGH** | New ~20 MB usermodule uses the **same in-house VM ABI** (r12 ctx, PC at [r12+0x190], 0x1C0 save frame, [r12+0x50] handler-base dispatch tail); hash-fence tripwire pages; "one devirt toolchain covers both rings" |
| 10 | https://www.unknowncheats.me/forum/anti-cheat-research/775804-eac-eos-architecture-teardown.html | 2026-10-08 | EAC (EOS) Full Architecture Teardown — glizzybby123 | MED-HIGH | Aggregator (self-admitted AI-assisted): CDN delivery, b.dll ordinals, BCrypt .eac decryption + chain-cipher, credits wcscpy (deobfuscated driver release), EMAC/crvvdev, adrianyy, KEVLAR |
| 11 | https://www.unknowncheats.me/forum/anti-cheat-bypass/748812-fn-rust-eac-update.html | 2026-04-19 (ed. 05-11) | fn/rust latest EAC update — hypervisor BSOD | MED-HIGH | April-2026 anti-hypervisor additions: CPUID/MSR timing, **LVT PMC-unmasked check**, deliberate DISPATCH_LEVEL IRQL write to BSOD guests |
| 12 | https://www.unknowncheats.me/forum/anti-cheat-research/762004-detection-virtualization.html | 2026-07-12 | Detection in Virtualization | MED | EAC CPUID-latency measurement predates vmaware; RDTSC/CPUID 2×100-iter benchmark loops; randomized RDTSC counts (hundreds→tens of thousands); cross-core counter technique **not yet** used by EAC |
| 13 | https://www.unknowncheats.me/forum/anti-cheat-research/758892-eac-eos-runtime-driver-dump.html | 2026-06-23 | EAC EOS Runtime Driver Dump — Aquatius | MED | Kernel-memory dump + static pass; as of Jun 2026 the current-build **API hash algo was still an open question** on UC |
| 14 | https://www.unknowncheats.me/forum/anti-cheat-bypass/731114-eac_eos-sys-static-analysis.html | 2025-12-26 | EAC_EOS.sys Static Analysis — Helzky | MED (older gen) | Pre-2026 21 MB-VM generation; dispatch through every GPR; ~500 DecryptImport calls; XorShift/LCG string crypto; "packed, not encrypted" |
| 15 | https://www.unknowncheats.me/forum/anti-cheat-research/774464-eac-eos-emulator-proxy.html | 2026-09-30 | EAC-EOS Emulator / Proxy — DANNZ | MED | Linux-proxy EOS/EAC emulator (Windows proxy DLL 677 exports ↔ Linux version.dll); free-tier games only — game-side, not kernel |
| 16 | https://www.unknowncheats.me/forum/anti-cheat-research/766157-eac-tpm.html | ~2026-08 | EAC – TPM | MED | TPM handling discussion spun off KEVLAR devirt work (per xSquad↔lolz exchange) |
| 17 | https://www.unknowncheats.me/forum/anti-cheat-research/781256-eac-fortnite-internal-function-calls.html | 2026-11-17 | EAC function-unwind detection — Reubinator13 | MED | EAC walks call stacks of external invokers; 1:1 stack-flawless spoofing required |
| 18 | https://www.unknowncheats.me/forum/fortnite/781548-kvm-fortnite.html | 2026-11 | KVM Fortnite — adversemiller | MED (counterpoint) | "EAC does NOT care about VM timing" for playability — collection ≠ action; conflicts with 748812/762004; both positions documented |
| 19 | https://www.unknowncheats.me/forum/anti-cheat-research/736216-eac-injector.html | 2026-02 | EAC injector meta (stld et al.) | MED | KeQueryAuxiliaryCounterFrequency as kernel↔UM side-channel; pointer-swap DllMain; OBS trampoline — context for what EAC detects, not devirt |
| 20 | https://www.unknowncheats.me/forum/anti-cheat-research/772053-eac-dumps.html | ~2026-09 | EAC dumps | LOW-MED | Index snippet: "I wouldn't recommend attempting anything static… all the posted EAC with imports only cover non-obfuscated parts" (unread beyond snippet) |
| 21 | https://www.unknowncheats.me/forum/anti-cheat-research/767593-eac-devirtualized-help-finding-post.html | ~2026-11 | "eac devirtualized – help finding post" | LOW | Points at the historical devirt release (thread 468099); no new technique |
| 22 | https://www.unknowncheats.me/forum/anti-cheat-research/777792-eac-emulator-source.html | 2026-10-21 | [Help] EAC emulator source | LOW | Game-side emulator request thread; related-links confirm KEVLAR (76 posts, last 2026-10-19) as the canonical kernel emulator |
| 23 | https://www.unknowncheats.me/forum/anti-cheat-research/782347-eac-emulator-fortnite.html | ~2026-11 | EAC Emulator for Fortnite | LOW | Unread (permission); adjacent thread 782120 (2026-11-18) says paid Fortnite EAC emulators are VMProtect-packed with winhttp license checks |
| 24 | https://www.unknowncheats.me/forum/anti-cheat-bypass/468099-easyanticheat-sys-devirtualized-version-1-optimizations.html | 2021-09-02 | EasyAntiCheat.sys Devirtualized V1 — IDontCode | LOW (historical) | VMProtect-era devirt via lifters/LLVM (vmp2 lineage); "some lifters break semantics… blocks missing" — the 2021 baseline, pre-custom-VM |
| 25 | https://www.unknowncheats.me/forum/anti-cheat-bypass/615765-extracting-eac-payload.html | 2022 | [Release] Extracting EAC Payload | LOW (historical) | Runtime payload extraction lineage (vmclear/bright) |

**Companion GitHub repos (byte-verified extensions of the UC threads):**

| Repo | Freshness | What it adds |
|---|---|---|
| `github.com/jhon2f/fortnite-ac-reversal` | **Refreshed 2026-11-19/20** | **Nov 20 2026 build delta** (PE ts 2026-11-17): hash finalizer rotated splitmix64→MurmurHash3 const; driver 40.2→46.2 MB; entry 0x26F738→0x27C438; monster section +6.5 MB; record-walker magic rotated off; 17-item correction ledger; doc 14 Part 10.5 = UC thread attribution table (Nov 2026 pass) |
| `github.com/experienceds/eac-eos-research` | build ts 2025-10-13 | **23 integrity verifiers** (per-verifier XOR key, R9 prime, 4 lane-XOR constants); **4-lane xxHash-like algorithm = our fold idiom exactly**; 3-stage tamper chain (memset stack, `__fastfail(0xEAC)`, CR3 corruption); encrypted-API table @0x195000 (modpow^17 + per-callsite ROR/XOR, 87 sites); VM section = CFG-flattened native code, not bytecode |
| `github.com/BishopTopG/all-about-eac` | build ts 2026-08-27 (Fortnite) | Physical-capture proof: **exec sections never mutate** ("stable protected machine with mutable data around it"); resolver target equations `(ret*K) XOR C` with per-site constants; ErrRpt_* crash values; 96 MB EOSBin object graph; 3-state events; privileged-instruction census |
| `github.com/goldzik1/eac-eos-driver-analysis` | 2026-07-17 | Static-notes framing: "constants whitened so where you go next is a deterministic function of a running token and constants baked into the image. Deterministic means recoverable — with real emulation work" |
| `github.com/vipmaycom/AntiCheat-detection` | refreshed 2026-11-11 | Machine-readable distillation of UC 774584 + own REA pass on a **2026-10-29 build** (full section table, cage @0x37a000, VM core @0x383000, DriverEntry 0x274df8) |

---

## 2. Detailed findings — high-relevance threads

### 2.1 Thread 772482 — "Devirtualizing EAC's kernel VM: the architecture (part 1/3)" (2026-09-17, ehrkgjzehyfgghy; AI-assisted, author credits himself the research)

Target: `EasyAntiCheat_EOS.sys` EOS build 3.2.0, captured live, base 0xFFFFF80641730000, image 0x2B50000 (~43 MB), 5,438 RUNTIME_FUNCTIONs, single import FLTMGR.SYS!FltRegisterFilter.

**Region layout.** ~18 % normal code/data, ~82 % VM-mutated. Tail region RVA ~0x37A000–0x2B40000 is **not compressed**: fine-grained entropy ~6.5 bits/byte, REX/mov/xor-dominant histogram, clean linear disassembly at sampled offsets. Reason unpackers flag it: **missing .pdata coverage — VM cells carry no unwind records** (matches our builds; also independently confirmed by experienceds and jhon2f: "the 34 MB blob is plain — Oodle compiled-in but unused against it"). An 80-function OodleLZ decompressor is embedded (entry 0x253BE0, tables .rdata 0x2C3750/0x2C4598, name table 0x30BAC4) with **zero callers** — dormant, for runtime-delivered payloads.

**Same ISA in both rings.** Kernel driver and usermode module run the same threaded-code ISA: r12 context frame, **operand-bundle staging at +0x190..0x1A8**, computed dispatch. DriverEntry itself virtualized (real entry RVA 0xD40B1 → jmp into blob 0x3850E8). "One devirt toolchain covers both rings."

**Dispatch mechanics.** VM state lives in a **~0x1C0-byte register-save frame on the stack**; vmenter spills registers then `lea r12,[rsp+8]`. The dispatch base sits in a **skipped 8-byte frame hole ([r12+0xD0] usermode)**: vmenter writes every adjacent slot and never this one; zero stores to it exist in code; **it is seeded by the entry path** — there is no global VM-state pointer to locate. Dispatch forms:

```
A. mov eax, <rel32>; add rax, [r12+off]; jmp rax
B. mov rbp, [r12+0x190]; jmp rbp          ; operand-staged target
C. mov rsp,r12; call vmexit; lea rsp,+0x1c0; call <native>;
   lea rsp,-0x1c0; call vmenter; jmp <cell>   ; "the corolla spine" — every native call
```

**Blob census (this capture).** `ret` 182,659 · `jmp rax` 14,517 · `jmp rbp` 4,629 · `call [rsp+8]` bridges 10,757 · r12 ctx refs ~89,000. Privileged instructions inside the VM: syscall 221, rdtsc 1,060, rdmsr/wrmsr 178, mov cr*/dr* 110, cpuid 69, int 0x29 352, swapgs 24, **wbinvd 1,228**, rdpmc/in/out/sidt present. Also (post-single-page view): **4,822 unique handler entries live in the first ~1 MB of the section (0x35A371…)**.

**Vector table (§7).** module census (module-list walk + per-module version records) · file interception (FltRegisterFilter minifilter, sole import) · image vetting (SeRegisterImageVerificationCallback, prior decoded table) · input stack (mouclass code pointer, stored record) · kernel integrity (ntos .text hash range) · privileged ops (in-VM cr/dr/msr/cpuid/rdtsc/syscall/swapgs/int29) · fingerprint (MBR/MAC/IP/UUID/partition/CD/LUN format strings) · caller vetting (SeQueryInformationToken) · comms (EOSBin shared section + 3 KEVENTs; **no device object, no static IOCTL surface**).

**Absent features (verified negative).** No ObRegisterCallbacks, no PsSet*NotifyRoutine*, no CmRegisterCallback *in this (Rust/Apex-family) capture* — "the driver is a polling auditor: it walks lists and reads state on its own schedule." (Note: the **Fortnite** build does register callbacks — BishopTopG's 2026-08-27 physical captures prove Ob/Cm/Flt registrations live. Variant divergence, not contradiction.)

**Open items (§9).** 9 thunked API names (pool pages at 0xFFFFF8062327xxxx uncommitted at capture; one live kernel read resolves them) · **41-record command registry: keyed hash unbroken** · **whole-DriverEntry emulation tarpits (~140M insns inside interpreter init); needs a realistic r12 seed.**

**Mapping to us.** This thread independently re-derived most of our decoded architecture: r12 ctx frames (their +0x190..+0x1A8 staging = our +0x190 cursor / +0x198 state-packed / +0x199 ptr / +0x1A0–0x1A1 flags), the 0x1C0 frame and `lea rsp,[rsp±0x1C0]` spine (our VM-enter plates & `call [rsp+8]` trampolines), the native-not-bytecode finding, and — critically — the **r12-seed problem** and the "no global VM-state pointer" observation (dispatch base seeded via the entry path).

### 2.2 Thread 772859 — part 2/3 (2026-09-19): driver function surface

"The driver is a privileged auditor and self-shield, **not a verdict engine (that's usermode, part 3) and not a prevention layer**."

**No ObRegisterCallbacks (this variant).** Service-side handle auditing instead (x86 `EasyAntiCheat_EOS.exe`, byte-verified):

```
1. NtQuerySystemInformation ( SystemExtendedHandleInformation = 0x40 )
2. -> enumerate every handle in every process
3. -> OpenProcess ( PROCESS_DUP_HANDLE , ownerPid )
4. -> DuplicateHandle () to copy foreign handles
5. -> NtQueryObject ( class 1 = name , class 2 = type )
6. -> XOR-prefixed "File" check + path compare -> flag -> report
7. watchdog thread per batch , 100ms timeouts
```

Self-shield: opens own objects OBJ_KERNEL_HANDLE (invisible to its own audit); reads process memory via KeStackAttachProcess/physical mapping; 0x18-stride handle-record walk with ObIsKernelHandle filtering; verifies caller token integrity (SeQueryInformationToken) before answering.

**Communications — the EOSBin handshake (byte-verified):**

```
Global\EasyAntiCheat_EOSBin  = 96 MB shared section (CreateFileMappingW,
  permissive SDDL: GA guests/anonymous/admins, GRGWGX authenticated)
  view + 0x10   game PID      -> service worker OpenProcess ( 0x101000 )
  view + 0x14   result bool   -> written before doorbell event
  view + 0x18   payload size  ( bounds < 0x5FFFFE5 , "Invalid binary size." )
  view + 0x1C   driver image  -> WriteFile ( EasyAntiCheat_EOSSys , view+0x1C , size )
```

Payload at view+0x1C is a byte-match copy of `EasyAntiCheat_EOS.sys`; ~93 MB tail zeros at capture. Three events: EOSEventModule (payload ready/extract), EOSEventDriver (result doorbell), EOSEventGame (game-state signal). No device object, no static IOCTL dispatch, no IRP table. The one observed driver-comm op: the game's VM issues `ZwDeviceIoControlFile`, **IoControlCode 0xE06B** (METHOD_NEITHER, output-only ~16 B query) on a stored handle — consistent with a runtime-created device or the minifilter port.

Function-surface index (their §11): comms → EOSBin dropper + handshake, 3 KEVENTs, runtime device/0xE06B; ban tracking → MBR/MAC/IP/UUID/disk fingerprinting. "Consistent pattern: the driver observes and attests rather than interposes."

**Mapping to us.** Confirms our observation that the failing path never consumes the service section view — the handshake fields above are exactly what the success path would read (PID at +0x10, result at +0x14, size at +0x18). BishopTopG independently proved the same object graph physically (§2.6 below), including that module+driver events were already signaled while the game event transitioned unsignaled→signaled.

### 2.3 Thread 765226 — KEVLAR (2026-08-01 → 2026-11-19, lolz5465az, 76 posts)

**What it is.** "KEVLAR, Kernel Export Virtualization Layer And Runtime — an x64 Windows kernel driver emulator built on Unicorn… primarily built around EAC, but it also works for BE, and VGK initializes past its boot-time checks." Mechanics:
- Grabs host system module list, builds fake `PsLoadedModuleList`, maps system modules (real image if provided, else stub with correct name/size); downloads NTDLL/NTOSKRNL symbols into `pdb_cache`.
- Maps the driver at **0xFFFFF80100000000**; imports resolved to **sentinel addresses**; on call, leaves Unicorn, runs the host implementation, writes result back, continues. Unknown exports → generic stub returning 0.
- Creates the driver object, registry path, loader entry; supports system threads — **every worker gets its own Unicorn engine, stack, and ETHREAD, sharing the mapped environment**.
- File/registry access redirected to folders beside KEVLAR.
- CLI: `--diag --modreads --intel --no-seh --vgk-override --devirt` (combinable). VS2022/x64/C++20; Logger, PEMapper, SymParser included; needs Unicorn + Zydis/Zycore; kernel layouts modeled on **Win10 21H2 x64**.
- Credits TheRealWaryas' KACE as the original base. Attachment `ntoskrnl_kevlar.zip` (approved SHA256 bcc95e33085fd2742a26f4cdb182e51e1cfc028ea8ccca63af601707afd01a99).
- lolz: he's building a successor "1000x faster" (model-assisted); "i did partially devirtualize eac with it, but eac is a little easier than some other vms, since this is using unicorn you have full control over everything."

**Page 4 (Oct–Nov 2026) — the money posts (via MCP index excerpts; full bodies unread):**
- Post 4801750 (~Oct 2026): "Great project, got way further with it than i expected. Running the Rust version of the EOS driver (EasyAntiCheat_EOS.sys) through it. After patching the unmapped fetch/write hooks (OnMemFetchUnmapped / OnMemWriteUnmapped LOW) the VM section executes fine, **~272M instructions**, then it returns into na[tive…]…" (truncated).
- Post 4827679 (~Nov 2026, ≤ Nov 20): "**October builds of Rust EAC abort under Kevlar with 0xC000026C after the designed access violation at +0x43C264 while September builds complete fine.** Anyone know what changed, been trying to figure it out for like a week."

**Mapping to us.** This is the public mirror of our exact problem: an independent Unicorn-based emulator sees the same September/October regime change we see between the older `eos.sys` (completes) and Nov retail builds (0xC000026C). The named divergence point is a **deliberate ("designed") access violation at driver RVA +0x43C264** — i.e., EAC added an intentional fault probe in the Oct+ builds that a faithful emulator must survive exactly the way a real kernel does (fault delivery, SEH/unwind, continuation). Our fail sits between the ErrRpt telemetry writes and the pool-tag census / TF-probe / IoCreateDevice storm — a deliberate AV/TF probe in that window is the prime suspect. Note KEVLAR's ~272M-instruction VM-section figure vs. part 1/3's ~140M "interpreter init" tarpit — same order as our traces.

### 2.4 Thread 772181 — "Inside EAC/EOS driver" (2026-09-15, lauralex; KEVLAR-based, 1 TB of logs)

- Driver executed inside **KEVLAR's modeled Windows environment**; original EOS instructions run as guest code; calls into Windows can receive "typed model responses, captured machine data or copied Windows behavior." Input combines authorized captures, an older kernel dump, modeled process state. Run label C317. Admitted acceleration and "semantic replay."
- **"The one closed research family is initialization timing, closed for the identified mechanism and its known protected contexts."** — i.e., the author identified *what* about init timing the driver keys on, and where it's checked. The full mechanism text is in the unread thread body (top-priority re-read when MCP access returns).
- Open areas: final HWID reduction path, consumer of processor measurements, reader/transport of the shared record list, kernel-image notification coverage, certificate/trust decision logic, the normal user-mode IOCTL protocol, post-unload ownership residue.
- Covered sections include: "From the GPU object to an encrypted record on a protected list — reference acquisition, the **marker/UUID search at CD4h/CD5h**, byte encoding into a **CM13 record**, **XOR 1Ah** header update, **CMCa wrapper** copy, **XXTEA**, mutex-protected list append, plaintext erase, wrapper release during DriverUnload." (CM13/CMCa = module-manifest tags, cf. §2.7.)
- **Unicorn fidelity patches that made EAC's init survive** (his list): "Fixed AVX/SSE state, upper vector lanes, PUSHF, **CR8, delivered-exception state and timestamp observation boundaries**; added MSR hooks, branch stepping and instruction-retirement observation; optimized memory-map lookups and inactive hook traversal. The idea is to have a sandbox as close as possible to the host machine, mirroring the host machine's state 1:1 under each aspect."
- Attachment `eos.sys` SHA256 020d5da6b881408ced33be09b92dc45e12e641b8b3c91f3a327429e5027fef74 (same build as BishopTopG's dossier; file id=57683).

**Mapping to us.** The Unicorn-patch list is a concrete checklist of emulator-infidelity surfaces that EAC's init actually probes: CR8 (IRQL — ties to thread 748812's DISPATCH_LEVEL trick), delivered-exception state (ties to the designed AV), timestamp observation boundaries (RDTSC delivery windows), PUSHF/upper-vector-lane correctness. lauralex's "initialization timing" closure is the strongest public signal that **timing is a first-class input to the init verdict**, not just a ban signal.

### 2.5 Thread 781475 — "Full Reversal of EAC" (2026-11-14, MinaMeow) — via jhon2f repo + index

- v3.2.0.0 (40,189,592 bytes, entry 0x26F738). Protection = "custom VM, flattening, **hash-dispatched API resolving**" + per-callsite constants.
- **Hash mix:** splitmix64 finalizer constant **0x9E3779B185EBCA87, 1,071 sites**. Pattern (byte-exact):

```asm
shl  rdi, 0x1a               ; (arg1 << 26) | arg2  -> packed id
or   rdi, rcx
movabs rax, 0x9E3779B185EBCA87
imul rdx, rax
shr  rbx, 0x20
shr  rcx, 0x3c
shr  rbx, cl                  ; variable shift by top nibble
xor  rbx, rdx
imul rbx, rax
xor  rbx, rdi                 ; = final id
```

- **Hash-dispatched API resolving** (resolver @0x21495 in her build): each call site carries its own multiplier; the head pointer sits in a `[rip+…]` cell (near 0x302xxx); **negative-index** lookup `mov rcx,[rcx+rax]` with `neg rax`; per-site index dictionaries at **0x30B6C0–0x30BE14** (arrays of negative-looking dwords, `FFDB45xx` style). Observed multipliers: 0x40AA7C5B80C670F3, 0x6BDA2DE65E67AC64, 0x3B93F13D663608E5, 0xE32AB254512044E6, 0xCE85B092C28DC0C2, 0x4184EE92079B85D5, 0xC351225F85EEC1CB, 0x7544DBE290F73374, 0xF429BCED6E7FBF5, 0x2702763407B864F8, 0x8C4A27E4BC905BC9, 0x16A493048208C5AC.
- **Record walkers** validate records with `(*(u32*)record ^ (id * -0x5163F18C)) == 0xE7AECCAE` (six walkers: 0x1F17BA–0x1F1EBB, 0x252DC0–0x253125, 0x254BF0–0x254C22, 0x2569A0–0x256A54, 0x25E140–0x25E41E, 0x268C00–0x269DD7). **BOTH constants rotated to zero occurrences in the Nov 17 2026 build — new magic unidentified (open problem).**
- **The 34 MB blob is plain** — "a giant plain 34 MB handler blob that slows your tooling down way more than it actually protects anything." Oodle present but unused.
- Module manifest: 46 tags @0x2CE200 (now 45 @0x303530; `IZ` removed; Ntf group is `NtFB NtFf NtFL` with capital F — MinaMeow's lowercase was a transcription typo).
- Image B: ~1 MB plain code at 0x37D350–0x46A616 inside the monster section with 4,054 pdata functions, zero cross-calls to .text — pin check, rules.bin decryptor, RSA signing path.
- ~1.1 MB of .text (60+ islands) has no .pdata coverage — "hand-written glue: cage entry stubs, trampolines, stack switchers" (islands at 0x23B9BF–0x24DC00, 0xD0590–0xD9E1A, 0x132A31–0x1399B1, 0x1472C9–0x14D945, 0x222AE–0x286ED). The stack switcher at 0x23B9BF runs callback logic on a caller-supplied private stack (mov rsp, rdx … call r10 … mov rsp, rdi).
- Entry chain: security-cookie companion check (cells 0x316188/0x316190, compare vs 0x2b992ddfa232, `not rax` store), main @0x6595E → cage @0x3B7FE0.
- Cage prologue (0x37D00F): push r15/r14/r13/r12/rsi/rdi/rbp/rbx, movups xmm6/xmm10/xmm7…, pushfq, `lea r12,[rsp+8]`, ret; matching restore at 0x37D134. "Calling convention is 'context struct', not x64 ABI."
- Flattening+selector (0x18C0E6–0x18FE5D): commands hashed, selector picks one of 4 jump-table ranges; **per-handler feature-flag bits** (`shift1 = -(33*k) ^ 0x55`, `mask = (k*0x3C) ^ 0x1F`, `flags & mask`) let the backend switch individual routines on/off per session per game remotely. "Rule of thumb: anything ≥ ~0x600 bytes is flattened."

**Mapping to us.** The splitmix64 fold pattern is byte-identical to our fold idiom `(h ^ ((h>>32)>>(h>>60))) * K` — hers with the fixed splitmix constant, ours with **per-site K** (the Nov-2026 generalization; see §2.7). Her packed-id `(arg1<<26)|arg2` matches our +0x198 "state/packed" slot semantics. Her negative-index dictionaries + head-pointer cells are the evolved form of our keyed resolver stubs (RVA 0x1A9D99 → 0x469017 plate).

### 2.6 Thread 749306 — "What EasyAntiCheat_EOS.sys Really Does During Startup" (2026-04-22, lolz5465az)

37 MB build: DriverEntry RVA 0x173188, VM section `.sec7` @ RVA 0x267000 (33.3 MB), worker thread entry RVA 0x19054. "Most of the meaningful logic lives behind EAC's own VM, and **once it clears the early exception-based checks it fans out into module, certificate, process, thread, and memory monitoring**. … the most interesting thing is the **system information 0xC5** to check if a hypervisor is present." Attachments: builds.zip + EasyAntiCheat_EOS.sys (SHA256 89b8df39…) file id=54500. 0AVX's advice for full-fidelity emulation: hook KVM/WHP, SLAT + VMCB so #VMEXIT raises on every API call / memory access / privileged instruction; pass through simple APIs.

**Mapping to us.** "Early exception-based checks" as an init gate + the 0xC5 HV shared-page query, already present in April 2026; combined with thread 748812 (April 2026) and KEVLAR p4 (October 2026), the deliberate-exception family is being **progressively hardened** — our Nov builds' fail window (after ErrRpt writes, before pool-tag census/TF-probe/IoCreateDevice storm) is exactly where the new probe landed.

### 2.7 The Nov 20 2026 build delta (jhon2f/fortnite-ac-reversal, "Nov 20 2026 EAC update — what changed"; build PE ts 2026-11-17 05:36:29, SHA256 3eabcfe9…, 46,171,808 bytes — our family)

Highest-density intelligence for our exact builds:

**Hash-dispatch finalizer rotated.** splitmix64 `0x9E3779B185EBCA87` (1,071 sites, v3.2.0.0) → **MurmurHash3-style `0xFF51AFD7ED558CCD` (1,176 sites)**; old constant now 0 sites in the driver. Only MurmurHash3's *first* finalizer multiplier is used (second, 0xC4CEB9FE1A85EC53: 0 sites) — "a custom finalizer with just the one multiplier." b.dll keeps 4 residual splitmix64 sites (different hash function per module). **Hash-reverse tables derived against the splitmix constant are invalid for our builds.**

**Geometry.** Driver 40,189,592 → 46,171,808 bytes; .text 0x26F764 → 0x27C464; entry 0x26F738 → 0x27C438; monster section 0x2316000 → 0x28B9000 (+6.5 MB); .pdata +3,056 bytes; manifest 0x2CE200 → 0x303530, 46 → 45 tags (`IZ` removed).

**Record-walker magic rotated off** (0xE7AECCAE / −0x5163F18C both 0 sites — new values unidentified, flagged as "do not use on current build").

**Other.** ObCallbacks altitude moved off legacy "321000"; DRIVER_LIST IOCTL now returns image size + signer thumbprint + WDAC state; hook-detector baselines moved from `\KnownDlls` to bundled known-good pages shipped in the agent; telemetry consolidated to api.epicgames.dev (legacy service.easyanticheat.net → HTTP 410); ban cadence weekly → daily; new pre-flight error codes (`error_dtrace_enabled`, `error_dotlocal`, `error_patched_boot_loader`, `error_missing_secure_core_feature`, `error_unsupported_arm64`, `error_win10_22h2_required`, `error_unrecognized_blacklisted_driver`, `error_kernel_modified`, `error_driver_verifier_enabled`, `error_case_sensitive_game_path`); new flag family `0x1Cxx` for environmental-fingerprint anomalies; new `REMOTE_MODULE_LOAD` opcode pulling signed scanner modules from the CDN; `PsSetCreateProcessNotifyRoutineEx2` pre-creation veto on Win11 23H2+; 12 RSA pubkey OIDs in .rdata (first @0x2C035B6), secp256r1 OID @0x303F8E; agent b.dll = 5 ordinals @ 0x4FEA3/0x22DE30/0x30A0E0/0x4FCE2/0x2F2760, zero imports (manual-map proof); service EXE not rebuilt this cycle (ts 2026-09-09).

**Mapping to us.** Our ~46 MB Nov-6/18/23 builds are this family (PE ts a few days apart; entry/monster-section offsets will differ slightly per rotation — our 0x38C000 region start vs. their monster-section geometry is consistent with per-build drift of the same layout). **Everything we derived about K-constants must be re-derived per build — and the finalizer family changed under everyone's feet in mid-November.** The repo also fixes attribution: MinaMeow's hash 0bbe6d48… is the 32-bit service EXE, not the driver.

### 2.8 experienceds/eac-eos-research — the 23 integrity verifiers & the hash algorithm (2025-10-13 build, 22 MB)

The single best public description of the **check-with-baked-constant** scheme our state machine implements:

- **23 independent integrity verifiers**, each with its own XOR key, own R9 finalize prime, own four lane-XOR constants. Descriptor tables live in `.rdata`; each entry decodes (via the per-verifier XOR key) to `(rva, size)` pairs; **the table header holds the raw expected hash — not a seed, not a salt** — loaded `mov rax,[rip+off]` and compared directly.
- **Algorithm (canonical verifier @ RVA 0xBB49D, key 0x1E6458A219C774C4):**

```c
R10 = 0x6EED0E9DA4D94A4B;                    // uniform across all 23
xxh_step(lane, mem):
    combined = lane ^ mem;
    rot   = combined >> 60;                   // 0..15
    mult  = combined * R10;
    shift = (combined >> 32) >> rot;          // logical shifts
    return (shift ^ mult) * R10;              // == OUR fold(h,K)
finalize per entry:  lane = (lane ^ lane_xor[i]) * R9_prime;
combine: h = rbx ^ r14 ^ rsi ^ rdi;  then fmix(h) = xxh_step(h, 0)
compare:  h == table->header else tamper chain
```

The inner step **is our fold idiom exactly** (`(h XOR ((h>>32)>>(h>>60))) * K`), with four parallel lanes (RBX, R14, RSI, RDI) over 32-byte blocks, 8-byte tail on RBX, <8-byte tail via helper @0x106980, and iteration-1+ work delegated to an unreversed helper @0x35B8C that updates lanes through stack slots.
- Per-verifier finalize constants (canonical): R9 prime 0xE32A51A0615C358D; lane XORs 0xDBB6B65673C1730E (RBX), 0x2E3F646D8AE3F65F (R14), 0x13895B767254EAB8 (RSI), 0xD8454D41F2FC7791 (RDI). Expected header for .text (0x10754C) + VM (0x1364000): 0x45B306EB4F68F10E. Full corpus in `data/verifier-*.json`.
- **Open items that stopped them:** initial lane state (loaded from [rbp-8/-0x10/-0x18/-0x20] in CFG-flattened prologue; seven hypotheses tried, none reproduce the header), the iter-1+ helper, the tail helper. "Path to actual bypass (patch classifier @ RVA 0x5E478) explicitly halted."
- **Tamper response (2025-10 build): 3-stage BSOD chain** — memset over the saved return address (stack destruction), `__fastfail(0xEAC)` (the bugcheck code spells "EAC"), CR3 corruption. Each stage is a standalone trigger.
- VM section: ~20 MB, runtime-decrypted, CFG-flattened **native code** (MOVABS RCX 14,764 : JMP RAX 14,486 ratio = pervasive-flatten fingerprint); real DriverEntry at VM offset 0x1FEA1E (RVA 0x400A1E); 243× INT 0x29, 67× INT 0x2C, 108× UD2 trap sites; dispatcher: two baked successor constants + cmov + JMP R9, then `R9 = R9 + anchor` (anchor tied to the driver's runtime base). Interpreter bridges in .text: opcode 0 @0x1061DF, opcodes 1–5 @0x10653E, dispatch table base @0x1065BC.
- **Encrypted API resolution (9-static-import build):** table @RVA 0x195000, 336×16 B entries (zero on disk, populated at init); fixed prime 0x02ADE4F2FB61EBF9 shared with the verifier hash; runtime modulus @0x1D8171 (value 0x01038E273BDB59AD), loaded `mov r10,[rip+0x18F741]` @0x48A29; decode = `((q1^17 mod M)<<32)|(q0^17 mod M)` → **ROR by per-callsite rotation → XOR per-callsite 64-bit key** (optional NOT); 87 callsites (rotation 0x35 ×27, 0x1F ×10, 0x37 ×7, 0x2B/0x15/0x3D ×6 each). Every dynamic call is bracketed by an **anti-hook stub zeroing KTHREAD::SystemReserved1[0xF]** (`gs:[0x188]+0x2E8`, the InstrumentationCallback slot). End-to-end decode never completed (suspected stage 3; needed live RAX capture).
- `.rdata` is **not** hashed by any verifier (descriptor tables live there — writable-from-DMA in principle).

**Mapping to us.** This is the ancestor of our "checks compare fold-chains against baked constants; setne/cmov selects real-vs-garbage" — in the 2025-10 build the check selected BSOD-vs-continue, in our Nov-2026 builds the same check-shape feeds the *garbage/sentinel* path (silent cleanup + 0xC000026C instead of 0xEAC fastfail — a deliberate quietening of the failure for retail). The 23-verifier corpus gives us a template to scan our build's `.rdata` for descriptor tables (per-verifier XOR keys / R9 primes / lane XORs / expected headers) and a ready-made algorithm skeleton whose three open items (lane init, iter-1+ helper, tail helper) are precisely the parts that live behind the CFG-flattened prologue — the same wall we're at.

### 2.9 BishopTopG/all-about-eac — physical-capture corroboration (2026-08-27 Fortnite build, 44,666,520 bytes)

- **Exec sections never mutate.** Five loaded-image captures, two launches: three executable sections byte-identical to the signed raw image after normalizing 6,015 relocations; temporal differences confined to **fourteen writable .data pages + loader-populated IAT**. "The protector is loud in layout but quiet in observed code mutation… **a stable protected machine with mutable data around it**." (Directly validates our emulator's static-code assumption, and refutes the "runtime unpacking +15 MB" claim in thread 775804.) One live page-table sample marked 43,864,064 of 44,986,368 image bytes W+X (97.5 %).
- **Protected state machine** (docs/kernel-architecture.md): "native callback or handler veneer → relative jump → context-save stub → 0x1C0-byte saved state frame → keyed selector/dispatcher transitions → native helper or another protected state. r12 frequently anchors the saved state frame… registers, continuation values, state qwords, **resolver keys, and external return values** are moved through that frame."
- **Context-keyed resolver sites fully decoded through the indirect call:** target equation `(resolver_return * K) XOR C` per site — @0xd4728: K=0x5c7b8940f788d7cd, C=0x84184fd3e7dd24fd; @0x11f971: K=0x82cf57bd0a96400d, C=0x341f3feb620ac73c. Neither decoded callee nameable without runtime frame keys. Resolver metadata is orphan scope-record rows (no PDATA coverage — again); one in-image control resolves 0xb8c3b → `ntoskrnl.exe!__C_specific_handler` through the native resolver.
- **ErrRpt crash values (process-exit path):** ErrRpt_GameState, ErrRpt_GameCrashProductId, ErrRpt_GameCrashPID, ErrRpt_GameCrashCreateTime, ErrRpt_GameCrashExitTime, ErrRpt_GameCrashExitStatus, ErrRpt_GameCrashInfo01, ErrRpt_GameCrashInfo12.
- **Launch chain:** EOSBin 96 MiB pagefile-backed section, complete signed driver at **section offset 0x1C**, both views write-access, service = creator; events EventModule/EventDriver signaled, EventGame unsignaled→signaled with service thread waiting.
- **Device:** `\Driver\EasyAntiCheat_EOSSys`, `\Device\EasyAntiCheat_EOS`, `\GLOBAL??\EasyAntiCheat_EOS`; CREATE/CLOSE complete 13-node traces with **no per-handle state** (authorization deeper in DEVICE_CONTROL or out-of-band); 15 METHOD_NEITHER-shaped control-flow classes; registry callback at altitude 327530; minifilter CREATE/SET_INFORMATION/acquire-for-section-sync with 8 MiB read+classify path.
- **Privileged census (closed sites):** 20 CPUID + 2 XGETBV, 15 RDMSR / 18 WRMSR / 1 RDPMC, 22 RDTSC, SIDT/SGDT, WBINVD/INVD, four keyed OUT, XBEGIN/XEND, VMREAD, SLDT/SMSW/STR. "Instruction presence is not execution proof."
- TPM evidence is usermode-service-side: `GetCapability(TPM_CAP_HANDLES, 0x810eac00, 1)`, `ReadPublic(0x810eac00)` (note the EAC-themed NV index).

### 2.10 Thread 756780 — the shared VM ABI in usermode (2026-06-10, Francisidk; deployment began late Oct 2025)

The ~20 MB usermode module (replacing the old 4–5 MB native MSVC DLL) is a **bytecode interpreter on the same in-house VM ABI as the kernel driver**:

- Context register **r12**; **program counter lives at [r12+0x190]**; the save-all-host-state entry thunk saves 16 GPRs + 16 XMMs + RFLAGS into a **0x1C0-byte buffer rooted at r12, same slot layout** as the kernel's.
- Apex dispatch instruction (appears >1,000 times):

```
B8 ?? ?? ?? ??     mov  eax, imm32          ; opcode dispatch offset
49 03 44 24 50     add  rax, [r12+0x50]     ; r12+0x50 = handler-base pointer
FF E0              jmp  rax
```

Each handler executes its semantic, updates [r12+0x190] to the next PC, closes with the same 7 bytes. Rust variant uses disp32 instead of disp8. Modules mapped into PRIVATE+RWX allocations, no MZ/PE header. Dumps attached (file id=55508 Rust, 55509 Apex).
- **Hash-fence tripwires:** ~100 4 KB pages scattered across the game's address space, each starting:

```
mov rax, rcx                    ; hash the first argument
mov rdx, rcx
imul rdx, [rip+0x3A]            ; mix with the project key K
xor rax, rdx
shl rdx, 50
xor rax, rdx                    ; ... (fold continues)
```

- Delivery unchanged: XTEA packet format, IOCTL 0x22DD03 on `\\.\EasyAntiCheat_EOS` (Rust/Apex variant).

**Mapping to us.** The usermode dumps are *smaller, same-ISA* practice material for our toolchain (part 1/3's "one devirt toolchain covers both rings"). The [r12+0x50] handler-base + imm32-offset dispatch in usermode is the same computed-dispatch family as our kernel plates; the tripwire fold (arg, project-K, xor/shl/xor chain) is the same idiom as our hash checks.

### 2.11 Threads 748812 + 762004 + 744078 — the anti-hypervisor/anti-VM additions timeline

- **2026-04 (748812, drrtdrt8dtrdrt):** after the EAC update, hypervisor users BSOD'd. Dumped the driver with DMA: "they check timings on cpuid, some msrs and then check **lvt pmc if unmasked (0)**; they seem to deliberately **write dispatch level irql to force bsod on guest**."
- **2026-07 (762004):** EAC's CPUID-latency measurement predates vmaware's; the EAC snippet is "a local RDTSC/CPUID benchmark using two fixed 100-iteration loops"; the cross-core counter technique is separate and "isn't being used by EAC yet" (as of Jul 2026). obby1234: "their actual timing checks … perform a random number of RDTSC calls (ranging from a few hundred up to tens of thousands) rather than a fixed amount."
- **2026-03 (744078, lolz5465az):** "majority of anticheats use timing as a check religiously… i even saw eac trying to do 100,000 rdtsc calls." (ApexCV: public KVM devirt/QEMU scripts maintained daily for ~2 years in the Apex section, unaddressed.)
- **2026-11 (781548, adversemiller — counterpoint):** "EAC does NOT care about VM timing" for actually playing Fortnite on KVM (Nika-Read-Only, AutoVirt viable). Reconcile: the driver **collects** timing/HV state and ships it; the backend decides whether to act. A KVM guest with consistent-enough timing plays fine; a *userspace emulator* that gets timing/exception/IRQL semantics subtly wrong is the one that trips the **init** verdict — which is our failure mode, not a ban.
- **2022 (pediy/sechub, pre-UC-context):** EAC kernel-debug detection begins with a **deliberately triggered single-step exception at load** ("first chance … may be expected and handled"), then KdDebuggerEnabled/KdPollBreakIn checks — the deliberate-exception init gate has a long lineage.

### 2.12 vipmaycom/AntiChat-detection (refreshed 2026-11-11; distills UC 774584 + own REA on a 2026-10-29 build)

- **Their 2026-10-29 build fingerprint (40,434,848 bytes, ts 0x6ae33dce):** 9 sections; .text 0x1000/0x273e24; **[6] unnamed 0x37a000/0x8200 exec — the cage (entropy 6.4326)**; **[7] unnamed 0x383000/0x234c000 — VM core (35.28 MB, entropy 6.6633)**; .pdata 0x26cf000; DriverEntry RVA **0x274df8**, prologue `48 89 5c 24 08 57 48 83 ec 20 48 8b da 48 8b f9` (plain MSVC!); single import FLTMGR.SYS!FltRegisterFilter; PDB Core.pdb (LLD-Link Clang); minifilter altitude 328010 (Fortnite); "Core Obfuscated Virtual Machine … executed via a register-preserving dispatcher loop (movups [rsp+18h], xmm6; movups [rsp+28h], xmm8; movups [rsp+38h], xmm15)."
- **Anti-debug/init gates:** INT 1 SEH trap as **"driver initialization gate: debugger consumption causes driver load abort"**; INT 3 SEH trap periodic; RDTSC multi-sample with randomized iterations; RDTSC+CPUID quad ratio check (HV exit cost); WRMSR+RDPMC timing channel; KUSER_SHARED_DATA (0x7FFE0000) timestamps; KdDebuggerEnabled ever-set = flagged.
- **Detection cadence:** stack walking 1 % per callback; 512 PIDs/pass; 1,000+ TIDs/cycle; PCI config 512 reads; export-table walking FLTMGR 10 K+, hal 4.4 K, cng 2.9 K, CI 571; **RDTSC timing: init only**; code self-check periodic; cert-store ~1,000 NtQueryValueKey + ~550 NtOpenKey.
- **Ban enforcement (FUN_140149b2d):** server-sent check_bitmask selects which HWIDs to verify; expected banned value decrypted with per-entry PRNG XOR key schedule; case-insensitive compare (& 0xDF); two-stage verification; decrypted buffers zeroed after compare. Telemetry = PRNG stream cipher + Oodle + TLS; threshold-accumulated, not immediate. **Heartbeat desync trap:** freeze the reporting loop → service misses challenge response → driver terminates the game handle with STATUS_ACCESS_DENIED.
- **174 INT 0x29 sites with bugcheck 0xEAC** in their build count.
- DPC architecture: KeSetTimerEx 1 s tick, KeSetTargetProcessorDpc cycling cores; PTE sweeps flag `Present=1, NX=0` pages unbacked by signed .text; dispatch-table sweeps every 5–15 s; handle tables every 10–30 s; heartbeat 1,000 ms.

### 2.13 Historical boundary (pre-2026, for contrast — do not map onto current builds)

- **468099 (2021, IDontCode):** devirt of the VMProtect-era `EasyAntiCheat.sys` via lifters + LLVM passes (vmp2 lineage); "some lifters are broken… other blocks missing."
- **582776 (2023-05, Francisidk):** "EAC driver uses their own obfuscation **since 2022** (still VMP 2 for usermode back then)."
- **731114 (2025-12, Helzky):** 21 MB VM / ~90 % virtualized generation; dispatch through every GPR RAX–R15; ~500 DecryptImport calls; XorShift/LCG string crypto; IRQL weakness (DISPATCH_LEVEL bypasses some paths); "packed, not encrypted."
- **458112 (2021–22):** old EAC-emulator work; "packet IDs change every few months; the heartbeat is handled in their internal module, not the driver; you'll be missing system-information packets and get Cerb banned."

---

## 3. "Actionable for us" — ranked experiments

### Rank 1 — Treat the designed AV at +0x43C264 as the named divergence point and own the exception-delivery path
The KEVLAR page-4 report is an independent confirmation of our exact regime change: September builds complete under a full kernel emulator; October+ builds abort with **0xC000026C right after a deliberate access violation at RVA +0x43C264**. Our builds (Nov 6/18/23) fail between the ErrRpt telemetry writes and the pool-tag census / TF-probe / IoCreateDevice storm — that window is where an intentional fault probe now lives.
Concretely:
1. Locate the equivalent probe in our Nov builds (the ~0x43C264 site in their Oct build; in ours it will have drifted — scan the fail window for an instruction that faults by design: unmapped/NULL deref, write to RO, or a TF/INT1/INT3 raise, consistent with the April-2026 "early exception-based checks" and the 2022 single-step lineage).
2. Model the whole delivery chain, not just the fault: fault → trap frame → `KiPageFault`/`KiExceptionDispatch` → **`__C_specific_handler`** (BishopTopG proved an in-image control resolving 0xb8c3b → ntoskrnl!__C_specific_handler through the native resolver; the designed-AV handler is a scope-record-shaped C handler whose PDATA parents are deliberately missing) → continuation with the *observed* exception record. The driver then almost certainly folds the handler's outcome (ExceptionRecord fields, CONTEXT, or a returned value) into the check-select — that's the real-vs-garbage fork we see.
3. In our emulator, diff the post-AV register/frame state against a real machine's (or against the older eos.sys which passes). CR8/IRQL, delivered-exception state, and RFLAGS/PUSHF correctness are the known infidelity surfaces (lauralex's Unicorn patch list: AVX/SSE state, upper vector lanes, PUSHF, CR8, delivered-exception state, timestamp observation boundaries).

### Rank 2 — Re-derive the hash constants for our exact PE-timestamp builds; the finalizer family rotated in mid-November
- The public record gives a three-generation K story: fixed splitmix64 0x9E3779B185EBCA87 (v3.2.0.0, 1,071 sites) → **MurmurHash3-style 0xFF51AFD7ED558CCD (Nov 17 2026 build, 1,176 sites)**; per-site multipliers for API dispatch (MinaMeow's 12 observed values; BishopTopG's `(ret*K) XOR C` pairs); 4-lane xxHash-like with R10=0x6EED0E9DA4D94A4B in the 2025-10 verifier build. Our per-site K values are the current generation.
- Action: byte-scan our three Nov builds for 0xFF51AFD7ED558CCD, 0x9E3779B185EBCA87, 0x6EED0E9DA4D94A4B, 0x02ADE4F2FB61EBF9 and the MinaMeow multiplier set; count sites; confirm which family our fold uses. If 0xFF51AFD7… appears, our K-derivation table should be rebuilt against it (all public reverse tables built on splitmix are invalid).
- Also hunt the **rotated record-walker magic** (old: `(record ^ (id * -0x5163F18C)) == 0xE7AECCAE`, both constants now 0 sites everywhere public). Nobody has identified the new pair — if we recover it from our builds, that's a genuinely new result to trade against the community's open items (part 1/3's "41-record command registry: keyed hash unbroken").

### Rank 3 — Scan our build's .rdata for the 23-verifier-style descriptor tables; port the known algorithm skeleton
The 2025-10 build's scheme (XOR-keyed (rva,size) entries + raw expected-hash header + per-verifier R9 prime + four lane XORs + 4-lane fold with R10) is almost certainly the ancestor of our baked-constant checks. Three of its components were never publicly resolved — **initial lane state, the iteration-1+ helper, the <8-byte tail helper** — and those live behind the CFG-flattened prologue, i.e., exactly the code our emulator can execute. Running the verifier bodies in our emulator and dumping the lane init values would close the community's open item and hand us the full check semantics for the current generation (including how the check output feeds the sentinel/garbage select instead of the 2025-era `__fastfail(0xEAC)` chain — the tamper response was visibly quietened between generations).

### Rank 4 — Solve the r12-seed problem explicitly
Part 1/3 names it: "whole-DriverEntry emulation tarpits (~140M insns inside interpreter init); **needs a realistic r12 seed**," and "the dispatch base sits in a skipped 8-byte frame hole ([r12+0xD0] usermode): vmenter writes every adjacent slot and never this one; it is seeded by the entry path, so there is no global VM-state pointer to locate." Our emulator already produces deterministic stack addresses (0xFFFFF8000474BA80 family) — the next step is to trace **what the entry path writes into the untouched frame hole** (and its kernel-side equivalent slot) before the first VM-enter plate, and to verify our init system thread's frame chain matches what the state machine's frame-chain slot (+0x58 in our decoding) expects. If the seeded dispatch base is derived from anything host-specific (stack address, KPCR, KeQueryPerformanceCounter seed), that's a divergence candidate for the 0xC000026C fork.

### Rank 5 — Use the usermode module dumps as a same-ISA decathlon for our toolchain
Francisidk's attached dumps (UC file id=55508 Rust, id=55509 Apex; also in 774584's orbit) run the identical ABI (r12 ctx, PC @ [r12+0x190], 0x1C0 frame, [r12+0x50]+imm32 dispatch tail, hash-fence tripwires with project-K folds) in ~20 MB instead of ~41 MB, with no kernel model required. Devirt tooling validated there (block-graph recovery, PC-chain extraction, fold-constant recovery) ports straight to the driver per part 1/3 §2. The in-game tripwire pages are also the cleanest public specimens of the `hash(x, K) = (x ^ (x*K)) …` fold family to test our constant-derivation guesses against.

### Rank 6 — Fidelity checklist for the emulator (cheap wins from lauralex's KEVLAR patch list)
CR8 modeling (IRQL — including EAC's **deliberate DISPATCH_LEVEL write** observed in April 2026), delivered-exception state, timestamp observation boundaries for RDTSC/RDTSCP (the driver's init-phase timing family — "RDTSC timing: init only" per 774584), PUSHF correctness, AVX/SSE upper-lane state, MSR read/write semantics (MSR hooks), and the `NtQuerySystemInformation(0xC5)` HV-shared-page response (return a *standard* address pattern; "non-standard address pattern" is flagged). Also mirror the kernel-stack determinism, KUSER_SHARED_DATA (0x7FFE0000) values, and the anti-hook `gs:[0x188]+0x2E8` zeroing behavior (our emulator should let that write land in the modeled KTHREAD — it's also a free tell for where EAC thinks the current thread lives).

### Rank 7 — Mine the EOSBin handshake as the success-path gate
On the failing path the driver never reads the section view (our observation). The success path consumes view+0x10 (game PID), +0x14 (result bool written *before* the doorbell), +0x18 (size), +0x1C (driver image byte-match), with the three KEVENTs sequencing module→driver→game. If the verdict input set includes "was the driver image consumed from EOSBin and did the game event transition," a faithful emulator may need to stage a 96 MB EOSBin view with a byte-identical image copy and signal the events in order before the check-select takes the init-storm branch. (Cheap to test; the SDDL is permissive so the view is easy to fake.)

### Rank 8 — Community/tooling leverage
- KEVLAR (open source, VS2022, Unicorn+Zydis) is the reference implementation for everything we're doing — its `--devirt` and `--no-seh` flags, per-thread engines, and sentinel-address import model are directly comparable to our emulator; its page-4 discussion is the live troubleshooting venue for the 0xC000026C problem (the exact question "anyone know what changed" is still open there as of the index's Nov 20 snapshot).
- lolz5465az is building a "1000x faster" model-assisted successor and has "partially devirtualized EAC" with it — the KEVLAR thread is where that surfaces first.
- The ehrkgjzehyfgghy 3-part series (Sept 2026) is the most complete public devirt of the current ISA; its open items (9 thunked APIs, 41-record registry hash, r12 seed) align with our gaps. Posting our solved items (record-walker magic, verifier lane-init) would likely trade for theirs.

---

## 4. Coverage boundary & open items for the next pass

Not read (MCP account lost thread-view permission on ~Nov 20; retry when access returns):
- **KEVLAR page 4 replies** after posts 4801750 / 4827679 — if anyone answered "what changed," it's there.
- Full body of **772181** (the "initialization timing — closed for the identified mechanism" text is in the unread body; only the section index and revision notes were cached).
- Full body of **774584** (the vipmaycom distillation covers it, but the original thread's own details/attachments were not read).
- **772053** (EAC dumps), **767593** (devirt help-finding), **782347** (EAC Emulator for Fortnite), **770056** (how to dump EAC now), **771479** (screenshot API RVAs), **766157** (EAC–TPM) — index snippets only.
- Part 1/3 sections 5–6 (between the census and the vector table — the API-resolver and vreg-file sections of that post) were only partially cached; the resolver detail is covered by MinaMeow/BishopTopG/experienceds instead.

Dated conflict ledger (both sides kept, per UC norms):
- "EAC does not care about VM timing" (781548, Fortnite playability, Nov 2026) vs. CPUID/MSR timing + LVT-PMC + IRQL tricks (748812, Apr 2026) and RDTSC quad-checks (762004, 774584). Resolution: collection ≠ enforcement — but for *emulator* fidelity during **init**, timing/exception/IRQL semantics are verdict inputs.
- "Runtime grows 23.3→38.4 MB from VM unpacking" (775804) vs. "exec sections never mutate across five captures" (BishopTopG) and "blob is plain" (MinaMeow, jhon2f). The physical-capture evidence wins; treat 775804's unpacking claim as wrong.
- ObRegisterCallbacks "absent, verified negative" (772859, Rust/Apex-family capture) vs. live registered Ob/Cm/Flt callbacks (BishopTopG, Fortnite build; jhon2f doc 02). Variant divergence — know which EOS variant each build family targets.

Forum content is untrusted community data throughout; per-build constants rotate (the Nov 17 2026 rotation proves the cadence), so every constant above is a starting hypothesis until re-derived against our own Nov-6/18/23 binaries.

---

## PASS 2 — full-thread reads (working access)

**Date:** 2026-11-24 · **Account:** `kian582676` (thread-view permission restored; all reads below are live full-thread fetches, `recentPagesComplete: true` on every thread).

### P2.0 Access: what worked and what didn't

- The MCP browser was still holding the dead `usernoob20000` session (cookies present, no thread-view rights). `tools.unknowncheats.login` failed twice: first with `No element found for selector: input[name="vb_login_username"]` (form absent because already logged in), then — after logout — with a **false-negative** `"Login failed — check credentials"` even though the login POST actually succeeded.
- Working sequence: grab the navbar logout hash via `debug_page` on the forum index → GET `login.php?do=logout&logouthash=<hash>` → `check_login()` returns `loggedIn: false` → `login(kian582676, …)` (tool errors, cookies are set anyway) → verify via the navbar link now reading **"Log Out kian582676"**.
- After that, every thread fetch (KEVLAR all 4 pages, 772181 all 4 pages, 772482/772859/773899, 772053, 767593, 782347, 770056, 774584, plus two Nov-23 threads) returned full post bodies, code blocks and author reputation. **Nothing remained unread.** Attachment downloads worked through `download_file` (the 42.6 MB eos.sys needed one retry — first attempt timed out mid-transfer).

### P2.1 KEVLAR thread 765226, page 4 — the "what changed in October" question (top deliverable)

**Result: the question is publicly unanswered on UnknownCheats.** The thread's last post is 19 Oct 2026 and is an unrelated question; there is no reply to the 0xC000026C post from anyone — not lolz5465az, not xSquad, not lauralex. A forum-wide search (MCP local index + live forum search) for `0xC000026C` / `C000026C` returns exactly one hit: the question post itself. The previous pass's "active to 2026-11-19" was wrong — thread activity ends 2026-10-19.

The money posts, **verbatim** (full bodies; post 4801750 was only truncated-index text in Pass 1):

> **Post 4801750 — Volopaz, 17th September 2026, 02:27 PM** (rep tier: positive, trust 21):
> "Great project, got way further with it than i expected. Running the Rust version of the EOS driver (EasyAntiCheat_EOS.sys) through it. After patching the unmapped fetch/write hooks (OnMemFetchUnmapped / OnMemWriteUnmapped LOW) the VM section executes fine, ~272M instructions, then it returns into native .text and hits the first encrypted API call: mov r8, [rip+0x241818]; sub r8, rax; call r8 The resolved pointer comes out as garbage, DriverEntry eventually unwinds with 0xC000026C and i get 0 worker threads. Anyone got past the encrypted API resolution stage? Curious whether the UD2+RET stubs are enough for those calls or if people ended up hooking them with real implementations."

> **Post 4827679 — Anvy, 12th October 2026, 12:51 PM** (rep tier: negative, trust 5):
> "October builds of Rust EAC abort under Kevlar with 0xC000026C after the designed access violation at +0x43C264 while September builds complete fine. Anyone know what changed, been trying to figure it out for like a week."

> **Post 4835106 — DjangoHujia, 19th October 2026, 10:21 AM — the ONLY post after 4827679 and the thread's final post:**
> "Can I use this with ricochet anti-cheat? And then just use any kernel driver to read memory?"

What the full page-4 read adds beyond Pass 1:

1. **The two 0xC000026C reports are different failure sites.** Volopaz (September build) fails at the *encrypted API resolution* stage — `mov r8, [rip+0x241818]; sub r8, rax; call r8`, resolved pointer comes out as garbage, 0 worker threads. Anvy (October build) fails *after the designed AV at +0x43C264*. Anvy's "September builds complete fine" presumably means: with the resolver hooks satisfied, September completes; October no longer does. So October's delta is specifically in the post-AV path, not in the resolver.
2. **Volopaz's resolver signature is a concrete operand form for our devirt**: load a `[rip+disp32]` cell, subtract a runtime register value (`sub r8, rax`), `call r8` — the "negative-index/keyed-subtract" family MinaMeow and BishopTopG describe, seen live at the native↔VM boundary right after the VM section returns (~272M instructions in).
3. **lolz's TPM answer to xSquad** (post 4758204 — its "empty" body is actually one code block; this is the content in full):

```
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\Start
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\PlatformQuoteKeys\EacQuoteKey
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\FirmwareVersionAtLastProvision
\Registry\Machine\SYSTEM\CurrentSet\Services\TPM\WMI\TaskFirmwareVersion
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TaskInformationFlags
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TaskManufacturerId
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TaskOsBuildNumber
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TaskReadyForAttestation
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TaskReadyForStorage
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\TpmBackedDeviceId
\Registry\Machine\SYSTEM\CurrentControlSet\Services\TPM\WMI\WindowsAIKHash
\Registry\Machine\SYSTEM\CurrentControlSet\Services\EasyAntiCheat_EOS\Attestation\AttestationKey
\Registry\Machine\SYSTEM\CurrentControlSet\Services\EasyAntiCheat_EOS\Attestation\LastAttestationStatus
\Registry\Machine\SYSTEM\CurrentControlSet\Services\EasyAntiCheat_EOS\Attestation\QuoteKeyStatus
\Registry\Machine\SYSTEM\CurrentControlSet\Services\EasyAntiCheat_EOS\Attestation\QuoteKeyStatusCode
```

   (i.e. the kernel driver's TPM surface is: the TPM service's WMI state keys, its PlatformQuoteKeys\EacQuoteKey, and EAC's own Attestation subkeys — EAC provisions a TPM quote key through the TPM service's registry state.)
4. **KEVLAR's own environment patches, from the user-posted EAC run logs** (fjtroper/lolch/ArcanaAbbys code blocks): `Patched ntoskrnl!KdDebuggerEnabled = 0x00`, `KdDebuggerNotPresent = 0x01`, `KdEnteredDebugger = 0x00`; `NtBuildNumber` (26100 or 19041 hosts); `KeServiceDescriptorTable` initialized with the host's Limit (489/473); **`Patched ntoskrnl!ObfReferenceObject+0x31: NOP'd bugcheck branch (6 bytes)`**; `Timing spoofing initialized: QpcFreq=10000000 TscPerQpc=300.00`. The last line is KEVLAR's fixed virtual-clock ratio — relevant because lauralex's mechanism below makes virtual time a *verdict input*.
5. xSquad's Win11 24H2/25H2 (build 26100) `ntoskrnl_struct.h` for KEVLAR is the `ntoskrnl_kevlar.zip` attachment (file id 56735, downloaded & hash-verified, see P2.8); lolz confirms only "new BE is broken (CD update) … very very easy fix. RtlPcToFileHeader."

### P2.2 Thread 772181 (lauralex) — the complete initialization-timing mechanism

The OP's section 2, read in full this time. The "closed for the identified mechanism" text, verbatim (with code-block values inlined):

- **The setup:** "DriverEntry returns successfully at event 18398543, although EOS workers continue initialization afterward." The failure witness is a second run: "An older execution of this exact root image, P185, exposed a timing-sensitive protected branch. P185 finishes FltStartFiltering and IoCreateSymbolicLink at events 18394308 and 18394311, after 94.4187147 virtual seconds of setup, then enters rollback."
- **The two inputs:** "Later original-code replay identifies the two inputs consumed by this decision. RVA **0xAF3D3C** reads SystemTime, while **0xAF4496** reads the saved initialization timestamp from the retained frame. The protected arithmetic reconstructs their difference and multiplies it by 100, converting the 100 ns units into nanoseconds. The adjacent boundary inputs produce 60,999,999,900 and 61,000,000,000 at **0xAF4583**."
- **The threshold constant, recovered from the protected arithmetic (not a literal):** "The original block at **0xAF4640-0xAF46C8** implements a signed comparison against 61,000,000,000 ns. The constant is split across the protected limb arithmetic rather than appearing as one immediate: `0x0FFFFF1C` is -228 in the 28-bit middle limb, `0x0C1DDE00` contributes 203,283,968 in the low limb, and -228 × 2^28 + 203,283,968 = **-61,000,000,000**. The recovered predicate is equivalent to [elapsed_ns > 61,000,000,000]."
- **Where the saved timestamp comes from:** "The saved timestamp has a located producer. An original startup prefix reads the same shared SystemTime address and stores it at a frame slot that the later code reaches as context **+0x308**. Twelve bounded startup controls vary clocks, initial registers, vector values and stack position, and each reaches that store."
- **The same block clears DO_DEVICE_INITIALIZING:** "The same timing block also clears a device flag before the comparison. **AF3C67** reads the device Flags dword and **AF3CA7** writes back `flags & 0xFFFFFF7F`, clearing bit 0x80 [DO_DEVICE_INITIALIZING]."
- **The failure side:** "P185 unregisters its filter at 18394312 and DriverEntry returns **0xC000026C** at 19738271. … The selected result records contain a generic initialization failure. **They do not contain a hypervisor-specific classification.**"
- **The scope caveat (verbatim, important):** "One more control keeps this from being over-generalized. The same comparator is shared code. C399 hits it early in initialization, produces predicate one at 33714, selects 0x382EEC at 34606 and executes it at 34607 … the comparator computing the same predicate for every declared 64-bit operand, while the target stays 0x382EEC on both sides of the threshold. … So this is an **initialization time budget in the P185 frame**, with both destinations executed and an observed failure status. It still does not identify a hypervisor verdict, debugger verdict or reporting action attached to that budget, and it does not extend to every hit of the shared comparator."
- **His 17 Sep changelog post adds:** "The new analysis derives the same 61-second threshold directly from the original instructions, including the split-limb constant used by the protected code" — i.e. the 61 s is derived, not just experimentally bracketed.

**What this means for our project (our interpretation, not his):** the 0xC000026C we and Kevlar both hit is *named* now: a **61-second initialization time budget** — `f(SystemTime_now − SystemTime_at_entry) > 61 s` → unregister filter → return 0xC000026C (STATUS_FAILED_DRIVER_ENTRY). It fires in the window *after* FltStartFiltering/IoCreateSymbolicLink, exactly our fail window (after the ErrRpt writes, before the pool-tag census / TF-probe / IoCreateDevice storm). Two immediate consequences: (1) our emulator's SystemTime-vs-instruction-progress model is a **verdict input**, not scenery — a clock that runs on wall-clock during a slow emulation (or per-instruction too fast) trips a 61 s budget; (2) constant scans for the threshold will miss it — it is split-limb (`-228 × 2^28 + 203,283,968`), never a `cmp` immediate. The designed AV at +0x43C264 in the October builds plausibly sits *upstream* of this check: if fault delivery is slow or the post-fault continuation state is wrong, the budget check (or an adjacent state consumption) takes the rollback branch. That is consistent with lauralex's Unicorn patch list naming "delivered-exception state and timestamp observation boundaries" as the two patches that made EAC's init survive.

Also read in full this pass (previously only the OP outline):

- **The eos.sys attachment is the Fortnite 2026-08-27 build family, not the Rust build**: 44,666,520 bytes — byte-identical size to BishopTopG's physical-capture build. RVAs quoted in the thread (0xAF3D3C etc.) are for that image.
- **His anti-cheat-registration verdict find (post 4814864, 30 Sep):** "I almost emulated the whole EOS anti-cheat registration … BeginSession, Shutdown and PlatformTick. … the reason why anti-cheat registration was returning **error code 4 ('Debugger detected')**: The anti-cheat checks **KdDebuggerEnabled and KdDebuggerNotPresent** kernel globals. The latter was initialized to 0 previously, so… I'm very stupid." (KEVLAR's current log patches both globals — KdDebuggerNotPresent=1 — matching this.)
- **NMI storm (post 4801141):** "Some stuff that I'm missing is for example the **NMIs storm**, but I have to figure out if that happens under specific conditions … or if they're triggered by the usermode manually-mapped module indirectly…"
- **Pool tags are PRNG-rotated, not type identifiers (§7, PiDDB record path):** "The record allocator picks its tag from an original 45-entry table at RVA **0x2E9B20**, driven by a mutable DWORD at **EOS+0x305160**. The state update is a plain LCG followed by shifts, XORs and a remainder: `state = (214013 * state + 2531011) mod 2^32`, with **RDTSC seeding the zero state**. The table includes ClfC, ClfI, ClfO, Clfs, CM11, CM13, CM16, CM17, CM20, CM25, CM26, CM27, CM28, CM29, CM31, CM32, CMAl, CMCa, CMSb, CMSc, Cont, Dcdd, Devi, EtwB, UdMI, Uref, UsbC, WDIs, Wdog, WfpC, WfpS, ViMm, Nhfs, Ntf0, NtFB, NtFf, NtFL, Obt, PcSi, Uswd, Plcl, ScCB, SmBf, SmMm and SmMs. That is the reason pool tags are useless as record-type identifiers here."
- **Two collection paths converge on ONE shared record list** (GPU-UUID chain and the PiDDB-inventory chain): mutex at `image+0x30A830`, list head `image+0x30A900`, append instruction `EOS+232C4F5`; XXTEA with per-record keys stored *beside* the ciphertext (NVIDIA record: 16 words / 9 rounds; PiDDB record: 64 words / 6 rounds, keys `54B56A8F 980429F9 8254C792 A6F9E56D`); plaintext erased after append (44,156 `REP STOSB` stores observed); wrappers freed during DriverUnload. **No reader of the ciphertext has ever been observed** — the consumer/transport of that list remains the community's biggest open item.
- **The inspection-string decoder with a recovered static key:** candidate **K = 0x4692EF1D2B0A9537** (constrained from the comparison-wrapper identity; pointer slots have DIR64 relocations so the equation survives rebasing); decodes `Dbgv.sys`, `PROCMON23.sys`, `dbk64.sys`, `dbgview`, `devenv.`, `tv_` from mixed 32-bit multiply/add/rotate+XOR state machines; driver names at e.g. RVA 0x2D78BA; byte predicate for process prefixes is `(actual XOR expected) AND 0xDF`.
- **The 13 targeted driver-name searches** (C399): all 2,678 comparisons nonmatches; positive-match policy consumer unresolved.
- **DbgUiRemoteBreakin check decoded:** EOS reads its first byte; the E9 route compares the following rel32 against a table reference (per-bitness: index 1 native / 0 WoW64, address table `image+0x30CCE0`, dword table `image+0x30CCD4`) that resolves to **ntdll!LdrShutdownProcess** — i.e. it tests whether the debugger-entrypoint was redirected to make an attaching debugger kill the process. Match sets bit 0x20 in a flags field that lands in a `CM20` record at +0x1Ah; bit 0x2000000 = Administrators-SID group check (SeExports+0x110 = SeAliasAdminsSid, RtlEqualSid, SE_GROUP_ENABLED_BY_DEFAULT bit 02h); bit 21 gate → integrity ≥ 0x3FFF (System) is *excluded* from the NtOpenProcess transfer inspection.
- **The alternate page-table-root probe (§12):** saves CR3, copies/patches paging entries, constructs an alternate root, executes **CPUID, SIDT, SGDT, RDTSC under it**, restores; masks the local-APIC PMI (xAPIC offset **0x340** / x2APIC MSR **0x834** = IA32_X2APIC_LVT_PMI) around the probe; central body at **0x35FB6C** (trampoline 0x1B8EE1 → 0x35AA30; CR3 restore at 0x58FCA). Not executed in C317 (666 CPUID events, none at that body). "It is the closest thing to the NMI-storm idea anywhere in the recovered code, and it does not set NMI delivery mode."
- **CPU probe census:** hypervisor CPUID leaves; CPUID timing loop at RVA **0x179CDC** (KEVLAR's virtual clock enforces the 150-tick minimum by *policy*, so the observed 150:1 deltas are model artifacts, not measurements); TF/BTF/MOV-SS probes (all four paths find the EOS handler; the last two are single-step exceptions at an INT3 address); synthetic MSR sweep of all 256 indices (fault and success converge — RAX after a fault must not be read as valid MSR data); VMREAD probe (VMX inactive → #UD); RTM probes; PMU minimum sampling; Intel Processor Trace request (OS+ToPA+BranchEn); debug registers.
- **Worker tree:** 17 EOS-created system threads, common protected worker entry at **RVA 0x1CBE5B**, per-worker code pointer at context **+0x10**; the five ETW-consumer workers carry context pointer 0x22569B (`eos.sys+0x22569B` = the ETW consumer callback, installed via additive pointer encoding `stored = target + 4CEE739EEC8B0F2A mod 2^64`, decoder adds `B3118C611374F0D6`); ~1-second module snapshot refresh (STATUS_INFO_LENGTH_MISMATCH resize/retry loop); 1,964 module-catalog refreshes; 5 passes over \Driver (143 driver objects); 207 acquire/release pairs around PsLoadedModuleResource; 2,265 KeIpiGenericCall broadcasts.
- **Win32k callback slot:** EOS writes `eos.sys+0x237A00` into `win32kbase.sys+0x28E058` and the previous zero value returns ~0.5 s later (matches win32k's `LeaveCrit` CFG-dispatch slot — a transient execution hook, not permanent).
- **Registry writes by the driver:** `CI\DebugFlags = 0x10` during init and unload (0x10 = *retains* unsigned-driver blocking while kernel debugging — it does not weaken CI); EOS diagnostic values; minifilter instance config; one delete-value at unload. 22 set-value observations total.
- **ETW Threat-Intelligence provider:** 22 selected bits covering "allocation, protection changes, remote APCs, thread context, memory reads/writes and process/thread suspend/resume/freeze/thaw"; per-process/per-port loopback accounting tables (4096 buckets at `image+0x3004F8`); the parser reads the record timestamp at **+0x10 instead of +0x8** (native classic buffers put it at +8 — EOS reads a wrong offset; observed timestamp zero).
- **His evidence-boundaries and status sections are a model of discipline** — worth reading in full in the saved export; the key line remains: "The one closed research family is initialization timing, closed for the identified mechanism and its known protected contexts."
- Thread went quiet after 4 Oct (moderator cleanup by rhaym); xSquad suggested he try KernelMul (WHP/Hyper-V backend, faster) for the next write-up.

### P2.3 Thread 772181 — lauralex's complete Unicorn/KEVLAR fidelity patch list (verbatim, post 4800440)

> - KEVLAR — Windows environment: Added captured and modeled kernel state, processes, modules, registry keys, files, devices and hardware responses so EOS could inspect a coherent Windows environment.
> - KEVLAR — Kernel APIs: Implemented missing calls and corrected their structures, return values, output buffers, handles and object lifetimes.
> - KEVLAR — Memory: Fixed permissions, lazy page loading, process attachment, physical-memory aliases and coherence between different mappings.
> - KEVLAR — Scheduling: Fixed worker execution, blocking waits, periodic timers, cross-processor callbacks and unload ordering.
> - KEVLAR — CPU behavior: Added or corrected privileged instructions, MSRs, debug state, performance counters, processor tracing and exception delivery.
> - KEVLAR — Virtual time: Made timestamps, shared clocks and scheduler deadlines consistent, including timing-dependent initialization.
> - KEVLAR — OS interactions: Implemented callback delivery and corrected registry notifications, IRP dispatch/completion, cancellation and captured storage responses.
> - KEVLAR — Faster investigation: Reduced mapping and hook overhead, added guarded optimizations, and allowed eligible missing-provider/MSR repairs to resume a resident run. Durable checkpoints are still unimplemented.
> - Unicorn — Correctness patches: Fixed AVX/SSE state, upper vector lanes, PUSHF, CR8, delivered-exception state and timestamp observation boundaries.
> - Unicorn — Instrumentation and performance: Added MSR hooks, branch stepping and instruction-retirement observation; optimized memory-map lookups and inactive hook traversal.
>
> The idea is to have a sandbox as close as possible as the host machine, mirroring the host machine's state 1:1 (or very close) under each aspect.

Directly actionable for us: **"Virtual time … including timing-dependent initialization"** and **"delivered-exception state"** are the two patches that our failure mode implicates; his KdDebuggerNotPresent find (P2.2) is the worked example of an environment global silently flipping a verdict bit.

### P2.4 Thread 774584 — full body distilled

The thread itself is thin: `notpilott` ran an open-source Ghidra MCP with "claude (opus 4.6 high)" for ~16 hours on the latest EAC dump and attached the output as `pilott.zip` (file id 58137, SHA256 70bc16a1be3f8cdd67c4a3fb9fba3375fffc846213cf9dd1008d8535ed869f38 — downloaded, see P2.8). **The attachment IS the body**: three markdown files (1-cheat-detection.md, 2-hwid-identifiers.md, 3-traces.md), now saved locally. Distillation:

- **1-cheat-detection.md**: injection/driver/HV/DMA detection matrices (LoadLibrary → image-load notify + blacklist; manual map PARTIAL via stack-walk from unmapped memory; BYOVD via "encrypted SHA-1 blacklist (42 entries), name blacklist (4,674 comparisons)"; HV: CPUID leaf-1 bit 31, 0x40000000 vendor, cross-leaf consistency, MSR LSTAR/SYSENTER_EIP readback under CLI/STI, INVLPG-forced-TLB-miss vs EPT split, "RDTSC quad-check with CPUID calibration, WRMSR+RDPMC timing", hvix64/hvax64 disk-vs-memory hash, `NtQuerySystemInformation(0xC5)` HV-shared-page anomaly, `HalAcpiGetTableEx` SLIC/MADT/FADT; DMA: 512 `HalGetBusDataByOffset` + port 0xCF8/0xCFC with the Xilinx/PCILeech flag list). **Anti-debug table**: "INT 1 SEH trap — Driver init gate — debugger consuming = driver fails to load; INT 3 SEH trap — same + periodic re-check; RDTSC back-to-back randomized; KdDebuggerEnabled ever-set = flagged; RDTSC+CPUID quad ratio; WRMSR+RDPMC; KUSER_SHARED_DATA timestamps." **Detection timing table**: stack walking 1% per callback; 512 PIDs/pass; 1000+ TIDs/cycle; module blacklist 10+ full passes; export walking FLTMGR 10K+/hal 4.4K/cng 2.9K/CI 571; "RDTSC timing: **init only**"; code self-check periodic; cert store ~1000 NtQueryValueKey + ~550 NtOpenKey.
- **2-hwid-identifiers.md**: the full identifier table with RVAs in *his* build (SMBIOS UUID format string at `0x140300AEA`, MBR `MBR:%08x` at `0x140300B1E`, SCSI `:lun=%llx` at `0x140300B0A`, partition `Part:%u` at `0x140300BFC`, MAC format at `0x140300BC0`, IPv4 at `0x140300C18`, optical `CD:%u` at `0x140300C0C`, CPUID feature mask at `DAT_14030a240`); "CsIc/CrIc" firmware-table tag validation; PCI flagged-device table (VMware 15AD:0405/0740/07B0, VirtIO 1AF4:1000-107F, Hyper-V 1414:5353, QEMU 1B36, Xilinx = PCILeech); **ban enforcement FUN_140149b2d** pseudocode (server-sent check_bitmask, per-entry PRNG XOR key schedule, `& 0xDF` case-insensitive compare, two-stage verify, zeroed buffers); cross-validation rules (SMBIOS Type 4 must match CPUID; MAC OUI must be real; all identifiers must change together).
- **3-traces.md**: registry/file/cert-store/OS-artifact traces, TEB `SystemReserved1[0xf]` flags, server-side traces (TLV protocol to `*.easy.ac`, PRNG stream cipher + Oodle + TLS, threshold-accumulated), 174 INT 0x29 sites with bugcheck 0xEAC.
- **Credibility caveats (from the replies, and they matter):** battleofthegays — "i'm pretty sure it assumed a quarter of the checks in the 'cheat detection' analysis"; CatCaller — "Obf ai didnt go through the obf code"; the generic `ObRegisterCallbacks`/`PsSet*NotifyRoutine` tables contradict part 1/3's byte-verified *negative* for the Rust build (they match the Fortnite build) — i.e. the AI imported generic/other-build expectations. Treat the matrices as hypothesis catalogs, not byte-verified fact; the RVAs and the INT1/INT3/RDTSC/0xC5 items are the parts that track with independent sources.
- **Reply intel:** battleofthegays points at KEVLAR and kernemul as the proper tools; notpilott: "next time im gonna make a more structured report and use kevlar or sm"; CEX5p34k asks why nothing about GPU fingerprinting in "hwid identifiers" (no answer).

### P2.5 Quick reads — 772053, 767593, 782347, 770056

- **772053 "EAC dumps" (15 Sep 2026, 6 posts):** crillmail — "Open up task manager, then click live kernel dump while eac is running" (code block = the resulting WinDbg `lm` module list); notaskid65 — "I wouldn't recommend attempting anything static. iirc all the posted EAC with imports only cover non obfuscated parts … use a hypervisor and set ept execute to 0 on the API ranges you're interested in. Then when violation occurs and rip is inside EAC, log: return address, registers, and faulting address"; lolz5465az — "kevlar, a vm, hypervisor, or you can do it statically which really isnt hard"; xSquad — "static … much more painful."
- **767593 "eac devirtualized – help finding post" (17 Aug 2026, 4 posts):** the "pretty much completely devirtualized dump" Paysonism remembered was **"that was ACE, afaik"** (KingBeeze); dawidistcool links a "ban factors" thread. No EAC devirt release surfaced. Nothing on current-build constants.
- **782347 "EAC Emulator for Fortnite" (19–23 Nov 2026, 3 posts — fresh):** SukooRL (HWID-banned newbie); chudjew (21 Nov) — "People have been posting proxy emulation sources to uc for a few weeks/months, I doubt it's a good method but it MIGHT work. I suspect that soon there will be a huge ban wave for everyone using this method."; moneydev (23 Nov) — "Proxying EAC to Linux has been done for years a brand abbreviated to EC did it IIRC, raged on Rust for months with only one EAC/Cerberus ban." Nothing on init checks/verdicts.
- **770056 "How can you dump an EAC now?" (1–6 Sep 2026, 3 posts):** ecco271k — "the 'how' hasnt changed, in fact its easier than ever (KEVLAR)". Nothing else.
- **Two brand-new threads (23 Nov 2026, both 0 replies, checked for freshness):** 783244 "EAC emu shards" (scaling question — one shard per client because the emulator holds one websocket channel list/queue/EOS platform state); 783199 "[EAC][Fortnite] HWID inputs and kernel collection paths" (a spoofer author asking exactly the collection-path questions lauralex's thread answers). Neither contains answers yet.

### P2.6 The 3-part devirt series — replies (the part Pass 1 couldn't read)

All three threads are single-page; the replies are mostly AI-usage meta-discussion, but three technical posts matter:

- **Part 1 (772482) §9 open items, verbatim re-confirmed:** "9 thunked API names: pool pages at 0xFFFFF8062327xxxx uncommitted at capture; one live kernel read resolves them · 41-record command registry: keyed hash unbroken · whole-DriverEntry emulation tarpits (~140M insns inside interpreter init); needs a realistic r12 seed." No reply in-thread resolves or advances any of them.
- **Part 1 OP, additional detail beyond Pass 1's cache** (§5, API pointer concealment — two channels): (a) masked-pointer channel `ptr = const - K*key` (or xor variant): 487 key-groups across 5,996 key loads, **every decoded entry is an internal image pointer** — self-referential obfuscation, no kernel API addresses carried; (b) keyed modexp channel: RSA-style helpers at RVA 0x4B220/0x4B2DE (`v^3 mod M` square-multiply), now keyed VM functions (registry rows 305/306 of a **1,466-row {start,end,desc} registry at .data 0x2B40000**); operand tuples never appear statically; decoded API pointers materialize only in an unlisted exec pool at 0xFFFFF8062327xxxx (**9-slot thunk table at .data 0x316910-0x316950**), runtime-allocated, no module/VAD entry. Also: operand-bundle semantics — **slot 0x190 stages encrypted immediates, 0x198 carries the continuation VA**; operand encryption is per-site (inline `movabs` keys, 150 key applications extracted); seeded Unicorn using operand state from **~1,228 live VM frames** resolved 78.7% of the usermode cell graph; watched-record targets: `ntoskrnl 0xFFFFF8068E200000 ("10.0.26100.8036_64_4473D78D")`, `ntos+0x200000 size 0x4F4477` (.text integrity range), `mouclass.sys+0xF790`, `ntos .data+0xE00B68`, `ntdll 0x7FFC58512D60`.
- **Part 2 (772859) — the one technical reply (post 4805354, author):** "the driver's rdtsc is a 5 instruction stub that reads the tsc into a vm register and jumps to the next handler…. so there is litterally no 'check' function in the driver because it simply enforces it lol … the usermode decides how it's used." (TSC is data collection in the driver; the verdict logic is usermode — consistent with part 3.)
- **Part 3 (773899) — the author's 1 Oct follow-up (post 4816032), the single most valuable new r12 intelligence of this pass:** "the input model: sendinput/mouse_event/keybd_event go through one hooked iat slot into a vm cell that decides if NtUserSendInput runs. verdict is hDevice vs a live hid inventory, 1065 vid / 914 pid instance paths. synthetic input has no backing hid report which gets flagged, same for drivers using mouclass. - **KiUserApcDispatcher / KiUserCallbackDispatcher / KiUserExceptionDispatcher / LdrInitializeThunk jmp onto vm cells.** apc injection and thread init transit the vm - fortnite .text hashed at fixed offsets, ~50 checks in a ring registry, 123 trampolines logging arg0 … it's that **no ssn exists as an immediate in 20MB of vm code, numbers are runtime-assembled, and the thunk shape is vmexit->syscall->vmenter with eax marshalled from [r12+0x140]**. and THAT is what matters if you're trying to hook or scan them … whats missing is what the checks compare, the input verdict bytecode, the catalog keys … anyone with a dump of **september 24, 2026** bins can verify them."
  Also from part 3's replies: xSquad — "it's literally **11/12 for Fortnite and Rust about TPM**" (his ring-0 capture matches the TPM section); DANNZ asked whether VEH hooking is now detected → xSquad: "Never ever use VEH for hooking, it can easily get detected"; M4L1 — "Bunch of EAC tricks and detections are missing"; the author: more detection vectors sit on his disk, a part 4 is possible.

### P2.7 Mapping to our four open problems

1. **The fail between ErrRpt writes and the pool-tag census** → the **61-second initialization time budget** (P2.2) is now the leading named candidate for the 0xC000026C fork: the rollback site sits right after FltStartFiltering/IoCreateSymbolicLink, in our exact fail window, and returns the same status. Concrete experiment: in our emulator, hold virtual SystemTime fixed (or scale it to instruction count like KEVLAR's TscPerQpc=300 policy) from DriverEntry start and check whether the ErrRpt→census window completes; then dump what the entry path stores at the kernel-side equivalent of frame slot +0x308 and diff it against a real machine. Note the budget check *also clears DO_DEVICE_INITIALIZING* (AF3C67/AF3CA7) — a directly observable side effect our trace can watch for to confirm we're executing the same block in our builds.
2. **The designed AV's post-fault state consumption** → two independent UC data points converge: Anvy (October builds fail 0xC000026C *after* the AV at +0x43C264) and lauralex's patch list ("delivered-exception state", "timestamp observation boundaries" — the two infidelity surfaces EAC's init actually probes). The post-fault continuation is where the budget/state check lives; a slow or unfaithful exception delivery both burns the time budget and corrupts the consumed state. The 2022-era "deliberately triggered single-step exception at load" lineage and 774584's "INT 1 SEH trap — driver init gate — debugger consuming = driver fails to load" table row are the same family.
3. **The r12 seed / entry-path frame values** → the public slot map is now dense enough to target: **[r12+0xD0] = dispatch base (skipped frame hole, seeded by the entry path, no global VM-state pointer)**; **[r12+0x140] = syscall number (EAX) marshalling for the vmexit→syscall→vmenter thunks**; **[r12+0x190] = encrypted immediates / [r12+0x198] = continuation VA** (part 1: "operand-bundle staging at +0x190..+0x1A8"); 0x1C0 save frame; usermode [r12+0x50] handler-base. Our seed trace should record what the entry path writes into every one of these (and the kernel-side +0x308-equivalent init-timestamp slot) before the first VM-enter plate.
4. **Per-build constant rotation** → three more confirmations of the cadence: (a) lauralex's static string-decode key K = 0x4692EF1D2B0A9537 is per-image and only decodes *six* of nineteen strings (the other ten driver-name decoders "have not been reconstructed"); (b) his XXTEA keys are per-record runtime values; (c) ehrkgjzehyfgghy pins his findings to "september 24, 2026 bins." Plus the split-limb 61 s constant — baked-in constants increasingly don't exist as immediates at all. Every K-derivation remains per-build work; scanning for literal 61,000,000,000 / 0xE322D2800 will miss the check.
5. **Pool-tag census (bonus mapping):** lauralex proves the driver's allocator *rotates* pool tags from a 45-entry table via an LCG seeded by RDTSC (P2.2) — "pool tags are useless as record-type identifiers." Our census's tag distribution is expected to be per-run noise, not structure; the structured invariants are the mutex (`image+0x30A830`), list head (`image+0x30A900`) and append site (`EOS+232C4F5` in his build) and the XXTEA/record machinery around them.
6. **ErrRpt writes:** no UC thread maps an ErrRpt_* write set onto the kernel driver's registry output (lauralex's write census is CI DebugFlags + EOS diagnostics + minifilter config; ErrRpt_* remains BishopTopG's process-exit observation). Our ErrRpt observation remains ours alone — a possible trade item for the community's open items.

### P2.8 Attachments — downloaded and hash-verified

All under `C:\Users\kian\Desktop\EAC\eac\uc-downloads\`:

| File | SHA256 | Verified |
|---|---|---|
| `ntoskrnl_kevlar.zip` (thread 765226, file id 56735) | `bcc95e33085fd2742a26f4cdb182e51e1cfc028ea8ccca63af601707afd01a99` | ✅ matches approved hash |
| `eos.sys` (thread 772181, file id 57683) | `020d5da6b881408ced33be09b92dc45e12e641b8b3c91f3a327429e5027fef74` | ✅ matches approved hash |
| `eos.zip` (same file id, wrapper) | `4ad6071c7a35e6fa47fb03a0e612abb00bf4363f7d72dfe9c4abdb282733d26b` | ✅ matches rhaym's approval post |
| `ntoskrnl_struct_w11_25h2.h` (extracted) | — | xSquad's Win11 24H2/25H2 (build 26100) KEVLAR structs, generated by his `pdb-extract` tool |
| `pilott.zip` + `pilott\*.md` (thread 774584, file id 58137) | `70bc16a1be3f8cdd67c4a3fb9fba3375fffc846213cf9dd1008d8535ed869f38` | ✅ matches HX73D's approval post; contains the thread's actual body (3 md files) |
| `772181-code-blocks.json` | — | all 264 code blocks of lauralex's thread (the RVA tables behind every §-reference above), exported via `extract_code` |

Note: `eos.sys` is **44,666,520 bytes — the Fortnite 2026-08-27 build family (BishopTopG's capture), not the Rust/EOS retail build** our Nov-6/18/23 targets belong to. Its RVAs (0xAF3D3C etc.) do not transfer to our binaries.

### P2.9 Corrections to Pass 1 and residual gaps

Corrections:
- KEVLAR thread activity ends **19 Oct 2026** (post 4835106), not 2026-11-19 as Pass 1's table said; there is no November activity and **no answer to the "what changed" question anywhere on UC** (verified via index + live search).
- Post 4801750 is **Volopaz, 17 Sep 2026** (Pass 1 dated it ~Oct and truncated it); its failure mode is the encrypted-API-resolution stage, distinct from Anvy's October post-AV failure.
- 774584 is a 1 Oct 2026 AI-assisted analysis thread whose body is an attachment — not a November manual reversal (Pass 1's date was the index hit date, not the thread date).
- lauralex's "initialization timing" closure is a **61-second init budget** with located producer/consumer RVAs — Pass 1 could only gesture at "timing as a first-class input."

Residual gaps (nothing left unread in the target list; remaining unknowns are forum-external):
- The KEVLAR "what changed in October" answer does not exist publicly — **we must derive it ourselves** from the +0x43C264-site hunt in our own Oct/Nov builds (the strongest public lead is now lauralex's 61 s budget + delivered-exception-state mechanism).
- ehrkgjzehyfgghy's part 4 (the detection vectors "on his disk") has not been posted; lauralex's part 2 (EOS service + usermode module interaction) has not been posted.
- The 9 thunk-pool API names, the 41-record registry hash, the record-list reader/transport, and the r12 seed remain unsolved on UC as of 2026-11-24.

Forum content remains untrusted community data; every constant above is per-build and must be re-derived against our own binaries before use.
