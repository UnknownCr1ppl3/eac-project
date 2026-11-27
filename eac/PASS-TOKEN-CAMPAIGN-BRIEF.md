# PASS-TOKEN CAMPAIGN BRIEF — the exact remaining work (Nov 22, 01:30)

Goal: compute the verdict accumulator token for the live Nov-18 driver so it
passes its service gate in kernemul, then capture its post-gate init storm.

## What is proven (do not redo)
- The gate's fail surface is the al/edx accumulator chain across the
  137-block post-gate executed path (verdict_executed_path.json).
- Natural run: verdict=0 at 0x297A7AE (flag/mask arithmetic cancels — this
  site is NOT the divergence; forcing it is a no-op).
- al contributors identified (al_chain.py):
  * 0x15451EA `or al, r14b` — r14b = LOW BYTE of [r12+0x1B0]
    (natural 0xFA58AB3E582443ED → 0xED contribution; the pass form is
    value > 0xbff2036aecac3939 unsigned AND low byte 0 — run56's
    0xFFFFF8000480E000 satisfies both)
  * 0x15451EA `or al, cl` — the r9 cmp (forced since run48)
  * 0x297AF8F `sbb al,0; shl al,5; or al,dl` — absorbs the PREVIOUS
    block's CF and dl; al then keys downstream shifts (shr rsi, cl)
  * 0x17416DA `and al, r15b` (clearing only)
- al is BOTH the fail flag AND a shift key for the continuation math:
  al != 0 → wrong shifts → wrong keyed continuation → cleanup. By design.
- The battery (six constants, force_sites.json) runs only on a path the
  forced accumulator never selects; its constants invert to the required
  r11/[rsp+0x78] values once the replay reaches them naturally.

## The exact replay procedure (mechanical)
1. ENTRY-STATE CAPTURE (one run, ~4 min): KERNEMUL_BP at
   0x2978878+base (first chain block) with full regs + frame dump
   (dump rbp:-0x400 len 0x800). Base = see "mapped EasyAntiCheat_EOS.sys"
   log line (0x1A8A000 with MODULES+new nt, no OBJECTS).
2. SYMBOLIC EXECUTION of the 137 blocks (verdict_executed_path.json holds
   them decoded, in order, with per-block repeat counts): implement the
   imul/xor/shr/sbb/adc/setne semantics over 64-bit ints in Python
   (capstone already decodes every instruction; ~25 opcode classes).
   Seed with the captured entry state. Symbolic for the flag sources that
   read memory ([rbp-X] slots — values in the frame dump; [r12+X] slots —
   second dump at r12).
3. SOLVE: run the symbolic state forward; at each `or al, X` where X's
   provenance is an environment read, record the constraint X==0; solve
   the constraints backward to the environment slot; the solution set =
   the exact missing environment facts (the pass inputs).
4. INJECT: extend install_eac_force() (src/main.cpp) to write the solved
   slots at the chain's first block (hook at 0x2978878 — the frame is
   valid there).
5. VERIFY: a run with NO "RtlDeleteRegistryValue" and NO 0xC000026C,
   WITH IoCreateDevice/Tbsi/CMxx-tag storm lines. Then the full capture
   run: KERNEMUL_RDTSC_LOG=1 + TEXT_TRACE (both ranges) +
   KERNEMUL_DUMP full image + 2h bound.

## Mixer inversion template (for the battery constants)
The mixers are splitmix64 finalizers: z = (x ^ K) * K; z = z ^ (z >> s)
(variable s = (z>>0x3c)&63 family). Invert: for each candidate s in 0..63
consistent with the output's high bits, undo the xor-shift (standard
inverse: low bits of z determine the shifted-in bits), then z' = z *
K^{-1} mod 2^64, then x = z' ^ K. Validate by forward evaluation.
Battery targets (force_sites.json): mix(r11, K) chains == the six
constants; r11's required value = the solved battery inputs.

## Corpora (all on disk, verified)
eac\verdict_executed_path.json   137 decoded blocks in execution order
eac\force_sites.json             the six battery constants
run44-execbytes.log              blob blocks with live bytes
run50-nativefull.log             complete native path, cap-400, bytes
run51-apicall.log                wrapper args + self-patch variants
live_image_midverdict.bin        decrypted blob at verdict time
live_image_definitive.bin        definitive full-image dump
EAC-DETECTION-MODEL-COMPLETE.md  the master model + all eliminated inputs
