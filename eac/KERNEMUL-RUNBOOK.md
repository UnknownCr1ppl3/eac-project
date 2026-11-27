# kernemul runbook — post-fix build (Nov 21)

Build: clean /O2 + all 4 unicorn patches + RAPTORLAKE + pe-iterator fix
+ dynamic EAC_SERVICE base + multi-range KERNEMUL_DUMP.
cwd for all runs: refs\kevlar-emulator\build-x64\Release
(fs_x86_64 + symbols are copied there after build; fs now carries the LIVE
Nov-18 driver as EasyAntiCheat_EOS.sys; Nov-6 kept as EasyAntiCheat_EOS_nov6.sys)

## Run 1 — crash sanity (fast)
.\kernemul.exe test_small.sys --max-ms=10000
expect: exit 0 / status line, NO 0xC0000005 host crash.

## Run 2 — user-mode loader (client) sanity
.\kernemul.exe eacclient.exe --max-ms=30000
expect: CreateFile/retry-loop or NtDelayExecution lines, no double
KiUserExceptionDispatcher fault at 0xB1450.
(If this still faults: unicorn patch set is not equivalent to old machine —
investigate before continuing.)

## Run 3 — eos.sys service-present parity (the Nov-12 breakthrough repro)
$env:KERNEMUL_EAC_GAME="1"; $env:KERNEMUL_AUTO_SYMLINK="1"
.\kernemul.exe eos.sys eacclient.exe --max-ms=1500000
milestones (from KB + 17:00 validation run):
  +50s   census registry writes (ErrRpt_* on software/wow6432node/easyanticheat_eos)
  +3m    TF probe (0x8000004) SEH-handled
  +5.5m  IoCreateDevice \Device\EasyAntiCheat_EOS + auto symlink
         Tbsi_GetDeviceInfo -> tpm 2.0, SystemCodeIntegrity, DMAR/IVRS probes
  then   subsystem storm (ClfO/CMCa/WfpS/UsbC/NtFB/Cont/Plcl...), ~20k+ lines
  NEW:   eacclient IRP_MJ_CREATE connect (needs Run 2 to pass)
  +150s  game seed callback deliveries armed (process-create RustClient.exe
         + image-loads on their own threads)

## Run 4 — live Nov-18 gate discovery
$env:KERNEMUL_EAC_GAME="1"; $env:KERNEMUL_AUTO_SYMLINK="1"
.\kernemul.exe EasyAntiCheat_EOS.sys eacclient.exe --max-ms=480000
read the gate fault RVA from the log signature:
  exception dispatch: code=0xC0000005, rip=EasyAntiCheat_EOS.sys+<RVA>, address=0x0
  -> SEH filter -> EXECUTE_HANDLER -> RtlDeleteRegistryValue -> status 0xC000026C
Nov-6 build's gate RVA was 0x3820B9. Live build's = whatever this shows.
If instead it reaches IoCreateDevice like eos.sys, the gate is device-based
(eacclient connect path) and EAC_SERVICE is not needed.

## Run 5 — live service-present capture (the devirt run)
$env:KERNEMUL_EAC_GAME="1"
$env:KERNEMUL_AUTO_SYMLINK="1"
$env:KERNEMUL_EAC_OBJECTS="1"
$env:KERNEMUL_EAC_LIFECYCLE="1"
$env:KERNEMUL_EAC_SERVICE="1"            # + "=RVA from run 4 via" KERNEMUL_EAC_SERVICE_RVA if moved
$env:KERNEMUL_DUMP="<base>+0x378000-<base>+0x1378000:live_slice_a.bin;<...>"   # multi-range, 16MB caps
$env:KERNEMUL_PERIODIC_DUMP="2000:<blob head range>:live_periodic"
.\kernemul.exe EasyAntiCheat_EOS.sys eacclient.exe --max-ms=7200000   # 2h
driver base from the "mapped EasyAntiCheat_EOS.sys at 0x..." log line;
dumps fire at bound (scheduler stopped first). Slices: whole SizeOfImage
minus headers, 16MB chunks (KERNEMUL_DUMP per-range cap raised to 64MB).

## Instruments available
KERNEMUL_BP=<va>[:reg[:len]]         breakpoint + reg dump + blob dump to bpdump_*.bin
KERNEMUL_WWATCH/RWATCH=<a>-<b>[:max][@vals]  value-filtered access watches
KERNEMUL_VM_DISPATCH=<rva>:<module>:<out.csv>[:max]  dispatch table trace
KERNEMUL_SLOT_TRACE=<module>:<blob_rva>[:max]  VM frame slot tracer
KERNEMUL_STOP_DUMP=<prefix>          thread stacks at bound
KERNEMUL_ETW_DUMP                    ETW session capture
caller channel: every THREAD_LOG line carries "at <module>+<rva>" = caller
KERNEMUL_TEXT_TRACE=<module>:<rva>:<rva>[:per-block-cap]  block trace, any range
KERNEMUL_TEXT_BYTES=1                 + live decrypted bytes per block
KERNEMUL_BP=<va>:<reg>:<len>[:<neg>]  bp + dump at reg (reg 16 = rip: the
                                      executing code; <neg> reads below)
KERNEMUL_TSC_SCALE=<factor>          rdtsc at crystal-consistent rate / factor
KERNEMUL_EAC_GATE_VALUE=nt|view|<hex>  what the gate slot is filled with
KERNEMUL_EAC_SERVICE_PROC=1           EasyAntiCheat_EOS.exe in the process list
KERNEMUL_EAC_SIGNAL=<ms>              service stand-in: signal named events
KERNEMUL_EAC_FORCE=1                  the gate defeat + post-gate repairs:
   - al := 0 at +0x297AF8F and +0x15451EA (verdict accumulator chain)
   - r9 := 0xDD9FC55F99CD6B8D at +0x15451F7 (the constant cmp)
   - six battery cmp sites equalized (+0x1544ADE .. +0x1544C98)
   - [r12+0x1B0] := kernel ptr at the verdict-block head (+0x1544991)
   - int3 inside the driver with no claimant -> pc+1 (exception level)
   - NULL r14 at the envelope parser (+0x1780) -> BE envelope synthesized
     into the section view (view+0x100), out buffer view+0x800, cursor 0
All force hooks resolve the driver base per run (module RVA), so
KERNEMUL_EAC_OBJECTS (which shifts the base by 0x4000) combines safely.
