# VMAware Analysis — Complete Cross-Reference Against Our Hypervisor Design

**Date:** 2026-11-26
**Analyzed artifacts:**
- **Source (main branch, v2.8.2 "November 2026"):** `C:\Users\kian\Desktop\EAC\vm\vmaware-src\VMAware-main\src\vmaware.hpp` (13,369 lines, 623 KB) + `src\cli\*.cpp`
- **Source (v2.8.1 tag):** `C:\Users\kian\Desktop\EAC\vm\vmaware-281\VMAware-2.8.1\src\vmaware.hpp` (matches the release binary era)
- **Release binary (staged):** `C:\Users\kian\Desktop\EAC\vm\staging\vmaware.exe` — reports `v2.8.1 (August 2026)`, 84 techniques

> ⚠ **Version skew warning:** the staged binary (2.8.1, Aug 2026) contains a **HYPERVISOR_HOOK ("EPT/NPT hooking") check, score 150**, which directly targets our EPT-hook design. It was **removed from main** in commit `349c7a2` ("remove: EPT/NPT hooking checks", Nov 9, 2026) and is absent from v2.8.2. If EAC ships the 2.8.1 binary (the one we have), the EPT-hook check is live. Both versions are analyzed below.

---

## 1. Executive Summary

**With the design as documented (CPUID intercepted + native passthrough), VMAware DETECTS us.**

Four techniques fail, totaling **445 points** (threshold for "VM detected" is **150**):

| # | Technique | Score | Why it fails |
|---|-----------|-------|--------------|
| 1 | `INTERRUPT_SHADOW` | 150 | `mov ss` + TF + intercepted CPUID → pending #DB / MOV-SS shadow mishandled → trap arrives at wrong RIP (or VM-entry invalid-state failure) |
| 2 | `EIP_OVERFLOW` | 150 | iretq into compat mode at `0xFFFFFFFE` + CPUID exit → naive `RIP += 2` = `0x100000000` (no 32-bit EIP wrap) → wrong fault / VM-entry failure |
| 3 | `SINGLE_STEP` | 100 | TF set, CPUID exit, pending trap lost → guest resumes at deliberately-invalid `0xC7 0xB2` → `#UD` instead of `#DB` |
| 4 | `TIMER` | 45 | Measures CPUID latency vs a serialize-barrier using a **cross-core software counter** (not RDTSC!) → sees the VM-exit round trip (~10× native) → ratio ≥ 2.75 |

**The single root cause is CPUID interception.** Our "transient one-shot TSC concealment after CPUID exits" is useless against VMAware — `TIMER` measures with a shared-memory counter incremented by a busy thread on another core, which no TSC manipulation can hide. **Native CPUID passthrough requires no interception at all**: on bare metal, leaf 1 ECX bit 31 is naturally 0 (hardware never auto-sets it — only a hypervisor that wants to advertise sets it), leaf 0x40000000 returns all-zeros, and leaf 0x40000001 returns 0. There is nothing to conceal.

**Removing CPUID interception fixes all four failures simultaneously** and makes the TSC-concealment subsystem unnecessary.

