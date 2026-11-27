# STATUS — NOV 25 SMALL HOURS (runs 139-142: the lookup = the NT export walk)

## THE LOOKUP IDENTIFIED — IT RESOLVES NTOSKRNL EXPORTS

The resolver chain's "lookup" (0x19D3754) walks THE NTOSKRNL EXPORT
TABLE:

    r8   = [struct+0x70] = nt+0x120 (the nt PE header location,
                                      per the module descriptor)
    r10  = [r8+0x88]  = 0x154000 = the nt EXPORT DIRECTORY RVA
                          (PE+0x88 = data dir #1: export RVA/size!)
    rdi  = [r8+0x8C]  = 0x1B561  = the nt EXPORT DIRECTORY SIZE
                          (measured live, run142; a real ~111KB size)
    rdx  = [[struct+0x118+0x68]] = the export ADDRESS TABLE
    edx  = dword [table + index*4] = an export's RVA (0x15C413...)
    the match:  add rdx, [r12+0xD8]   (entry + key)
                sete bl
    the second: test rdi, rdi; sete r9b   (the export size == 0?)
    BOTH cmovs select 0x482761 on ZF; the default = 0x3A33DC.

THE MODULE DESCRIPTOR (the "struct" at [r12+0x118] = 0x474BAD0, on the
VM stack): +0x68 = the export-table pointer, +0x70 = the PE-header
pointer (nt+0x120), +0xE0/+0xE8/+0xF0 = a triple copied to frame slots
+0x58/+0xD8(the KEY)/+0x190. The fixup block (0x2C2D9FA) rebase-fills
the struct's fields (dword + base = full VA) and gates every field on
VALIDITY CHECKS (the fields != 0), with a LOCAL FALLBACK (r11=[rbp-0x38])
when they fail.

## THE CRITICAL UNRESOLVED QUESTION (sharp)

The walk's match (entry + key == 0) with key = [struct+0xE8] =
0xFFFFF80000000000 (the nt base) is arithmetically impossible for a
32-bit zero-extended export RVA. AND the second condition (the export
SIZE == 0) is false on every real machine. Either:
  (a) the key slot's value is wrong at match time on our runs (the
      struct's +0xE8 should hold the -RVA form, or the key should be
      re-written by a cell between the fixup and the lookup), or
  (b) the branch polarity is inverted from our reading: 0x3A33DC (the
      default we always take) may be the SUCCESS path and 0x482761 the
      ERROR path - in which case our walk is CORRECT and the fail is
      downstream of the dispatch.

RESOLVING (a)-vs-(b): disassemble BOTH dispatch targets (0x3A33DC and
0x482761, corpus or on-disk) and see which one leads to the
result-write blocks (0x483EE3/0x3A4B5E) vs the cleanup. NOTE: 0x3A4B54
(the next corpus entry after the lookup!) is 0x3A33DC + acc's
0x1778-ish... = THE PLATE CONTAINING the result-write at +0xA! (0x3A4B5E
= 0x3A4B54+0xA = the write!!) — STRONG HINT: THE DEFAULT PATH (0x3A33DC)
LEADS DIRECTLY TO THE RESULT-WRITE PLATE (0x3A4B54+0xA)!!! — i.e. (b):
our dispatch IS the correct path, and the result-write DID run via
0x3A4B5E — re-examine run140's zero hits (the BP was at 0x483EFB — the
OTHER plate's write — the 0x3A4B5E write was never instrumented!).

## THE MEASUREMENTS (all banked)

- run139: (dead-code trap on 0x244E3EF — never executes)
- run140: the 0x483EFB result-write BP = ZERO hits (the 0x48-plate's
  write never runs — but the 0x3A4B5E write was NOT instrumented!)
- run141: the match test, 40 hits = the table walk; the entries
  (0x15C413...) = export RVAs; the key = the nt base; the index = 0x1B561
  = THE EXPORT SIZE
- run142: the validity inputs: r8 = nt+0x120 (the PE header), r10 =
  0x154000 (the export RVA), the struct at 0x474BAD0

## THE IMMEDIATE NEXT STEP (one BP)

BP at the 0x3A4B5E write (the OTHER result-write: mov rax,[r12+0x198];
mov rbx,[r12+0x90]; mov [rax],rbx) — if THIS fires, the lookup SUCCEEDS
on our runs, the operand slots DO get written (through the pointer in
+0x198!), and the entire fail moves DOWNSTREAM to what the write puts
there (the value [r12+0x90]) or where it lands ([r12+0x198]).

## RUN 143/144 ADDENDUM (the arithmetic slip fixed, both writes dead)

BP at the 0x3A4B5E write entry (0xFFFFF80001E32B5E): ZERO hits.
BOTH result-write paths (0x483EE3 and 0x3A4B5E) are never entered.

## THE NATIVE PLATE TARGET DECODED (0xB0AC6 - the real loop body!)

0x3A4B54's first instruction jumps to 0xB0AC6 (native .text):
    rax=[r12]; rcx=[r12+0x88] (the CURSOR); rdx=[r12+0xB8] (the bound)
    rsi=[r12+0xE0] (the STRING POINTER - the entry+key fixup!)
    rdi = rcx+1; r8 = rdx-rcx; cmp r8,1; cmove rdi,rdx
    cmp byte [rsi+rcx], 0         ; *** THE STRING TERMINATOR TEST ***
    cmove rdi, rcx                ; terminator -> the cursor stops
    ecx=0x482761 (hit); edx=0x3A33DC (loop)
    cmove rdx, rcx                ; terminator/end -> the HIT cell
    mov [r12+0x88], rdi           ; the cursor advances
    cmove rdx, rcx (r8==1 end)
    add rdx, rax; jmp rdx         ; dispatch acc+cell

THE LOOKUP = A STRLEN-STYLE SCAN over the export NAME string, one
character per plate-loop iteration, the hit = the NUL terminator or
the bound. The hit cell = acc+0x482761 = 0x483ED9 (the plate!) -> its
first insn jumps to 0x2831329 (the continuation). The RESULT-WRITE
(+0xA on the plates) = the FINAL STORE - reached only by a computed
dispatch (cell-constant + acc) that NEVER fires on our runs.

## THE FINAL STRUCTURAL PICTURE

The resolver: fixups (0x2C2D9FA, base-relocations of the module
descriptor's RVAs) -> the export-walk block (0x19D3754: the export
address-table entry + the key) -> the native strlen loop (0xB0AC6 via
the plates) -> the hit cell (0x483ED9 -> 0x2831329) -> ... the
result-write (never dispatched to). The chain runs FAR (the scan works,
the export walk works) and the final write's dispatch = the missing
link. The accumulator (driver+0x1778, stable per invocation) + the
cell constants determine every dispatch; the write's dispatch cell
never fires on our runs.

NEXT: BP at 0x483EE3 (the write ENTRY, VA 0xFFFFF80001F11EE3) to catch
any dispatch that lands there; if zero: the write is reached only via
a cell whose constant+acc combination our acc's evolution never
produces - instrument the acc ([r12+0]) at every plate transit to map
its evolution vs the required dispatch targets.
