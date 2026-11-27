# ESP PLAN (M5) — external Rust ESP on the live HV (2026-11-25)

## Reader (the g_driver contract for rust_sdk.h)
IdentityMapping (SharedCheatLibrary\memory.hpp):
- INST_IDENTITY_MAP (comms callback via vdm CallKernelFunction) returns
  pIdentity: the WHOLE of physical memory identity-mapped into our process
  (read at pIdentity + phys, zero kernel transitions, zero vmcalls/read).
- VirtToPhy(va): manual 4-level walk of the GAME's page tables through the
  identity view, using the driver-tracked game CR3 (*_pGameCr3 — updated by
  the subscription/CR3 tracking).
- read<T>(gameVa) = *(T*)(pIdentity + VirtToPhy(gameVa)) + page-spanning
  handling. g_driver->read<T> in rust_sdk.h maps 1:1 onto this.

## Game attach
- INST_SUBSCRIBE_GAME("RustClient.exe") — the driver watches process
  creation, tracks CR3 (game CR3 keeps changing: KVA shadow) and fills
  PROC_INFO (imageBase, lastDllBase = GameAssembly.dll base).
- VMCALL_GET_INFO(pProcInfo, &gameCr3, key) — bases + tracked CR3.
- game_base = procInfo.lastDllBase (GameAssembly.dll), per the SDK's
  provenance note (dump: game_base @ runtime 0x7FFF830F0000).

## Entity walk (rust_sdk.h, [LIVE]-verified)
- bn_chain: holder=[base+0xEF94440] -> sfd=[+0xB8] ->
  realm=decrypt_bn_0([sfd+0x18]) -> coll=decrypt_bn_1([realm+0x18]) ->
  list=[coll+0x20] -> array=[list+0x10], count=[list+0x18] ->
  entity_i=[array+0x20+i*8]
- decryption::base_networkable_0/1 = the per-32-bit-lane stubs (constants
  in the SDK; reimplement, they are verified).
- local_player: BasePlayer nested typeinfo slot base+0xEEC8868 -> static
  fields -> wrapper 0x8D8 -> decrypt (proven chain = base_networkable_0
  copy) -> KeyedCollection values (swapped lo/hi pair: count=min, array=max).

## Per-entity data
- Position: entity -> BaseEntity.model @0x1C0 -> Model.boneTransforms @0x50
  -> array [i] -> native Transform -> TransformData (indirect @0x28) ->
  world position @0x90 (Vector3). rootBone/eyeBone/headBone/neckBone
  indices in model namespace for skeleton ESP.
- Name: BasePlayer._displayName @0x328.
- Health: BaseCombatEntity (klass_rvas::BaseCombatEntity 0xEFB3078) —
  check klass_layout base_combat_entity for the health field.
- Flags/team: playerFlags @0x6F8, currentTeam (PENDING in dump — verify).
- Distance filter, sleeper/alive (base_player_flags).

## Camera / projection
- main_camera: klass=[base+0xEEECF60] -> sfd=[+0xB8] -> camera=[sfd+0x78]
  -> native=[camera+0x10 (m_CachedPtr)] -> worldToCameraMatrix @native+0x70
  (16 floats, [LIVE]-verified); camera.position @0x444, FOV @0x170.
- Project: w2c * v, perspective divide, screen coords; handle resolution
  via camera.aspect / screen size query (SetCursorPos-free overlay math).

## Overlay
- Transparent click-through topmost window (WS_EX_LAYERED|
  WS_EX_TRANSPARENT|WS_EX_TOPMOST|WS_EX_NOACTIVATE), Direct2D or GDI+
  render loop at ~60fps, 1920x1080 fullscreen.
- The overlay process is a plain unsigned usermode exe; combined with
  EPT-hidden driver + identity reads there is no game-side footprint.

## Build/integration
- New project: C:\Users\kian\Desktop\EAC\cheat\rust-esp\ (rust_sdk.h copied).
- Standalone VS solution linking: SharedCheatLibrary (IdentityMapping,
  comms headers) + the loader path (run under an elevated host that did
  the LoadSKLib attach, or standalone: attach via CPUIDVmCall after the
  driver is loaded by run-m1).
- NOTE: VMCALL_READ_VIRT/WRITE_VIRT are PROPRIETARY_PAGE_TABLES-gated and
  inert in our build - ALL reads go through the identity map (this is the
  intended exitless path anyway).

## Status (18:2x, v1 BUILT + ATTACH-VALIDATED live)
- RustEsp.exe built (cheat\rust-esp\build-esp.cmd) and validated against the
  live HV: attach -> identity map 0x400000000000 -> wait loop. CPUID-vmcall
  channel works; identity map works; ntoskrnl base needs ELEVATION
  (NtQuerySystemInformation(11) is denied to medium-IL) => the ESP runs
  elevated via the admin channel (and needs admin anyway for fresh boots).
- Data walk (for_each_entity + positions + camera) awaits live Rust.

## RUNTIME PROCEDURE for the live Rust test (important)
The subscription's &gameCr3 pointer must belong to a LIVE process, so the
ESP itself must do the fresh load:
  1. reboot
  2. run RustEsp.exe ELEVATED (it runs the full EneIo->CheatDriver load,
     subscribes with ITS &gameCr3, maps ITS identity view)
  3. start Rust (with EAC)
  4. ESP console prints the entity scan every 2s
NEVER: run-m1 + RustEsp in the same boot (run-m1's dead TestLoader would own
the subscription slot; the driver's CR3 tracking would write through the
dead pointer when Rust starts = freed-page corruption).
Current boot has run-m1's stale subscription active - safe while Rust stays
closed; the driver only writes on game launch.

## Status (19:5x — ESP v2 OVERLAY WORKING, user-confirmed)
- Full pipeline: attach -> identity map -> subscription (re-bind semantics)
  -> bn_chain walk (969 entities classified) -> real players via
  runtime_class == BasePlayer klass slot -> names (il2cpp string),
  health, positions (managed Transform -> cached_ptr+0x10 -> native+0x28
  -> TransformData+0x90).
- Overlay: transparent click-through topmost window, world-to-screen via
  camera::viewMatrix (+0x2FC, combined proj*w2c), boxes + name + hp bar +
  distance, scan thread (2Hz) decoupled from render (~120fps).
- Build: cheat\rust-esp\build-esp.cmd [exeName] (gdi32+user32 linked);
  iteration: eac\esp-rebuild-relaunch.ps1 rotates exe names (running exe is
  locked), starts new (re-binds CR3 tracking) THEN kills old. NEVER kill
  the current subscriber while the game runs (dangling &cr3 writes).
- Reader: gameCr3 kept fresh from GET_INFO lastTrackedCr3 each scan.

## Lessons from today's incidents
1. 15:55 0x101 bugcheck: EPT-toggle livelock -> breaker added.
2. 19:05 full freeze: killed the CR3-subscription owner with the game
   running -> driver wrote through dangling pointer into reused pages.
   RULE: subscription owner stays alive; rotate exe + re-bind first.
3. Game-only freeze once during dev (CR3-exit tracking overhead suspected -
   quantify later; possibly switch to sampled CR3 tracking).

## Remaining for EAC-facing readiness
1. Soak test (stability under load) - full dumps armed.
2. Live EAC validation (user timing): load ESP -> join EAC server.
   Watch: EAC service start, game stability, no client kicks.
3. Optional polish: skeleton/bones (model.boneTransforms + names),
   head dot, item/loot ESP (DroppedItemContainer), config hotkeys.