**Second finding (2.8.1 binary only):** `HYPERVISOR_HOOK` (150 pts) detects any EPT hook that splits exec vs. read/write views on a page it probes (ntdll `.text` first, then its own image page). Our hooks must never target ntdll or VMAware/EAC-scanner image pages. Its second half (ERMSB/#DB probe) passes because we never intercept #DB.

**With CPUID interception removed and EPT hooks off ntdll/scanner pages: every check passes** and the CLI prints `CONCLUSION: Running on bare metal` (0 points; only the machine-local GPU gamma false-positive of 20 pts may appear, as it does on the operator's box today — see §8).

---

## 2. How VMAware's Scoring Works (v2.8.2, same model in 2.8.1)

### Constants (`vmaware.hpp:893-895`)
```cpp
static constexpr u16 threshold_score = 150;       /* Standard threshold score */
static constexpr u16 high_threshold_score = 300;  /* --high-threshold */
static constexpr bool SHORTCUT = true;            /* stop once threshold met */
```

### Technique table (2.8.2, Windows-relevant portion; `vmaware.hpp:15571-15670`)
```cpp
{ VM::TRAP,{ 150, VM::trap } },
{ VM::KVM_INTERCEPTION,{ 150, VM::kvm_interception } },
{ VM::SVM_EXCEPTIONS,{ 95, VM::svm_exceptions } },
{ VM::MEASURED_BOOT,{ 150, VM::measured_boot } },
{ VM::INTERRUPT_SHADOW,{ 150, VM::interrupt_shadow } },
{ VM::EIP_OVERFLOW,{ 150, VM::eip_overflow } },
{ VM::SINGLE_STEP,{ 100, VM::single_step } },
{ VM::TPM,{ 45, VM::tpm } },
{ VM::VCPU_SCHEDULING,{ 100, VM::vcpu_scheduling } },   /* experimental */
{ VM::NVRAM,{ 100, VM::nvram } },
{ VM::CPU_HEURISTIC,{ 90, VM::cpu_heuristic } },
{ VM::ACPI_SIGNATURE,{ 100, VM::acpi_signature } },
{ VM::POWER_CAPABILITIES,{ 25, VM::power_capabilities } },
{ VM::GPU_CAPABILITIES,{ 20, VM::gpu_capabilities } },
{ VM::MSR,{ 100, VM::msr } },
{ VM::VIRTUAL_PROCESSORS,{ 100, VM::virtual_processors } },
{ VM::WINE,{ 150, VM::wine } },
{ VM::DBVM,{ 150, VM::dbvm } },
{ VM::UD,{ 100, VM::ud } },
{ VM::DRIVERS,{ 50, VM::drivers } },
{ VM::HANDLES,{ 100, VM::device_handles } },
{ VM::KERNEL_OBJECTS,{ 100, VM::kernel_objects } },
{ VM::EMULATION,{ 100, VM::emulation } },               /* experimental */
{ VM::DLL,{ 50, VM::dll } },
{ VM::DISPLAY,{ 25, VM::display } },
{ VM::VIRTUAL_REGISTRY,{ 100, VM::virtual_registry } },
{ VM::MUTEX,{ 100, VM::mutex } },
{ VM::VPC_INVALID,{ 75, VM::vpc_invalid } },
{ VM::VMWARE_STR,{ 35, VM::vmware_str } },
{ VM::GAMARUE,{ 30, VM::gamarue } },
{ VM::CUCKOO,{ 30, VM::cuckoo } },
/* Windows + Linux */
{ VM::FIRMWARE,{ 100, VM::firmware } },
{ VM::DISK,{ 150, VM::disk } },
{ VM::DEVICES,{ 95, VM::devices } },
{ VM::SYSTEM_REGISTERS,{ 50, VM::system_registers } },
{ VM::BOOT_LOGO,{ 90, VM::boot_logo } },
{ VM::AZURE,{ 30, VM::azure } },
/* Cross-platform */
{ VM::TIMER,{ 45, VM::timer } },
{ VM::VMID,{ 100, VM::vmid } },
{ VM::CPU_BRAND,{ 95, VM::cpu_brand } },
{ VM::CPUID_SIGNATURE,{ 95, VM::cpuid_signature } },
{ VM::HYPERVISOR_STR,{ 150, VM::hypervisor_str } },
{ VM::HYPERVISOR_BIT,{ 150, VM::hypervisor_bit } },
{ VM::BOCHS_CPU,{ 100, VM::bochs_cpu } },
{ VM::KGT_SIGNATURE,{ 80, VM::intel_kgt_signature } }
```
(2.8.1 additionally registers `{VM::HYPERVISOR_HOOK,{150, VM::hypervisor_hook}}` at `vmaware-281:15822`.)

### Accumulation (`run_all`, `vmaware.hpp:14867-14927`)
```cpp
static run_result run_all(const flagset& flags, const bool shortcut = false) noexcept {
    ...
    for (size_t i = technique_begin; i < technique_end; ++i) {      /* enum order */
        const technique& tech = tech_table[i];
        if (!tech.run || core::is_disabled(flags, static_cast<u8>(i))) continue;
        vmaware_technique res;
        if (ec.executed[i]) res = ec.cache[i];                     /* cached (CLI runs checker() first) */
        else { res = tech.run(); ec.cache[i] = res; ec.executed[i] = true; }

        if (res.detected) {
            const u8 pts = (res.score > 0) ? res.score : tech.points;
            result.points += pts;
            result.detected_count++;
            ...brand_scores[...]++...
        }
        if (shortcut && (result.points >= threshold_points)) return result;   /* early exit */
    }
```

### Verdict functions (`vmaware.hpp:15104-15129`)
```cpp
static bool detect(...) {
    const u16 points = core::run_all(flags, SHORTCUT);
    const u16 threshold = ...HIGH_THRESHOLD ? 300 : 150;
    return (points >= threshold);                 /* ≥150 = "VM", <150 = "bare metal" */
}

static u8 percentage(...) {
    const u16 points = core::run_all(flags, SHORTCUT);
    ...
    if (points >= threshold) return 100;          /* 100% ⟺ detected */
    if (points >= 100) return 99;
    return static_cast<u8>(std::min<u16>(points, 99));
}
```

**Key facts:**
- **"VM detected" = accumulated points ≥ 150** (300 with `--high-threshold`). One 150-point technique alone is enough.
- `percentage()` is capped: 100 only when detected; 100–149 points → 99%.
- `detect()`/`percentage()` use the **SHORTCUT**: once ≥150 points is reached, remaining techniques are skipped (execution order = enum order, Windows checks first). `detected_count()` (`vmaware.hpp:15337`) runs **without** shortcut, so the "VM detections: X/84" summary counts everything.
- Brand: each technique can carry a brand (`KVM`, `VMWARE`, …); brand tallies pick the winner, with merge rules for combos (QEMU+KVM etc.). Our failures return brand-less `true`, so the brand stays `Unknown` while `is_vm = true`.
- **Experimental note:** in 2.8.2, `VCPU_SCHEDULING` and `EMULATION` run **by default** (`generate_default()` sets all technique bits; `vmaware.hpp:14932-14955`). The CLI flag `--experimental` **disables** them (confusingly named — see help text: "`--experimental` disable experimental techniques").

---

## 3. CLI Modes (there is no `--hypervisor` flag)

From `src/cli/main.cpp:58-93` (help text) and `output.cpp:419-468`:

| Mode | Behavior |
|------|----------|
| *(no args)* | Full summary: runs every technique (incl. experimental in 2.8.2), prints the per-check table + `VM brand / VM type / VM likeliness % / VM confirmation / VM detections X/N / CONCLUSION` |
| `--all` / `-a` | Same set but re-enables anything disabled via `--disable`, and prints unsupported/OS-inapplicable techniques too (`generate_all()`, `vmaware.hpp:14957`) |
| `--detect` / `-d` | Prints `1` (VM) or `0` (bare metal) — `VM::detect()` |
| `--stdout` / `-s` | **Exit code only: 0 = VM detected, 1 = bare metal** (inverted logic: `return !VM::detect(...)`) |
| `--percent` / `-p` | Prints 0–100 |
| `--brand` / `-b` | Brand string (`Unknown` if none) |
| `--type` / `-t` | "VM type" string — this is the closest thing to a "hypervisor mode": returns `Hypervisor (Type 1)`, `Hypervisor (Type 2)`, `Sandbox`, `Emulator`, `Container`, `Host machine`, `Unknown` (`vmaware.hpp:15352-15435`) |
| `--conclusion` / `-c` | Human conclusion string |
| `--json` | Writes JSON: `is_detected, brand, conclusion, percentage, detected_technique_count, vm_type, detected_techniques[]` (`output.cpp:348-413`) — **this is the machine-readable form EAC would consume** |
| `--number` / `-n` | Total technique count (84 on the 2.8.1 binary, 80 in 2.8.2) |
| `--high-threshold` | Threshold 150 → 300 |
| `--dynamic` | 8-way conclusion wording instead of 2-way |
| `--experimental` | **Disables** VCPU_SCHEDULING + EMULATION |
| `--disable <tech>` | Disable specific techniques by name |
| `--detected-only`, `--verbose`, `--enums`, `--no-ansi`, `--rich`, `--output`, `--disable-notes` | Output shaping |

Non-dynamic conclusion logic (`vmaware.hpp:15448+`): `percentage ≤ 20 → "Very unlikely"` … `is_vm → "Running inside a VM"`, else `"Running on bare metal"`.

---

## 4. Detailed Per-Check Analysis

Legend: **PASS** = cannot detect our design · **FAIL** = detects our design as documented · **COND** = conditional (depends on an aspect not pinned in the design notes).

Our design recap: CPUID intercepted w/ full native passthrough; CR4.VMXE hidden via read-shadow; TSC concealment after CPUID exits; LBR save-controls; MSR bitmap traps only IA32_TSC (0x10); VMX instructions in guest → #UD injected; EPT 2MB identity + exec-shadow/read-original hooks; VPID/INVPCID on; pin-based controls 0 (no NMI/EXTINT exits); empty exception bitmap; no I/O exits; descriptor tables native; VBS/HVCI off on target.

### 4.1 Cross-platform CPUID checks

#### 4.1.1 HYPERVISOR_BIT — 150 pts — **PASS**
```cpp
// vmaware.hpp:4604-4632
cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::features);   // leaf 1
constexpr u32 HYPERVISOR_MASK = (1u << 31);
...
if (ecx & HYPERVISOR_MASK) { ... return true; }
```
Reads CPUID.1.ECX[31]. Hardware **never auto-sets** this bit; a hypervisor sets it only if it deliberately advertises itself. Our passthrough returns the native value → bit clear → not detected. (If we stop intercepting CPUID entirely, it is clear natively too.) The check has Hyper-V root-partition special-casing via `util::hyper_x()`; with Hyper-V/VBS off, `CPUID.1.ECX[31]=0` → `hyper_x()==HYPERV_UNKNOWN`, no special path.

#### 4.1.2 HYPERVISOR_STR — 150 pts — **PASS**
```cpp
// vmaware.hpp:4641-4662
cpu::cpuid(regs, cpu::leaf::hypervisor);               // leaf 0x40000000
std::memcpy(out, regs, sizeof(regs));
return (strlen(out + 4) >= 4);                          // EBX:ECX:EDX as string
```
On bare metal, leaf 0x40000000 returns EAX=0 (max hypervisor leaf = 0) and EBX/ECX/EDX = 0 → empty string → not detected. True with interception (passthrough) or without.

#### 4.1.3 VMID — 100 pts — **PASS**
```cpp
// vmaware.hpp:4531-4541 + vmid_template at 1340-1418
return ( cpu::vmid_template(cpu::leaf::basic_info) ||      // "GenuineIntel" → no brand match
         cpu::vmid_template(cpu::leaf::hypervisor) ||      // 0x40000000 → empty
         cpu::vmid_template(cpu::leaf::hv_enlightenment)); // 0x40000100 → empty
```
`vmid_template` string-matches the 12-byte vendor at leaves 0, 0x40000000, 0x40000100 against 27 known signatures (`"VMwareVMware"`, `"KVMKVMKVM"`, `"Microsoft Hv"`, …). Native values match none → PASS.

#### 4.1.4 CPUID_SIGNATURE — 95 pts — **PASS**
```cpp
// vmaware.hpp:4747-4765: leaf 0x40000001 EAX == 0x00766853 (SimpleVisor)?
cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::hv_interface);
if (eax == simplevisor) return core::add(brand_enum::SIMPLEVISOR);
```
Then, on Intel, it pins the thread to one CPU and cross-checks topology leaves:
```cpp
// vmaware.hpp:4893-4923
/* leaf 1 EBX[31:24] Initial APIC ID vs leaf 0x0B/0x1F x2APIC ID */
if (vb_edx < 255 && (vb_edx & 0xFF) != initial_apic_id) return true;
...
/* leaf 0x0B vs 0x1F x2APIC IDs */
if (vb_level != 0 && vb_edx != v1f_edx) return true;
```
And the final trap (catches hypervisors that answer 0x40000000 but not other reserved leaves):
```cpp
// vmaware.hpp:4956-4978
constexpr u32 invalid_leaf = 0x04201337u;
constexpr u32 hv_leaf = 0x40000000u;
cpu::cpuid(inv.data(), invalid_leaf, subleaf);
cpu::cpuid(hv.data(), hv_leaf, subleaf);
return inv != hv;    // reserved leaf result must equal 0x40000000 result on real HW
```
Our handler forwards native results for **every** leaf (both 0x04201337 and 0x40000000 hit native hardware) → all comparisons consistent → PASS. This check exists to catch hypervisors that *spoof* CPUID values; pure passthrough is invisible to it. (It also passes if CPUID is not intercepted at all.)

#### 4.1.5 CPU_BRAND — 95 pts — **PASS**
```cpp
// vmaware.hpp:4549-4595
const char* brand = cpu::get_brand();   // CPUID 0x80000002-4
if (string::starts_with(brand, "QEMU Virtual CPU version")) ...
checks[] = { "qemu","kvm","vbox","virtualbox","bhyve","parallels" };
if (find(brand,"monitor") || find(brand,"hypervisor") || find(brand,"hvisor")) return true;
```
Native brand (e.g. `Intel(R) Core(TM) i7-...`) matches nothing → PASS.

#### 4.1.6 BOCHS_CPU — 100 pts — **PASS**
```cpp
// vmaware.hpp:4672-4738
if (intel) { if (strcmp(brand, "              Intel(R) Pentium(R) 4 CPU        ") == 0 || ...) → BOCHS }
else if (amd) { ...AMD Athlon(tm) processor..., K8 easter-egg leaf 0x8FFFFFFF ECX==0 → BOCHS }
```
Real Intel CPU: brand ≠ Bochs string; the AMD path is not taken → PASS.

#### 4.1.7 KGT_SIGNATURE — 80 pts — **PASS**
```cpp
// vmaware.hpp:5032-5049
cpu::cpuid(unused, unused, ecx, edx, cpu::leaf::hv_privileges);  // 0x40000003
if (ecx == 0x4D4D5645 /* 'EVMM' */ && edx == 0x43544E49 /* 'INTC' */) → INTEL_KGT
```
Native 0x40000003 returns zeros → PASS.

#### 4.1.8 VIRTUAL_PROCESSORS — 100 pts — **PASS**
```cpp
// vmaware.hpp:10513-10534
__cpuid(regs, cpu::leaf::hypervisor);          // 0x40000000
const u32 max_leaf = regs[0];
if (max_leaf < cpu::leaf::hv_processors /*0x40000005*/ || max_leaf > 0x400000FFu) return false;
__cpuid(regs, cpu::leaf::hv_processors);
if (max_virtual_processors == 0xFFFFFFFF || max_logical_processors == 0) return true;
```
EAX at 0x40000000 = 0 → early return → PASS.

### 4.2 Instruction / exception behavior checks (the ones that bite us)

#### 4.2.1 TIMER — 45 pts — **FAIL** (with CPUID interception; PASS without)

`vmaware.hpp:5058-5491`. This is a two-part latency measurement. Part 1 — CPUID vs a serialize barrier, using a **software counter on a second core** (this is the part that defeats our TSC concealment):

```cpp
// counter thread on a different core, vmaware.hpp:5168-5203
while (!state.test_done.load(...)) { TICK512(); ... }        // state.counter++ forever

// measurement, engine::execute_timer, vmaware.hpp:2241-2297
r_pre = *counter_ptr; emit_barrier(barrier_tag()); r_post = *counter_ptr;   // reference: SERIALIZE/LFENCE/MFENCE
...
v_pre = *counter_ptr;
__asm__ volatile ("cpuid" : ...);                                          // or __cpuid(dummy, 0)
v_post = *counter_ptr;
```
Verdict:
```cpp
// vmaware.hpp:5457-5478
const double latency_ratio = best_ref_l ? (double)best_cpuid_l / (double)best_ref_l : 0;
if (latency_ratio >= threshold /* 2.75 */) hypervisor_detected = true;      // VMEXIT latency
else if (best_cpuid_l >= 12000 || best_ref_l >= 12000) hypervisor_detected = true;

const double exception_ratio = best_db_l ? (double)best_db_l / (double)best_api_l : 0.0;
if (exception_ratio >= 2.5) hypervisor_detected = true;                     // #DB interception
```
Part 2 compares TF-#DB delivery latency vs `ZwRaiseException` (targets hypervisors that intercept #DB — Hyper-V does; **we don't**, so part 2 passes).

**Why we fail part 1:** each guest CPUID costs a full VM-exit/VM-entry round trip (~1000–2000 cycles) on top of native CPUID (~100–150 cycles); the barrier instruction doesn't exit. The measured ratio is roughly `(2 cross-core reads + cpuid + exit) / (2 cross-core reads + barrier)` ≈ 3–10 ≥ 2.75. Best-of-5-trials with interquartile-mean filtering removes noise; pinning + priority boost removes scheduler noise; `VirtualLock` removes page-fault noise. There is no realistic exit path fast enough to stay under 2.75 while still intercepting. **The RDTSC one-shot concealment is irrelevant: the clock is a shared-memory counter, not the TSC.**

**Fix:** remove the CPUID-exiting control bit entirely (recommended — see §6). Note this also makes the "TSC concealment after CPUID exits" subsystem dead code — with no CPUID exits there is nothing to conceal.

#### 4.2.2 INTERRUPT_SHADOW — 150 pts — **FAIL** (with CPUID interception; PASS without)

`vmaware.hpp:11014-11196`. The stub:
```cpp
// vmaware.hpp:489-504
static const unsigned char cpuid_blockstep_stub[] = {
    0x53,                                /* 0:  push rbx */
    ...
    0x9D,                                /* 13: popfq          <- TF was set via [rsp]|0x100 */
    0x8E, 0xD0,                          /* 14: mov ss, ax     <- MOV SS shadow starts */
    0x0F, 0xA2,                          /* 16: cpuid          <- buggy hypervisor traps here */
    0x5B,                                /* 18: pop rbx        <- bare metal traps here */
    ...
};
```
Expected bare-metal behavior: `popfq` sets TF → the trap after `mov ss` is held by the MOV-SS shadow → shadow closes after the *following* instruction (`cpuid`) → pending #DB fires at offset **18**. The check:
```cpp
// vmaware.hpp:11168-11176
baremetal_target_ip = reinterpret_cast<ULONG_PTR>(cpuid_blockstep_stub) + 18;
__try { memory::execute(cpuid_blockstep_stub); }
__except (exception_handler::execute(...)) { }
if (anomaly_detected || trap_ip == 0 || trap_ip != baremetal_target_ip) hypervisor_detected = true;
```
Any wrong-exception (e.g. #UD, which KVM injects for RDPRU) or wrong-RIP counts as detection. An AMD-only RDPRU variant (`rdpru_blockstep_stub`, offset 21) runs only when `CPUID.80000008.EBX[4]` — skipped on Intel.

**Why we fail:** our CPUID exit occurs *instead of* the guest retiring `cpuid`, while the guest is inside the MOV-SS blocking window with a pending TF trap. The VMCS saves this as `GUEST_INTERRUPTIBILITY."blocking by MOV SS"=1` (+ pending debug state). A naive handler that just emulates CPUID, advances RIP to 18, and VM-enters:
- leaves the shadow active → the instruction at 18 executes under it → #DB arrives one boundary late → `trap_ip = 19 ≠ 18` → **detected**; or
- if pending-#DB (BS) is also recorded, VM-entry with "blocking by MOV SS" + pending BS trips the VM-entry consistency check → **VM-entry failure (crash path)**; or
- if the pending trap is dropped → `trap_ip == 0` → **detected**.

**Fix:** remove CPUID interception (native execution → identical to bare metal). If CPUID must stay intercepted, the handler must (a) clear `blocking by MOV SS` in `GUEST_INTERRUPTIBILITY` when it emulates the completion of the shadowed instruction, and (b) re-inject the pending #DB as a **trap at the boundary** (VM-entry event injection, vector 1, type=trap, at the post-cpuid RIP, or via `VMCS_GUEST_PENDING_DEBUG_EXCEPTIONS.BS` with the shadow cleared) so the #DB fires *before* the next guest instruction.

#### 4.2.3 SINGLE_STEP — 100 pts — **FAIL** (with CPUID interception; PASS without)

`vmaware.hpp:12803-12899`. Stub (2.8.2 `cpuid_singlestep_stub`, `vmaware.hpp:571-579`; 2.8.1 `singlestep_stub` is identical logic):
```cpp
0x49, 0x89, 0xD8,                         /* mov r8, rbx */
0x9C,                                     /* pushfq */
0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* or [rsp], 0x100 (set TF) */
0x9D,                                     /* popfq */
0x0F, 0xA2,                               /* cpuid */
0xC7, 0xB2,                               /* db 0xC7, 0xB2  (C7 /4 = #UD!) */
0xC3                                      /* ret */
```
```cpp
// vmaware.hpp:12850-12862
__try { memory::execute(cpuid_singlestep_stub); }
__except (...) {
    if (exc_code_cpuid == EXCEPTION_SINGLE_STEP) cpuid_is_vm = false;  // bare metal: #DB right after CPUID
}
/* anything else (#UD from 0xC7/0xB2, or no exception) → VM */
```
Bare metal: TF set by `popfq` → `cpuid` retires → #DB trap fires **after cpuid, before the next instruction** → `EXCEPTION_SINGLE_STEP` → passes. 

**Why we fail:** the CPUID exit happens before the trap boundary; after our handler forwards values and advances RIP, the trap for the cpuid boundary never fires (there was no hardware instruction retirement). Guest resumes at `0xC7 0xB2` (ModRM `B2` = reg field 4 → `C7 /4` → guaranteed `#UD`) → `EXCEPTION_ILLEGAL_INSTRUCTION` → detected. The comment in VMAware says it exactly: *"hypervisor delayed the trap flag over cpuid, execution fell through into the bad bytes"*.

**Fix:** remove CPUID interception, or on any instruction-exit with guest `RFLAGS.TF=1`, inject the pending #DB trap at the boundary before resuming (same mechanism as §4.2.2).

#### 4.2.4 EIP_OVERFLOW — 150 pts — **FAIL** (with CPUID interception; PASS without)

`vmaware.hpp:12908-13095`. Maps a page at `0xFFFF0000`, puts `cpuid` (0F A2) at `0xFFFFFFFE`, then `iretq` into **32-bit compatibility mode** (CS=0x23) with RIP=0xFFFFFFFE:
```cpp
// vmaware.hpp:13041-13069
u8* execution_target = reinterpret_cast<u8*>(boundary_base) + 0xFFFEULL;
execution_target[0] = 0x0F; execution_target[1] = 0xA2;    // cpuid at 0xFFFFFFFE
...
frame.ip = 0xFFFFFFFEULL; frame.cs = 0x23;                 // compat mode
memory::execute(switch_stub, &frame, stack32_ptr, &saved_rsp);   // iretq
```
```cpp
// vmaware.hpp:12977-12984 (VEH)
if (fault_ip == 0x0 && cs_reg == 0x23) { hypervisor_detected = false; }  // bare metal: EIP wraps to 0 → #PF at RIP 0
```
On real hardware the 32-bit EIP wraps: `0xFFFFFFFE + 2 = 0x00000000` → #PF fetching at 0 with CS=0x23.

**Why we fail:** our CPUID exit handler does 64-bit `RIP += VM_exit_instruction_length` → `RIP = 0x100000000`. VM-entering a compat-mode guest with RIP ≥ 2^32 violates the VM-entry guest-state checks (invalid guest state → VM-entry failure / crash path), or if it somehow proceeds, the #PF reports the wrong RIP → VEH never clears the flag → **detected**.

**Fix:** remove CPUID interception; or mask `RIP &= 0xFFFFFFFF` when the guest is in compatibility mode (check CS.L==0 in VMX mode) before resuming.

#### 4.2.5 TRAP — 150 pts — **PASS**
`vmaware.hpp:10825-10983`. Intel-only (AMD returns false); mobile-SKU bailout by brand letter `U`. Sets a DR0 hardware breakpoint at `trampoline_stub+14` (the instruction right after `cpuid`) **and** TF, then:
```cpp
// vmaware.hpp:10940-10954
constexpr u64 required_bits = (1ULL << 14) | 1ULL; /* DR6 BS | B0 */
const u64 status = info->ContextRecord->Dr6;
if ((status & required_bits) != required_bits) { ... *ctx->hypervisor_caught = true; }
...
if (hit_count != 1) hypervisor_caught = true;    /* trap swallowed */
```
On Intel, simultaneous TF + DR0 fires one #DB with **both** DR6.BS and DR6.B0 set. We never intercept #DB (empty exception bitmap), and **DR0–DR7 are not VMCS guest fields** — they are not touched by VMX transitions, so the guest's DR state stays native. IA32_DEBUGCTL (LBR) is the only debug MSR the VMCS swaps, and it does not affect DR6. Exception delivered natively, DR6 = BS|B0, RIP correct → PASS.

#### 4.2.6 UD — 100 pts — **PASS**
```cpp
// vmaware.hpp:10991-11006
static const unsigned char ud_stub[] = { 0x0F, 0x0B, 0xC3 }; /* ud2; ret */
__try { memory::execute(ud_stub); }
__except (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION ? ... ) { saw_ud = true; }
return !saw_ud;
```
`ud2` raises a native #UD (empty exception bitmap → not intercepted) → PASS. (Our "VMX instructions → #UD injected" policy concerns VMCALL etc., not UD itself.)

#### 4.2.7 DBVM — 150 pts — **PASS**
Two sub-checks, `vmaware.hpp:11204-11393` (2.8.2; 2.8.1 equivalent at 11489-11613):

**(a) try_keys** — executes a `vmcall` (Intel) with DBVM magic (`level2pass = 0xFEDCBA98`):
```cpp
__try { memory::execute(target_stub, &vcall_info, &vmcall_result); }
__except (EXCEPTION_EXECUTE_HANDLER) { vmcall_result = 0; }
return (((vmcall_result >> 24) & 0xFF) == 0xCE);    // DBVM status
```
VMCALL in VMX non-root always VM-exits to us; our design injects #UD (same as bare metal, where VMCALL outside VMX is #UD). The SEH handler zeroes the result → 0xCE check fails → not DBVM → PASS. ⚠ The #UD injection must be a proper *fault at the VMCALL RIP* (do **not** advance RIP before injecting), or the stub's following `ret` executes and the result is a silent success — either way no 0xCE status, but a corrupted advance could trip other heuristics.

**(b) try_icebp** — executes `ICEBP` (0xF1, `int1`):
```cpp
// 2.8.2: vmaware.hpp:11316-11338
if (exception_code == EXCEPTION_SINGLE_STEP) {
    if (exception_rip != (stub_base_addr + 1)) *rip_failed_out = true;   // must advance RIP past 1-byte ICEBP
}
if (invalid_fault) return true;          // #UD/#GP at the ICEBP itself → detected
if (!step_triggered) return true;        // swallowed → detected
```
(2.8.1 variant additionally sets DR0–DR3 exec breakpoints and verifies DR7/DR6 restoration.) ICEBP is vector 1; our exception bitmap is empty → delivered natively, trap semantics, RIP advanced → #DB at `stub+1` → PASS.

#### 4.2.8 MSR — 100 pts — **PASS**
```cpp
// vmaware.hpp:12546, 12723-12731
constexpr u32 random_msr = 0xDEADBEEFu;
...
if (try_read(random_msr))  { vma_debug("MSR: Detected hypervisor not correctly handling #GP on read");  return true; }
if (try_write(random_msr, 0ULL)) { ... return true; }
```
RDMSR/WRMSR of an unimplemented MSR must raise #GP. This runs in user mode (CPL3), where RDMSR raises #GP for privilege reasons regardless — the check catches hypervisors that trap *all* MSRs and emulate them without enforcing CPL. Our MSR bitmap traps only **IA32_TSC (0x10)**; `0xDEADBEEF` is also outside the three bitmap-controlled ranges (0x0–0x1FFF, 0x40000000–0x40001FFF, 0xC0000000–0xC0001FFF), so it can never cause an exit → native #GP → PASS.

#### 4.2.9 KVM_INTERCEPTION — 150 pts — **PASS**
```cpp
// vmaware.hpp:12752-12793
const void* stubs[2] = { vmcall_stub, vmmcall_stub };
for (int i = 0; i < 2; ++i) {
    const DWORD exception_status = memory::execute_handler(stubs[i], &info);
    if (!fault_hit) return true;          // hypervisor swallowed the hypercall
    ...KVM quirk: write-#PF patching at the insn → return true;...
}
```
- `vmcall` → VM-exit to us → we inject #UD → exception → `fault_hit` → OK.
- `vmmcall` on Intel is natively #UD → exception → OK.
- No instruction patching on our side → PASS.

#### 4.2.10 SVM_EXCEPTIONS — 95 pts — **PASS (skipped)**
```cpp
// vmaware.hpp:13103-13149
if (!cpu::is_amd()) return false;      // Intel target → skipped
```
AMD-only: executes `VMLOAD`, expects #UD (no SVM) or #GP (SVME on). On Intel it's skipped; even if run, `VMLOAD` is native #UD on Intel → `return false` → PASS.

#### 4.2.11 CPU_HEURISTIC — 90 pts — **PASS**
Three parts, `vmaware.hpp:11955-12538`:
1. **CPUID-vs-execution consistency** for AES (`_mm_aesenc_si128`), AVX, AVX2, AVX512:
```cpp
if (!support) { ... "Hypervisor detected hiding AES capabilities" → true; }   // executes fine but CPUID says no
__except (...#UD...) { if (support) { ...not handled correctly → true; } }   // CPUID says yes but #UD
```
Passthrough CPUID + real execution → always consistent → PASS.
2. **Vendor cross-check via CLZERO** (runs on Intel too — `proceed` stays true, `exception=true`): executes `clzero` on an "Intel" CPU — must fault (#UD on Intel); if it silently succeeds or zeroes memory, the host is really AMD → detected. Native Intel → #UD as expected → PASS.
3. **Chipset vendor heuristic** (PCI config / SMBIOS cross-check, `vmaware.hpp:12512-12523`): real machine → consistent → PASS.

#### 4.2.12 SYSTEM_REGISTERS (Red Pill) — 50 pts — **PASS**
```cpp
// vmaware.hpp:6893-6929 (per-core pinned)
__asm__ volatile("sgdt %0" : "=m"(gdtr));  ...
if ((gdt_base >> 24) == 0xFF) found = true;         // legacy VMware signature
...
__sidt(&idtr);
if ((idt_base >> 24) == 0xE8) { ...VPC/Hyper-V signature... found = true; }
/* + SLDT (x86-32 only), SMSW (x86-32 only) */
```
GDTR/IDTR are VMCS guest-state fields; we load them with the **native** values (design: "descriptor tables untouched"), so SGDT/SIDT in the guest return native addresses. Native Windows GDT/IDT bases don't match the legacy `0xFF`/`0xE8` signatures → PASS. (Note: these instructions are unprivileged and don't VM-exit — descriptor-table exiting is off.)

#### 4.2.13 MEASURED_BOOT — 150 pts — **PASS**
```cpp
// vmaware.hpp:13352-13363
if (pcr_index == 0 && event_type == 0x80000008) {
    const u64 base_addr = read_u64(payload);
    const u64 blob_len = read_u64(payload + 8);
    if ((base_addr == 0x830000 && blob_len == 0xD0000) ||   // OVMF SEC/PEI bounds
        (base_addr == 0x900000 && blob_len == 0xE80000)) return true;
}
```
Reads the TCG log via `Tbsi_Get_TCG_Log_Ex` / `Tbsi_Get_TCG_Log` and looks for **OVMF** (QEMU firmware) memory-bound events. Real firmware TPM log → no match → PASS. Our hypervisor doesn't touch measured boot.

#### 4.2.14 TPM — 45 pts — **PASS**
`vmaware.hpp:13456-14245`. Sends real TPM2 commands (`Tbsip_Submit_Command`, TPM2_GetCapability) and:
- compares the implemented-algorithm list with **libtpm's** exact set → match = swtpm/`libtpm` emulator → detected (`vmaware.hpp:13963-13981`);
- OEM bailouts (Lenovo/HP/Acer/Dell buggy firmware), log/boot-log equality and PCR replay checks for swtpm.
Real hardware TPM → algorithm set differs from libtpm, logs behave like real hardware → PASS.

#### 4.2.15 VCPU_SCHEDULING — 100 pts (2.8.2, experimental but ON by default) — **PASS**
```cpp
// vmaware.hpp:14258-14359
/* GetLogicalProcessorInformationEx twice, 25ms apart */
if (topology_runs[0].size() != topology_runs[1].size()) return true;   // core count changed
if (core_before.group_id != core_after.group_id || mask/efficiency changed) return true;
```
Catches vCPU migration/mismatched topology in VMs. We run on the physical topology and never alter it → both runs identical → PASS.

#### 4.2.16 EMULATION — 100 pts (2.8.2, experimental but ON by default) — **PASS**
`vmaware.hpp:14370-14742` — an emulator-detector (QEMU-TCG/bochs), 8 sub-checks: 15-byte instruction limit (`limit_15_stub`, silicon #GP), cross-page instruction straddle, two-byte INT3, AAM radix (32-bit), ALU AF/PF after `INC`, x87 80-bit precision, FPU overflow status word, KUSER_SHARED_DATA liveness. All execute natively on real silicon (no interception — these are ordinary instructions and memory reads) → PASS.

### 4.3 OS / firmware / device artifact checks (all PASS on the real target machine)

None of these can see a memory-invisible VT-x hypervisor; they enumerate VM artifacts in the OS. Baseline run on the operator's machine confirms (§8). Summary with core snippet each:

| Technique | Score | Mechanism (source) | Verdict |
|---|---|---|---|
| `DLL` | 50 | `GetModuleHandleW(L"sbiedll.dll"/"vmcheck.dll"/"cmdvrt64.dll"/"cuckoomon.dll"/...)` (`vmaware.hpp:9564-9586`) | **PASS** — none loaded |
| `WINE` | 150 | `ntdll!wine_get_version`, `kernel32!wine_get_unix_file_name`, `MulDiv(1,INT_MIN,INT_MIN)==0`, `IsNativeVhdBoot` stub behavior (`9594-9646`) | **PASS** — native Windows |
| `POWER_CAPABILITIES` | 25 | `NtPowerInformation(SystemPowerCapabilities)` → VM pattern `!(S0\|\|S3\|\|S4\|\|HiberFile) && (S1\|\|S2)` or no sleep states at all (`9654-9701`) | **PASS** — desktop S-states present (baseline confirms) |
| `GAMARUE` | 30 | Registry `ProductId` vs sandbox blacklist `55274-640-2673064-23950` etc. (`9709-9823`) | **PASS** — real ProductId |
| `VPC_INVALID` | 75 | x86-32 only — `__emit 0F 3F 07 0B` (VPC invalid opcode), checks `ebx` (`9842-9909`) | **PASS** — disabled on x64 |
| `VMWARE_STR` | 35 | x86-32 only — `str` (TR selector) == `0x4000` (`9918-9941`) | **PASS** — disabled on x64 |
| `MUTEX` | 100 | `NtOpenMutant(L"\\BaseNamedObjects\\Sandboxie_...", L"...MicrosoftVirtualPC7...")` (`9951-10032`) | **PASS** — absent |
| `CUCKOO` | 30 | `NtOpenFile(L"\\??\\C:\\Cuckoo", L"\\??\\pipe\\cuckoo")` (`10042-10119`) | **PASS** — absent |
| `DISPLAY` | 25 | `GetDeviceCaps(BITSPIXEL)*PLANES != 32 \|\| LOGPIXELSX < 90` (`10127-10138`) | **PASS** — 32bpp display |
| `DRIVERS` | 50 | `NtQuerySystemInformation(SystemModuleInformation)` module names `vboxguest/vmusbmouse/vmmemctl` + IVSHMEM/Looking-Glass device-class GUID keys (`10146-10370`) | **PASS** — none present |
| `GPU_CAPABILITIES` | 20 | `GetDeviceCaps(COLORMGMTCAPS)` lacks `CM_GAMMA_RAMP` → detected (`10378-10410`) | **PASS** for the hypervisor; ⚠ **machine-local false positive on the operator's box** (baseline: `virtual GPUs DETECTED`, 20 pts) — driver/monitor quirk, harmless (20 < 150), but it shows as "VM likeliness: 20%" |
| `HANDLES` | 100 | `NtOpenFile(L"\\??\\VBoxMiniRdrDN", L"\\??\\HGFS", ...)` (`10418-10505`) | **PASS** — absent |
| `VIRTUAL_REGISTRY` | 100 | Opens `\REGISTRY\USER`, `NtQueryObject` name must match (Sandboxie redirect detection) (`10543-10686`) | **PASS** — real registry |
| `ACPI_SIGNATURE` | 100 | SetupDi device enumeration: `PNP0A06`+`HOTPLUG/GPE0/SMI`, `ACPI(DRAC)`, `#ACPI(VMOD)/#ACPI(VMBS)/#VMBUS(/#VPCI(`, AMD ven 1022 on Intel Q35 slots (`10694-10817`) | **PASS** — real ACPI |
| `FIRMWARE` | 100 | ACPI tables (FADT OEM ID etc. vs 21 vendor strings `VMware/QEMU/OVMF/innotek/...`, DSDT AML patterns, C2/C3 latencies, APIC overrides) (`7120-8110`) | **PASS** — real firmware tables |
| `DEVICES` | 95 | PCI vendor:device ID table (RedHat virtio 0x1AF4, VMware 0x15AD, QEMU, VBox 0x80EE, Xen 0x5853, vGPU...) via SetupDi (`8116-8452`) | **PASS** — real hardware |
| `BOOT_LOGO` | 90 | CRC32 of the boot logo bitmap vs known VM logos (`8461+`) | **PASS** — real logo |
| `DISK` | 150 | Physical drive inquiry data: serials `QM000*`/`VB`-hex, NVMe OACS virtualization+namespace w/o self-test, SUBNQN `org.qemu`, OUI 52:54:00, EUI64 (`8587-9245`) | **PASS** — real disks |
| `AZURE` | 30 | hostname `runnervmXXXX` (`7072-7110`) | **PASS** — normal hostname |
| `KERNEL_OBJECTS` | 100 | `\Device` object directory: `VmGenerationCounter` + `VmGid` (Hyper-V VMBus) (`11400-11562`) | **PASS** — Hyper-V off |
| `NVRAM` | 100 | (admin) `NtEnumerateSystemEnvironmentValuesEx`: variable names starting `VMM`, Red Hat certs in `PKDefault` (`11571-11947`) | **PASS** — real UEFI NVRAM (EAC runs elevated; still no artifacts) |

### 4.4 2.8.1-only checks (present in the staged binary)

#### 4.4.1 HYPERVISOR_HOOK ("EPT/NPT hooking") — 150 pts — **COND — PASS only if no EPT exec/read-split hook is active on probed pages**

`vmaware-281:13070-13379`. Two parts:

**Part 1 — breakpoint-swap (detects exec/write split EPT hooks):**
```cpp
// find CC CC pair in ntdll's executable sections; fall back to VMAware's own page
void* pointer = find_double_cc_ntdll(ntdll);
if (!pointer) pointer = find_double_cc(current_func_ptr);
...
if (!memory::execute_handler(pointer)) return false;      // executing CC must raise an exception
// make the page RWX, then:
*static_cast<volatile u8*>(pointer) = 0xC3;               // overwrite CC with RET (data write)
nt_flush_instruction_cache(current_process, pointer, 1);
...
if (memory::execute_handler(pointer)) hook_detected = true; // still faults on exec → write was swallowed
else { /* re-execute on every core via SetThreadAffinityMask; any throw → hook_detected = true */ }
```
If the write went through but **execution still fetched the old `0xCC`**, the exec translation differs from the data translation → EPT hook → **detected (150 pts = instant "VM")**. With our "exec=shadow, read=original" hooks:
- The scan reads ntdll `.text` **via data reads** → sees original bytes → finds a `CC CC` padding pair.
- If that page is one of our hooked pages, the `0xC3` write lands in the read/write view (original page) while execution fetches the shadow page → still `0xCC` → exception → **DETECTED**, on every core.
- If the page is **not** hooked (identity-mapped, single translation), the write is visible to the icache-flushed execution → RET → no exception → passes.

**Verdict: PASS iff we never EPT-hook ntdll `.text` pages (or VMAware's own image pages, which are the fallback target).** Rule: EPT hooks must be confined to EAC/game module pages; ntdll/kernel32 must stay single-translation. (Also: any hooked page that we later allow to be scanned must not contain `CC CC` pairs within executable sections.)

**Part 2 — ERMSB / #DB probe (Everdox):**
```cpp
// vmaware-281:13329-13377
ctx.Dr0 = src_page + 0x1000;    // 1-byte R/W breakpoint in the source page
ctx.Dr7 = 0x30001;              // local enable, RW=11 (read/write), LEN=00 (1 byte)
...
__try { __movsb(dst_page, src_page, 0x2000); }   // rep movsb crossing the breakpoint
__except (...) {}
...
return hook_detected || !ermsb_trap_detected;   // #DB MUST fire
```
A VEH counts `EXCEPTION_SINGLE_STEP`. Hypervisors that EPT-hook pages and suppress #DB during string ops (to hide the split translation) fail this. **We never intercept #DB (empty exception bitmap) and don't do movs shadowing → #DB fires natively → this part passes.** Combined verdict: `hook_detected || !ermsb_trap_detected` → false || false → **PASS**, subject to the Part-1 page condition above.

> This technique was removed in main on Nov 9, 2026 (commit `349c7a2`) — but the 2.8.1 release binary in staging **still has it**, and it carries a 150 score (detection threshold by itself).

#### 4.4.2 AUDIO (2.8.1) — PASS
Registry `MMDevices\Audio\Render` subkeys (audio endpoints): sandboxes/headless boxes have none (`vmaware-281:11012+`). Gaming machine has audio endpoints → PASS.

#### 4.4.3 CLOCK (2.8.1) — PASS
Looks for the PC/AT **PIT** ("PC-class System Timer") device via SetupDi (`vmaware-281:12753+`); VMs commonly lack it. Desktop board has the PIT → PASS.

#### 4.4.4 FILE_ACCESS_HISTORY — N/A (Linux-only: `~/.local/share/recently-used.xbel` entry count)

### 4.5 Linux / macOS-only checks — N/A on Windows

Registered only for their platforms (table guard `#if (VMAWARE_LINUX)` / `#if (VMAWARE_APPLE)`): `SMBIOS_VM_BIT, KMSG, CVENDOR, QEMU_FW_CFG, SYSTEMD, CTYPE, DOCKERENV, DMIDECODE, DMESG, HWMON, LINUX_USER_HOST, QEMU_VIRTUAL_DMI, QEMU_USB, HYPERVISOR_DIR, UML_CPU, VBOX_MODULE, SYSINFO_PROC, DMI_SCAN, PODMAN_FILE, WSL_PROC, MAC, CONTAINER_PID, BLUESTACKS_FOLDERS, AMD_SEV_MSR, TEMPERATURE, CGROUP, PROCESSES, MMIO` (Linux); `MAC_MEMSIZE, MAC_IOKIT, MAC_SIP, IOREG_GREP, HWMODEL, MAC_SYS, THREAD_COUNT` (Apple). `VM::check()` returns false for platform-inapplicable techniques (`util::is_unsupported`), and the CLI marks them unsupported/skipped. Irrelevant to the Windows target.

---

## 5. Behavior of specific design elements against VMAware

| Design element | VMAware exposure | Verdict |
|---|---|---|
| CPUID native passthrough **via exit handler** | TIMER / INTERRUPT_SHADOW / SINGLE_STEP / EIP_OVERFLOW all detect the exit itself | **FAIL — remove interception** |
| CPUID leaf 1 bit 31 clear, no 0x40000000 vendor | HYPERVISOR_BIT / HYPERVISOR_STR / VMID / CPUID_SIGNATURE | PASS (naturally true on bare metal, no interception needed) |
| CR4.VMXE read-shadow (guest reads don't see it) | No VMAware check reads CR4 (user-mode tool) | Invisible; keep for EAC |
| TSC one-shot concealment after CPUID exits | TIMER uses a cross-core software counter, not RDTSC | Useless vs. VMAware; becomes dead code once CPUID no longer exits |
| TSC_OFFSET = 0, RDTSC non-exiting | No check uses RDTSC deltas | Fine |
| RDMSR(0x10) trapped for coherence | No user-mode MSR reads (MSR check expects #GP at CPL3) | Invisible to VMAware |
| VMX MSR 0x480–0x48F untrapped | No check reads MSRs from user mode | Invisible to VMAware |
| VMX instructions → #UD injected | DBVM (vmcall 0xCE), KVM_INTERCEPTION (no exception = detected) | PASS — #UD matches bare-metal VMCALL behavior; inject at faulting RIP, no advance |
| EPT 2MB identity map | No VMAware check probes page size / EPT directly | Invisible |
| EPT hooks exec=shadow/read=original | **HYPERVISOR_HOOK (2.8.1 binary only, 150 pts)** — CC-swap test on ntdll/own pages | **COND** — never hook ntdll or scanner images |
| VPID + INVPCID | Not user-mode observable | Invisible |
| Pin-based controls 0 (no NMI/EXTINT exits) | TIMER part 2 would see event-delivery jitter; VMAware notes IPI-spam → `best_*_l >= 12000` | PASS — no exits, no latency |
| Empty exception bitmap | TRAP, UD, DBVM/ICEBP, INTERRUPT_SHADOW delivery, TIMER #DB ratio, ERMSB | PASS — all exceptions delivered natively |
| No I/O exits | No I/O-port-based check in VMAware | Invisible |
| Descriptor tables native | SYSTEM_REGISTERS (SGDT/SIDT/SLDT/SMSW) | PASS |
| No hypervisor shared page | Nothing to scan | PASS |
| VBS/HVCI off | hyper_x() never reports Hyper-V root; KERNEL_OBJECTS/VIRTUAL_PROCESSORS/HYPERV brands clean | PASS |

---

## 6. Required Changes (priority order)

1. **Remove CPUID interception entirely** (clear the "CPUID exiting" VM-execution control).
   - Leaf 1 bit 31, leaf 0x40000000, 0x40000001, 0x40000003, 0x40000005 are **already** bare-metal-clean without any masking on this machine (no Hyper-V below us). There is nothing to hide.
   - Flips TIMER, INTERRUPT_SHADOW, SINGLE_STEP, EIP_OVERFLOW from FAIL to PASS and eliminates the INTERRUPT_SHADOW/EIP_OVERFLOW VM-entry-failure crash paths.
   - Sub-decision: keep the IA32_TSC (0x10) MSR trap if EAC's kernel driver needs coherent RDMSR(0x10); it has zero VMAware visibility. Drop the "TSC concealment after CPUID exits" logic — no CPUID exits remain.
2. **If CPUID interception must be kept** (only if a future need to mask a nested hypervisor appears), then all of the following are mandatory:
   - In the CPUID exit handler, when `GUEST_INTERRUPTIBILITY` has `blocking by MOV SS` set: clear it (the emulated instruction completed the shadow window) and deliver the pending trap — inject #DB (vector 1, trap) at the post-instruction RIP, or leave `PENDING_DEBUG.BS` set with the shadow cleared so hardware raises it at the first guest boundary.
   - Same for plain `RFLAGS.TF=1` exits: inject the boundary #DB before resuming (SINGLE_STEP).
   - Mask RIP to 32 bits for compat-mode guests when advancing past an intercepted instruction (EIP_OVERFLOW).
   - Accept that TIMER will flag us (VM-exit round trip can't get under the 2.75× ratio) — i.e., this option is not viable against VMAware at all.
3. **EPT hook placement rule (for the 2.8.1 binary):** never place exec/read-split hooks on **ntdll** (or any module whose `.text` the scanner can enumerate — VMAware falls back to *its own* page if ntdll scanning fails, so never hook VMAware/other scanner images either). Restrict split-translation hooks to EAC/game module pages. Alternative hardening: make data writes to hooked pages propagate to the shadow view (write-through both views), which defeats the CC-swap test even on hooked pages.
4. **Verify VMCALL #UD injection semantics:** inject as a fault at the VMCALL RIP without advancing RIP (DBVM's `try_keys` tolerates it either way, but correct fault semantics keep other future checks quiet).
5. **Keep:** empty exception bitmap, pin-based 0, no I/O exits, descriptor-table native, VMXE read shadow, debug-controls save/restore. All invisible or passing.

**Post-fix expected VMAware output (both 2.8.1 and 2.8.2):** `VM brand: Unknown / VM type: Unknown / VM likeliness: 0–20% / VM confirmation: false / VM detections: 0–1/84 / CONCLUSION: Running on bare metal` (the 1×20-pt GPU_CAPABILITIES gamma false-positive may persist on this specific machine — it is a driver/monitor property, not a hypervisor artifact; both baseline and post-fix behave identically).

---

## 7. Full Verdict Matrix (Windows target)

| Technique | Score | With CPUID exit (current design) | Without CPUID exit (recommended) |
|---|---|---|---|
| HYPERVISOR_BIT | 150 | PASS | PASS |
| HYPERVISOR_STR | 150 | PASS | PASS |
| CPUID_SIGNATURE | 95 | PASS | PASS |
| VMID | 100 | PASS | PASS |
| CPU_BRAND | 95 | PASS | PASS |
| BOCHS_CPU | 100 | PASS | PASS |
| KGT_SIGNATURE | 80 | PASS | PASS |
| VIRTUAL_PROCESSORS | 100 | PASS | PASS |
| **TIMER** | 45 | **FAIL** | PASS |
| TRAP | 150 | PASS | PASS |
| UD | 100 | PASS | PASS |
| **INTERRUPT_SHADOW** | 150 | **FAIL** (or crash) | PASS |
| DBVM | 150 | PASS | PASS |
| MSR | 100 | PASS | PASS |
| KVM_INTERCEPTION | 150 | PASS | PASS |
| **SINGLE_STEP** | 100 | **FAIL** | PASS |
| **EIP_OVERFLOW** | 150 | **FAIL** (or crash) | PASS |
| SVM_EXCEPTIONS | 95 | PASS (skipped, Intel) | PASS (skipped) |
| MEASURED_BOOT | 150 | PASS | PASS |
| TPM | 45 | PASS | PASS |
| VCPU_SCHEDULING (exp) | 100 | PASS | PASS |
| EMULATION (exp) | 100 | PASS | PASS |
| CPU_HEURISTIC | 90 | PASS | PASS |
| SYSTEM_REGISTERS | 50 | PASS | PASS |
| 21 OS-artifact checks (DLL…NVRAM) | 5–150 | PASS | PASS |
| **HYPERVISOR_HOOK (2.8.1 only)** | 150 | **COND** (PASS iff no split-hook on ntdll/scanner pages) | **COND** (same condition) |
| AUDIO / CLOCK (2.8.1 only) | — | PASS | PASS |
| **Total points** | | **≥ 445 → "VM detected"** | **0–20 → "bare metal"** |

---

## 8. Baseline Run (operator machine, no hypervisor, staged 2.8.1 binary)

```
vmaware.exe --no-ansi --disable-notes
→ [  DETECTED  ] Checking virtual GPUs...        (GPU_CAPABILITIES, 20 pts — machine-local false positive)
→ all other 83 checks: NOT DETECTED
VM brand: Unknown
VM type: Unknown
VM likeliness: 20%
VM confirmation: false
VM detections: 1/84
===== CONCLUSION: Running on bare metal =====
```
Confirms: (a) all OS-artifact checks pass on this hardware, (b) all instruction-behavior checks pass on real silicon (this is the "ground truth" we must reproduce under the hypervisor), (c) the only noise is the gamma-ramp quirk, worth 20 harmless points.

---

## 9. Appendix — Version Differences That Matter

| Item | v2.8.1 (staged binary, Aug 2026) | v2.8.2 (main, Nov 2026) |
|---|---|---|
| Technique count | 84 | 80 |
| HYPERVISOR_HOOK (EPT/NPT hooking, 150) | **Present** | **Removed** (commit `349c7a2`, Nov 9 2026) |
| AUDIO / CLOCK / FILE_ACCESS_HISTORY | Present (AUDIO/CLOCK on Windows) | Removed |
| VCPU_SCHEDULING / EMULATION | Absent | Present (experimental, **enabled by default**) |
| MMIO (Linux) | Absent | Present (Linux-only) |
| DBVM ICEBP check | DR0–DR3 + DR7=0x55 restore check | Cleaner: RIP must be `stub+1`, #UD/#GP or swallow = detected |
| TIMER | CPUID-latency core | + #DB-interception timing (exception_ratio ≥ 2.5), AMD FX support, removed hardware prefetching |
| CPUID_SIGNATURE | — | + SimpleVisor sig, cross-leaf APIC ID checks, 0x04201337-vs-0x40000000 equality trap |
| SINGLE_STEP | CPUID variant only | + AMD RDPRU variant (CR4.TSD #GP tolerated) |

**Design must satisfy both versions** — the changes in §6 do.
