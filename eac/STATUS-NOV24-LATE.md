# STATUS — NOV 24 LATE (runs 81-94)

## CORRECTION #2 (run94 + run86 order check)
The "final block -> exit function" chain (0x185B245 -> 0x39074D -> 0x4D241C)
is the POST-CLEANUP exit path. run86 line order: RtlDeleteRegistryValue
(line 2934) runs BEFORE 0x185B245 (line 2948). The cleanup decision happens
EARLIER — the verdict IS the keyed native-call dispatch: the VM's spine
trampolines (0x38C6D6-family, before the cleanup line) call the keyed
resolver (0x1A9D99), which returns RtlDeleteRegistryValue = "the verdict is
cleanup" (matches the old KB: "keyed call #2 -> resolver -> RtlDelete =
THE VERDICT").

## REAL CAPTURE (first ever) — eosbin
eosbin_MANUAL_134036.bin: 96MB live Global\EasyAntiCheat_EOSBin captured
mid-game (fixed ctypes restypes — MapViewOfFile returns c_void_p!).
Header live values: (1, 0x6000000, +0x08=0, +0x0C=0x10006, +0x10=gamePID
12260, +0x14=1, +0x18=0x2B3B0A0). Payload at +0x1C = DECRYPTED live PE
(ts 0x6B0424ff, 8 sec). Nothing past payload. Watcher-v2 (eosbin_watch2.py)
runs continuous+heartbeat dumps while the game is up.
run92: feeding the REAL capture verbatim (EAC_VIEW, now full-96MB capable)
=> SAME 0xC000026C verdict, ZERO view reads. Section content = eliminated.

## FALSIFIED (cumulative #16-#19)
#16 payload-in-view (run81) / #17 real loader list (run82) / #18 real PE
headers at DllBases (run84) / #19 real captured section verbatim (run92).

## NEW BUILD
Nov-23 driver (1046F0A8.., 46,214,808B, entry 0x284A38, gate at +0x456D17)
staged as fs_x86_64\EasyAntiCheat_EOS_Nov23.sys; behaves identically
(runs 89-92: same verdict). Nov-18 kept as _Nov18; eos.sys unchanged.

## NEW INSTRUMENTS (built, tested)
- KERNEMUL_EAC_VERDICT=<hex>: writes [r12+0x1A0] at 0x185B245 (now known
  to be post-cleanup — knob retained, semantics corrected)
- KERNEMUL_EAC_LANDING=<delta>: rax delta at the final jmp (same)
- KERNEMUL_EAC_VIEW full-96MB capable; KERNEMUL_TEXT_BYTES=<n> configurable
- VERDICT/LANDING arm WITHOUT the legacy force set (guard added)

## NEXT TARGET (corrected)
The verdict = the keyed resolver call at the cleanup executor (0x23260A
family pre-cleanup): the resolver 0x1A9D99 input hash selects
RtlDeleteRegistryValue. Concrete next experiment: hook the resolver
(BP at 0x1A9D99 entry+exit, dump input hash + returned API) on the natural
fail path AND on eos.sys's PASS path — the hash diff IS the verdict delta,
and eos passes in the same emulator, giving a working oracle.
