// ============================================================================
// rust-dumper SDK -- AUTO-GENERATED, DO NOT EDIT
// ============================================================================
// 
// Generated: 2026-11-25 14:02:21 (local)
// game_base @ runtime: 0x7FFF830F0000  (image size 0x1010F000)
// 
// Provenance (single source of truth):
//   AUTO     = resolved by a direct lookup (name, type, or live match)
//   GUESS    = structural fallback; plausible but UNVERIFIED, check before use
//   CONST    = engine / ABI constant, not discoverable at runtime
//   KNOWN    = curated table; names cross-checked against live metadata
//   LIVE     = field verified against a live object in this run
//   USER     = explicit consumer reference; not a current live verification
//   SCANNED  = offset decoded from agreeing native field accesses
//   PENDING  = gap this run (class absent, not in a server, or technique TBD)
// 
// Anything marked GUESS came from a heuristic after the direct lookup failed.
// Treat those as leads, not as facts -- they are the values most likely wrong.
// 
// All offsets are byte offsets from the start of the containing object.
// All *_rva values are relative to game_base (GameAssembly.dll) unless the
// comment says otherwise.
// ============================================================================

#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

#ifndef RUST_SDK_DRIVER_HEADER
#define RUST_SDK_DRIVER_HEADER "../../Utilities/MemoryReader.h"
#endif

#include RUST_SDK_DRIVER_HEADER

namespace rust_sdk {
	namespace game_image {
		constexpr std::uint32_t TIMESTAMP = 0x6B05B393;
		constexpr std::uint32_t SIZE = 0x1010F000;
	}

    // ------------------------------------------------------------------------
    // IL2CPP API exports (RVAs from GetProcAddress at runtime)
    // ------------------------------------------------------------------------
	namespace il2cpp_api {
		constexpr std::uintptr_t domain_get = 0x79C120; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t domain_get_assemblies = 0x79C140; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t domain_assembly_open = 0x79C130; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t assembly_get_image = 0x7C60; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_from_name = 0x7855F0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t image_get_class_count = 0xADF0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t image_get_class = 0x79E560; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_methods = 0x79B770; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_fields = 0x79B520; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_nested_types = 0x79B5A0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_type = 0x687530; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_name = 0xA810; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_namespace = 0xA920; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_parent = 0xE190; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_image = 0x7C60; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_flags = 0x79B850; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_interfaces = 0x79B5B0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_get_static_field_data = 0x2920; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_instance_size = 0x79B810; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t class_from_il2cpp_type = 0x79B500; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t type_get_object = 0x79E280; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t type_get_class_or_element_class = 0x79E2A0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t type_get_name = 0x79E2D0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t type_get_attrs = 0x79E4F0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_param_count = 0x79CDD0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_name = 0xA920; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_param = 0x79CDE0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_param_name = 0x79CEA0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_return_type = 0xACF0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_class = 0xA930; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t method_get_flags = 0x79CE90; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_get_offset = 0x79C3E0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_get_type = 0x3C4C70; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_get_parent = 0xA810; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_get_name = 0x7C60; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_get_flags = 0x79C3C0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t field_static_get_value = 0x79C530; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t object_get_class = 0x7C60; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t object_new = 0x79D1A0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t resolve_icall = 0x79B3E0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t gchandle_get_target = 0x79C860; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t gchandle_new = 0x79C810; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t gchandle_free = 0x79C900; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t array_new = 0x79B400; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t string_new = 0x79D2C0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t thread_attach = 0x79DED0; // [AUTO] GetProcAddress on GameAssembly.dll
		constexpr std::uintptr_t thread_current = 0x79DEA0; // [AUTO] GetProcAddress on GameAssembly.dll
	}

    // ------------------------------------------------------------------------
    // GC handle table (il2cpp_gchandle_* body scan)
    // ------------------------------------------------------------------------
	namespace gc_handles {
		constexpr std::uintptr_t array_rva = 0xF357900; // [AUTO] writable rip-relative target inside the gchandle exports -- deref to turn a handle into an object pointer
	}

    // ------------------------------------------------------------------------
    // Klass typeinfo RVAs (deref to get the Il2CppClass*)
    // ------------------------------------------------------------------------
	namespace klass_rvas {
		constexpr std::uintptr_t BaseNetworkable = 0x0; // [PENDING] typeinfo not cached this run -- reach it as BaseNetworkable: deref klass_rvas::BaseEntity then follow klass_layout::parent_off 1 time(s)
		constexpr std::uintptr_t BaseEntity = 0xEEE6C70; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BaseCombatEntity = 0xEFB3078; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BasePlayer = 0xEEE6710; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BaseNpc = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t BaseVehicle = 0xEFA1C10; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t DroppedItemContainer = 0xEF143A8; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t OreResourceEntity = 0xEF14390; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t CollectibleEntity = 0xEF129D8; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BuildingBlock = 0xEECAD80; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BuildingPrivlidge = 0xEEE6328; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t Door = 0xEEB20D0; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t WorldItem = 0xEF12AF8; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t Signage = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t MainCamera = 0xEEECF60; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t PlayerInventory = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t PlayerModel = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t PlayerInput = 0xEEABB50; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BaseMovement = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t TOD_Sky = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t ItemDefinition = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t BaseProjectile = 0xEEFC208; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t HeldEntity = 0xEF14680; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t BaseViewModel = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t HackableLockedCrate = 0x0; // [PENDING] find_class + .data slot scan
		constexpr std::uintptr_t CursorManager = 0xEEB9D10; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t Item = 0x0; // [PENDING] type-nav via PlayerLoot.entitySource
		constexpr std::uintptr_t ItemId = 0x0; // [PENDING] type-nav via BaseEntity method returning Item
		constexpr std::uintptr_t ItemContainer = 0x0; // [PENDING] generic arg of PlayerLoot.containers
		constexpr std::uintptr_t ConsoleSystem_Command = 0xEF67B60; // [AUTO] type-nav via Facepunch.Console <Find>b__0
		constexpr std::uintptr_t Model = 0xEF5DCC8; // [AUTO] type of BaseEntity.model
		constexpr std::uintptr_t LocalPlayer = 0xEEE6710; // [AUTO] find_class + .data slot scan
		constexpr std::uintptr_t PlayerEyes = 0x0; // [PENDING] compatibility alias for PlayerEyes_static (static Vector3 owner)
		constexpr std::uintptr_t PlayerEyes_static = 0x0; // [PENDING] PlayerEyes static Vector3 owner from nested metadata + .data slot scan
		constexpr std::uintptr_t PlayerEyes_instance = 0xEF148E0; // [AUTO] instance PlayerEyes class, not its nested static holder
	}

    // ------------------------------------------------------------------------
    // Il2CppClass internal layout
    // ------------------------------------------------------------------------
	namespace klass_layout {
		constexpr std::uint32_t  name_ptr = 0x10; // [CONST] Il2CppClass::name -- IL2CPP standard since metadata v15
		constexpr std::uint32_t  static_fields = 0xB8; // [CONST] Il2CppClass::static_fields, cross-checked against the BaseNetworkable chain walk
		constexpr std::uint32_t  parent_off = 0x58; // [CONST] Il2CppClass::parent
	}

    // ------------------------------------------------------------------------
    // Class accessors (verified cached class or parent path)
    // ------------------------------------------------------------------------
	namespace klass_ptrs {
		inline std::uintptr_t BaseNetworkable(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BaseEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BaseEntity);
			for (unsigned int iDepth = 0; uClass && iDepth < 1; ++iDepth)
				uClass = g_driver->read<std::uintptr_t>(uClass + klass_layout::parent_off);

			return uClass;
		}

		inline std::uintptr_t BaseEntity(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BaseEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BaseEntity);

			return uClass;
		}

		inline std::uintptr_t BaseCombatEntity(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BaseCombatEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BaseCombatEntity);

			return uClass;
		}

		inline std::uintptr_t BasePlayer(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BasePlayer)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BasePlayer);

			return uClass;
		}

		inline std::uintptr_t BaseVehicle(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BaseVehicle)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BaseVehicle);

			return uClass;
		}

		inline std::uintptr_t DroppedItemContainer(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::DroppedItemContainer)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::DroppedItemContainer);

			return uClass;
		}

		inline std::uintptr_t OreResourceEntity(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::OreResourceEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::OreResourceEntity);

			return uClass;
		}

		inline std::uintptr_t CollectibleEntity(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::CollectibleEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::CollectibleEntity);

			return uClass;
		}

		inline std::uintptr_t BuildingBlock(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BuildingBlock)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BuildingBlock);

			return uClass;
		}

		inline std::uintptr_t BuildingPrivlidge(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BuildingPrivlidge)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BuildingPrivlidge);

			return uClass;
		}

		inline std::uintptr_t Door(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::Door)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::Door);

			return uClass;
		}

		inline std::uintptr_t WorldItem(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::WorldItem)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::WorldItem);

			return uClass;
		}

		inline std::uintptr_t MainCamera(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::MainCamera)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::MainCamera);

			return uClass;
		}

		inline std::uintptr_t PlayerInput(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::PlayerInput)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::PlayerInput);

			return uClass;
		}

		inline std::uintptr_t BaseProjectile(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::BaseProjectile)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::BaseProjectile);

			return uClass;
		}

		inline std::uintptr_t HeldEntity(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::HeldEntity)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::HeldEntity);

			return uClass;
		}

		inline std::uintptr_t CursorManager(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::CursorManager)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::CursorManager);

			return uClass;
		}

		inline std::uintptr_t ConsoleSystem_Command(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::ConsoleSystem_Command)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::ConsoleSystem_Command);

			return uClass;
		}

		inline std::uintptr_t Model(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::Model)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::Model);

			return uClass;
		}

		inline std::uintptr_t LocalPlayer(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::LocalPlayer)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::LocalPlayer);

			return uClass;
		}

		inline std::uintptr_t PlayerEyes_instance(std::uintptr_t uGameBase) {
			if (!uGameBase || !g_driver || !klass_rvas::PlayerEyes_instance)
				return 0;

			auto uClass = g_driver->read<std::uintptr_t>(uGameBase + klass_rvas::PlayerEyes_instance);

			return uClass;
		}

	}

    // ------------------------------------------------------------------------
    // LocalPlayer - cached self entity
    // ------------------------------------------------------------------------
	namespace local_player {
        // walk:
        //   klass   = [game_base + base]
        //   sfd     = [klass + static_fields]
        //   wrapper = [sfd + wrapper_class_ptr]
        //   coll    = il2cpphandle::get_target(decryption::local_player(wrapper))
        //   list    = [coll + entity]              // KeyedCollection -> values
        //   a = [list + list_lo], b = [list + list_hi]
        //   count = min(a, b), array = max(a, b)   // rust swaps the two per update
        //   players[i] = [array + array_data + i * 8]
		constexpr std::uintptr_t base = 0xEEC8868; // [AUTO] BasePlayer nested-typeinfo slot -- every step below searched for, never hardcoded
		constexpr std::uint32_t  static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
		constexpr std::uintptr_t wrapper_class_ptr = 0x8D8; // [AUTO] offset in static_field_data to the HiddenValue over the player collection
		constexpr std::uint32_t  entity = 0x20; // [CONST] offset to the values list inside the decrypted KeyedCollection
		constexpr std::uint32_t  hv_in_wrapper = 0x18; // [CONST] payload offset inside the wrapper, fed to decryption::local_player
		constexpr std::uint32_t  list_lo = 0x10; // [CONST] first of the swapped {array, count} pair on the values list
		constexpr std::uint32_t  list_hi = 0x18; // [CONST] second of the pair -- count is min(lo, hi), array is max(lo, hi)
		constexpr std::uint32_t  array_data = 0x20; // [CONST] Il2CppArray header size; elements start here
        // PROVEN: the list resolved this run contained our own BasePlayer.
        // the harvested chain that actually decrypted this walk;
        //       decryption::local_player is overwritten with a copy of it
        constexpr const char* verified_chain = "base_networkable_0";
        // NOTE: the proven chain was harvested under a different name. If
        //       decryption::local_player is replaced by a later pass, the walk
        //       above decrypts to garbage and yields a null list.

        // independently discovered cache. unlike the walk above, this one really
        // does resolve to the single local BasePlayer -- verified by decrypting it
        // to a live player this run. use this one if you want *us*, not the list.
        //   klass = [game_base + discovered_slot_klass_rva]
        //   sfd   = [klass + static_fields]
        //   slot  = [sfd + discovered_entity_field_off]
        //   self  = discovered_is_wrapped ? resolve(decrypt(slot + payload)) : slot
		constexpr std::uintptr_t discovered_slot_klass_rva = 0x0; // [PENDING] holder class found by wrapper-count search
		constexpr std::uintptr_t discovered_entity_field_off = 0x0; // [PENDING] offset of the self slot inside that holder's static_field_data
		constexpr std::uint32_t  discovered_is_wrapped = 0x0; // [CONST] 1 = the slot holds a HiddenValue wrapper, run decryption::local_player on the payload; 0 = raw BasePlayer*
		constexpr std::uint32_t  discovered_hv_in_wrapper = 0x0; // [CONST] per-class wrapper-internal payload offset override; 0 = use base_networkable::hv_offset
		constexpr std::uint32_t  static_slot_hits = 0x0; // [CONST] static slots found holding a BasePlayer this run (0)
		constexpr std::uint32_t  candidates_seen = 0x0; // [CONST] static, 0-param methods on LocalPlayer returning BasePlayer
	}

    // ------------------------------------------------------------------------
    // BasePlayer.inventory accessor (call to bypass the wrapper)
    // ------------------------------------------------------------------------
	namespace base_player_inventory {
		constexpr std::uintptr_t getter_rva = 0x0; // [PENDING] BasePlayer instance method, 0 params, returns PlayerInventory*
		constexpr std::uint32_t  candidates_seen = 0x0; // [CONST] instance, 0-param methods on BasePlayer returning PlayerInventory
	}

    // ------------------------------------------------------------------------
    // BaseNetworkable entity chain
    // ------------------------------------------------------------------------
	namespace bn_chain {
        // walk:
        //   holder  = holder_class(game_base)   // owned nested static holder, NOT BaseNetworkable itself
        //   sfd     = [holder + static_fields]
        //   realm   = resolve(decryption::base_networkable_0([sfd + wrapper_class_ptr]))
        //   coll    = resolve(decryption::base_networkable_1([realm + collection_in_realm]))
        //   list    = entities ? [coll + entities] : coll
        //   array   = [list + bufferlist_items], count = int32[list + bufferlist_count]
        //   entity  = [array + arr_data + i * 8]
		constexpr std::uintptr_t static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
        constexpr bool verified = true;
		constexpr std::uintptr_t holder_rva = 0xEF94440; // [LIVE] populated TypeInfo slot for the actual static holder; zero uses the nested-type path
		constexpr std::uintptr_t holder_nested_index = 0x6; // [LIVE] index in BaseNetworkable's owned nested-type array
		constexpr std::uintptr_t wrapper_class_ptr = 0x18; // [LIVE] offset inside static_fields to wrapper
		constexpr std::uintptr_t realm_payload = 0x18; // [LIVE] verified first wrapper payload offset
		constexpr std::uintptr_t collection_payload = 0x18; // [LIVE] verified second wrapper payload offset
		constexpr std::uintptr_t collection_in_realm = 0x18; // [LIVE] realm field containing the collection wrapper
		constexpr std::uintptr_t entities = 0x20; // [LIVE] collection field leading to the verified list; zero means the collection itself
		constexpr std::uintptr_t wrapper_flag = 0x0; // [PENDING] legacy walk step is not part of the verified two-stage chain; use get_list
		constexpr std::uintptr_t wrapper_enc = 0x0; // [PENDING] legacy walk step is not part of the verified two-stage chain; use get_list
		constexpr std::uintptr_t dict_in_realm = 0x0; // [PENDING] legacy walk step is not part of the verified two-stage chain; use get_list
		constexpr std::uintptr_t dict_values = 0x0; // [PENDING] legacy walk step is not part of the verified two-stage chain; use get_list
		constexpr std::uintptr_t bufferlist_items = 0x10; // [LIVE] BufferList items offset
		constexpr std::uintptr_t bufferlist_count = 0x18; // [LIVE] BufferList count offset
		constexpr std::uintptr_t arr_data = 0x20; // [CONST] array data offset
	}

    // ------------------------------------------------------------------------
    // BaseNetworkable - entity list chain + instance fields
    // ------------------------------------------------------------------------
	namespace base_networkable {
		constexpr std::uintptr_t hv_offset = 0x18; // [LIVE] requires a verified BaseNetworkable wrapper
		constexpr std::uintptr_t net = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t parentEntity = 0x38; // [LIVE] validated using 12 live instance(s), within the runtime instance size
		constexpr std::uintptr_t prefabID = 0x54; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t globalBroadcast = 0x60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t networkRange = 0x6C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t children = 0x78; // [LIVE] validated using 116 live instance(s), within the runtime instance size
	}

    // ------------------------------------------------------------------------
    // BaseEntity
    // ------------------------------------------------------------------------
	namespace base_entity {
		constexpr std::uintptr_t positionLerp = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t triggers = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t bounds = 0x194; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t model = 0x1C0; // [LIVE] validated using 11 live instance(s), within the runtime instance size
		constexpr std::uintptr_t flags = 0x1C8; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Model (type of BaseEntity.model) + bone indices
    // ------------------------------------------------------------------------
	namespace model {
		constexpr std::uintptr_t rootBone = 0x28; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t eyeBone = 0x38; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t boneTransforms = 0x50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t boneNames = 0x58; // [AUTO] verified against the current metadata dump
		constexpr std::uint32_t  bone_array_count_off = 0x18; // [CONST] Il2CppArray length field
		constexpr std::uint32_t  bone_array_data_off = 0x20; // [CONST] Il2CppArray payload start
		constexpr std::uint32_t  bone_array_elem_size = 0x8; // [CONST] one Transform pointer per element
		constexpr std::uint32_t  pelvis_bone_idx = 0x0; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_hip_bone_idx = 0x1; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_knee_bone_idx = 0x3; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_foot_bone_idx = 0x4; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_hip_bone_idx = 0xE; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_knee_bone_idx = 0x10; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_foot_bone_idx = 0x11; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  spine2_bone_idx = 0x15; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  spine4_bone_idx = 0x17; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_clavicle_bone_idx = 0x18; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_upperarm_bone_idx = 0x19; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_forearm_bone_idx = 0x1A; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  l_hand_bone_idx = 0x1D; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_clavicle_bone_idx = 0x3C; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_upperarm_bone_idx = 0x3D; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_forearm_bone_idx = 0x3E; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  r_hand_bone_idx = 0x41; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  neck_bone_idx = 0x34; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
		constexpr std::uint32_t  head_bone_idx = 0x35; // [CONST] live-probed via Model.boneNames (rig has 94 bones this build)
	}

    // ------------------------------------------------------------------------
    // Unity 6 native Transform internals
    // ------------------------------------------------------------------------
	namespace unity_transform_native {
		constexpr std::uint32_t  access_struct_off = 0x28; // [CONST] UnityTransformAccess { TransformData* td; uint32 index; } inside the native Transform
	}

	namespace transform_data {
		constexpr std::uint32_t  pos_base_off = 0x18; // [CONST] TransformData -> TransformArray (AOS matrices)
		constexpr std::uint32_t  indices_b_off = 0x20; // [CONST] TransformData -> parent index table (int32[])
		constexpr std::uint32_t  root_pos_off = 0x90; // [CONST] root world position (Vector3)
		constexpr std::uint32_t  root_quat_off = 0xA0; // [CONST] root world rotation (Quaternion)
		constexpr std::uint32_t  matrix_stride = 0x30; // [CONST] bytes per AOS slot: pos@0, quat@0x10, scale@0x20
		constexpr std::uint32_t  walker_max_depth = 0x10; // [CONST] max parent-walk levels; humanoid head->root is 6-10
		constexpr std::uint32_t  slot_pos_off = 0x0; // [CONST] Vector3 position inside one AOS slot
		constexpr std::uint32_t  slot_pad_off = 0xC; // [CONST] 4-byte pad after position -- preserve it on writes
		constexpr std::uint32_t  slot_quat_off = 0x10; // [CONST] Quaternion rotation inside one AOS slot
		constexpr std::uint32_t  slot_scale_off = 0x20; // [CONST] Vector3 scale inside one AOS slot
		constexpr std::uint32_t  slot_pos_quat_size = 0x20; // [CONST] contiguous pos+pad+quat size for a merged write
	}

    // ------------------------------------------------------------------------
    // BaseEntity.Flags
    // ------------------------------------------------------------------------
	namespace base_entity_flags {
		constexpr std::uint32_t  Placeholder = 0x1; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  On = 0x2; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  OnFire = 0x4; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Open = 0x8; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Locked = 0x10; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Debugging = 0x20; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Disabled = 0x40; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved1 = 0x80; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved2 = 0x100; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved3 = 0x200; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved4 = 0x400; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved5 = 0x800; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Broken = 0x1000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Busy = 0x2000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved6 = 0x4000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved7 = 0x8000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Reserved8 = 0x10000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
	}

    // ------------------------------------------------------------------------
    // BasePlayer.PlayerFlags
    // ------------------------------------------------------------------------
	namespace base_player_flags {
		constexpr std::uint32_t  Unused1 = 0x1; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  CombatZone = 0x2; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  IsAdmin = 0x4; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  ReceivingSnapshot = 0x8; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Sleeping = 0x10; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Spectating = 0x20; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Wounded = 0x40; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  IsDeveloper = 0x80; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Connected = 0x100; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  ThirdPersonViewmode = 0x400; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  EyesViewmode = 0x800; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  ChatMute = 0x1000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  NoSprint = 0x2000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Aiming = 0x4000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  DisplaySash = 0x8000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Relaxed = 0x10000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  SafeZone = 0x20000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  ServerFall = 0x40000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Incapacitated = 0x80000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Workbench1 = 0x100000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Workbench2 = 0x200000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Workbench3 = 0x400000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  VoiceRangeBoost = 0x800000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  ModifyClan = 0x1000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  LoadingAfterTransfer = 0x2000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  NoRespawnZone = 0x4000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  IsInTutorial = 0x8000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  IsRestrained = 0x10000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  CreativeMode = 0x20000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  WaitingForGestureInteraction = 0x40000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
		constexpr std::uint32_t  Ragdolling = 0x80000000; // [CONST] curated bit value; literal name confirmed present on the live enum this run
	}

    // ------------------------------------------------------------------------
    // BaseCombatEntity
    // ------------------------------------------------------------------------
	namespace base_combat_entity {
		constexpr std::uintptr_t skeletonProperties = 0x238; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t baseProtection = 0x240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t startHealth = 0x248; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t lifestate = 0x2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t markAttackerHostile = 0x2B6; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t _health = 0x2BC; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t _maxHealth = 0x2C0; // [SCANNED] offset decoded from agreeing native field accesses
	}

    // ------------------------------------------------------------------------
    // BasePlayer
    // ------------------------------------------------------------------------
	namespace base_player {
		constexpr std::uintptr_t ragdoll = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currentGesture = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t modelState = 0x7B0; // [USER] consumer signature reference; erased ModelState identity still requires semantic recovery
		constexpr std::uintptr_t currentTeam = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t waterBody = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t Belt = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t blueprints = 0x768; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t gestureViewModel = 0x440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t player_input = 0x7D0; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t isRagdolled = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t inventory = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t UserIDString = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t movement = 0x3F8; // [LIVE] validated using 1 live instance(s), within the runtime instance size
		constexpr std::uintptr_t clActiveItem = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t _lookingAtEntity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t modifiers = 0x728; // [LIVE] validated using 2 live instance(s), within the runtime instance size
		constexpr std::uintptr_t held_entity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t mounted = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t eyes = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t lastSentTick = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t metabolism = 0x330; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t lastSentTickTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t voiceSpeaker = 0x540; // [LIVE] validated using 2 live instance(s), within the runtime instance size
		constexpr std::uintptr_t playerFlags = 0x6F8; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t hitboxCollision = 0x448; // [LIVE] validated using 5 live instance(s), within the runtime instance size
		constexpr std::uintptr_t _displayName = 0x328; // [LIVE] decoded from a live BasePlayer
		constexpr std::uintptr_t playerModel = 0x4E0; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t _lookingAt = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t GetEntity = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // PlayerEyes
    // ------------------------------------------------------------------------
	namespace player_eyes {
		constexpr std::uintptr_t viewOffset = 0x0; // [PENDING] member not resolved in the current dump
// viewOffset is an inline encrypted Vector3 in 16-byte storage; preserve the fourth word.
		constexpr std::uint32_t  viewOffset_xor = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uint32_t  viewOffset_add = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uint32_t  viewOffset_rotate = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uint32_t  viewOffset_rotate_2 = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t bodyRotation = 0x0; // [PENDING] member not resolved in the current dump
// position is computed from the transform, rotation and eye offsets; no raw position field.
		constexpr std::uintptr_t position = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // PlayerInput
    // ------------------------------------------------------------------------
	namespace player_input {
		constexpr std::uintptr_t state = 0x28; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t rotation = 0x34; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t bodyAngles = 0x50; // [SCANNED] offset decoded from agreeing native field accesses
	}

    // ------------------------------------------------------------------------
    // PlayerModel
    // ------------------------------------------------------------------------
	namespace player_model {
// boneTransforms, rootBone and eyeBone belong to model, reached through BaseEntity.model.
		constexpr std::uintptr_t jawBone = 0x268; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t neckBone = 0x270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t headBone = 0x278; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isNpc = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t heldEntity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t position = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t velocity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t newVelocity = 0x4E0; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t rotation = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t isLocalPlayer = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t _multiMesh = 0x588; // [LIVE] validated using 6 live instance(s), within the runtime instance size
	}

    // ------------------------------------------------------------------------
    // SkinnedMultiMesh (type of PlayerModel::skinned_mesh)
    // ------------------------------------------------------------------------
	namespace skinned_multi_mesh {
		constexpr std::uintptr_t shadowOnly = 0x20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t eyesView = 0x22; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t skeleton = 0x28; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t skeletonSkinLod = 0x30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t parts = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t skinNumber = 0x60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t meshNumber = 0x64; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t meshSubNumber = 0x68; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t hairNumber = 0x6C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t dyeNumber = 0x70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t skinType = 0x74; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t SkinCollection = 0x78; // [AUTO] verified against the current metadata dump

		constexpr std::uintptr_t renderers = 0x40; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uint32_t  renderers_items = 0x10; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uint32_t  renderers_size = 0x18; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uint32_t  renderers_array_data = 0x20; // [CONST] payload start of the Renderer[] -- elements are 8-byte managed pointers
		constexpr std::uint32_t  renderers_array_count = 0x18; // [CONST] Il2CppArray length, cross-check against renderers_size
        // Renderer itself declares no managed fields; everything useful
        // lives on the native object at unity_object::cached_ptr
	}

    // ------------------------------------------------------------------------
    // Material instance ids (stable per build, re-dump after a game update)
    // ------------------------------------------------------------------------
	namespace materials {
        // Unity hands out deterministic instance ids to assets loaded from
        // the same bundles in the same order, so these hold for this build
        // and shift when the game updates. regenerate after each patch.
        //
        // only the materials the SDK names are here; the full set of every
        // loaded material is written beside this file as *_materials.h
		constexpr std::uint32_t  loaded_total = 0x1ADE; // [CONST] 6878 material(s) loaded this run

		constexpr std::uint32_t  GreenGlow = 0x1D4E4; // [AUTO] asset 'GreenGlow' | shader: Rust/Standard
		constexpr std::uint32_t  RedGlow = 0x1D5E8; // [AUTO] asset 'RedGlow' | shader: Rust/Standard
		constexpr std::uint32_t  GlowGreen = 0x42982; // [AUTO] asset 'Glow_Green' | shader: Rust/Standard
		constexpr std::uint32_t  GlowRed = 0x8FA02; // [AUTO] asset 'Glow_Red' | shader: Rust/Standard
		constexpr std::uint32_t  NeonOn = 0x0; // [PENDING] not loaded this run -- check again in-game, or the asset was renamed
		constexpr std::uint32_t  NeonOff = 0x0; // [PENDING] not loaded this run -- check again in-game, or the asset was renamed
		constexpr std::uint32_t  LaserFlareGreen = 0xA314A; // [AUTO] asset 'LaserFlare_Green' | shader: Rust/Flare
		constexpr std::uint32_t  LaserFlareBlue = 0x8A510; // [AUTO] asset 'LaserFlare_Blue' | shader: Rust/Flare
		constexpr std::uint32_t  LaserFlareYellow = 0xA314C; // [AUTO] asset 'LaserFlare_Yellow' | shader: Rust/Flare
		constexpr std::uint32_t  Emissive = 0xF0994; // [AUTO] asset 'emissive' | shader: Particles/Additive (HDR)
		constexpr std::uint32_t  RedEmissive = 0x33806; // [AUTO] asset 'red_emissive' | shader: Rust/Standard
		constexpr std::uint32_t  GreenEmissive = 0x2B6CC; // [AUTO] asset 'green_emissive' | shader: Rust/Standard
	}

    // ------------------------------------------------------------------------
    // UnityEngine.Renderer native (offsets from m_CachedPtr)
    // ------------------------------------------------------------------------
	namespace renderer_native {
		constexpr std::uintptr_t material_direct = 0x0; // [KNOWN] no inline material slot on this build; use material_array below
		constexpr std::uintptr_t material_array = 0x140; // [LIVE] dynamic_array data pointer -- matched against GetSharedMaterial
		constexpr std::uintptr_t material_count = 0x148; // [GUESS] plausible neighboring size word; count still needs verification
		constexpr std::uint32_t  material_elem_size = 0x4; // [LIVE] elements are PPtr instance ids -- read 4 bytes per entry
        // walk:
        //   arr = [native_renderer + material_array];
        //   n   = [native_renderer + material_count];
        //   e   = arr + i * material_elem_size;
	}

    // ------------------------------------------------------------------------
    // PlayerInventory
    // ------------------------------------------------------------------------
	namespace player_inventory {
		constexpr std::uintptr_t crafting = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t loot = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t containerBelt = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t containerMain = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t containerWear = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // BaseMovement
    // ------------------------------------------------------------------------
	namespace base_movement {
		constexpr std::uintptr_t adminCheat = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t Owner = 0x30; // [LIVE] validated using 1 live instance(s), within the runtime instance size
		constexpr std::uintptr_t targetMovement = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ItemContainer
    // ------------------------------------------------------------------------
	namespace item_container {
		constexpr std::uintptr_t itemCount = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t flags = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t playerOwner = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t entityOwner = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t itemList = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t uid = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t capacity = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // WorldItem
    // ------------------------------------------------------------------------
	namespace world_item {
		constexpr std::uintptr_t item = 0x210; // [SCANNED] offset decoded from agreeing native field accesses
	}

    // ------------------------------------------------------------------------
    // Item
    // ------------------------------------------------------------------------
	namespace item {
		constexpr std::uintptr_t worldEnt = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t position = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t parent = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t amount = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t info = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t uid = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t contents = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t heldEntity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t _condition = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t _maxCondition = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ItemDefinition
    // ------------------------------------------------------------------------
	namespace item_definition {
		constexpr std::uintptr_t itemid = 0x20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t shortname = 0x28; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t displayName = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t iconSprite = 0x50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t category = 0x58; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stackable = 0x78; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t rarity = 0x94; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t condition = 0xB8; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // BaseProjectile
    // ------------------------------------------------------------------------
	namespace base_projectile {
		constexpr std::uintptr_t automatic = 0x3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t projectileVelocityScale = 0x39C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t nextAttackTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t reloadTime = 0x3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t primaryMagazine = 0x3E8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fractionalReload = 0x3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t reloadStartDuration = 0x3F4; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t reloadFractionDuration = 0x3F8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t reloadEndDuration = 0x3FC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimSway = 0x408; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimSwaySpeed = 0x40C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t recoilProperties = 0x410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimCone = 0x420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t hipAimCone = 0x424; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimconePenaltyPerShot = 0x428; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimConePenaltyMax = 0x42C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stancePenaltyScale = 0x438; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isBurstWeapon = 0x447; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t canChangeFireModes = 0x448; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t numShotsFired = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t nextReloadTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t startReloadTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t stancePenalty = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t aimconePenalty = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t sightAimConeScale = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hipAimConeScale = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t isReloading = 0x444; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t currentBurst = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // Projectile (per-shot ballistics)
    // ------------------------------------------------------------------------
	namespace projectile {
		constexpr std::uintptr_t initialVelocity = 0x28; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t drag = 0x34; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gravityModifier = 0x38; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t thickness = 0x3C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t initialDistance = 0x44; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // ItemModProjectile (ammo definition)
    // ------------------------------------------------------------------------
	namespace item_mod_projectile {
		constexpr std::uintptr_t projectileObject = 0x20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t numProjectiles = 0x38; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t projectileVelocity = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t projectileVelocitySpread = 0x44; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // ListComponent<Projectile> (every live projectile)
    // ------------------------------------------------------------------------
	namespace projectile_list {
		constexpr std::uintptr_t projectile_klass_rva = 0xF146248; // [AUTO] generic instantiation typeinfo slot found by matching generic arg 0 == Projectile
		constexpr std::uint32_t  klass_needs_parent_walk = 0x0; // [CONST] 0 = the slot IS the ListComponent klass, no parent walk needed
		constexpr std::uint32_t  klass_parent_off = 0x58; // [CONST] Il2CppClass::parent, reserved for a via-parent fallback
		constexpr std::uint32_t  klass_static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
		constexpr std::uintptr_t instance_in_static = 0x0; // [PENDING] singleton offset requires a live instance check; reflection alone is insufficient
		constexpr std::uint32_t  instance_in_static_probed = 0x0; // [PENDING] reflection walk result, drift detection only -- do NOT use
		constexpr std::uint32_t  vals_in_hashset = 0x0; // [PENDING] backing managed array of the set
	}

    // ------------------------------------------------------------------------
    // HeldEntity / BaseViewModel
    // ------------------------------------------------------------------------
	namespace held_entity {
		constexpr std::uintptr_t punchAdded = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hideViewmodel = 0x240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t viewModel = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t viewModel_inner = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uint32_t  viewModel_wrapped = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t handBone = 0x268; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t holdInfo = 0x278; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t ownerItemUID = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t primaryMagazine = 0x0; // [PENDING] member not resolved in the current dump
	}

	namespace base_view_model {
		constexpr std::uintptr_t useViewModelCamera = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t model = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t animator = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t viewmodelSway = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t ironSights = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t viewmodelBob = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t viewmodelLower = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // AttackEntity
    // ------------------------------------------------------------------------
	namespace attack_entity {
		constexpr std::uintptr_t deployDelay = 0x2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t repeatDelay = 0x2F4; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t animationDelay = 0x2F8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t effectiveRange = 0x2FC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t nextAttackTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t timeSinceDeploy = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t noHeadshots = 0x346; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t StartAttackCooldown = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // BaseProjectile (extended fields + method RVAs)
    // ------------------------------------------------------------------------
	namespace base_projectile_ext {
		constexpr std::uintptr_t MuzzlePoint = 0x3D8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimconePenaltyPerShot = 0x428; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimConePenaltyMax = 0x42C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stancePenaltyScale = 0x438; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t hasADS = 0x43C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t manualCycle = 0x43E; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isBurstWeapon = 0x447; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t needsCycle = 0x4C4; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t sightAimConeScale = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hipAimConeScale = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t isReloading = 0x444; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t stancePenalty = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t aimconePenalty = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t LaunchProjectile = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t ScaleRepeatDelay = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // RecoilProperties
    // ------------------------------------------------------------------------
	namespace recoil_properties {
		constexpr std::uintptr_t recoilYawMin = 0x18; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t recoilYawMax = 0x1C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t recoilPitchMin = 0x20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t recoilPitchMax = 0x24; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t useCurves = 0x50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t overrideAimconeWithCurve = 0x5C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t newRecoilOverride = 0x80; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Magazine
    // ------------------------------------------------------------------------
	namespace magazine {
		constexpr std::uintptr_t definition = 0x10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t capacity = 0x18; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t contents = 0x1C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t ammoType = 0x20; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // BaseMelee
    // ------------------------------------------------------------------------
	namespace base_melee {
		constexpr std::uintptr_t damageProperties = 0x390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxDistance = 0x3A8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t attackRadius = 0x3AC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isAutomatic = 0x3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t blockSprintOnAttack = 0x3B1; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gathering = 0x3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t canThrowAsProjectile = 0x388; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // FlintStrikeWeapon
    // ------------------------------------------------------------------------
	namespace flint_strike {
		constexpr std::uintptr_t successFraction = 0x4C8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t strikeRecoil = 0x4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t _didSparkThisFrame = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // CompoundBowWeapon
    // ------------------------------------------------------------------------
	namespace compound_bow {
		constexpr std::uintptr_t stringHoldDurationMax = 0x4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stringBonusDamage = 0x4F4; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stringBonusDistance = 0x4F8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t stringBonusVelocity = 0x4FC; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Projectile (extended fields + method RVAs)
    // ------------------------------------------------------------------------
	namespace projectile_ext {
		constexpr std::uintptr_t swimScale = 0xF8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t swimSpeed = 0x104; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t damageProperties = 0x80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t weaponA = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t weaponB = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t sourceProjectilePrefab = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t projectileID = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t owner = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t mod = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitTest = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currentVelocity = 0x16C; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t currentPosition = 0x178; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t sentPosition = 0x190; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t previousPosition = 0x19C; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t previousVelocity = 0x1A8; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t traveledDistance = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t traveledTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t launchTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t UpdateVelocity = 0x4F96B00; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t Retire = 0x4F74FF0; // [SCANNED] offset decoded from agreeing native field accesses
		constexpr std::uintptr_t DoHit = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t CalculateEffectScale = 0x4F81F40; // [SCANNED] offset decoded from agreeing native field accesses
	}

    // ------------------------------------------------------------------------
    // HitTest
    // ------------------------------------------------------------------------
	namespace hit_test {
		constexpr std::uintptr_t type = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t AttackRay = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t RayHit = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t damageProperties = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t gameObject = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t collider = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t MaxDistance = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t Forgiveness = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitDistance = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t Radius = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitNormal = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitPoint = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitEntity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t ignoreEntity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitTransform = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitPart = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t HitMaterial = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // GameTrace
    // ------------------------------------------------------------------------
	namespace game_trace {
		constexpr std::uintptr_t Trace = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ProtoBuf.PlayerProjectileUpdate
    // ------------------------------------------------------------------------
	namespace player_projectile_update {
		constexpr std::uintptr_t curPosition = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t travelTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t projectileID = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t curVelocity = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ProtoBuf.PlayerProjectileAttack
    // ------------------------------------------------------------------------
	namespace player_projectile_attack {
		constexpr std::uintptr_t playerAttack = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t travelTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitVelocity = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitDistance = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ProtoBuf.Attack
    // ------------------------------------------------------------------------
	namespace protobuf_attack {
		constexpr std::uintptr_t pointStart = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitPosLocal = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitPosWorld = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitNrmWorld = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitNrmLocal = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t pointEnd = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hitID = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // PositionLerp / TransformInterpolator
    // ------------------------------------------------------------------------
	namespace position_lerp {
		constexpr std::uintptr_t interpolator = 0x0; // [PENDING] member not resolved in the current dump
	}

	namespace transform_interpolator {
		constexpr std::uintptr_t list = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t last = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // PhysX SDK singleton (RVA is relative to UnityPlayer.dll)
    // ------------------------------------------------------------------------
	namespace physx_sdk {
		constexpr std::uintptr_t global_ptr_rva = 0x21EEA08; // [AUTO] anchor 'Wrong version: PhysX version is' -> rip-relative xref -> first store into writable data
	}

    // ------------------------------------------------------------------------
    // MainCamera (managed wrapper)
    // ------------------------------------------------------------------------
	namespace main_camera {
        // walk:
        //   klass  = [game_base + main_camera_c]   // external: base
        //   sfd    = [klass + static_fields]       // external: chain1
        //   camera = [sfd + camera_object]         // external: chain2
        //   native = [camera + cached_ptr]         // external: chain3
        //   view   = native + camera::viewMatrix
		constexpr std::uintptr_t main_camera_c = 0xEEECF60; // [AUTO] MainCamera class typeinfo slot
		constexpr std::uint32_t  static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
		constexpr std::uintptr_t camera_object = 0x78; // [LIVE] static slot containing a verified UnityEngine.Camera
		constexpr std::uint32_t  cached_ptr = 0x10; // [CONST] UnityEngine.Object::m_CachedPtr -> native camera. PROVEN this run: the live worldToCameraMatrix was found at native+0x70
	}

	namespace main_camera_static {
		constexpr std::uintptr_t camera_transform_off = 0x38; // [AUTO] static Transform slot whose world position matched the live camera
	}

    // ------------------------------------------------------------------------
    // UnityEngine.Camera native fields
    // ------------------------------------------------------------------------
	namespace camera {
		constexpr std::uintptr_t static_base_rva = 0xEEECF60; // [AUTO] MainCamera typeinfo slot
		constexpr std::uintptr_t static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
		constexpr std::uintptr_t object_offset = 0x78; // [LIVE] static slot containing a verified UnityEngine.Camera
		constexpr std::uintptr_t native_offset = 0x10; // [CONST] m_CachedPtr offset
		constexpr std::uintptr_t viewMatrix = 0x2FC; // [LIVE] consumer reference agrees with combined projection * world-to-camera matrix; equivalent caches may exist
		constexpr std::uintptr_t worldToCameraMatrix = 0x70; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t projectionMatrix = 0x0; // [PENDING] native offset not verified in this run
		constexpr std::uintptr_t position = 0x444; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t fieldOfView = 0x170; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t nearClip = 0x454; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t farClip = 0x458; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t aspect = 0x4E0; // [LIVE] unique match against a managed camera property
		constexpr std::uintptr_t culling_mask = 0x42C; // [LIVE] unique match against a managed camera property
	}

    // ------------------------------------------------------------------------
    // Unity native object model
    // ------------------------------------------------------------------------
	namespace unity_object {
		constexpr std::uint32_t  cached_ptr = 0x10; // [CONST] UnityEngine.Object::m_CachedPtr -> native object
	}

	namespace unity_component {
		constexpr std::uint32_t  game_object = 0x20; // [CONST] native Component -> owning GameObject
	}

	namespace unity_game_object {
		constexpr std::uint32_t  components = 0x20; // [CONST] native GameObject -> Components array
		constexpr std::uint32_t  component_count = 0x30; // [CONST] int32 count of Components
		constexpr std::uint32_t  component_stride = 0x10; // [CONST] bytes per Components[] entry
		constexpr std::uint32_t  component_ptr_in_entry = 0x8; // [CONST] native pointer inside one entry
		constexpr std::uint32_t  component_handle_in_native = 0x18; // [CONST] native component -> managed handle
	}

	namespace unity_transform {
		constexpr std::uint32_t  indirect_ptr_off = 0x28; // [CONST] native Transform -> TransformData
		constexpr std::uint32_t  world_pos_off = 0x90; // [CONST] TransformData -> root world position (Vector3)
		constexpr std::uint32_t  encoding_hint = 0x0; // [CONST] 0 = indirect Vector3, 1 = column-major Matrix4x4
	}

    // ------------------------------------------------------------------------
    // TOD_Sky instances (static List<TOD_Sky>)
    // ------------------------------------------------------------------------
	namespace tod_sky_static {
		constexpr std::uintptr_t klass_rva = 0xEFB27E8; // [LIVE] validated using 1 live instance(s), within the runtime instance size
		constexpr std::uint32_t  static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
		constexpr std::uintptr_t instance_field = 0x58; // [LIVE] validated using 1 live instance(s), within the runtime instance size
	}

    // BEGIN TOD FIELD CATALOG
    // Every declared TOD field. Inherited fields live in the exporting base type.
    // Instance offsets use the managed object; static offsets use its class static_fields.
    // Constants are values, not offsets. Masked fields/absent constant values stay PENDING.
    // TOD_AmbientParameters : System.Object
    namespace tod_ambient_parameters
    {
        constexpr std::uintptr_t Mode = 0x10; // [AUTO] TOD instance TOD_AmbientType TOD_AmbientParameters::Mode
        constexpr std::uintptr_t Saturation = 0x14; // [AUTO] TOD instance float TOD_AmbientParameters::Saturation
        constexpr std::uintptr_t UpdateInterval = 0x18; // [AUTO] TOD instance float TOD_AmbientParameters::UpdateInterval
    }

    // TOD_AmbientType : System.Enum
    namespace tod_ambient_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_AmbientType::value__
        constexpr std::uintptr_t None = 0x0; // [PENDING] TOD constant TOD_AmbientType TOD_AmbientType::None; constant value unavailable
        constexpr std::uintptr_t Color = 0x0; // [PENDING] TOD constant TOD_AmbientType TOD_AmbientType::Color; constant value unavailable
        constexpr std::uintptr_t Gradient = 0x0; // [PENDING] TOD constant TOD_AmbientType TOD_AmbientType::Gradient; constant value unavailable
        constexpr std::uintptr_t Spherical = 0x0; // [PENDING] TOD constant TOD_AmbientType TOD_AmbientType::Spherical; constant value unavailable
    }

    // TOD_Animation : UnityEngine.MonoBehaviour
    namespace tod_animation
    {
        constexpr std::uintptr_t CameraMovement = 0x20; // [AUTO] TOD instance float TOD_Animation::CameraMovement
        constexpr std::uintptr_t WindDegrees = 0x24; // [AUTO] TOD instance float TOD_Animation::WindDegrees
        constexpr std::uintptr_t WindSpeed = 0x28; // [AUTO] TOD instance float TOD_Animation::WindSpeed
        constexpr std::uintptr_t field_7a4231861df41a2cec68c30b28329bd0adb1bd47 = 0x0; // [PENDING] TOD instance bool TOD_Animation::%7a4231861df41a2cec68c30b28329bd0adb1bd47; offset unavailable or masked
        constexpr std::uintptr_t field_398729104d306e92a568dcf594d441328531485e = 0x38; // [AUTO] TOD instance object TOD_Animation::%398729104d306e92a568dcf594d441328531485e
    }

    // TOD_AtmosphereParameters : System.Object
    namespace tod_atmosphere_parameters
    {
        constexpr std::uintptr_t RayleighMultiplier = 0x10; // [AUTO] TOD instance float TOD_AtmosphereParameters::RayleighMultiplier
        constexpr std::uintptr_t MieMultiplier = 0x14; // [AUTO] TOD instance float TOD_AtmosphereParameters::MieMultiplier
        constexpr std::uintptr_t Brightness = 0x18; // [AUTO] TOD instance float TOD_AtmosphereParameters::Brightness
        constexpr std::uintptr_t Contrast = 0x1C; // [AUTO] TOD instance float TOD_AtmosphereParameters::Contrast
        constexpr std::uintptr_t NightBrightness = 0x20; // [AUTO] TOD instance float TOD_AtmosphereParameters::NightBrightness
        constexpr std::uintptr_t NightContrast = 0x24; // [AUTO] TOD instance float TOD_AtmosphereParameters::NightContrast
        constexpr std::uintptr_t Directionality = 0x28; // [AUTO] TOD instance float TOD_AtmosphereParameters::Directionality
        constexpr std::uintptr_t Fogginess = 0x2C; // [AUTO] TOD instance float TOD_AtmosphereParameters::Fogginess
    }

    // TOD_Audio : UnityEngine.MonoBehaviour
    namespace tod_audio
    {
        constexpr std::uintptr_t field_d37620832579af8029d42d2044a1df5c5c466ce1 = 0x20; // [AUTO] TOD instance object TOD_Audio::%d37620832579af8029d42d2044a1df5c5c466ce1
    }

    // TOD_AudioAtDay : TOD_Audio
    namespace tod_audio_at_day
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_AudioAtDay::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_AudioAtDay::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_0c6dccb513b665a07e4eb661994a30171c5751a8 = 0x0; // [PENDING] TOD instance bool TOD_AudioAtDay::%0c6dccb513b665a07e4eb661994a30171c5751a8; offset unavailable or masked
    }

    // TOD_AudioAtNight : TOD_Audio
    namespace tod_audio_at_night
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_AudioAtNight::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_AudioAtNight::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_0c6dccb513b665a07e4eb661994a30171c5751a8 = 0x0; // [PENDING] TOD instance bool TOD_AudioAtNight::%0c6dccb513b665a07e4eb661994a30171c5751a8; offset unavailable or masked
    }

    // TOD_AudioAtTime : TOD_Audio
    namespace tod_audio_at_time
    {
        constexpr std::uintptr_t Volume = 0x28; // [AUTO] TOD instance UnityEngine.AnimationCurve TOD_AudioAtTime::Volume
    }

    // TOD_Billboard : UnityEngine.MonoBehaviour
    namespace tod_billboard
    {
        constexpr std::uintptr_t Altitude = 0x20; // [AUTO] TOD instance float TOD_Billboard::Altitude
        constexpr std::uintptr_t Azimuth = 0x24; // [AUTO] TOD instance float TOD_Billboard::Azimuth
        constexpr std::uintptr_t Distance = 0x28; // [AUTO] TOD instance float TOD_Billboard::Distance
        constexpr std::uintptr_t Size = 0x2C; // [AUTO] TOD instance float TOD_Billboard::Size
    }

    // TOD_Camera : UnityEngine.MonoBehaviour
    namespace tod_camera
    {
        constexpr std::uintptr_t sky = 0x20; // [AUTO] TOD instance TOD_Sky TOD_Camera::sky
        constexpr std::uintptr_t DomePosToCamera = 0x28; // [AUTO] TOD instance bool TOD_Camera::DomePosToCamera
        constexpr std::uintptr_t DomePosOffset = 0x2C; // [AUTO] TOD instance UnityEngine.Vector3 TOD_Camera::DomePosOffset
        constexpr std::uintptr_t DomeScaleToFarClip = 0x38; // [AUTO] TOD instance bool TOD_Camera::DomeScaleToFarClip
        constexpr std::uintptr_t DomeScaleFactor = 0x3C; // [AUTO] TOD instance float TOD_Camera::DomeScaleFactor
        constexpr std::uintptr_t field_829446d0f3a3d12060f5b445fe94883c8d0be180 = 0x40; // [AUTO] TOD instance object TOD_Camera::%829446d0f3a3d12060f5b445fe94883c8d0be180
        constexpr std::uintptr_t field_2beff35c37b26f55aabf81a83ec39ed1130d9e01 = 0x48; // [AUTO] TOD instance object TOD_Camera::%2beff35c37b26f55aabf81a83ec39ed1130d9e01
    }

    // TOD_CloudParameters : System.Object
    namespace tod_cloud_parameters
    {
        constexpr std::uintptr_t Size = 0x10; // [AUTO] TOD instance float TOD_CloudParameters::Size
        constexpr std::uintptr_t Opacity = 0x14; // [AUTO] TOD instance float TOD_CloudParameters::Opacity
        constexpr std::uintptr_t Coverage = 0x18; // [AUTO] TOD instance float TOD_CloudParameters::Coverage
        constexpr std::uintptr_t Sharpness = 0x1C; // [AUTO] TOD instance float TOD_CloudParameters::Sharpness
        constexpr std::uintptr_t Coloring = 0x20; // [AUTO] TOD instance float TOD_CloudParameters::Coloring
        constexpr std::uintptr_t Attenuation = 0x24; // [AUTO] TOD instance float TOD_CloudParameters::Attenuation
        constexpr std::uintptr_t Saturation = 0x28; // [AUTO] TOD instance float TOD_CloudParameters::Saturation
        constexpr std::uintptr_t Scattering = 0x2C; // [AUTO] TOD instance float TOD_CloudParameters::Scattering
        constexpr std::uintptr_t Brightness = 0x30; // [AUTO] TOD instance float TOD_CloudParameters::Brightness
    }

    // TOD_CloudQualityType : System.Enum
    namespace tod_cloud_quality_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_CloudQualityType::value__
        constexpr std::uintptr_t Low = 0x0; // [PENDING] TOD constant TOD_CloudQualityType TOD_CloudQualityType::Low; constant value unavailable
        constexpr std::uintptr_t Medium = 0x0; // [PENDING] TOD constant TOD_CloudQualityType TOD_CloudQualityType::Medium; constant value unavailable
        constexpr std::uintptr_t High = 0x0; // [PENDING] TOD constant TOD_CloudQualityType TOD_CloudQualityType::High; constant value unavailable
    }

    // TOD_ColorOutputType : System.Enum
    namespace tod_color_output_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_ColorOutputType::value__
        constexpr std::uintptr_t Raw = 0x0; // [PENDING] TOD constant TOD_ColorOutputType TOD_ColorOutputType::Raw; constant value unavailable
        constexpr std::uintptr_t Dithered = 0x0; // [PENDING] TOD constant TOD_ColorOutputType TOD_ColorOutputType::Dithered; constant value unavailable
    }

    // TOD_ColorRangeType : System.Enum
    namespace tod_color_range_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_ColorRangeType::value__
        constexpr std::uintptr_t Auto = 0x0; // [PENDING] TOD constant TOD_ColorRangeType TOD_ColorRangeType::Auto; constant value unavailable
        constexpr std::uintptr_t HDR = 0x0; // [PENDING] TOD constant TOD_ColorRangeType TOD_ColorRangeType::HDR; constant value unavailable
        constexpr std::uintptr_t LDR = 0x0; // [PENDING] TOD constant TOD_ColorRangeType TOD_ColorRangeType::LDR; constant value unavailable
    }

    // TOD_ColorSpaceType : System.Enum
    namespace tod_color_space_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_ColorSpaceType::value__
        constexpr std::uintptr_t Auto = 0x0; // [PENDING] TOD constant TOD_ColorSpaceType TOD_ColorSpaceType::Auto; constant value unavailable
        constexpr std::uintptr_t Linear = 0x0; // [PENDING] TOD constant TOD_ColorSpaceType TOD_ColorSpaceType::Linear; constant value unavailable
        constexpr std::uintptr_t Gamma = 0x0; // [PENDING] TOD constant TOD_ColorSpaceType TOD_ColorSpaceType::Gamma; constant value unavailable
    }

    // TOD_Components : UnityEngine.MonoBehaviour
    namespace tod_components
    {
        constexpr std::uintptr_t Space = 0x20; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Space
        constexpr std::uintptr_t Stars = 0x28; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Stars
        constexpr std::uintptr_t Sun = 0x30; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Sun
        constexpr std::uintptr_t Moon = 0x38; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Moon
        constexpr std::uintptr_t Atmosphere = 0x40; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Atmosphere
        constexpr std::uintptr_t Clear = 0x48; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Clear
        constexpr std::uintptr_t Clouds = 0x50; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Clouds
        constexpr std::uintptr_t VClouds = 0x58; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::VClouds
        constexpr std::uintptr_t ForegroundFog = 0x60; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::ForegroundFog
        constexpr std::uintptr_t Billboards = 0x68; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Billboards
        constexpr std::uintptr_t Light = 0x70; // [AUTO] TOD instance UnityEngine.GameObject TOD_Components::Light
        constexpr std::uintptr_t field_bf044a22b46dd31383f3eefe4f08decce23a44b7 = 0x78; // [AUTO] TOD instance object TOD_Components::%bf044a22b46dd31383f3eefe4f08decce23a44b7
        constexpr std::uintptr_t field_cb54c4f0191c3a459269fb026513ab1e96c687f3 = 0x80; // [AUTO] TOD instance object TOD_Components::%cb54c4f0191c3a459269fb026513ab1e96c687f3
        constexpr std::uintptr_t field_fd12018ad4c9250da759e61d1193ffc82f072877 = 0x88; // [AUTO] TOD instance object TOD_Components::%fd12018ad4c9250da759e61d1193ffc82f072877
        constexpr std::uintptr_t field_9103abce31673e7ceca05f594efbb33e6c8af139 = 0x90; // [AUTO] TOD instance object TOD_Components::%9103abce31673e7ceca05f594efbb33e6c8af139
        constexpr std::uintptr_t field_360906ac000ed47c07f202f7a3c9682c8ebf4501 = 0x98; // [AUTO] TOD instance object TOD_Components::%360906ac000ed47c07f202f7a3c9682c8ebf4501
        constexpr std::uintptr_t field_56e5aa4012654613f8badc19a24edd61df6f859b = 0xA0; // [AUTO] TOD instance object TOD_Components::%56e5aa4012654613f8badc19a24edd61df6f859b
        constexpr std::uintptr_t field_c0a1081779915a896738063a015c98af4798c244 = 0xA8; // [AUTO] TOD instance object TOD_Components::%c0a1081779915a896738063a015c98af4798c244
        constexpr std::uintptr_t field_f378892626720a68678b9698308e3f87eb7a9882 = 0xB0; // [AUTO] TOD instance object TOD_Components::%f378892626720a68678b9698308e3f87eb7a9882
        constexpr std::uintptr_t field_48d72422c8efdd8da14bf4e2330e2ad0f5f685c3 = 0xB8; // [AUTO] TOD instance object TOD_Components::%48d72422c8efdd8da14bf4e2330e2ad0f5f685c3
        constexpr std::uintptr_t field_e487577a8f05dea75c00be495a4ffd5717c4f842 = 0xC0; // [AUTO] TOD instance object TOD_Components::%e487577a8f05dea75c00be495a4ffd5717c4f842
        constexpr std::uintptr_t field_4aceffab4a1166c0b85401b2881c3fefec938278 = 0xC8; // [AUTO] TOD instance object TOD_Components::%4aceffab4a1166c0b85401b2881c3fefec938278
        constexpr std::uintptr_t field_44774c12be2e1de62403872169a6b81a94d2c5e3 = 0xD0; // [AUTO] TOD instance object TOD_Components::%44774c12be2e1de62403872169a6b81a94d2c5e3
        constexpr std::uintptr_t field_fdba119d32326d38d9d57cb7aebbaec4419ef3aa = 0xD8; // [AUTO] TOD instance object TOD_Components::%fdba119d32326d38d9d57cb7aebbaec4419ef3aa
        constexpr std::uintptr_t field_d85f1dd60d2e132bb7b6d8a6cbb8ae1b62ec007f = 0xE0; // [AUTO] TOD instance object TOD_Components::%d85f1dd60d2e132bb7b6d8a6cbb8ae1b62ec007f
        constexpr std::uintptr_t field_2cbb197c71c1c6262ec96ce80774efe38a3e6f17 = 0xE8; // [AUTO] TOD instance object TOD_Components::%2cbb197c71c1c6262ec96ce80774efe38a3e6f17
        constexpr std::uintptr_t field_accaa13ce41025282245c382e575bfde82c0987c = 0xF0; // [AUTO] TOD instance object TOD_Components::%accaa13ce41025282245c382e575bfde82c0987c
        constexpr std::uintptr_t field_4b998eb599122e6081f1cbd9dab5a2a602c9d82f = 0xF8; // [AUTO] TOD instance object TOD_Components::%4b998eb599122e6081f1cbd9dab5a2a602c9d82f
        constexpr std::uintptr_t field_3c60225bcc316b9bf845a2d7ea97e92e7cf7dd53 = 0x100; // [AUTO] TOD instance object TOD_Components::%3c60225bcc316b9bf845a2d7ea97e92e7cf7dd53
        constexpr std::uintptr_t field_5d5cd141e34f621becd984a0c4e71823e306badd = 0x108; // [AUTO] TOD instance object TOD_Components::%5d5cd141e34f621becd984a0c4e71823e306badd
        constexpr std::uintptr_t field_74a06ab4c2b5c63d783c1de9fe9cc2ce1afe69e7 = 0x110; // [AUTO] TOD instance object TOD_Components::%74a06ab4c2b5c63d783c1de9fe9cc2ce1afe69e7
        constexpr std::uintptr_t field_16a28b9c09d5f9f27536edee0259013d76bcba5d = 0x118; // [AUTO] TOD instance object TOD_Components::%16a28b9c09d5f9f27536edee0259013d76bcba5d
        constexpr std::uintptr_t field_601a67f62369875d4d506686e3fdf70655c8d2da = 0x120; // [AUTO] TOD instance object TOD_Components::%601a67f62369875d4d506686e3fdf70655c8d2da
        constexpr std::uintptr_t field_27b037c55e4706bf77ad1dacc5c75e5d66e97132 = 0x128; // [AUTO] TOD instance object TOD_Components::%27b037c55e4706bf77ad1dacc5c75e5d66e97132
        constexpr std::uintptr_t field_71536c0167f169aabb0293e39767918a8424d755 = 0x130; // [AUTO] TOD instance object TOD_Components::%71536c0167f169aabb0293e39767918a8424d755
        constexpr std::uintptr_t field_14b4a445320a6569b3a1ac9c131da743bdc85b14 = 0x138; // [AUTO] TOD instance object TOD_Components::%14b4a445320a6569b3a1ac9c131da743bdc85b14
        constexpr std::uintptr_t field_c4868e189a3530235c2985b580f78dc8e196fdb2 = 0x140; // [AUTO] TOD instance object TOD_Components::%c4868e189a3530235c2985b580f78dc8e196fdb2
        constexpr std::uintptr_t field_60604abec2f204ad7d6b1964bff57f95673f8e95 = 0x148; // [AUTO] TOD instance object TOD_Components::%60604abec2f204ad7d6b1964bff57f95673f8e95
        constexpr std::uintptr_t field_286c42ba8b997c4a13ec13430fb6dadcd30d90d4 = 0x150; // [AUTO] TOD instance object TOD_Components::%286c42ba8b997c4a13ec13430fb6dadcd30d90d4
        constexpr std::uintptr_t field_1c32187d7ed988fac5b64197c6c3cf34cf9c5469 = 0x158; // [AUTO] TOD instance object TOD_Components::%1c32187d7ed988fac5b64197c6c3cf34cf9c5469
        constexpr std::uintptr_t field_875efc73ff086ce5e9f7a822da41d29fa3fa3dba = 0x160; // [AUTO] TOD instance object TOD_Components::%875efc73ff086ce5e9f7a822da41d29fa3fa3dba
        constexpr std::uintptr_t field_43eb4b849a1deee6c8b80fad2988e49ad8d4a795 = 0x168; // [AUTO] TOD instance object TOD_Components::%43eb4b849a1deee6c8b80fad2988e49ad8d4a795
        constexpr std::uintptr_t field_332e53aafc43356c8631e845d686ef439601b900 = 0x170; // [AUTO] TOD instance object TOD_Components::%332e53aafc43356c8631e845d686ef439601b900
        constexpr std::uintptr_t field_0ad4d8ab258ce131be5b19fb6bed4f8a383e9ab6 = 0x178; // [AUTO] TOD instance object TOD_Components::%0ad4d8ab258ce131be5b19fb6bed4f8a383e9ab6
        constexpr std::uintptr_t field_af62119a117f1585c7e70d8d3a28e9d445fadde9 = 0x180; // [AUTO] TOD instance object TOD_Components::%af62119a117f1585c7e70d8d3a28e9d445fadde9
        constexpr std::uintptr_t field_8ec33263fd412308e836ea9482e3396273b5ac4e = 0x188; // [AUTO] TOD instance object TOD_Components::%8ec33263fd412308e836ea9482e3396273b5ac4e
        constexpr std::uintptr_t field_fd43e82a56f084dbe83ce7886822a08c4482e52d = 0x190; // [AUTO] TOD instance object TOD_Components::%fd43e82a56f084dbe83ce7886822a08c4482e52d
        constexpr std::uintptr_t field_62820c0cd2bd82b7df18bdb3317a058ad5053d6b = 0x198; // [AUTO] TOD instance object TOD_Components::%62820c0cd2bd82b7df18bdb3317a058ad5053d6b
        constexpr std::uintptr_t field_a6edda65a8f8cfcbbce0e58639bfdbb696cde081 = 0x1A0; // [AUTO] TOD instance object TOD_Components::%a6edda65a8f8cfcbbce0e58639bfdbb696cde081
        constexpr std::uintptr_t field_2b8d9b8821a4c84fe5f7c177de6a845d08205bb9 = 0x1A8; // [AUTO] TOD instance object TOD_Components::%2b8d9b8821a4c84fe5f7c177de6a845d08205bb9
        constexpr std::uintptr_t field_55f265eab36a2d4d68046379dee6c990d5e8018f = 0x1B0; // [AUTO] TOD instance object TOD_Components::%55f265eab36a2d4d68046379dee6c990d5e8018f
        constexpr std::uintptr_t field_2ff70977d255f3a7ab67532c07bc3656da33ace9 = 0x1B8; // [AUTO] TOD instance object TOD_Components::%2ff70977d255f3a7ab67532c07bc3656da33ace9
        constexpr std::uintptr_t field_78aea806ad962e284bc90baa4c3c273a5f7897d5 = 0x1C0; // [AUTO] TOD instance object TOD_Components::%78aea806ad962e284bc90baa4c3c273a5f7897d5
        constexpr std::uintptr_t field_338a7415adbed8b8f05dca092fdc25bc6b2a6652 = 0x1C8; // [AUTO] TOD instance object TOD_Components::%338a7415adbed8b8f05dca092fdc25bc6b2a6652
        constexpr std::uintptr_t field_3ec8e1c94f808c2fdf4c462d0a7b2cce73ffcf72 = 0x1D0; // [AUTO] TOD instance object TOD_Components::%3ec8e1c94f808c2fdf4c462d0a7b2cce73ffcf72
        constexpr std::uintptr_t field_e264ccc7c8fd2c7bf14edb4ac539974ba547f430 = 0x1D8; // [AUTO] TOD instance object TOD_Components::%e264ccc7c8fd2c7bf14edb4ac539974ba547f430
        constexpr std::uintptr_t field_998da68570e0f7e2e8d57e21ff4761dea5f4aa3c = 0x1E0; // [AUTO] TOD instance object TOD_Components::%998da68570e0f7e2e8d57e21ff4761dea5f4aa3c
    }

    // TOD_CycleParameters : System.Object
    namespace tod_cycle_parameters
    {
        constexpr std::uintptr_t Hour = 0x10; // [AUTO] TOD instance float TOD_CycleParameters::Hour
        constexpr std::uintptr_t Day = 0x14; // [AUTO] TOD instance int TOD_CycleParameters::Day
        constexpr std::uintptr_t Month = 0x18; // [AUTO] TOD instance int TOD_CycleParameters::Month
        constexpr std::uintptr_t Year = 0x1C; // [AUTO] TOD instance int TOD_CycleParameters::Year
        constexpr std::uintptr_t RedMoonLerp = 0x20; // [AUTO] TOD instance float TOD_CycleParameters::RedMoonLerp
    }

    // TOD_DayParameters : System.Object
    namespace tod_day_parameters
    {
        constexpr std::uintptr_t SunColor = 0x10; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::SunColor
        constexpr std::uintptr_t LightColor = 0x18; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::LightColor
        constexpr std::uintptr_t RayColor = 0x20; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::RayColor
        constexpr std::uintptr_t SkyColor = 0x28; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::SkyColor
        constexpr std::uintptr_t CloudColor = 0x30; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::CloudColor
        constexpr std::uintptr_t FogColor = 0x38; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::FogColor
        constexpr std::uintptr_t AmbientColor = 0x40; // [AUTO] TOD instance UnityEngine.Gradient TOD_DayParameters::AmbientColor
        constexpr std::uintptr_t LightIntensity = 0x48; // [AUTO] TOD instance float TOD_DayParameters::<LightIntensity>k__BackingField
        constexpr std::uintptr_t runtimeLightIntensity = 0x4C; // [AUTO] TOD instance float TOD_DayParameters::runtimeLightIntensity
        constexpr std::uintptr_t ShadowStrength = 0x50; // [AUTO] TOD instance float TOD_DayParameters::ShadowStrength
        constexpr std::uintptr_t AmbientMultiplier = 0x54; // [AUTO] TOD instance float TOD_DayParameters::<AmbientMultiplier>k__BackingField
        constexpr std::uintptr_t runtimeAmbientMultiplier = 0x58; // [AUTO] TOD instance float TOD_DayParameters::runtimeAmbientMultiplier
        constexpr std::uintptr_t ReflectionMultiplier = 0x5C; // [AUTO] TOD instance float TOD_DayParameters::<ReflectionMultiplier>k__BackingField
        constexpr std::uintptr_t runtimeReflectionMultiplier = 0x60; // [AUTO] TOD instance float TOD_DayParameters::runtimeReflectionMultiplier
        constexpr std::uintptr_t ReflectionMaxClamp = 0x64; // [AUTO] TOD instance float TOD_DayParameters::ReflectionMaxClamp
    }

    // TOD_FogParameters : System.Object
    namespace tod_fog_parameters
    {
        constexpr std::uintptr_t Mode = 0x10; // [AUTO] TOD instance TOD_FogType TOD_FogParameters::Mode
        constexpr std::uintptr_t HeightBias = 0x14; // [AUTO] TOD instance float TOD_FogParameters::HeightBias
    }

    // TOD_FogType : System.Enum
    namespace tod_fog_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_FogType::value__
        constexpr std::uintptr_t None = 0x0; // [PENDING] TOD constant TOD_FogType TOD_FogType::None; constant value unavailable
        constexpr std::uintptr_t Atmosphere = 0x0; // [PENDING] TOD constant TOD_FogType TOD_FogType::Atmosphere; constant value unavailable
        constexpr std::uintptr_t Directional = 0x0; // [PENDING] TOD constant TOD_FogType TOD_FogType::Directional; constant value unavailable
        constexpr std::uintptr_t Gradient = 0x0; // [PENDING] TOD constant TOD_FogType TOD_FogType::Gradient; constant value unavailable
    }

    // TOD_ImageEffect : UnityEngine.MonoBehaviour
    namespace tod_image_effect
    {
        constexpr std::uintptr_t sky = 0x20; // [AUTO] TOD instance TOD_Sky TOD_ImageEffect::sky
        constexpr std::uintptr_t field_6580c29fff204d2ba81fb1164637eb50bb57403a = 0x28; // [AUTO] TOD instance object TOD_ImageEffect::%6580c29fff204d2ba81fb1164637eb50bb57403a
        constexpr std::uintptr_t field_1950b750c2d5996b9ede050d0d6334084fa6de0d = 0x0; // [PENDING] TOD instance bool TOD_ImageEffect::%1950b750c2d5996b9ede050d0d6334084fa6de0d; offset unavailable or masked
        constexpr std::uintptr_t field_64a78ac6272ecf385ac2142b7d9488d32bf99ded = 0x0; // [PENDING] TOD instance bool TOD_ImageEffect::%64a78ac6272ecf385ac2142b7d9488d32bf99ded; offset unavailable or masked
    }

    // TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c : System.Object
    namespace tod_image_effect_nested_type_c6cd176bc1063c011ae44d83f5863041a34d9d4c
    {
    }

    // TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c : System.Object
    namespace tod_image_effect_nested_type_c6cd176bc1063c011ae44d83f5863041a34d9d4c_static_fields
    {
        constexpr std::uintptr_t field_f1c2fc389fdeaef581d912d6581f5c321f6c5edb = 0x0; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%f1c2fc389fdeaef581d912d6581f5c321f6c5edb
        constexpr std::uintptr_t field_fb437f8c15cce0971bac198359ecd746ea8db523 = 0x8; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%fb437f8c15cce0971bac198359ecd746ea8db523
        constexpr std::uintptr_t field_aac914be0292a39250410a937b32b24278c86803 = 0x10; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%aac914be0292a39250410a937b32b24278c86803
        constexpr std::uintptr_t field_99c0d6a36e4dea906dbe6dd108e93f70d70f2270 = 0x18; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%99c0d6a36e4dea906dbe6dd108e93f70d70f2270
        constexpr std::uintptr_t field_77b66225f4909508ae1157bfa60bd9afac7525d2 = 0x20; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%77b66225f4909508ae1157bfa60bd9afac7525d2
        constexpr std::uintptr_t field_0b67886e4ae023990f0e48cc4de3770dce005270 = 0x28; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%0b67886e4ae023990f0e48cc4de3770dce005270
        constexpr std::uintptr_t field_d781cfad7eff826d3f6e6e0b8539fb7b0896c546 = 0x30; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%d781cfad7eff826d3f6e6e0b8539fb7b0896c546
        constexpr std::uintptr_t field_9e411cc8c290be8e9d867bc97f0e980b14db5fc8 = 0x38; // [AUTO] TOD static object TOD_ImageEffect/%c6cd176bc1063c011ae44d83f5863041a34d9d4c::%9e411cc8c290be8e9d867bc97f0e980b14db5fc8
    }

    // TOD_ImageEffect/ResolutionType : System.Enum
    namespace tod_image_effect_nested_resolution_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_ImageEffect/ResolutionType::value__
        constexpr std::uintptr_t Low = 0x0; // [PENDING] TOD constant TOD_ImageEffect.ResolutionType TOD_ImageEffect/ResolutionType::Low; constant value unavailable
        constexpr std::uintptr_t Normal = 0x0; // [PENDING] TOD constant TOD_ImageEffect.ResolutionType TOD_ImageEffect/ResolutionType::Normal; constant value unavailable
        constexpr std::uintptr_t High = 0x0; // [PENDING] TOD constant TOD_ImageEffect.ResolutionType TOD_ImageEffect/ResolutionType::High; constant value unavailable
    }

    // TOD_Light : UnityEngine.MonoBehaviour
    namespace tod_light
    {
        constexpr std::uintptr_t field_ce646c00c022f1b9ae8d7665c12d2bfd5857330c = 0x20; // [AUTO] TOD instance object TOD_Light::%ce646c00c022f1b9ae8d7665c12d2bfd5857330c
    }

    // TOD_LightAtDay : TOD_Light
    namespace tod_light_at_day
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_LightAtDay::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_LightAtDay::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_4566b05d75b598bbdebd8aa6e25a634bd04e7dae = 0x0; // [PENDING] TOD instance bool TOD_LightAtDay::%4566b05d75b598bbdebd8aa6e25a634bd04e7dae; offset unavailable or masked
    }

    // TOD_LightAtNight : TOD_Light
    namespace tod_light_at_night
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_LightAtNight::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_LightAtNight::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_4566b05d75b598bbdebd8aa6e25a634bd04e7dae = 0x0; // [PENDING] TOD instance bool TOD_LightAtNight::%4566b05d75b598bbdebd8aa6e25a634bd04e7dae; offset unavailable or masked
    }

    // TOD_LightAtTime : TOD_Light
    namespace tod_light_at_time
    {
        constexpr std::uintptr_t Intensity = 0x28; // [AUTO] TOD instance UnityEngine.AnimationCurve TOD_LightAtTime::Intensity
    }

    // TOD_LightParameters : System.Object
    namespace tod_light_parameters
    {
        constexpr std::uintptr_t UpdateInterval = 0x10; // [AUTO] TOD instance float TOD_LightParameters::UpdateInterval
        constexpr std::uintptr_t MinimumHeight = 0x14; // [AUTO] TOD instance float TOD_LightParameters::MinimumHeight
    }

    // TOD_LoadSkyFromFile : UnityEngine.MonoBehaviour
    namespace tod_load_sky_from_file
    {
        constexpr std::uintptr_t sky = 0x20; // [AUTO] TOD instance TOD_Sky TOD_LoadSkyFromFile::sky
        constexpr std::uintptr_t textAsset = 0x28; // [AUTO] TOD instance UnityEngine.TextAsset TOD_LoadSkyFromFile::textAsset
    }

    // TOD_MaxAttribute : UnityEngine.PropertyAttribute
    namespace tod_max_attribute
    {
        constexpr std::uintptr_t max = 0x18; // [AUTO] TOD instance float TOD_MaxAttribute::max
    }

    // TOD_MeshQualityType : System.Enum
    namespace tod_mesh_quality_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_MeshQualityType::value__
        constexpr std::uintptr_t Low = 0x0; // [PENDING] TOD constant TOD_MeshQualityType TOD_MeshQualityType::Low; constant value unavailable
        constexpr std::uintptr_t Medium = 0x0; // [PENDING] TOD constant TOD_MeshQualityType TOD_MeshQualityType::Medium; constant value unavailable
        constexpr std::uintptr_t High = 0x0; // [PENDING] TOD constant TOD_MeshQualityType TOD_MeshQualityType::High; constant value unavailable
    }

    // TOD_MinAttribute : UnityEngine.PropertyAttribute
    namespace tod_min_attribute
    {
        constexpr std::uintptr_t min = 0x18; // [AUTO] TOD instance float TOD_MinAttribute::min
    }

    // TOD_MoonParameters : System.Object
    namespace tod_moon_parameters
    {
        constexpr std::uintptr_t MeshSize = 0x10; // [AUTO] TOD instance float TOD_MoonParameters::MeshSize
        constexpr std::uintptr_t MeshSizeRed = 0x14; // [AUTO] TOD instance float TOD_MoonParameters::MeshSizeRed
        constexpr std::uintptr_t MeshBrightness = 0x18; // [AUTO] TOD instance float TOD_MoonParameters::MeshBrightness
        constexpr std::uintptr_t MeshBrightnessDefault = 0x1C; // [AUTO] TOD instance float TOD_MoonParameters::MeshBrightnessDefault
        constexpr std::uintptr_t MeshContrast = 0x20; // [AUTO] TOD instance float TOD_MoonParameters::MeshContrast
        constexpr std::uintptr_t HaloSize = 0x24; // [AUTO] TOD instance float TOD_MoonParameters::HaloSize
        constexpr std::uintptr_t HaloBrightness = 0x28; // [AUTO] TOD instance float TOD_MoonParameters::HaloBrightness
        constexpr std::uintptr_t Position = 0x2C; // [AUTO] TOD instance TOD_MoonPositionType TOD_MoonParameters::Position
    }

    // TOD_MoonPositionType : System.Enum
    namespace tod_moon_position_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_MoonPositionType::value__
        constexpr std::uintptr_t OppositeToSun = 0x0; // [PENDING] TOD constant TOD_MoonPositionType TOD_MoonPositionType::OppositeToSun; constant value unavailable
        constexpr std::uintptr_t Realistic = 0x0; // [PENDING] TOD constant TOD_MoonPositionType TOD_MoonPositionType::Realistic; constant value unavailable
    }

    // TOD_NightParameters : System.Object
    namespace tod_night_parameters
    {
        constexpr std::uintptr_t MoonColor = 0x10; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::MoonColor
        constexpr std::uintptr_t MoonColorRed = 0x18; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::MoonColorRed
        constexpr std::uintptr_t LightColor = 0x20; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::LightColor
        constexpr std::uintptr_t RayColor = 0x28; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::RayColor
        constexpr std::uintptr_t SkyColor = 0x30; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::SkyColor
        constexpr std::uintptr_t CloudColor = 0x38; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::CloudColor
        constexpr std::uintptr_t FogColor = 0x40; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::FogColor
        constexpr std::uintptr_t AmbientColor = 0x48; // [AUTO] TOD instance UnityEngine.Gradient TOD_NightParameters::AmbientColor
        constexpr std::uintptr_t LightIntensity = 0x50; // [AUTO] TOD instance float TOD_NightParameters::<LightIntensity>k__BackingField
        constexpr std::uintptr_t runtimeLightIntensity = 0x54; // [AUTO] TOD instance float TOD_NightParameters::runtimeLightIntensity
        constexpr std::uintptr_t ShadowStrength = 0x58; // [AUTO] TOD instance float TOD_NightParameters::ShadowStrength
        constexpr std::uintptr_t AmbientMultiplier = 0x5C; // [AUTO] TOD instance float TOD_NightParameters::<AmbientMultiplier>k__BackingField
        constexpr std::uintptr_t runtimeAmbientMultiplier = 0x60; // [AUTO] TOD instance float TOD_NightParameters::runtimeAmbientMultiplier
        constexpr std::uintptr_t ReflectionMultiplier = 0x64; // [AUTO] TOD instance float TOD_NightParameters::<ReflectionMultiplier>k__BackingField
        constexpr std::uintptr_t runtimeReflectionMultiplier = 0x68; // [AUTO] TOD instance float TOD_NightParameters::runtimeReflectionMultiplier
        constexpr std::uintptr_t ReflectionMaxClamp = 0x6C; // [AUTO] TOD instance float TOD_NightParameters::ReflectionMaxClamp
    }

    // TOD_Parameters : System.Object
    namespace tod_parameters
    {
        constexpr std::uintptr_t Cycle = 0x10; // [AUTO] TOD instance TOD_CycleParameters TOD_Parameters::Cycle
        constexpr std::uintptr_t World = 0x18; // [AUTO] TOD instance TOD_WorldParameters TOD_Parameters::World
        constexpr std::uintptr_t Atmosphere = 0x20; // [AUTO] TOD instance TOD_AtmosphereParameters TOD_Parameters::Atmosphere
        constexpr std::uintptr_t Day = 0x28; // [AUTO] TOD instance TOD_DayParameters TOD_Parameters::Day
        constexpr std::uintptr_t Night = 0x30; // [AUTO] TOD instance TOD_NightParameters TOD_Parameters::Night
        constexpr std::uintptr_t Sun = 0x38; // [AUTO] TOD instance TOD_SunParameters TOD_Parameters::Sun
        constexpr std::uintptr_t Moon = 0x40; // [AUTO] TOD instance TOD_MoonParameters TOD_Parameters::Moon
        constexpr std::uintptr_t Light = 0x48; // [AUTO] TOD instance TOD_LightParameters TOD_Parameters::Light
        constexpr std::uintptr_t Stars = 0x50; // [AUTO] TOD instance TOD_StarParameters TOD_Parameters::Stars
        constexpr std::uintptr_t Clouds = 0x58; // [AUTO] TOD instance TOD_CloudParameters TOD_Parameters::Clouds
        constexpr std::uintptr_t Fog = 0x60; // [AUTO] TOD instance TOD_FogParameters TOD_Parameters::Fog
        constexpr std::uintptr_t Ambient = 0x68; // [AUTO] TOD instance TOD_AmbientParameters TOD_Parameters::Ambient
        constexpr std::uintptr_t Reflection = 0x70; // [AUTO] TOD instance TOD_ReflectionParameters TOD_Parameters::Reflection
    }

    // TOD_Particle : UnityEngine.MonoBehaviour
    namespace tod_particle
    {
        constexpr std::uintptr_t field_a340ce4ca891f206cf9f9a3d70e04d9a1268bcbb = 0x20; // [AUTO] TOD instance object TOD_Particle::%a340ce4ca891f206cf9f9a3d70e04d9a1268bcbb
    }

    // TOD_ParticleAtDay : TOD_Particle
    namespace tod_particle_at_day
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_ParticleAtDay::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_ParticleAtDay::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_1dc3dfd4fc06d149f74a084ffc6463393d309215 = 0x0; // [PENDING] TOD instance bool TOD_ParticleAtDay::%1dc3dfd4fc06d149f74a084ffc6463393d309215; offset unavailable or masked
    }

    // TOD_ParticleAtNight : TOD_Particle
    namespace tod_particle_at_night
    {
        constexpr std::uintptr_t fadeTime = 0x28; // [AUTO] TOD instance float TOD_ParticleAtNight::fadeTime
        constexpr std::uintptr_t field_46b7efa32cdb3f531e6922650849e4ffa12c32dc = 0x0; // [PENDING] TOD instance bool TOD_ParticleAtNight::%46b7efa32cdb3f531e6922650849e4ffa12c32dc; offset unavailable or masked
        constexpr std::uintptr_t field_1dc3dfd4fc06d149f74a084ffc6463393d309215 = 0x0; // [PENDING] TOD instance bool TOD_ParticleAtNight::%1dc3dfd4fc06d149f74a084ffc6463393d309215; offset unavailable or masked
    }

    // TOD_ParticleAtTime : TOD_Particle
    namespace tod_particle_at_time
    {
        constexpr std::uintptr_t Emission = 0x28; // [AUTO] TOD instance UnityEngine.AnimationCurve TOD_ParticleAtTime::Emission
    }

    // TOD_RangeAttribute : UnityEngine.PropertyAttribute
    namespace tod_range_attribute
    {
        constexpr std::uintptr_t min = 0x18; // [AUTO] TOD instance float TOD_RangeAttribute::min
        constexpr std::uintptr_t max = 0x1C; // [AUTO] TOD instance float TOD_RangeAttribute::max
    }

    // TOD_Rays : TOD_ImageEffect
    namespace tod_rays
    {
        constexpr std::uintptr_t GodRayShader = 0x38; // [AUTO] TOD instance UnityEngine.Shader TOD_Rays::GodRayShader
        constexpr std::uintptr_t ScreenClearShader = 0x40; // [AUTO] TOD instance UnityEngine.Shader TOD_Rays::ScreenClearShader
        constexpr std::uintptr_t SkyMaskShader = 0x48; // [AUTO] TOD instance UnityEngine.Shader TOD_Rays::SkyMaskShader
        constexpr std::uintptr_t UseDepthTexture = 0x50; // [AUTO] TOD instance bool TOD_Rays::UseDepthTexture
        constexpr std::uintptr_t BlendMode = 0x54; // [AUTO] TOD instance TOD_Rays.BlendModeType TOD_Rays::BlendMode
        constexpr std::uintptr_t Intensity = 0x58; // [AUTO] TOD instance float TOD_Rays::Intensity
        constexpr std::uintptr_t Resolution = 0x5C; // [AUTO] TOD instance TOD_ImageEffect.ResolutionType TOD_Rays::Resolution
        constexpr std::uintptr_t BlurIterations = 0x60; // [AUTO] TOD instance int TOD_Rays::BlurIterations
        constexpr std::uintptr_t BlurRadius = 0x64; // [AUTO] TOD instance float TOD_Rays::BlurRadius
        constexpr std::uintptr_t MaxRadius = 0x68; // [AUTO] TOD instance float TOD_Rays::MaxRadius
        constexpr std::uintptr_t field_ce6048f7a3edb775360786e39e4d0bd6695457e7 = 0x70; // [AUTO] TOD instance object TOD_Rays::%ce6048f7a3edb775360786e39e4d0bd6695457e7
        constexpr std::uintptr_t field_0bbba6e8b02af0711de5ed75accff0ca53cc5623 = 0x78; // [AUTO] TOD instance object TOD_Rays::%0bbba6e8b02af0711de5ed75accff0ca53cc5623
        constexpr std::uintptr_t field_eb33a8b77ce442eef40187beb06d0b9f85ff105f = 0x80; // [AUTO] TOD instance object TOD_Rays::%eb33a8b77ce442eef40187beb06d0b9f85ff105f
    }

    // TOD_Rays/BlendModeType : System.Enum
    namespace tod_rays_nested_blend_mode_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_Rays/BlendModeType::value__
        constexpr std::uintptr_t Screen = 0x0; // [PENDING] TOD constant TOD_Rays.BlendModeType TOD_Rays/BlendModeType::Screen; constant value unavailable
        constexpr std::uintptr_t Add = 0x0; // [PENDING] TOD constant TOD_Rays.BlendModeType TOD_Rays/BlendModeType::Add; constant value unavailable
    }

    // TOD_ReflectionParameters : System.Object
    namespace tod_reflection_parameters
    {
        constexpr std::uintptr_t Mode = 0x10; // [AUTO] TOD instance TOD_ReflectionType TOD_ReflectionParameters::Mode
        constexpr std::uintptr_t ClearFlags = 0x14; // [AUTO] TOD instance UnityEngine.Rendering.ReflectionProbeClearFlags TOD_ReflectionParameters::ClearFlags
        constexpr std::uintptr_t CullingMask = 0x18; // [AUTO] TOD instance UnityEngine.LayerMask TOD_ReflectionParameters::CullingMask
        constexpr std::uintptr_t ProbePrefab = 0x20; // [AUTO] TOD instance UnityEngine.GameObject TOD_ReflectionParameters::ProbePrefab
    }

    // TOD_ReflectionType : System.Enum
    namespace tod_reflection_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_ReflectionType::value__
        constexpr std::uintptr_t None = 0x0; // [PENDING] TOD constant TOD_ReflectionType TOD_ReflectionType::None; constant value unavailable
        constexpr std::uintptr_t Cubemap = 0x0; // [PENDING] TOD constant TOD_ReflectionType TOD_ReflectionType::Cubemap; constant value unavailable
    }

    // TOD_Render : UnityEngine.MonoBehaviour
    namespace tod_render
    {
        constexpr std::uintptr_t field_ba2a83d2a5a541b6f423d598b47f56724aefc8aa = 0x20; // [AUTO] TOD instance object TOD_Render::%ba2a83d2a5a541b6f423d598b47f56724aefc8aa
    }

    // TOD_RenderAtDay : TOD_Render
    namespace tod_render_at_day
    {
    }

    // TOD_RenderAtNight : TOD_Render
    namespace tod_render_at_night
    {
    }

    // TOD_Resources : UnityEngine.MonoBehaviour
    namespace tod_resources
    {
        constexpr std::uintptr_t Skybox = 0x20; // [AUTO] TOD instance UnityEngine.Material TOD_Resources::Skybox
        constexpr std::uintptr_t MoonLOD0 = 0x28; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::MoonLOD0
        constexpr std::uintptr_t MoonLOD1 = 0x30; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::MoonLOD1
        constexpr std::uintptr_t MoonLOD2 = 0x38; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::MoonLOD2
        constexpr std::uintptr_t SkyLOD0 = 0x40; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::SkyLOD0
        constexpr std::uintptr_t SkyLOD1 = 0x48; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::SkyLOD1
        constexpr std::uintptr_t SkyLOD2 = 0x50; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::SkyLOD2
        constexpr std::uintptr_t CloudsLOD0 = 0x58; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::CloudsLOD0
        constexpr std::uintptr_t CloudsLOD1 = 0x60; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::CloudsLOD1
        constexpr std::uintptr_t CloudsLOD2 = 0x68; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::CloudsLOD2
        constexpr std::uintptr_t StarsLOD0 = 0x70; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::StarsLOD0
        constexpr std::uintptr_t StarsLOD1 = 0x78; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::StarsLOD1
        constexpr std::uintptr_t StarsLOD2 = 0x80; // [AUTO] TOD instance UnityEngine.Mesh TOD_Resources::StarsLOD2
        constexpr std::uintptr_t field_a759d4213db867d76ec8224023309a1576efe7ca = 0x0; // [PENDING] TOD instance bool TOD_Resources::%a759d4213db867d76ec8224023309a1576efe7ca; offset unavailable or masked
        constexpr std::uintptr_t field_018f564ba7049f48e10d9bad8b9b667bed2e36e8 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%018f564ba7049f48e10d9bad8b9b667bed2e36e8; offset unavailable or masked
        constexpr std::uintptr_t field_d322e50ae2d4a897f32075be44c7ce20e9f44610 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%d322e50ae2d4a897f32075be44c7ce20e9f44610; offset unavailable or masked
        constexpr std::uintptr_t field_fca64d5a9e9e1683494b4266e2f152f32c139022 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%fca64d5a9e9e1683494b4266e2f152f32c139022; offset unavailable or masked
        constexpr std::uintptr_t field_180309e7c911d0e8e2dcf3372a4569a94ee47429 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%180309e7c911d0e8e2dcf3372a4569a94ee47429; offset unavailable or masked
        constexpr std::uintptr_t field_6deb4b9827d3639165a7b886208af87ca4e46bc7 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%6deb4b9827d3639165a7b886208af87ca4e46bc7; offset unavailable or masked
        constexpr std::uintptr_t field_9e6e1413c54106bb810f541e3bf01f13a2d0ea48 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%9e6e1413c54106bb810f541e3bf01f13a2d0ea48; offset unavailable or masked
        constexpr std::uintptr_t field_f8e77161d1fddb658b42b69d147cfa6096b52bd7 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%f8e77161d1fddb658b42b69d147cfa6096b52bd7; offset unavailable or masked
        constexpr std::uintptr_t field_60582f84515d4f67f2f9e95d94b160b76f37f79f = 0x0; // [PENDING] TOD instance bool TOD_Resources::%60582f84515d4f67f2f9e95d94b160b76f37f79f; offset unavailable or masked
        constexpr std::uintptr_t field_ecf22cb2b38e94da691c86732029df3e7dafdec1 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%ecf22cb2b38e94da691c86732029df3e7dafdec1; offset unavailable or masked
        constexpr std::uintptr_t field_e99682a9248e8d14f7bf09ab4b23d9d9193cb416 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%e99682a9248e8d14f7bf09ab4b23d9d9193cb416; offset unavailable or masked
        constexpr std::uintptr_t field_c9b98ecdd23d4bca0d73ed8e78d609045012dff6 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c9b98ecdd23d4bca0d73ed8e78d609045012dff6; offset unavailable or masked
        constexpr std::uintptr_t field_c5c76f3257dd59e721455abdb9c7e8641e5bdf34 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c5c76f3257dd59e721455abdb9c7e8641e5bdf34; offset unavailable or masked
        constexpr std::uintptr_t field_c52725a16e8bd4c0ee3c1a433178d78ff705596e = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c52725a16e8bd4c0ee3c1a433178d78ff705596e; offset unavailable or masked
        constexpr std::uintptr_t field_e773c069efaf88776f265f54d0e6d3392832c7ca = 0x0; // [PENDING] TOD instance bool TOD_Resources::%e773c069efaf88776f265f54d0e6d3392832c7ca; offset unavailable or masked
        constexpr std::uintptr_t field_0ea0123f9c325854f9ac934057e7a72ff98de426 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%0ea0123f9c325854f9ac934057e7a72ff98de426; offset unavailable or masked
        constexpr std::uintptr_t field_962fbe8e26306e1467db75a85d3ecdb0848b6ae5 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%962fbe8e26306e1467db75a85d3ecdb0848b6ae5; offset unavailable or masked
        constexpr std::uintptr_t field_0a4342ea50388d7866cf4d4a674211c67a5622c9 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%0a4342ea50388d7866cf4d4a674211c67a5622c9; offset unavailable or masked
        constexpr std::uintptr_t field_af9259ce1c5c0cfc43c0e10615cf0e7e967cf623 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%af9259ce1c5c0cfc43c0e10615cf0e7e967cf623; offset unavailable or masked
        constexpr std::uintptr_t field_a6ca26e636f936673628e27b11870a68f46e2140 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%a6ca26e636f936673628e27b11870a68f46e2140; offset unavailable or masked
        constexpr std::uintptr_t field_e6a64c837aa51886f89fb32d0953d6ffe2eaad53 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%e6a64c837aa51886f89fb32d0953d6ffe2eaad53; offset unavailable or masked
        constexpr std::uintptr_t field_6f5c2d20a2e56a9664c61370620787617eaab5ee = 0x0; // [PENDING] TOD instance bool TOD_Resources::%6f5c2d20a2e56a9664c61370620787617eaab5ee; offset unavailable or masked
        constexpr std::uintptr_t field_f14a7ff437aed1b07de5dfdcb83305deb6aa6243 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%f14a7ff437aed1b07de5dfdcb83305deb6aa6243; offset unavailable or masked
        constexpr std::uintptr_t field_22b36b08272dfcb6f4472deec352e3c747c806ef = 0x0; // [PENDING] TOD instance bool TOD_Resources::%22b36b08272dfcb6f4472deec352e3c747c806ef; offset unavailable or masked
        constexpr std::uintptr_t field_f05ab6c7c3e5d6ad3c941b820ae2bd5ee9fa74f3 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%f05ab6c7c3e5d6ad3c941b820ae2bd5ee9fa74f3; offset unavailable or masked
        constexpr std::uintptr_t field_b148b2ec74c9401f538fbe1d2baef741aaa01671 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%b148b2ec74c9401f538fbe1d2baef741aaa01671; offset unavailable or masked
        constexpr std::uintptr_t field_c55fe72637c12dcb4808b0e077ed520694d86d2a = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c55fe72637c12dcb4808b0e077ed520694d86d2a; offset unavailable or masked
        constexpr std::uintptr_t field_6b893f62cfa6e6ca48d32e6bc356f5d117645dd0 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%6b893f62cfa6e6ca48d32e6bc356f5d117645dd0; offset unavailable or masked
        constexpr std::uintptr_t field_36ba481aea97f89b0b78952c919fdfbfa983dd43 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%36ba481aea97f89b0b78952c919fdfbfa983dd43; offset unavailable or masked
        constexpr std::uintptr_t field_1465a8912df96e521a828b4ccad07f2f66fd3dc3 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%1465a8912df96e521a828b4ccad07f2f66fd3dc3; offset unavailable or masked
        constexpr std::uintptr_t field_c99f89d36ae1724c5551aa16a4e8c6478beba2bc = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c99f89d36ae1724c5551aa16a4e8c6478beba2bc; offset unavailable or masked
        constexpr std::uintptr_t field_dd09362aa26cc5bcaa2f846282bbeb28b2b43906 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%dd09362aa26cc5bcaa2f846282bbeb28b2b43906; offset unavailable or masked
        constexpr std::uintptr_t field_7c475c834bf29fb9293e330d80220a057864884e = 0x0; // [PENDING] TOD instance bool TOD_Resources::%7c475c834bf29fb9293e330d80220a057864884e; offset unavailable or masked
        constexpr std::uintptr_t field_5d968185d5d88f3cc83f06fe4411a52436e381b5 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%5d968185d5d88f3cc83f06fe4411a52436e381b5; offset unavailable or masked
        constexpr std::uintptr_t field_6e8cb0455934c9502ec89ab6da1ea6e4ba6cb9d2 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%6e8cb0455934c9502ec89ab6da1ea6e4ba6cb9d2; offset unavailable or masked
        constexpr std::uintptr_t field_168c8d3b8f774289aadb4ae226bba54c70d1c6f4 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%168c8d3b8f774289aadb4ae226bba54c70d1c6f4; offset unavailable or masked
        constexpr std::uintptr_t field_a9d39e35485355b805762a9482f9f9327d60e1d4 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%a9d39e35485355b805762a9482f9f9327d60e1d4; offset unavailable or masked
        constexpr std::uintptr_t field_acbb1a8477b3c7eb80520575f0d2b2a3ffa4d160 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%acbb1a8477b3c7eb80520575f0d2b2a3ffa4d160; offset unavailable or masked
        constexpr std::uintptr_t field_c734175d30b094c755c042583043048d5c055d27 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%c734175d30b094c755c042583043048d5c055d27; offset unavailable or masked
        constexpr std::uintptr_t field_7617fb23d75be2e9753a0c1184419494f8a8076e = 0x0; // [PENDING] TOD instance bool TOD_Resources::%7617fb23d75be2e9753a0c1184419494f8a8076e; offset unavailable or masked
        constexpr std::uintptr_t field_3b9d17bb62b12f8df737a558b2eabb7d87c97148 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%3b9d17bb62b12f8df737a558b2eabb7d87c97148; offset unavailable or masked
        constexpr std::uintptr_t field_66e4567fd0c9f55f5405e4a698d5d98f645e8177 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%66e4567fd0c9f55f5405e4a698d5d98f645e8177; offset unavailable or masked
        constexpr std::uintptr_t field_a0ffcd3a47e50dc9ad945bbaeea6d91515760659 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%a0ffcd3a47e50dc9ad945bbaeea6d91515760659; offset unavailable or masked
        constexpr std::uintptr_t field_9bad7343daea06965d64a7bc4c75fc2a27231af8 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%9bad7343daea06965d64a7bc4c75fc2a27231af8; offset unavailable or masked
        constexpr std::uintptr_t field_402b8ce113cf9ebb7ce4c9efe5cd50af6265b6ae = 0x0; // [PENDING] TOD instance bool TOD_Resources::%402b8ce113cf9ebb7ce4c9efe5cd50af6265b6ae; offset unavailable or masked
        constexpr std::uintptr_t field_12e2e3a3241fdea3a006589be56cebd63ecf4323 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%12e2e3a3241fdea3a006589be56cebd63ecf4323; offset unavailable or masked
        constexpr std::uintptr_t field_77499a8f005394675707f013004b1a4565723f9d = 0x0; // [PENDING] TOD instance bool TOD_Resources::%77499a8f005394675707f013004b1a4565723f9d; offset unavailable or masked
        constexpr std::uintptr_t field_f014026bbc097dca17904c323dcc96b8e8ab2488 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%f014026bbc097dca17904c323dcc96b8e8ab2488; offset unavailable or masked
        constexpr std::uintptr_t field_a65ab33fbcb5e921e52e6a4bc63daabfa349b8db = 0x0; // [PENDING] TOD instance bool TOD_Resources::%a65ab33fbcb5e921e52e6a4bc63daabfa349b8db; offset unavailable or masked
        constexpr std::uintptr_t field_fd664f684511050f454b5a5bce873a5da3ea1d91 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%fd664f684511050f454b5a5bce873a5da3ea1d91; offset unavailable or masked
        constexpr std::uintptr_t field_5645f1570e9cfa075b1eb559a0da2d6e240eccc8 = 0x0; // [PENDING] TOD instance bool TOD_Resources::%5645f1570e9cfa075b1eb559a0da2d6e240eccc8; offset unavailable or masked
        constexpr std::uintptr_t field_7d7a9f98da21a8c2559a895671f88622a2c14b9d = 0x0; // [PENDING] TOD instance bool TOD_Resources::%7d7a9f98da21a8c2559a895671f88622a2c14b9d; offset unavailable or masked
        constexpr std::uintptr_t field_90c3c9ebee1fcfbe9978ed9b1c924bd189408a2d = 0x0; // [PENDING] TOD instance bool TOD_Resources::%90c3c9ebee1fcfbe9978ed9b1c924bd189408a2d; offset unavailable or masked
    }

    // TOD_Scattering : TOD_ImageEffect
    namespace tod_scattering
    {
        constexpr std::uintptr_t ScatteringShader = 0x38; // [AUTO] TOD instance UnityEngine.Shader TOD_Scattering::ScatteringShader
        constexpr std::uintptr_t ScreenClearShader = 0x40; // [AUTO] TOD instance UnityEngine.Shader TOD_Scattering::ScreenClearShader
        constexpr std::uintptr_t SkyMaskShader = 0x48; // [AUTO] TOD instance UnityEngine.Shader TOD_Scattering::SkyMaskShader
        constexpr std::uintptr_t DitheringTexture = 0x50; // [AUTO] TOD instance UnityEngine.Texture2D TOD_Scattering::DitheringTexture
        constexpr std::uintptr_t SinglePass = 0x58; // [AUTO] TOD instance bool TOD_Scattering::SinglePass
        constexpr std::uintptr_t GlobalDensity = 0x5C; // [AUTO] TOD instance float TOD_Scattering::GlobalDensity
        constexpr std::uintptr_t HeightFalloff = 0x60; // [AUTO] TOD instance float TOD_Scattering::HeightFalloff
        constexpr std::uintptr_t StartDistance = 0x64; // [AUTO] TOD instance float TOD_Scattering::StartDistance
        constexpr std::uintptr_t ZeroLevel = 0x68; // [AUTO] TOD instance float TOD_Scattering::ZeroLevel
        constexpr std::uintptr_t Resolution = 0x6C; // [AUTO] TOD instance TOD_ImageEffect.ResolutionType TOD_Scattering::Resolution
        constexpr std::uintptr_t BlurIterations = 0x70; // [AUTO] TOD instance int TOD_Scattering::BlurIterations
        constexpr std::uintptr_t BlurRadius = 0x74; // [AUTO] TOD instance float TOD_Scattering::BlurRadius
        constexpr std::uintptr_t MaxRadius = 0x78; // [AUTO] TOD instance float TOD_Scattering::MaxRadius
        constexpr std::uintptr_t field_ded3be1994f02f3819440ca188b802d1fc9e26d3 = 0x80; // [AUTO] TOD instance object TOD_Scattering::%ded3be1994f02f3819440ca188b802d1fc9e26d3
        constexpr std::uintptr_t field_698694d6fce94db3b23631dc38c7de48abae17a9 = 0x88; // [AUTO] TOD instance object TOD_Scattering::%698694d6fce94db3b23631dc38c7de48abae17a9
        constexpr std::uintptr_t field_eb33a8b77ce442eef40187beb06d0b9f85ff105f = 0x90; // [AUTO] TOD instance object TOD_Scattering::%eb33a8b77ce442eef40187beb06d0b9f85ff105f
        constexpr std::uintptr_t field_ce6048f7a3edb775360786e39e4d0bd6695457e7 = 0x98; // [AUTO] TOD instance object TOD_Scattering::%ce6048f7a3edb775360786e39e4d0bd6695457e7
    }

    // TOD_Shadows : TOD_ImageEffect
    namespace tod_shadows
    {
        constexpr std::uintptr_t ShadowShader = 0x38; // [AUTO] TOD instance UnityEngine.Shader TOD_Shadows::ShadowShader
        constexpr std::uintptr_t CloudTexture = 0x40; // [AUTO] TOD instance UnityEngine.Texture2D TOD_Shadows::CloudTexture
        constexpr std::uintptr_t Cutoff = 0x48; // [AUTO] TOD instance float TOD_Shadows::Cutoff
        constexpr std::uintptr_t Fade = 0x4C; // [AUTO] TOD instance float TOD_Shadows::Fade
        constexpr std::uintptr_t Intensity = 0x50; // [AUTO] TOD instance float TOD_Shadows::Intensity
        constexpr std::uintptr_t field_7aabeb8c6f58df98617bf928e37db5d88aa1b132 = 0x58; // [AUTO] TOD instance object TOD_Shadows::%7aabeb8c6f58df98617bf928e37db5d88aa1b132
    }

    // TOD_Sky : UnityEngine.MonoBehaviour
    namespace tod_sky
    {
        constexpr std::uintptr_t ColorSpace = 0x20; // [AUTO] TOD instance TOD_ColorSpaceType TOD_Sky::ColorSpace
        constexpr std::uintptr_t ColorRange = 0x24; // [AUTO] TOD instance TOD_ColorRangeType TOD_Sky::ColorRange
        constexpr std::uintptr_t ColorOutput = 0x28; // [AUTO] TOD instance TOD_ColorOutputType TOD_Sky::ColorOutput
        constexpr std::uintptr_t SkyQuality = 0x2C; // [AUTO] TOD instance TOD_SkyQualityType TOD_Sky::SkyQuality
        constexpr std::uintptr_t CloudQuality = 0x30; // [AUTO] TOD instance TOD_CloudQualityType TOD_Sky::CloudQuality
        constexpr std::uintptr_t MeshQuality = 0x34; // [AUTO] TOD instance TOD_MeshQualityType TOD_Sky::MeshQuality
        constexpr std::uintptr_t StarQuality = 0x38; // [AUTO] TOD instance TOD_StarQualityType TOD_Sky::StarQuality
        constexpr std::uintptr_t Cycle = 0x40; // [AUTO] TOD instance TOD_CycleParameters TOD_Sky::Cycle
        constexpr std::uintptr_t World = 0x48; // [AUTO] TOD instance TOD_WorldParameters TOD_Sky::World
        constexpr std::uintptr_t Atmosphere = 0x50; // [AUTO] TOD instance TOD_AtmosphereParameters TOD_Sky::Atmosphere
        constexpr std::uintptr_t Day = 0x58; // [AUTO] TOD instance TOD_DayParameters TOD_Sky::Day
        constexpr std::uintptr_t Night = 0x60; // [AUTO] TOD instance TOD_NightParameters TOD_Sky::Night
        constexpr std::uintptr_t Sun = 0x68; // [AUTO] TOD instance TOD_SunParameters TOD_Sky::Sun
        constexpr std::uintptr_t Moon = 0x70; // [AUTO] TOD instance TOD_MoonParameters TOD_Sky::Moon
        constexpr std::uintptr_t Stars = 0x78; // [AUTO] TOD instance TOD_StarParameters TOD_Sky::Stars
        constexpr std::uintptr_t Clouds = 0x80; // [AUTO] TOD instance TOD_CloudParameters TOD_Sky::Clouds
        constexpr std::uintptr_t Light = 0x88; // [AUTO] TOD instance TOD_LightParameters TOD_Sky::Light
        constexpr std::uintptr_t Fog = 0x90; // [AUTO] TOD instance TOD_FogParameters TOD_Sky::Fog
        constexpr std::uintptr_t Ambient = 0x98; // [AUTO] TOD instance TOD_AmbientParameters TOD_Sky::Ambient
        constexpr std::uintptr_t Reflection = 0xA0; // [AUTO] TOD instance TOD_ReflectionParameters TOD_Sky::Reflection
        constexpr std::uintptr_t field_95b8c6b402eadab67b114978f24a471c4fedc28f = 0x0; // [PENDING] TOD instance bool TOD_Sky::%95b8c6b402eadab67b114978f24a471c4fedc28f; offset unavailable or masked
        constexpr std::uintptr_t field_5a4c41edcbd350b95f7b6bca3031eecae9e10a43 = 0xB0; // [AUTO] TOD instance object TOD_Sky::%5a4c41edcbd350b95f7b6bca3031eecae9e10a43
        constexpr std::uintptr_t field_e74ebec9cdd0b1b5f8e19f4e693f21049b0a2518 = 0xB8; // [AUTO] TOD instance object TOD_Sky::%e74ebec9cdd0b1b5f8e19f4e693f21049b0a2518
        constexpr std::uintptr_t field_575547576566d11561c1ed5937d3f5ec4845e43b = 0x0; // [PENDING] TOD instance bool TOD_Sky::%575547576566d11561c1ed5937d3f5ec4845e43b; offset unavailable or masked
        constexpr std::uintptr_t field_7dcb15c90f10a6e7b398e39a932e6aade4cee96b = 0x0; // [PENDING] TOD instance bool TOD_Sky::%7dcb15c90f10a6e7b398e39a932e6aade4cee96b; offset unavailable or masked
        constexpr std::uintptr_t field_7a40721fe0429ac8304a6e5ef3b09d8d0c3558d4 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%7a40721fe0429ac8304a6e5ef3b09d8d0c3558d4; offset unavailable or masked
        constexpr std::uintptr_t field_56406c68553ce853b26c7c3b166a9c411a8ee128 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%56406c68553ce853b26c7c3b166a9c411a8ee128; offset unavailable or masked
        constexpr std::uintptr_t field_7c9c1c854d70b7c720af73fb25e5fcbb6bc91a7d = 0x0; // [PENDING] TOD instance bool TOD_Sky::%7c9c1c854d70b7c720af73fb25e5fcbb6bc91a7d; offset unavailable or masked
        constexpr std::uintptr_t field_6b77263e93ae798778a6bcb3ee1677918917b996 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%6b77263e93ae798778a6bcb3ee1677918917b996; offset unavailable or masked
        constexpr std::uintptr_t field_2de3c8042acd31a49a57ec0717ab54efcb640f24 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%2de3c8042acd31a49a57ec0717ab54efcb640f24; offset unavailable or masked
        constexpr std::uintptr_t field_d831d4cbeaa85f6390b14ed10e258193730b023f = 0x0; // [PENDING] TOD instance bool TOD_Sky::%d831d4cbeaa85f6390b14ed10e258193730b023f; offset unavailable or masked
        constexpr std::uintptr_t field_13243dd6aadb36013c55bd0a1d942ce9c2a78af8 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%13243dd6aadb36013c55bd0a1d942ce9c2a78af8; offset unavailable or masked
        constexpr std::uintptr_t field_8694593a5da1cccf85d57dd53e9dacd6e834405b = 0x0; // [PENDING] TOD instance bool TOD_Sky::%8694593a5da1cccf85d57dd53e9dacd6e834405b; offset unavailable or masked
        constexpr std::uintptr_t field_f5a714c7371ebeb4461e4fed338d81f419d83db3 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%f5a714c7371ebeb4461e4fed338d81f419d83db3; offset unavailable or masked
        constexpr std::uintptr_t field_3c1dedb1100d1c9a2be6171d171463aa6b68829a = 0x0; // [PENDING] TOD instance bool TOD_Sky::%3c1dedb1100d1c9a2be6171d171463aa6b68829a; offset unavailable or masked
        constexpr std::uintptr_t field_d0ac824c78b116d4bbd255afbc77029e1c845d8e = 0x0; // [PENDING] TOD instance bool TOD_Sky::%d0ac824c78b116d4bbd255afbc77029e1c845d8e; offset unavailable or masked
        constexpr std::uintptr_t field_fe2d2e06c66626f2cede89aa11caa2e19e264ff5 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%fe2d2e06c66626f2cede89aa11caa2e19e264ff5; offset unavailable or masked
        constexpr std::uintptr_t field_baac839cc813d46c18df66139ddca44c7ecf04ad = 0x0; // [PENDING] TOD instance bool TOD_Sky::%baac839cc813d46c18df66139ddca44c7ecf04ad; offset unavailable or masked
        constexpr std::uintptr_t field_51cc56c4ebc41651be75b858d93f2a9a1e19e467 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%51cc56c4ebc41651be75b858d93f2a9a1e19e467; offset unavailable or masked
        constexpr std::uintptr_t field_6f910b9757b4463ddcc6e8b9e2586cff987f5546 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%6f910b9757b4463ddcc6e8b9e2586cff987f5546; offset unavailable or masked
        constexpr std::uintptr_t field_7f69ed0595928c39be2dc3e95d917a6e0fa24549 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%7f69ed0595928c39be2dc3e95d917a6e0fa24549; offset unavailable or masked
        constexpr std::uintptr_t field_b4e598096c9844dea3a85de8397e462b869c43d7 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%b4e598096c9844dea3a85de8397e462b869c43d7; offset unavailable or masked
        constexpr std::uintptr_t field_343b15c3333fd59c42d5f2368eaf1401fe2854c7 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%343b15c3333fd59c42d5f2368eaf1401fe2854c7; offset unavailable or masked
        constexpr std::uintptr_t field_56d91b67486daa660dae43347e545d3a89e3ff24 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%56d91b67486daa660dae43347e545d3a89e3ff24; offset unavailable or masked
        constexpr std::uintptr_t field_3cdca7ce0e3be14d67bfaeff34c5a041c816e7e0 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%3cdca7ce0e3be14d67bfaeff34c5a041c816e7e0; offset unavailable or masked
        constexpr std::uintptr_t field_5a6fa42b19e1aa958e8288b49be4e516433c37ee = 0x0; // [PENDING] TOD instance bool TOD_Sky::%5a6fa42b19e1aa958e8288b49be4e516433c37ee; offset unavailable or masked
        constexpr std::uintptr_t field_0b191207735c5dd1fdacfbd2d9fa0e4eb3ce9bfc = 0x0; // [PENDING] TOD instance bool TOD_Sky::%0b191207735c5dd1fdacfbd2d9fa0e4eb3ce9bfc; offset unavailable or masked
        constexpr std::uintptr_t field_3ef6ae0dadd740ae96fe5ce5103668f06b13d3c6 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%3ef6ae0dadd740ae96fe5ce5103668f06b13d3c6; offset unavailable or masked
        constexpr std::uintptr_t field_6ec44de8152f5b55a3b25d97da547d5afaa061bd = 0x0; // [PENDING] TOD instance bool TOD_Sky::%6ec44de8152f5b55a3b25d97da547d5afaa061bd; offset unavailable or masked
        constexpr std::uintptr_t field_f4695f9af8402068217dd8ce9cf3b33677f27b45 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%f4695f9af8402068217dd8ce9cf3b33677f27b45; offset unavailable or masked
        constexpr std::uintptr_t field_c0558becb1cfea0adc2e2d46cb6aa000bcd5df1d = 0x0; // [PENDING] TOD instance bool TOD_Sky::%c0558becb1cfea0adc2e2d46cb6aa000bcd5df1d; offset unavailable or masked
        constexpr std::uintptr_t field_3c9bcf44725cdf1f129abb08f9aebdb6079f618d = 0x0; // [PENDING] TOD instance bool TOD_Sky::%3c9bcf44725cdf1f129abb08f9aebdb6079f618d; offset unavailable or masked
        constexpr std::uintptr_t field_a5d998d9f13a6f7938b2ef54e161544198e31b3a = 0x0; // [PENDING] TOD instance bool TOD_Sky::%a5d998d9f13a6f7938b2ef54e161544198e31b3a; offset unavailable or masked
        constexpr std::uintptr_t field_41e2a58d36e4fbdc9aaf9f98d22b313580d76002 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%41e2a58d36e4fbdc9aaf9f98d22b313580d76002; offset unavailable or masked
        constexpr std::uintptr_t field_d6eb014ba5a2dcf9adcf82e54a644c78e2db9a8a = 0x0; // [PENDING] TOD instance bool TOD_Sky::%d6eb014ba5a2dcf9adcf82e54a644c78e2db9a8a; offset unavailable or masked
        constexpr std::uintptr_t field_f3160675c515ffc6e8ec9ac5e24d8fc1d89d69d5 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%f3160675c515ffc6e8ec9ac5e24d8fc1d89d69d5; offset unavailable or masked
        constexpr std::uintptr_t field_f1ce516eb6f6e009c384c024b12b69a6daaf145d = 0x0; // [PENDING] TOD instance bool TOD_Sky::%f1ce516eb6f6e009c384c024b12b69a6daaf145d; offset unavailable or masked
        constexpr std::uintptr_t field_ef292a9dda999150976d87bcd23c73331b207386 = 0x220; // [AUTO] TOD instance object TOD_Sky::%ef292a9dda999150976d87bcd23c73331b207386
        constexpr std::uintptr_t field_93a0a93cfac96de8cf9d5071d9022f6620147fec = 0x228; // [AUTO] TOD instance object TOD_Sky::%93a0a93cfac96de8cf9d5071d9022f6620147fec
        constexpr std::uintptr_t field_b5a965fa74a53d19abdbcd6227a215c18ee2bfd9 = 0x230; // [AUTO] TOD instance object TOD_Sky::%b5a965fa74a53d19abdbcd6227a215c18ee2bfd9
        constexpr std::uintptr_t field_aa5a3177ba8eb4825edb98543cc01a2d43cbdb4c = 0x0; // [PENDING] TOD instance bool TOD_Sky::%aa5a3177ba8eb4825edb98543cc01a2d43cbdb4c; offset unavailable or masked
        constexpr std::uintptr_t field_58aa9502d9d6b6574513164c93ef4d1e790b50d4 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%58aa9502d9d6b6574513164c93ef4d1e790b50d4; offset unavailable or masked
        constexpr std::uintptr_t field_12f307c21f4320039492b98453264692b455be18 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%12f307c21f4320039492b98453264692b455be18; offset unavailable or masked
        constexpr std::uintptr_t field_04ebe0deaca1b4225353ac0e4d15f0ef7813f25c = 0x0; // [PENDING] TOD instance bool TOD_Sky::%04ebe0deaca1b4225353ac0e4d15f0ef7813f25c; offset unavailable or masked
        constexpr std::uintptr_t field_8ad860a8e5b38cb5d2b2da876d888117c0756821 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%8ad860a8e5b38cb5d2b2da876d888117c0756821; offset unavailable or masked
        constexpr std::uintptr_t field_c477d5f7976ff5ff94a2339faa18ea238faab1ab = 0x0; // [PENDING] TOD instance bool TOD_Sky::%c477d5f7976ff5ff94a2339faa18ea238faab1ab; offset unavailable or masked
        constexpr std::uintptr_t field_fa9c098df27b5a20bb56acf15df7f11bdcd61da2 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%fa9c098df27b5a20bb56acf15df7f11bdcd61da2; offset unavailable or masked
        constexpr std::uintptr_t field_a5cae7d64a38f4fcd06b9b3090c98cc7b4bf435c = 0x0; // [PENDING] TOD instance bool TOD_Sky::%a5cae7d64a38f4fcd06b9b3090c98cc7b4bf435c; offset unavailable or masked
        constexpr std::uintptr_t field_cacdc4ec07282f4f3354861aaa5930a5b3522ac5 = 0x0; // [PENDING] TOD instance bool TOD_Sky::%cacdc4ec07282f4f3354861aaa5930a5b3522ac5; offset unavailable or masked
    }

    // TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964 : System.Object
    namespace tod_sky_nested_type_1caaa738b0169bafb3a7ac9ec0c92722345c4964
    {
    }

    // TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964 : System.Object
    namespace tod_sky_nested_type_1caaa738b0169bafb3a7ac9ec0c92722345c4964_static_fields
    {
        constexpr std::uintptr_t field_722368d1cf794a297f1e7f5bebca56b7c216e99d = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%722368d1cf794a297f1e7f5bebca56b7c216e99d; offset unavailable or masked
        constexpr std::uintptr_t field_81e29c244989039a56ca0b7d704f059bac6df2ee = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%81e29c244989039a56ca0b7d704f059bac6df2ee; offset unavailable or masked
        constexpr std::uintptr_t field_9370aa43abafe37f5569dd7f8ff1c60e9bf15e3c = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%9370aa43abafe37f5569dd7f8ff1c60e9bf15e3c; offset unavailable or masked
        constexpr std::uintptr_t field_c92b34f9960ba09302721234b47ce02223898be8 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%c92b34f9960ba09302721234b47ce02223898be8; offset unavailable or masked
        constexpr std::uintptr_t field_100bd1252aaff5491acfa2b5f87365f2bdfd5db7 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%100bd1252aaff5491acfa2b5f87365f2bdfd5db7; offset unavailable or masked
        constexpr std::uintptr_t field_6082664c236a9a46951143130bef899c6bf04379 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%6082664c236a9a46951143130bef899c6bf04379; offset unavailable or masked
        constexpr std::uintptr_t field_57b14c0694d3691fb6f096aa72175d116211c531 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%57b14c0694d3691fb6f096aa72175d116211c531; offset unavailable or masked
        constexpr std::uintptr_t field_be7cdd290d161f9575a2399bedb2652902a9dffe = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%be7cdd290d161f9575a2399bedb2652902a9dffe; offset unavailable or masked
        constexpr std::uintptr_t field_dfab830559cbfa909c19fd01addcd8675507227e = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%dfab830559cbfa909c19fd01addcd8675507227e; offset unavailable or masked
        constexpr std::uintptr_t field_7dea4012b02a274ec7d1bc0d63e1213847d81c60 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%7dea4012b02a274ec7d1bc0d63e1213847d81c60; offset unavailable or masked
        constexpr std::uintptr_t field_3c4b41be3e564f61cfb1918273d535e35a8cc2f7 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%3c4b41be3e564f61cfb1918273d535e35a8cc2f7; offset unavailable or masked
        constexpr std::uintptr_t field_64dbfeb993be4478277e413f1678f89ea8c3fcb2 = 0x30; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%64dbfeb993be4478277e413f1678f89ea8c3fcb2
        constexpr std::uintptr_t field_c6f9431f5a0bd6c6e7d9ad47d3c02ae1ad9a7082 = 0x38; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%c6f9431f5a0bd6c6e7d9ad47d3c02ae1ad9a7082
        constexpr std::uintptr_t field_deaeed562582f2933e4e284b0031fc0e9cb6e477 = 0x40; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%deaeed562582f2933e4e284b0031fc0e9cb6e477
        constexpr std::uintptr_t field_7c0ba5206ddb11eaa006c01f426f76b2ac90171f = 0x48; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%7c0ba5206ddb11eaa006c01f426f76b2ac90171f
        constexpr std::uintptr_t field_2417572a92f452d2b8ed77985394118ef0d5e78b = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%2417572a92f452d2b8ed77985394118ef0d5e78b; offset unavailable or masked
        constexpr std::uintptr_t field_a5ade2870051b6c647b7be3fb98a155286639105 = 0x58; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%a5ade2870051b6c647b7be3fb98a155286639105
        constexpr std::uintptr_t field_2627ec76d1c812cb4b5718f5cdf9740796de684b = 0x60; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%2627ec76d1c812cb4b5718f5cdf9740796de684b
        constexpr std::uintptr_t field_716c627b8ae8fb92fc011b7ccc33efb7244c69ae = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%716c627b8ae8fb92fc011b7ccc33efb7244c69ae; offset unavailable or masked
        constexpr std::uintptr_t field_6e2f4f65360d8b75615dbc2c675fcfe3cfe0f711 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%6e2f4f65360d8b75615dbc2c675fcfe3cfe0f711; offset unavailable or masked
        constexpr std::uintptr_t field_363e27d80066b783b08be187de18662552b6d1b8 = 0x70; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%363e27d80066b783b08be187de18662552b6d1b8
        constexpr std::uintptr_t field_20869597596cb6a4bb2edabb03c99297f6e91e32 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%20869597596cb6a4bb2edabb03c99297f6e91e32; offset unavailable or masked
        constexpr std::uintptr_t field_459da63186d28b7bcebd9ac376559c57fc6fbfb4 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%459da63186d28b7bcebd9ac376559c57fc6fbfb4; offset unavailable or masked
        constexpr std::uintptr_t field_03da6adfa491b8186e36cea98085e2d3b8ccca15 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%03da6adfa491b8186e36cea98085e2d3b8ccca15; offset unavailable or masked
        constexpr std::uintptr_t field_aa54520a832e2d177e37d9f5c632003a82f363cc = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%aa54520a832e2d177e37d9f5c632003a82f363cc; offset unavailable or masked
        constexpr std::uintptr_t field_621bece7f2fb798ec2b169e18235c62700950e2a = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%621bece7f2fb798ec2b169e18235c62700950e2a; offset unavailable or masked
        constexpr std::uintptr_t field_03a089a140218e27b90abeba743ed990b12d2dc7 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%03a089a140218e27b90abeba743ed990b12d2dc7; offset unavailable or masked
        constexpr std::uintptr_t field_7ba15ce79803dd9accefd88ce1120eb9b4ba63cf = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%7ba15ce79803dd9accefd88ce1120eb9b4ba63cf; offset unavailable or masked
        constexpr std::uintptr_t field_f463a7076cb0a14b10362ab6c103541d806165ae = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%f463a7076cb0a14b10362ab6c103541d806165ae; offset unavailable or masked
        constexpr std::uintptr_t field_7bd4bd517bb3ba31ad934c066e5fd5c6f6486f67 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%7bd4bd517bb3ba31ad934c066e5fd5c6f6486f67; offset unavailable or masked
        constexpr std::uintptr_t field_dfe31bf33327bac588352491f30e352bb32d60d2 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%dfe31bf33327bac588352491f30e352bb32d60d2; offset unavailable or masked
        constexpr std::uintptr_t field_c8612fc7866aa998aa6064bed1469ba6ff8b8083 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%c8612fc7866aa998aa6064bed1469ba6ff8b8083; offset unavailable or masked
        constexpr std::uintptr_t field_f623e2640c8d04c689ccf4365eb16d0f417cdb95 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%f623e2640c8d04c689ccf4365eb16d0f417cdb95; offset unavailable or masked
        constexpr std::uintptr_t field_b0ed79310654422424f9beca07e0aeb99a09a6c2 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%b0ed79310654422424f9beca07e0aeb99a09a6c2; offset unavailable or masked
        constexpr std::uintptr_t field_143d4907d45101f070fc57b7d110020c108163db = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%143d4907d45101f070fc57b7d110020c108163db; offset unavailable or masked
        constexpr std::uintptr_t field_153b864cfd60d4050ec2faa0125d1f7458c865dc = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%153b864cfd60d4050ec2faa0125d1f7458c865dc; offset unavailable or masked
        constexpr std::uintptr_t field_792887ec2bc5ea81ba1b5d5a1d0da07e51429f93 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%792887ec2bc5ea81ba1b5d5a1d0da07e51429f93; offset unavailable or masked
        constexpr std::uintptr_t field_31911ff3f6da67db032f8f234e80ed24d537ccca = 0xB8; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%31911ff3f6da67db032f8f234e80ed24d537ccca
        constexpr std::uintptr_t field_9db0c4df68147e7e66e378c647869e33bdc36435 = 0x0; // [PENDING] TOD static bool TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%9db0c4df68147e7e66e378c647869e33bdc36435; offset unavailable or masked
        constexpr std::uintptr_t field_139f5cca903869a85b29a7bbf27361a6cf410a03 = 0xC8; // [AUTO] TOD static object TOD_Sky/%1caaa738b0169bafb3a7ac9ec0c92722345c4964::%139f5cca903869a85b29a7bbf27361a6cf410a03
    }

    // TOD_Sky/%9d90899fa6aeb1ad0a3672b565921d63a6716102 : System.Object
    namespace tod_sky_nested_type_9d90899fa6aeb1ad0a3672b565921d63a6716102
    {
        constexpr std::uintptr_t field_a6eb34c93d85b57215db58f1fe1a1ec08e714996 = 0x0; // [PENDING] TOD instance bool TOD_Sky/%9d90899fa6aeb1ad0a3672b565921d63a6716102::%a6eb34c93d85b57215db58f1fe1a1ec08e714996; offset unavailable or masked
        constexpr std::uintptr_t field_93e283a4f4de468f56185022bef80a50f5682029 = 0x18; // [AUTO] TOD instance object TOD_Sky/%9d90899fa6aeb1ad0a3672b565921d63a6716102::%93e283a4f4de468f56185022bef80a50f5682029
        constexpr std::uintptr_t field_f920631a4471eefde861082a4a639f84ac958d47 = 0x20; // [AUTO] TOD instance object TOD_Sky/%9d90899fa6aeb1ad0a3672b565921d63a6716102::%f920631a4471eefde861082a4a639f84ac958d47
    }

    // TOD_SkyQualityType : System.Enum
    namespace tod_sky_quality_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_SkyQualityType::value__
        constexpr std::uintptr_t PerVertex = 0x0; // [PENDING] TOD constant TOD_SkyQualityType TOD_SkyQualityType::PerVertex; constant value unavailable
        constexpr std::uintptr_t PerPixel = 0x0; // [PENDING] TOD constant TOD_SkyQualityType TOD_SkyQualityType::PerPixel; constant value unavailable
    }

    // TOD_StarParameters : System.Object
    namespace tod_star_parameters
    {
        constexpr std::uintptr_t Size = 0x10; // [AUTO] TOD instance float TOD_StarParameters::Size
        constexpr std::uintptr_t Brightness = 0x14; // [AUTO] TOD instance float TOD_StarParameters::Brightness
        constexpr std::uintptr_t Position = 0x18; // [AUTO] TOD instance TOD_StarsPositionType TOD_StarParameters::Position
        constexpr std::uintptr_t ColorScale = 0x1C; // [AUTO] TOD instance UnityEngine.Color TOD_StarParameters::ColorScale
    }

    // TOD_StarQualityType : System.Enum
    namespace tod_star_quality_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_StarQualityType::value__
        constexpr std::uintptr_t Low = 0x0; // [PENDING] TOD constant TOD_StarQualityType TOD_StarQualityType::Low; constant value unavailable
        constexpr std::uintptr_t Medium = 0x0; // [PENDING] TOD constant TOD_StarQualityType TOD_StarQualityType::Medium; constant value unavailable
        constexpr std::uintptr_t High = 0x0; // [PENDING] TOD constant TOD_StarQualityType TOD_StarQualityType::High; constant value unavailable
    }

    // TOD_StarsPositionType : System.Enum
    namespace tod_stars_position_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_StarsPositionType::value__
        constexpr std::uintptr_t Static = 0x0; // [PENDING] TOD constant TOD_StarsPositionType TOD_StarsPositionType::Static; constant value unavailable
        constexpr std::uintptr_t Rotating = 0x0; // [PENDING] TOD constant TOD_StarsPositionType TOD_StarsPositionType::Rotating; constant value unavailable
    }

    // TOD_SunParameters : System.Object
    namespace tod_sun_parameters
    {
        constexpr std::uintptr_t MeshSize = 0x10; // [AUTO] TOD instance float TOD_SunParameters::MeshSize
        constexpr std::uintptr_t MeshBrightness = 0x14; // [AUTO] TOD instance float TOD_SunParameters::MeshBrightness
        constexpr std::uintptr_t MeshBrightnessDefault = 0x18; // [AUTO] TOD instance float TOD_SunParameters::MeshBrightnessDefault
        constexpr std::uintptr_t MeshContrast = 0x1C; // [AUTO] TOD instance float TOD_SunParameters::MeshContrast
    }

    // TOD_Time : UnityEngine.MonoBehaviour
    namespace tod_time
    {
        constexpr std::uintptr_t DayLengthInMinutes = 0x20; // [AUTO] TOD instance float TOD_Time::DayLengthInMinutes
        constexpr std::uintptr_t ProgressTime = 0x24; // [AUTO] TOD instance bool TOD_Time::ProgressTime
        constexpr std::uintptr_t UseDeviceDate = 0x25; // [AUTO] TOD instance bool TOD_Time::UseDeviceDate
        constexpr std::uintptr_t UseDeviceTime = 0x26; // [AUTO] TOD instance bool TOD_Time::UseDeviceTime
        constexpr std::uintptr_t UseTimeCurve = 0x27; // [AUTO] TOD instance bool TOD_Time::UseTimeCurve
        constexpr std::uintptr_t TimeCurve = 0x28; // [AUTO] TOD instance UnityEngine.AnimationCurve TOD_Time::TimeCurve
        constexpr std::uintptr_t field_8209d428c5e7517d775646d84fac7112e9a2fff5 = 0x30; // [AUTO] TOD instance object TOD_Time::%8209d428c5e7517d775646d84fac7112e9a2fff5
        constexpr std::uintptr_t field_ecd9d9fd723aa9fccd4bfbce0e2456940a60fa4f = 0x38; // [AUTO] TOD instance object TOD_Time::%ecd9d9fd723aa9fccd4bfbce0e2456940a60fa4f
        constexpr std::uintptr_t field_5e2b1a71e5fac1ae1b873fbf355c71d4500d9298 = 0x40; // [AUTO] TOD instance object TOD_Time::%5e2b1a71e5fac1ae1b873fbf355c71d4500d9298
        constexpr std::uintptr_t field_97fe706dfca15b3c344616ea40d941a06303b624 = 0x48; // [AUTO] TOD instance object TOD_Time::%97fe706dfca15b3c344616ea40d941a06303b624
        constexpr std::uintptr_t field_9ca2d452a728ef5269475c503e8661874a2544d4 = 0x50; // [AUTO] TOD instance object TOD_Time::%9ca2d452a728ef5269475c503e8661874a2544d4
        constexpr std::uintptr_t field_398729104d306e92a568dcf594d441328531485e = 0x58; // [AUTO] TOD instance object TOD_Time::%398729104d306e92a568dcf594d441328531485e
        constexpr std::uintptr_t field_a2054f3625d5d9035dd701ddf1e6be987723f077 = 0x60; // [AUTO] TOD instance object TOD_Time::%a2054f3625d5d9035dd701ddf1e6be987723f077
        constexpr std::uintptr_t field_fad5904ed2cd78be7e9dd5a54e6ea16b20d1c5a7 = 0x68; // [AUTO] TOD instance object TOD_Time::%fad5904ed2cd78be7e9dd5a54e6ea16b20d1c5a7
        constexpr std::uintptr_t field_e58f3ae0f036c36834d925c970074e06748f3410 = 0x70; // [AUTO] TOD instance object TOD_Time::%e58f3ae0f036c36834d925c970074e06748f3410
        constexpr std::uintptr_t field_c133546bf9c32541cbf89f7e2d77eb54dc6732ee = 0x78; // [AUTO] TOD instance object TOD_Time::%c133546bf9c32541cbf89f7e2d77eb54dc6732ee
        constexpr std::uintptr_t field_208498e4c2befaf29863b2f6bba734dc9c4f9760 = 0x80; // [AUTO] TOD instance object TOD_Time::%208498e4c2befaf29863b2f6bba734dc9c4f9760
        constexpr std::uintptr_t field_4436f186e1979571e1397d5650f1e04fc179bd44 = 0x0; // [PENDING] TOD instance bool TOD_Time::%4436f186e1979571e1397d5650f1e04fc179bd44; offset unavailable or masked
    }

    // TOD_WeatherManager : UnityEngine.MonoBehaviour
    namespace tod_weather_manager
    {
        constexpr std::uintptr_t RainParticleSystem = 0x20; // [AUTO] TOD instance UnityEngine.ParticleSystem TOD_WeatherManager::RainParticleSystem
        constexpr std::uintptr_t FadeTime = 0x28; // [AUTO] TOD instance float TOD_WeatherManager::FadeTime
        constexpr std::uintptr_t Rain = 0x2C; // [AUTO] TOD instance TOD_WeatherManager.RainType TOD_WeatherManager::Rain
        constexpr std::uintptr_t Clouds = 0x30; // [AUTO] TOD instance TOD_WeatherManager.CloudType TOD_WeatherManager::Clouds
        constexpr std::uintptr_t Atmosphere = 0x34; // [AUTO] TOD instance TOD_WeatherManager.AtmosphereType TOD_WeatherManager::Atmosphere
        constexpr std::uintptr_t field_cfdb790e33aa3f8fdc4658aa7c60118383b43627 = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%cfdb790e33aa3f8fdc4658aa7c60118383b43627; offset unavailable or masked
        constexpr std::uintptr_t field_9dbd9eeb89cd12027fc7b8c9d5fd4e59d0b33dd6 = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%9dbd9eeb89cd12027fc7b8c9d5fd4e59d0b33dd6; offset unavailable or masked
        constexpr std::uintptr_t field_b056857492ec087b6b4c82aad0db02437443b576 = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%b056857492ec087b6b4c82aad0db02437443b576; offset unavailable or masked
        constexpr std::uintptr_t field_36b3d7da8671b00e85306081e86f1cb4133b443d = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%36b3d7da8671b00e85306081e86f1cb4133b443d; offset unavailable or masked
        constexpr std::uintptr_t field_99347b0a06f20eb587e75da82aab87b33a1ce3b8 = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%99347b0a06f20eb587e75da82aab87b33a1ce3b8; offset unavailable or masked
        constexpr std::uintptr_t field_58b0ea0362028c991d7642b21ec554d77a2918ca = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%58b0ea0362028c991d7642b21ec554d77a2918ca; offset unavailable or masked
        constexpr std::uintptr_t field_4484b222647effb665f0a0b7a06de855bbdedcf7 = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%4484b222647effb665f0a0b7a06de855bbdedcf7; offset unavailable or masked
        constexpr std::uintptr_t field_58abbf99718ac6807f6b6145f65956e058dd1d7e = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%58abbf99718ac6807f6b6145f65956e058dd1d7e; offset unavailable or masked
        constexpr std::uintptr_t field_edf6e9e3a144e51776a0bcdbca3578a43d032cec = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%edf6e9e3a144e51776a0bcdbca3578a43d032cec; offset unavailable or masked
        constexpr std::uintptr_t field_b9b32785621d726f7b5554ac0634be82f7e4ab1f = 0x0; // [PENDING] TOD instance bool TOD_WeatherManager::%b9b32785621d726f7b5554ac0634be82f7e4ab1f; offset unavailable or masked
    }

    // TOD_WeatherManager/AtmosphereType : System.Enum
    namespace tod_weather_manager_nested_atmosphere_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_WeatherManager/AtmosphereType::value__
        constexpr std::uintptr_t Clear = 0x0; // [PENDING] TOD constant TOD_WeatherManager.AtmosphereType TOD_WeatherManager/AtmosphereType::Clear; constant value unavailable
        constexpr std::uintptr_t Storm = 0x0; // [PENDING] TOD constant TOD_WeatherManager.AtmosphereType TOD_WeatherManager/AtmosphereType::Storm; constant value unavailable
        constexpr std::uintptr_t Dust = 0x0; // [PENDING] TOD constant TOD_WeatherManager.AtmosphereType TOD_WeatherManager/AtmosphereType::Dust; constant value unavailable
        constexpr std::uintptr_t Fog = 0x0; // [PENDING] TOD constant TOD_WeatherManager.AtmosphereType TOD_WeatherManager/AtmosphereType::Fog; constant value unavailable
    }

    // TOD_WeatherManager/CloudType : System.Enum
    namespace tod_weather_manager_nested_cloud_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_WeatherManager/CloudType::value__
        constexpr std::uintptr_t None = 0x0; // [PENDING] TOD constant TOD_WeatherManager.CloudType TOD_WeatherManager/CloudType::None; constant value unavailable
        constexpr std::uintptr_t Few = 0x0; // [PENDING] TOD constant TOD_WeatherManager.CloudType TOD_WeatherManager/CloudType::Few; constant value unavailable
        constexpr std::uintptr_t Scattered = 0x0; // [PENDING] TOD constant TOD_WeatherManager.CloudType TOD_WeatherManager/CloudType::Scattered; constant value unavailable
        constexpr std::uintptr_t Broken = 0x0; // [PENDING] TOD constant TOD_WeatherManager.CloudType TOD_WeatherManager/CloudType::Broken; constant value unavailable
        constexpr std::uintptr_t Overcast = 0x0; // [PENDING] TOD constant TOD_WeatherManager.CloudType TOD_WeatherManager/CloudType::Overcast; constant value unavailable
    }

    // TOD_WeatherManager/RainType : System.Enum
    namespace tod_weather_manager_nested_rain_type
    {
        constexpr std::uintptr_t field_value_ = 0x0; // [AUTO] TOD instance int TOD_WeatherManager/RainType::value__
        constexpr std::uintptr_t None = 0x0; // [PENDING] TOD constant TOD_WeatherManager.RainType TOD_WeatherManager/RainType::None; constant value unavailable
        constexpr std::uintptr_t Light = 0x0; // [PENDING] TOD constant TOD_WeatherManager.RainType TOD_WeatherManager/RainType::Light; constant value unavailable
        constexpr std::uintptr_t Heavy = 0x0; // [PENDING] TOD constant TOD_WeatherManager.RainType TOD_WeatherManager/RainType::Heavy; constant value unavailable
    }

    // TOD_WorldParameters : System.Object
    namespace tod_world_parameters
    {
        constexpr std::uintptr_t Latitude = 0x10; // [AUTO] TOD instance float TOD_WorldParameters::Latitude
        constexpr std::uintptr_t Longitude = 0x14; // [AUTO] TOD instance float TOD_WorldParameters::Longitude
        constexpr std::uintptr_t UTC = 0x18; // [AUTO] TOD instance float TOD_WorldParameters::UTC
    }

    // END TOD FIELD CATALOG
    // ------------------------------------------------------------------------
    // Chams / Material Rendering
    // ------------------------------------------------------------------------
	namespace chams {
		constexpr std::uintptr_t PlayerModel_MultiMesh = 0x588; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t MultiMesh_RendererList = 0x40; // [LIVE] validated using 6 live instance(s), within the runtime instance size
		constexpr std::uintptr_t Renderer_UnityObj = 0x10; // [CONST] UnityObject ptr on Renderer
		constexpr std::uintptr_t Renderer_MaterialArray = 0x140; // [AUTO] Material Array on Renderer
		constexpr std::uintptr_t Renderer_MaterialCount = 0x148; // [AUTO] Material Count on Renderer
		constexpr std::uintptr_t ManagedListItems = 0x10; // [CONST] Items array on managed List
		constexpr std::uintptr_t ManagedListSize = 0x18; // [CONST] Size on managed List
		constexpr std::uintptr_t ManagedArrayFirstElem = 0x20; // [CONST] First element on managed Array
	}

    // ------------------------------------------------------------------------
    // CursorManager (SingletonComponent - all-static state)
    // ------------------------------------------------------------------------
	namespace cursor_manager {
		constexpr std::uint32_t  static_fields = 0xB8; // [CONST] Il2CppClass::static_fields
        // every declared field on CursorManager is a PRIVATE STATIC whose
        // name is a build-specific hash. reach one with:
        //   klass = *(uint64*)(game_base + klass_rvas::CursorManager);
        //   sfd   = *(uint64*)(klass + cursor_manager::static_fields);
        //   val   = *(T*)(sfd + <offset>);
        // identifiers below are synthesised from type+offset (the underlying
        // hash rotates every build); the hash is preserved in the comment for
        // cross-referencing against dump.cs.
		constexpr std::uint32_t  static_unknown_0 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %407b3db5c77d7d637112cff9eae259d85ca73797)
		constexpr std::uint32_t  static_unknown_1 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %816c14722226fee102cedc45629710ccece2ffeb)
		constexpr std::uint32_t  static_unknown_2 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %9836ce9d8a10738dc50a1543f07a681b6a3a7d8b)
		constexpr std::uint32_t  static_unknown_3 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %b1c44d833d56f61f29a3650da50dc03f148d3a62)
		constexpr std::uint32_t  static_unknown_4 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %fc65e30ffa4d2395d150eeb36d4912511d1c2229)
		constexpr std::uint32_t  static_unknown_5 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %b9dc9ab4a600d8ec28f56daeb37ce375ce7544b4)
		constexpr std::uint32_t  static_unknown_6 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %81888a7e3a687c9a59ad83db46332d04cc78003e)
		constexpr std::uint32_t  static_unknown_7 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %b8d724a9dfda40de627a2ce20cb029f55f469a3d)
		constexpr std::uint32_t  static_unknown_8 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %32a8a686e6684daabb255ed446dc663558a8a285)
		constexpr std::uint32_t  static_unknown_9 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %2e27e1cbff58eb243432945c16a265924c0e8612)
		constexpr std::uint32_t  static_unknown_10 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %3a0cbae6b45a43806708475dc4509f91c99e8f7a)
		constexpr std::uint32_t  static_unknown_11 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %0cf4b1c5b126e50725f13d8bbb9dbfce0f5cf862)
		constexpr std::uint32_t  static_unknown_12 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %51b1176c3aa10cdfed0fe946b7b2102edc0cc70f)
		constexpr std::uint32_t  static_unknown_13 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %c4b60ef9c8a62ff8b1842c2feb218ba4e4275490)
		constexpr std::uint32_t  static_unknown_14 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %5fc22f4012da79ccbda85aec4f43778193be50da)
		constexpr std::uint32_t  static_unknown_15 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %3dc6488880e18e032f3977ad4d35fb51a655d0a6)
		constexpr std::uint32_t  static_unknown_16 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %2c420443aa6364167154b310182bbc701945237b)
		constexpr std::uint32_t  static_unknown_17 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %74dc56c6fb6880d41016492cabd085cf9611b4dd)
		constexpr std::uint32_t  static_unknown_18 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %c94a8a525c77749bab1a734ca17df32d180b83ff)
		constexpr std::uint32_t  static_unknown_19 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %88a1c8e651fa30d7fa1784b49ef955734f830ec7)
		constexpr std::uint32_t  static_unknown_20 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %e4672af6eb4b009e4cb597069c5e043479f2aaf3)
		constexpr std::uint32_t  static_unknown_21 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %65ce6421cc21fbb889bd60f2c5fad4fa7f3a76f0)
		constexpr std::uint32_t  static_unknown_22 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %a8c6dc6deea7505cbe2a78a7b84ea7765716d12b)
		constexpr std::uint32_t  static_unknown_23 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %b7f5dad7ff1ab22a614f5ed754c20254729c985a)
		constexpr std::uint32_t  static_unknown_24 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %e77269830ad8664cf8d7b75b873da3c1e4264521)
		constexpr std::uint32_t  static_unknown_25 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %3eec4d7531c5f605d47e35b8a53492826f6336a2)
		constexpr std::uint32_t  static_unknown_26 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %3746175cb8d1ce9cd93e4c8631d071b5ea4b2c0d)
		constexpr std::uint32_t  static_unknown_27 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %005ab4d3f799b4a1d05b13ec76ba95277b197b0f)
		constexpr std::uint32_t  static_unknown_28 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %a54907bf6598e6c91ff9278eae4e4c82746f53bd)
		constexpr std::uint32_t  static_unknown_29 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %f3ae2a443e3c85a5848c1e5a3e19adf1bc9fb065)
		constexpr std::uint32_t  static_unknown_30 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %be3612f707f5e11a50c4eccc09272d8ae58db662)
		constexpr std::uint32_t  static_unknown_31 = 0x0; // [PENDING] static unknown at +0x0 (metadata name: %1089975d2f5377dd4b1da0a56a2dce699d6b1952)
	}

    // ------------------------------------------------------------------------
    // HackableLockedCrate
    // ------------------------------------------------------------------------
	namespace hackable_locked_crate {
		constexpr std::uint32_t  timer_seconds = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // ConsoleSystem
    // ------------------------------------------------------------------------
	namespace console_system {
		constexpr std::uintptr_t index_client_find_rva = 0x0; // [PENDING] ConsoleSystem.Index.Client::Find(System.String) -- call-graph filtered from ShowIfConvarEnabled::OnEnable
		constexpr std::uintptr_t get_override_offset = 0x0; // [PENDING] Command -> Func<String> getter delegate
		constexpr std::uintptr_t set_override_offset = 0x0; // [PENDING] Command -> Action<String> setter delegate
		constexpr std::uintptr_t call_offset = 0x0; // [PENDING] Command -> public Action<...> invoke delegate
	}

    // ------------------------------------------------------------------------
    // Method RVAs (call via game_base + rva)
    // ------------------------------------------------------------------------
	namespace methods {
		constexpr std::uintptr_t BlockJump = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t GroundCheck = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t ClientInput = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t SpeedMultiplier = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t FrameUpdate = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t TeleportTo = 0x0; // [PENDING] member not resolved in the current dump
	}

    // ------------------------------------------------------------------------
    // Player metabolism & movement state
    // ------------------------------------------------------------------------
	namespace player_metabolism {
		constexpr std::uintptr_t calories = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hydration = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t heartrate = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t temperature = 0x48; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t poison = 0x50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t radiation_level = 0x58; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t radiation_poison = 0x60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t wetness = 0x68; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t dirtyness = 0x70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t oxygen = 0x78; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bleeding = 0x80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t comfort = 0x88; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t pending_health = 0x90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isDirty = 0x98; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x39F7980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x39F7AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x39F7B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x39F7C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x39F7D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x39F8120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x39F83E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x39F84A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x39F8760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x39F7980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x39F88C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x39F8920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x39F89E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x39F8A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x39F8B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x39F8CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x39F8F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x39F8FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x39F90F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x39F7980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x39F9520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x39F95E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x39F96B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x39F9B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x39F9BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x39F9C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x39F9FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x39FA020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x39FA080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x39FA170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x39FA620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x39FA710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x39FA870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x39FAAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x39FAC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x39FAD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x39FAD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x39FB040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x39FB0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x39FB120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x39FB1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x39FB340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x39FB6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x39FBAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x39FBB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x39FBCA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x39FC010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x39FC2D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x39FC330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x39FC390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x39FC460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x39FC560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x39FC710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x39FCC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x39FCDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x39FCF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x39FD090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x39FD230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x39F89E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x39FD6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x39FD810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x39FD870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x39FDB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x39FDF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x39FDF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x39FE030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x39FE2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x39F7980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x39FE4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x39FE560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x39FE6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x39FEB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x39FEBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x39FEC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x39FED50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x39FEE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x39FEED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x39FEF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x39FF040; // [AUTO] verified against the current metadata dump
	}

	namespace metabolism_attribute {
		constexpr std::uintptr_t value = 0x20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t min = 0x18; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t max = 0x1C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t startMin = 0x10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t startMax = 0x14; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3393780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x33937A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3393810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3393840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x33938A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3393960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x33939B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x33939F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3393AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3393AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x3393B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3393B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x3393BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x3393BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x3393C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3393C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3393C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3393CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3393CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3393DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x3393E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3393E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3393CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3393E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3393EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x3393EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3393F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3393F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3393AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3393F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x3393FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3394090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x33940F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3394140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x33941A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x33941D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3394230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3394290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x33942F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x3394340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3394360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3394390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3394420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x33944C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3394530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3394590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0xA31C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x33945D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x3394630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0xA31C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x33946A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3394700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3394770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x3393CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3394830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x3394870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x33948A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x33948D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x3394930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3394950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x33949D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3394A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3394A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x3394A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x3394A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3394B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x3394BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x3394C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x3394CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x3394DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x3394E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x33939B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x3394E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x3394F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x3394FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x3394FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x3395090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x33950F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x33951C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x3395200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x3395230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x3395290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x3395360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x3393F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0xA31C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x3395390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x33953F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x3395410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x3395480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x3395500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x3395510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x3395550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x3395580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x33955C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x33955F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x3395650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x3395660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x3395670; // [AUTO] verified against the current metadata dump
	}

	namespace model_state {
		constexpr std::uintptr_t flags = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t poseType = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t waterLevel = 0x0; // [PENDING] member not resolved in the current dump
	}

	namespace input_state {
		constexpr std::uintptr_t current = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t previous = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x4A5AC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4A5ACF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4A5ADF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4A5AE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4A5AE60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4A5AF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4A5AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4A5B010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4A5B0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4A5B190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x4A5B210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4A5B2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x4A5B420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4A5B520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4A5B600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4A5B700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4A5B740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x4A5B760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4A5B790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4A5B7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4A5B810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4A5B8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x4A5B950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4A5B980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4A5BA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x4A5BA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4A5BA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4A5B700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4A5BB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4A5BC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x4A5BC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4A5BD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x4A5BE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4A5AF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4A5BF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4A5C000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4A5C010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4A5C0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x4A5C190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x4A5BC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4A5C250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4A5B210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4A5C2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4A5C2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4A5C3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4A5C500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4A5C5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4A5C670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4A5AE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4A5C6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4A5C7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4A5C880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4A5C920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4A5C950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4A5C9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x4A5C9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x4A5CAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4A5CB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4A5CC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x4A5CC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4A5C9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4A5C950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x4A5CCC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4A5AE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4A5CD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x4A5CC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x4A5ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x4A5B7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x4A5CE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x4A5C9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x4A5CF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x4A5B2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x4A5D030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x4A5D110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x4A5D180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x4A5AE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x4A5ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x4A5B210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x4A5D1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x4A5C9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x4A5AF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x4A5CF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x4A5D280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x4A5D390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x4A5AF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x4A5AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x4A5D450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x4A5B700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x4A5D490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x4A5B950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x4A5B210; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Building system
    // ------------------------------------------------------------------------
	namespace building_grade {
		constexpr std::uintptr_t type = 0x18; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t baseHealth = 0x2C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t baseCost = 0x30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t damageProtection = 0x40; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x94C980; // [AUTO] verified against the current metadata dump
	}

	namespace building_block {
		constexpr std::uintptr_t grade = 0x360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t currentGrade = 0x360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t blockDefinition = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t skin = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t customColour = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t lastGradeChangeTime = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x1B1A520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x59F6070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x59F6270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x59F63D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x59F63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3B22590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x59F6400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x59F64A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x59F6610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x59F6770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x59F67D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x59F6930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2CA51E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2CA6910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x59F69E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x59F6AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x59F6B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x59F6B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x59F6B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x59F7080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x59F7270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x59F72A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x59F7350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x59F73A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x59F7630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x59F7A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x59F7A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x59F7CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x59F7DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x59F7EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x59F8020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x59F8180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x59F8390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x59F83A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x59F8590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x59F85B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x59F8AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x59F8AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x59F8BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x59F8D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x59F8E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x59F9390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x59F9450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3B22590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x1B1A520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x59F9C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x59F9DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x577E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x59F9DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x59F6B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x221E3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x59F9E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x59F9ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x59FA460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x59FA990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x59FAEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3EBFD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x221E3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x59FAFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x59FB0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x59FB100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x577E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x59FB4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x59F6B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x59FB550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x59FB690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x59FB7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x59F8390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x59FB870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x59FB8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x59FB920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x1B1A520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x59FB9D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x59FBBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x59FBDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x59FBFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x59F6400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x577E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x59FC0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x59FC120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x59FC1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x59FD870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x59FE680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x59FE750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x27A3350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x59FE8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x59FE940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x59FE9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x59FEB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x59FF1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x59FF280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x59FF310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x59FF3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x59FF630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x59FF790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x59FFB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x59FFCC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x59FFCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x59FFE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x59FFE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x59FB4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x59FFE30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x59FFEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x59FFEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x5A00280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x5A00370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x5A004A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x5A004C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x59F6770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x5A00510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x145CF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x5A006B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x5A006D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x5A00820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x5A008C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x3EBFD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x5A00930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x5A00B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x5A00D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x5A00FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x5A013B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x5A01510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x59F8BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x5A01A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x5A01E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x5A01EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x5A01F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x5A020E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x59F8390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x5A028A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x5A029F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x4CC81D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x3B22590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x1B1A520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x59F63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x5A02A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x59F63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x5A02D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x5A02E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x5A02E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x5A030B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x5A03280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x16B64D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x5A03290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x5A03910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x5A03940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x5A03990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x3B1A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x5A03AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x3B1A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x3EBFD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x5A03C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x5A03CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x4CC81D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x5A03E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x59F8590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x5A03ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x5A04010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x5A041D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x5A041F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x5A042E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x5A04390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x5A043A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x5A043C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x5A043F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x5A04600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x5A04640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x5A04700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x5A04720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x5A053B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x5A056F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x5A05780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x5A057E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x5A05820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x5A05960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x5A059D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x59F63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x16B7BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x5A05A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x4CC81D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x5A05FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x5A05FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x5A06210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x59F63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x5A06370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x5A065D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x5A065E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x5A066F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x5A06D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x577E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x5A06D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x5A06E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x3B1A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x5A06E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x577E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x59F8BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x59F8390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x59F7A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x5A06ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x5A07030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x5A07190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x5A07220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x5A08460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x3B1A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x5A08490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x5A08520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x1B1A520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x5A087B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x5A088F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x5A08C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x5A08D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x5A08D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x59F9DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x5A095C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x5A09800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x5A098E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x5A099C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x5A09BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x5A09D00; // [AUTO] verified against the current metadata dump
	}

	namespace stability_entity {
		constexpr std::uintptr_t grounded = 0x310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t cachedStability = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t cachedDistanceFromGround = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x5A77E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x5A77F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x5A78020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x5A78060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x5A78140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x5A78220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x5A78300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x5A78330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x5A78410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x5A78410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x5A78020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x5A78410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x5A78410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x11D42D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x5A78440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x5A78520; // [AUTO] verified against the current metadata dump
	}

	namespace decay_entity {
		constexpr std::uintptr_t upkeepTimer = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t decayDuration = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t canBeDemolished = 0x2D8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t timePlaced = 0x304; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t decayVariance = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2CCC7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2CCC850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2CCCC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2CCCD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2CCCD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2CCCDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2CCCE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2CCCE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2CCD020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x2CCD0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2CCD4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2CCD520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2CCD580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2CCD9C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x2CCDA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2CCDC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2CCDD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x2CCDFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x2CCE140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2CCE150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x2CCE1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x2CCE1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x2CCE360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x2CCE4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2CCE570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2CCEBC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2CCEC20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2CCEC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2CCCD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x2CCEED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2CCEF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2CCEFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x2CCF010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2CCF050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2CCF0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2CCF170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x2CCF1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x2CCF2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2CCF440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x2CCF780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2CCF830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2CCF8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x2CCFA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x2CCFAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x2CCE1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x2CCFB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x2CCFD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x2CD0180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2CD01D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x2CD0260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x2CD0440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x2CD0490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x2CD0670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x2CD06B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x2CD0700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x2CD0780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x2CD0820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x2CD09F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x2CD0A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x2CD0AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x2CD0C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x2CD0C90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x2CD0D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x2CD0D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x2CD0DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x2CD0E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x2CD0EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x2CD10A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x2CD1290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x2CD1310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x2CD1370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x2CD13A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x2CD1460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x2CD15C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x2CD17B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x2CD17F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x2CD19D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x2CD1BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x2CD1C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x2CD1CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x2CD1F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x2CD2020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x2CD20C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x2CD2500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x2CD2540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x2CD25E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x2CD2830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x2CD28B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x2CD28D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x2CD2F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x2CD2FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x2CD0670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x2CCDFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x2CD30A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x2CD30E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x2CD3520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x2CD3590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x2CD35F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x2CD3640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x2CD36C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x2CD3B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x2CD3B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x2CD3BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x2CD3D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x2CD3D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x2CD3F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x2CD3FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x2CD4650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x2CD4670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x2CD46F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x2CD4770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x2CD4820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x2CD48A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x2CD4900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x2CD4930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x2CCF010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x2CD4990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x2CD4AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x2CD4B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x2CD4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x2CD4D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x2CD4DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x2CD4F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x2CD4FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x2CD5010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x2CD5090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x2CD5130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x2CD51B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x2CD5220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x2CD53A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x2CD55A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x2CD5660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x2CD5720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x2CD57A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x2CD5920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x2CD5F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x2CD5FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x202DA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x2CD6050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x2CD6070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x2CD60B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x2CD6100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x2CD6290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x2CD63F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x2CD6420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x2CD6480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x2CD6AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x2CCEBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x2CD6B70; // [AUTO] verified against the current metadata dump
	}

	namespace building_privlidge {
		constexpr std::uintptr_t authedPlayers = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t floorCount = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t allowedConstructionItems = 0x418; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t upkeepBuffer = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t cachedProtectedMinutes = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t cachedUpkeepCostFraction = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x27031E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x27034F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x27035B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2703670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x27036E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2703710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2703720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2703810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x21196F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2703980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2703A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2703B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x27034F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2703BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x2703C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2703C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x2703CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x22FD5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x2704080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2704090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x2704150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x2704200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x2704480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x27044C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2704580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2704680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x27048F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x2704960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2706380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x27063A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2703980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x27063B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2706720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2706730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2706770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x27081C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2703710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2708280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2708290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x2708550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x2709FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x270A0C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x270A3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x270A490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x270A550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x270A8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x270A960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x270A9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x270AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x270AA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x270AAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x270ABD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x270C620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x270C650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x270C690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x27035B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x270C770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x270CA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x270E450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x270E560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x270E620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x270E8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x270EA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x270EA60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x270EB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x270EC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x2703710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x22FD5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x270EC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x270ECA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x270ECB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x270ED40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x270ED70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x270EE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x270EE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x270EF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x270EFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x270F020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x270F3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x270F3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x270F3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x270F420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x270F510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x270F820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x270F8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x270F930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x270FA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x270FAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x270FBA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x270FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x270FC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x2704080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x21196F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x270FC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x270FCA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x270FCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x26B8910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x270FDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x270FE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x2706730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x270FED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x2710110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x2710270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x2710330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x2710360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x2710370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x2710440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x2119990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x2708280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x2703710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x2704080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x2710460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x27107F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x2712230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x27122E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x2712520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x2703C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x27125E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x27063A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x27126A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x2712730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x27127E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x2712A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x2712AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x2712E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x2712F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x2712FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x27130F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x2713320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x27063A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x27133E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x2713740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x2704080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x2713760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x2713820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x2713AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x2713D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x2713D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x2703810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x27048F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x2713D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x2713E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x270F3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x2713E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x26B8910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x270E560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x2713F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x2715950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x2715A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x2715D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x2715D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x2715E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x270F8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x2715EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x2710440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x2715EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x2715F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x270FE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x2706720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x27161C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x2716200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x2716210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x27162F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x2716350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x27163E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x2716410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x27166B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x2716740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x2716AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x2119990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x2716B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x2716D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x2716EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x2716F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x2716FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x2717070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x27170A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x2717170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x27171B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x27172C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x2717490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x21196F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x2717540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x2706730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x2717580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x22FD5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x27177C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x2717860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x2717970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x27179A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x2710360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x27193D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x2719460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x26B8910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x2703A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x2719500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x22FD5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x2719780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x2719820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x2719930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x2719970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x27199C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x2719C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x2719C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x2719C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x2719D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x22FD5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x270ECA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x2719D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x2704080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x270FC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x271A0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x271A120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x270A9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x271A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x271A2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x271A340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x271A3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x271A4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0xC828A0; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Containers & storage
    // ------------------------------------------------------------------------
	namespace storage_container {
		constexpr std::uintptr_t inventorySlots = 0x328; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t panelName = 0x338; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isLootable = 0x335; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isLockable = 0x336; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxStackSize = 0x370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t needsBuildingPrivilegeToUse = 0x374; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t onlyOneUser = 0x3A4; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x39E4FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x39E50D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x39E5100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x1592B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x39E5280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x39E52C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x39E53E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x39E55A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x39E5930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x39E5A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x39E5B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x39E5CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x39E5E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x39E5F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x39E5F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x39E6020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x394D020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x39E60F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x39E6490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x39E6530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x39E65D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x39E6960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x39E6970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x1007870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x39E6D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x39E6DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x39E6E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3024C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x39E6FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x39E7020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x39E7150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x39E7180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x39E72B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x39E73E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x39E7510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x39E75D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x39E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x39E8310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x39E8390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x39E84D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x39E8570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x39E86A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x39E8760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x39E8800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x39E8920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x39E89F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x39E8D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x39E8EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x39E9230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x39E92C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x39E9310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x39E93B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x39E94E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x39E9510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x39E95D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x39E9690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x1010930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x39E97C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x39E9880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x39EA4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x39EA510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x39EA640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x39EA770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x39EA860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x39EA930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x39EAA60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x39EAB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x39EAC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x39EAD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x39EADA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x39EAE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x39EAEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x39EAF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x39EBC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x39EC5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x39EC5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x39EC670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x39ECA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x39ECA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x39ECB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x39ECC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x1010930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x39ECC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x39ECD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x39ECD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x39ECEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x39ECF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x2979980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x39ECFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x39ED110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x39ED140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x39ED270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x39E52B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x39ED2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x39EDFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x39ED270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x39EE080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x39EE1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x39EEE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x39EEE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x39EEEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x39EEF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x39EF030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x39EF060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x39E5F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x39EF120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x39EF1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x39E5270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x39EF2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x39EF360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x39EF400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x39EF790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x39EF7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x39EF880; // [AUTO] verified against the current metadata dump
	}

	namespace base_oven {
		constexpr std::uintptr_t temperature = 0x3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t smeltSpeed = 0x444; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fuelSlots = 0x448; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t inputSlots = 0x44C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t outputSlots = 0x450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t cookingTemperature = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t startupTime = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t allowByproductCreation = 0x430; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x1B5C4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x1B5C530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x1B5C5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x1B5CC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x1B5CC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x1B5CE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x1B5CEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x1B5CF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x1B5CFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x1B5D010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x1B5D0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x1B5D170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x1B5D540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x1B5D5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x1B5D610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x1B5D660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x1B5D6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x1B5D900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x1B5D940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x1B5DA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x1B5DA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x1B5E370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x1B5E3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x1B5E570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x1B5E590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x1B5E900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x1B5EA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x1B5EB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x1B5ED60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x1B5CFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x1B5EE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x1B5EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x1B5EEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x1B5F100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x1B5F180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x1B5F4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x1B5F540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x1B5F5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x1B5FF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x1B5FF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x1B600B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x1B60100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x1B60170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x1B602A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x1B60320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x1B60350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x1B603C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x1B60420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x1B5CFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x1B60510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x1B605B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x1B60620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x1B5D5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x1B60640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x1B606D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x1B609F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x1B60A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x1B612C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x1B61300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x1B61350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x1B61490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x1B61520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x1B615A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x1B617B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x1B61880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x1B618C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x1B619F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x1B61D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x1B5CC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x1B61E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x1B61F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x1B61FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x1B62060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x1B5EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x1B62140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x1B62170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x1B621D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x1B62310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x1B62420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x1B62AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x1B62C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x1B62E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x1B5EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x1B634D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x1B63500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x1B63710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x1B5D5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x1B638A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x1B638E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x1B63970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x1B639F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x1B63A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x1B63B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x1B63C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x1B63E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x1B63F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x1B63F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x1B63FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x1B640F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x1B64450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x1B5E570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x1B64590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x1B645E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x1B64630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x1B5E570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x1B64670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x1B64880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x1B648D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x1B64A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x1B64BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x1B64BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x1B64D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x1B65620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x1B65670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x1B65730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x1B657C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x1B605B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x1B65820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x1B65B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x1B65BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x1B65CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x1B65D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x1B65DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x1B65E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x1B65EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x1B638E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x1B66030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x1B66050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x1B663B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x1B664E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x1B66880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x1B668E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x1B66980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x1B67320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x1B674B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x1B67570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x1B5DA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x1B67630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x1B67670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x1B676B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x1B676F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x1B67760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x1B67830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x1B678F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x1B67910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x1B68200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x1B682C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x1B68310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x1B638E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x1B689E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x1B68A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x1B68B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x1B68BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x1B638E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x1B68CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x1B68CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x1B68D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x1B68D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x1B68E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x1B68EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x1B68F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x1B68FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x1B5D5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x1B69100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x1B5CFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x1B69790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x1B698B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x1B69F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x1B69F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x1B6A050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x1B6A120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x1B6A7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x1B6A860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x1B6A8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x1B6AA60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x1B6AAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x1B6AC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x1B5EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x1B6AD40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x1B6AED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x1B6B240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x1B6B280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x1B6B2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x1B5E570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x1B5CC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x1B6B410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x1B6B5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x1B6B690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x1B6BA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x1B6BB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x1B6BEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x1B5E480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x1B6BF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x1B6C020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x1B6C140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x1B6C2E0; // [AUTO] verified against the current metadata dump
	}

	namespace loot_container {
		constexpr std::uintptr_t lootDefinition = 0x3B8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxDefinitionsToSpawn = 0x3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t minSecondsBetweenRefill = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t maxSecondsBetweenRefill = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t initialLootSpawn = 0x3CC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t scrapAmount = 0x3DC; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3CC0DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3CC0E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3CC0EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3CC0F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x3CC0F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3CC0F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3CC0FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x3CC0FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3CC0E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3CC0FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x377BAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3CC1000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x1010930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x3CC1110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x1010930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3CC11E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3CC11F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3773BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3CC1300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3CC13B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x3776E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3CC13D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3CC13E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3CC0E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3CC1410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x3CC0FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3CC14C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3CC14F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3CC0FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3CC1500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x3CC1610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3CC1680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3CC1790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3CC0FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x3CC0FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x377BA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3CC17C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3773E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x3CC18D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x3CC19E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3CC0E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3CC1A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3CC1A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3CC0FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3CC1A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3CC1A50; // [AUTO] verified against the current metadata dump
	}

	namespace stash_container {
		constexpr std::uintptr_t isHidden = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t hideDelay = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t buggedOut = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x29738B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2973910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2973920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2973930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2973970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2973990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x29739D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2973A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x2973A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2973B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2973DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x29741B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2974270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x2528330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2974280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2974710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x29749E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x2974A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x2974A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2974D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x2974D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x2974DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x2974E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x2974E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x2974EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x2973910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2975340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2975400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2975630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x2975660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2975830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2975840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2975880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x2975940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2975E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2974270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2975EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2975F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x2974270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2976140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2976370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x29763B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x29767B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x2976CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2976CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x2976D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2977060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x2977090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x29772F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2977580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x2977590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x2977680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x2977B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x2976CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x2977D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x2978060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x2978460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x2978600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x29786C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2978890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x29788F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x2978930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x2973910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x2978E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x2978E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x2978E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x2979370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x29793B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x29793F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x2973910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x2979420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x2979440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x2975830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x2979680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x2979980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x29799A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x2979A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x2979A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x2979B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x2979E70; // [AUTO] verified against the current metadata dump
	}

	namespace vending_machine {
		constexpr std::uintptr_t shopName = 0x400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t vendingOrders = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t sellOrders = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currencyID = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t transactionActive = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x1452D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x1452E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x1453210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x1454810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x14548A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x1454910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x14549A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x1454B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x1454D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x1454DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x14563C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x1456420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x14569A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x14569E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x1456AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x1456C90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x14582A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x14582E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x14582F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x1458350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x14584A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x1458A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x1458A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x1458A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x1458BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x1458C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x1458C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x145A1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x145A210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x145A270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x145A3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x145A420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x145A430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0xDB3AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x145A470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x145A480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x145A630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x145A6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x145A770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x145BD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x145BE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x145BEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x145BF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x145BF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x145BFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x145C080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x145C0E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x145C120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x145C140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x145C1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x145C200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x145C2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x145C340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x145C370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x145C3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x145C410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x145C500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x145C510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x145C550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x10F3D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x145C5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x145C5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x145C9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x145C9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x14563C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x145CA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x145CAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x145CB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x145CB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x145CF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x145CF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x145CF40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x145CF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x145CF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x145D0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x1321090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x145D1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x145D220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x145D370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x145D540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x145D660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x145D760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x145D8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x145D8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x145D930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x145DA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x145DB00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x145DC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x145DCE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x145DCF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x145DD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x145DDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x145F3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x145F550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x145F5C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x145F7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x145A420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x145A420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x145F8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x145F960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x145FEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x145FF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x1460040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x1460090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x1460290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x1460340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x1460380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x1460390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x1460380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x14608B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x1460900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x1460920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x1460950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x14609A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x1460AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x1460B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x1460B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x1460BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x1460C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x1461030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x1461090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x1461200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x1461250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x1461290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x14613E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x14617D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x1461BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x1461C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x1462010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x1462020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x14620B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x14582E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x1462120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x145A470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x14621B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x14621D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x14623A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x1462400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x1462450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x1462470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x1320C90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x14624C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x14624F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x14625B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x1325E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x1462690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x14626D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x14626E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x1462710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x14627D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x14627E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x1462800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x1463E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x1463E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x1463E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x1463F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x1458A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x1464070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x145A470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x14644D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x1464500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x1464530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x14647B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x14647F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x14582E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x1464850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x1464870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x14582E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x14648A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x14648E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x1464920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x14649D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x1464A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0xF910F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x1464A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x145C340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x1464B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x1464BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x1464C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x1460380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x1464D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x1464EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x1464EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x1465040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x1465090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x14651E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x1465210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x1465250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x14652B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x14652F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x1465380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x1465470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x1466A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x14582E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x145C5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x1466AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x14627D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x1466B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x1466B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x1466B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x1325E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x1466BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x1466BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x1466DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x1466FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x145C500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x1466FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x1460380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x1467110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x1467260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x1467270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x14672B0; // [AUTO] verified against the current metadata dump
	}

	namespace recycler {
		constexpr std::uintptr_t recycleEfficiency = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x63DD9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x505C510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x63DDA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x63DDA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x63DDA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x63DDA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x63DDAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x63DDB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x63DDC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x63DDCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x63DDDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x63DE690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x63DE6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x63DE8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x63DE8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x63DE950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x63DE970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x63DEA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x63DEB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x63DEC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x63DED00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x63DEE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x63DEEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x63DEF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x63DEF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x63DF150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x11181E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x63DF310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4C192F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x63DF380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x63DF4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x63DF5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x63DF600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x197E8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x11181E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x63DF780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x63DF9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x63DFB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x63DFBA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x211B720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x63DFBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x63DFD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x11181E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x63DFDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x63DFDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x63DFE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x63E0170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x63E04D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x63E0560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x111C850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x63E0590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x63E05B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x63E0670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x111A510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x63E09A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x63E0B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x63E0C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x63E0C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4C192F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x63E0C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x63E0D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x63DEC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x197E8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x63E1010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x63E1120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x63E11E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x11181E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x63E1220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x63E1310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x63E1600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x63E16C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x63E1780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x63E17E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x63E1900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x63E19A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x63E1BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x63E1D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x63E1DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x63DEC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x63E1E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x63E1E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x63E1EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x63E20F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x63E2150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x63E2360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x63DE690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x11181E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x63E24A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x63E25C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x63E2620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x63E2950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x63E2AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x63DDA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x63E2B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x63E2B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x63E2C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x211B720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x63E2D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x63E3070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x63E25C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x63E30D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x63E3150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x63E3220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x63E3230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x63E3380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x63E33C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x63E33D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x63E3430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x63E34C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x63E3500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x63E3860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x63E39E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x63E3D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x63E3D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x63E3DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x63E3E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x63E3ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x63E4010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x63E4070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x63E4360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x63E43C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x63E46F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x63E4770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x63E48A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x63E4900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x63E4920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x63E4A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x63E4A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x63E4AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x63E4B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x63E4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x63E4CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x63E4E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x63E25C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x63E4EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x63E4FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x111A370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x63DE690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x63E50E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x63E5140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x63E52D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x63E5330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x63E53F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x63E5590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x63DE690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x63E33C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x63E5730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x63E5770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x63E5AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x111EB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x63E5B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x63E5C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x63E5C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x63E5D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x63E5D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x63E5F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x63E5F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x63E33C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x63E60D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x197E8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x63E6230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x63E62E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x63E6320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x63E6440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x63E64D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x63E6800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x63E6870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x63E6900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x63E69C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x63DDDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x63E3220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x63E6D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x63E6DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x63E6EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x63E6F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x63E6F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x63E6FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x211B720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x63E7320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x63E0560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x63E7390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x4C17490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x111A370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x63E6F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x63E7420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x63E7510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x63E7580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x63E75C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x63DDA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x63E75E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x11197F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x111A510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x63E7610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x63E7F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x63E80B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x197E8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x63E8210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x63E8410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x63E84D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x63E85D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x63E8930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x63E8940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x63E8A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x1115390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x63E8C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x63E33C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x63E8CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x63E5F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x63E95B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x63E96B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x63E97B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x63DF4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x63E9960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x63E6F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x63E99A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x63E9A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x63E9DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x63EA6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x63EA870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x197E8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x63EA8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x63EAA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x63EADA0; // [AUTO] verified against the current metadata dump
	}

	namespace dropped_item_container {
		constexpr std::uintptr_t lootPanelName = 0x2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxItemCount = 0x2E8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t playerDropping = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x652F170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x652F190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x652F1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x652F230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x652F2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x652F370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x652F440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x652F490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x652F4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x652F510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x652F5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x652F600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x652F190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x652F6D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x652F700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x652FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x652FC20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x652FCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x652FD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x652FE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x652FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x652F510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x652FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x652FEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x652FFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x11155F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x652F170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x6530030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x1DB6470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x6530510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x6530570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x65305A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x65305F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x6530650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x652FD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x6530680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x6530750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x1DB6470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x652F170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x65307B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x1DB6470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x6530880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x65308B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x6530970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x6530680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x65307B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x6530E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x6530EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x6531380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x65313B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x6531400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x65314C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x6531580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x65315E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x65316A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x6531700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x65307B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x6531770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x6531800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x6531850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x6531920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x6531E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x6531EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x652FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x6531F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x6531FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x6532030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x652FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x6532100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x65321D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x6532290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x6532300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x6532360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x65323B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x2F8E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x6532480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x2A5DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x652FBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x11DF7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x65324E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x6532360; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Traps, turrets & deployables
    // ------------------------------------------------------------------------
	namespace gun_trap {
		constexpr std::uintptr_t triggerAngle = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t sensorRadius = 0x3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t power = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t gun = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x375C3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x375C490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2001CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x375C4B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x375C550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x1467260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2001CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x375C570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x375C630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x375CAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x375CF40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x375D3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2001CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x375D860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x375D880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x375D8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x375D940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2001CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x375DE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x375DE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x375E330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x375E350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x375E7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x375E850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x375ED00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x375ED20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x375F200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x375C3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x375F6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x375FB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x3760000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3760490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3760940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3760960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x3760E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x375D860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x375C570; // [AUTO] verified against the current metadata dump
	}

	namespace flame_turret {
		constexpr std::uintptr_t arc = 0x3B8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t triggerDuration = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t flameRange = 0x3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fuelPerSec = 0x3C8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t needsLiquidFuel = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x505A370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x505A390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x505A7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x505A960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x505A970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x505A990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x505A9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x505A9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x375D8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x505AAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x505AF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x505AF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x505AF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x505AF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x505AFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x505B3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x505B570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x505B7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x505B7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x505B7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x505B810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x505B9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x1467260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x505BDF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x505BE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x505C060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x505C4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x505C4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x505AF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x505C4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x505C510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x505C560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x505C700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x505C8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x505C910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x505C980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x505A970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x505CDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x505CDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x505CF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x505D3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x505D430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x505D820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x505D890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x505D8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x505AA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x505DA70; // [AUTO] verified against the current metadata dump
	}

	namespace auto_turret {
		constexpr std::uintptr_t bulletSpeed = 0x410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t sightRange = 0x500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t aimCone = 0x560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bulletDamage = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t aimDir = 0x4D8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t target = 0x4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gun_yaw = 0x4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gun_pitch = 0x4F8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t eyePos = 0x4C8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t muzzlePos = 0x4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t attachedWeapon = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t peekIndex = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t targetTrigger = 0x4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t numConsecutiveMisses = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2527190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2527260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2527290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2527B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2527B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2527C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2527C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x2527E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2528150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2528200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2528230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2528250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x2528260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2528330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x2528340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2528490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x25284A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x2528500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2528540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x25287B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x25287F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x2528AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0xEA0850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x2528B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2528B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2528BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2528C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x2528D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2528DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2528DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2528E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x2528F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2529010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2529030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2529110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x25293F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2529450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x2529480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2529500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2529D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x2529D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x252A010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x252A040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x252A070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x1705EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x252A0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x252A1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x252A1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x252A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x252A210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x252A2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x252A2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x252A340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x252A440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x252A490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x252A4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x252A550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x252A5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x252A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x252A6D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x252A740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x252AA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x252AA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x252AA60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x252AA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x252B070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x252B4B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x252A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x252B4B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x252B4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x252B530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x252B650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x252B6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0xDB20C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x252BAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x252BCF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x252BD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x252A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x252BD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x252C5C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x252C660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x252C670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x252C840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x252C970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x252C9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x252CA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x2528200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x252CA60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x252CA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x252CBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x252CC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x13279F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x252CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x252CF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x18B02C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x252CF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x252CFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x252D030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x2528490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x252D6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x252CA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x252D720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x252D770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x252DC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x252DC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x252DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x252E310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x252E370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x252E380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x252E3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x252E460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x252E490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x252E5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0xDA6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x252E620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x252EAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x2527C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x252EB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x252EC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x252EC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x252EE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x252A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x252EE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x252EF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x252EFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x252EFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x252F210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x252F2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x252F3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x252F420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x1325AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x252A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x252F460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x252FB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x252FF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x2530140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x2532620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x2532820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x2532BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x2532BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x2532C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0xA54960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x2532C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x2532C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x2532E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x2532F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x252A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x2532F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x2533270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x2533890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x25338D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x25338E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x252A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x2533910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x2534490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x25345A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x2534600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x2534620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x25346F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x2534790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x25347D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x2534840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x2534C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x2535100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x252E380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x2535120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x2535370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x2535950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x25287B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x2535C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x252B4B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x2535D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x25368D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x25368E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x1517920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x2536910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x2536AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x2536C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x25390E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x252A6D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x2539150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x2539A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x2539D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x2539D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x2539D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x2539E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x2539EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x253A020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x253A6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x253A710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x253A780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x253A8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x253A980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x2528330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x2529D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x2527C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x253AC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x253AC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x252BD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x252A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x253AC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x253AD40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x253AE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x253B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x253B190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x253B690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x1467AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x252F210; // [AUTO] verified against the current metadata dump
	}

	namespace sam_site {
		constexpr std::uintptr_t vehicleScanRadius = 0x414; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t missileScanRadius = 0x418; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t currentTarget = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t staticRespawn = 0x430; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3CDF4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3CDF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3CDF5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3CDF5C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x3CDF680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3CDF720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x3CDF760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3CDF820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x1321900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3CDF880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x3CE01F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x11ED210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x3CE0200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3CE0240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3CE0260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3CE02C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3CE02E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3CE0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3CE0360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3CE0810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x13213B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x3CE0880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3CE08C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3CE0DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3CE0DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3CE0F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3CE0F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3CE1960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3CE1B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x3CE1CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3CE2150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3CE2A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x3CE2A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3CE2E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3CE3780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3CE37D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3CE3820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3CE02C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x3CE4170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x3CE4B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x3CE4B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x3CE4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3CE4C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3CE1B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3CE4C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x3CE4CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3CDF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x3CE1B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0xF13BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x3CE4D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x3CE4D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3CE4D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x3CE4DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3CE4E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3CE4E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x3CE5060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x3CE5120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3CE51A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x3CE5240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x13279F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x11ED210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x3CE5BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x3CE5C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x3CE1B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x3CE1B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x3CE5CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x3CE0810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x3CE5CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x3CE5D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x3CE5DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x3CE5E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x3CE5E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x3CE5EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x3CE0260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x3CE5F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x3CE6460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x3CE4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x3CE6510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x3CE69C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x3CE6A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x3CE6C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x3CE6CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x3CE6D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x3CE6D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x3CE6E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x3CE6EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x3CE0260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x3CE6EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x3CE7390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x3CE73D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x3CE02C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x3CE7490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x3CE74D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x3CE7E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x3CE8760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x3CE90D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x3CE9570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x3CE9620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x3CEA140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x3CEA260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x3CEABB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x3CEAC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x3CEAC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x3CEB5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x3CEBF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x3CEC080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x3CEC570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x3CEC630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x3CEC670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x3CE0240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x3CEC730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x1325940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x3CEC7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x3CDF740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x3CED110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x3CED270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x3CDF740; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Vehicles & mounts
    // ------------------------------------------------------------------------
	namespace base_mountable {
		constexpr std::uintptr_t eyePositionOverride = 0x2E8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t canWieldItems = 0x30C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxMountDistance = 0x330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t mountAnchor = 0x318; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t isMobile = 0x3D1; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t pitchClamp = 0x2FC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t yawClamp = 0x304; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t rigidBody = 0x3C8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t mountTimeStatType = 0x3A8; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x266E7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x266E870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x266EE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x266EF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x266EF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x266F870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x266FB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x266FBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x266FF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x266FFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x266FFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x1062DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x26704B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x26704C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x2670630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x1DD5090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x26706A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x1DB4C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x26706F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x26706F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2670710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x26707D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2670810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2670820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x26708E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2670A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2670AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2670B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2670D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2670E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2670E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x26711A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2671210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x1AF8A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2671240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x2671670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x2671AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2671B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x2671C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x2671C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x2671C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x2671D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x2671EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x2672190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x2672320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x2672360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2672430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x26724F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x2672600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x2672640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x2672700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x2672840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x26728E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x2672920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x2672990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x26729A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x2672DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x2673410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x2672840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x26739A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x2673AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x26740B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x26743F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x26706F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x2674480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x2674790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x2674830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x2674B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x2674B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x2674B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x2674CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x2672840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x2674FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x2675030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x26750C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x2675170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0xEE48F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x2675390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x2675CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x2672840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x2676610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x2676930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x26770A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x26770B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x2677150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x26772F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x2677570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x26775E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x2677A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x2677D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x2677DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x26788A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x2021010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x26788F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x2678980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x2678C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x2673AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x2678D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x2678F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x2670E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x2679510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x26795A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x2679700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x2679740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x2679760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x26797C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x26797D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x26799A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x2679B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x2679FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x267A040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x267A070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x267A100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x267A140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x267A150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x267A1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x267A210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x1DD5200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x2674B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x267A410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x267A560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x1DD5200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x267A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x267A740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x267A750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x267AD60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x267ADE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x267B040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x267B6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x267B7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x267B8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x26706F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x26704B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x267BA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x267BB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x267BC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x267C250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x2674B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x267C2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x267C710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x267C820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x267CC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x267CD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x267CE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x267CEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x267D7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x267D8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x267D8E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x267DB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x267DC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x1062DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x267DCE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x267A560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x267A730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x267DDA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x267DF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x267E080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x267E090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x267E1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x267E2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x267E780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x267E910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x267EF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x2674B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x267EFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x267F060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x267F120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x267F460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x267F470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x267F5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x267F7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x267F7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x1DD5350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x267FC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x2680510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x2680600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x2680AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x11E3A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x2680B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x2680E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x26788F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x2680E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x2681450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x2681500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x2681570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x26815A0; // [AUTO] verified against the current metadata dump
	}

	namespace base_vehicle {
		constexpr std::uintptr_t mountPoints = 0x3F8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t seatClip = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t maxSpeed = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3BA2830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3BA2860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3BA2890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3BA2910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3BA2930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3BA2950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x3BA2C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3BA3120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3BA3150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x3BA3170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3BA3360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x3BA3440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x3AC56B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x3BA3460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3BA35A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3BA3620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x18B02C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3BA36E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3BA3BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x3BA3BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3BA3C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3BA3D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3BA3EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3BA3F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0xC8D1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3BA3F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3BA3FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3BA40B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3BA4110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x3BA4170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3BA4260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3BA42A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3BA42B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x3BA4590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x3BA4610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3BA47F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3BA48A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x3BA48C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3BA4BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3BA4E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3BA4E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3BA4F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3BA4FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3BA4FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x3BA5080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x3BA50B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x3BA51E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3BA52D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3BA52F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3BA5340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x3BA55B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3BA5670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x3BA5690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x3BA57E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x3BA5A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3BA5A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x3BA5A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3BA5B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3BA5C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3BA5D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x3BA5ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x2674B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x3BA5340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x3BA5F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x3BA6000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x3BA6050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x3BA6530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x3BA6550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x3BA6570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x3BA6720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x3BA48A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x3BA6770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x3BA6860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x3BA6D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x3BA6D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x3BA6DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x3BA6E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x3BA6E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x3BA6EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x3BA6F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x3BA6F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x3BA6FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x3BA4610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x3BA6FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x3BA7040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x3BA7530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x3BA7550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x3BA7610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x3BA7630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x3BA7650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x3BA7710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x3BA77C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x3BA7820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x3BA7850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x3BA7870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x3BA79A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x3BA7AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x3BA7B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x3BA7FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x3AC56B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x3BA80E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x3BA8230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x3BA8260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x3BA8350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x3BA83B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x3BA8430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x3BA8610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x3BA88F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x3BA8920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x3BA8940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x267F7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x3BA8B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x3BA8BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x3BA8BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x3BA8C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x2674B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x3BA8C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x3BA35A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x3BA8CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x3BA8D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x100A540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x3BA8E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x3BA8F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x3BA8F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x3BA9200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x3BA9280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x3BA9490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x3BA9770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x3BA9850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x3BA9920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x3BA99E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x3BA7650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x3BA9A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x3BA9B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x3BA9B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x3BA6720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x3BA9BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x3BA9BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x3BA9C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x3BA9CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x3BA9CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x3BA3BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x3BA9CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x3BA9EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x3BA9F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x3BA9FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x3BA4610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x3BAA0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x30440B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x3BA4BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x3BAA0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x3BAA0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x3BAA0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x3BAA150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x3BAA200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x3BAA340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x3BAA550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x3BAA600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x3BAA690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x3BAA7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x3BAA910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x3BAA970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x3BAAA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x3BAAAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x3BAAF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x3BAB010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x3BAB0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x3BAB110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x3BAB130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x3BAB1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x3BAB210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x3BAB230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x3BAB360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x3BAA970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x3BAB370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x3BAB4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x3BAB590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x3BAB610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x3BAA970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x3BAB7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x3BA7650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x3BABA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x3BABB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x3BABC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x3BABCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x3BABD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x3BABD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x3BABD50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x3BABDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x3BABDF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x3BA5340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x3BABE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x3BABEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x3BABEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x3BABF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x3BA6D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x3BABF40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x3BAC000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x3BAC150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x3BA3F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x3BAC1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x3BAC250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x3BAC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x3BAC7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x3BAC800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x3BAC820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x3BAC840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x3BAC870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x3BA5710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x3BA4610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x3BAAA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x3BAC890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x3BAC940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x3BABB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x3BAC960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x3BAC9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x3BACBC0; // [AUTO] verified against the current metadata dump
	}

	namespace base_helicopter {
		constexpr std::uintptr_t engineThrustMax = 0x438; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxCratesToSpawn = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2D3AC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2D3ACE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2D3AD60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2D3ADD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2D3ADF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2D3AE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2D3AE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x2D3AE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2D3AEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2D3B450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2D3B480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x2D3B540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2D3B610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x2D3B680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x2D3B6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x2D3B760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2D3BD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2D3BD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x2D3C400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2D3CA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2D3CA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2D3CAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x2D3D0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2D3D5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2D3D650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2D3D670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2D3D690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2D3D6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2D3D6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x2D3D740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x2D3DD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2D3E300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x2D3E900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2D3E9C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x2D3EEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x2D3F3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2D3F470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x2D3F4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x2D3F5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x2D3F5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x2D3F5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x2D3F620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x2D3F650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x2D3F720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x2D3FC20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x2D40110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x2D401D0; // [AUTO] verified against the current metadata dump
	}

	namespace minicopter {
		constexpr std::uintptr_t maxRotorSpeed = 0x4E8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t motorForceConstant = 0x538; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t liftFraction = 0x488; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t torqueScale = 0x43C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fuelPerSec = 0x560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t pilotSeatIndex = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t fuelStorageID = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t engineController = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x5D5CF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x5D5D280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x5D5D2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x5D5D350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x5D5D3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x5D5D470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x5D5D500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x5D5D590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x5D5D610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x5D5D630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x5D5D690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x5D5D9D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x5D5DA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x5D5DA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x5D5DAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x5D5DE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x5D5DEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x5D5DEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x5D5DF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x5D5E010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x5D5E350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x5D5E3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x5D5E410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x5D5E440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x5D5E780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x5D5E8E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x5D5E940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x5D5EC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x5D5EFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x5D5F2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x5D5F330; // [AUTO] verified against the current metadata dump
	}

	namespace scrap_transport_helicopter {
		constexpr std::uintptr_t fuelPerSec = 0x560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t pilotSeatIndex = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x4CB4F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4CB4FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x4CB5030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4CB50B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4CB5BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4CB6670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4CB6700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x4CB6720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4CB6E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4CB7500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4CB75F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4CB7630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4CB6700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4CB8110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x4CB8190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4CB8240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4CB82D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4CB6700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4CB8480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4CB8510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x4CB8590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4CB88B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4CB8F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4CB8FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4CB9260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4CB9400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x4CB9A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4CB9D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x4CBA370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4CBA430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4CBA760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4CBA910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x4CBABB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x4CBB640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4CBBC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x4CB5030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4CBC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4CBC390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4CBC420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4CBC460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4CBC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4CBC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x4CBC520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4CBC5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4CBC6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x4CBC6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4CBC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4CBC7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4CBC880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4CBD1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4CBD1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4CBD230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4CBDC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4CBDD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4CB5030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4CBE7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4CBE960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x4CBE9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x4CBEA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4CBEAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4CBECA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x4CB5030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4CBF310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4CBF480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4CBF760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x4CBF830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4CB8190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4CBF8E0; // [AUTO] verified against the current metadata dump
	}

	namespace base_boat {
		constexpr std::uintptr_t engineThrust = 0x438; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t steeringScale = 0x43C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gasPedal = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t steering = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t buoyancy = 0x450; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3FCAB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3FCAB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3FCABE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3FCAC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x3E126C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3FCAD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3FCB200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x3FCAB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3FCB230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3DF97C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x3FCB2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3FCB2D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x3FCB370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x3FCB3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x3FCB490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3FCB550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3DF97C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3FCB560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3FCB600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3FCB6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x3FCB730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3FCB7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3FCB840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3FCB900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3FCBDF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x3FCC2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3FCC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3FCC800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3FCC8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3DF94B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x3FCC930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3FCC9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3FCC9D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3FCAB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x3FCCEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x3FCCF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3FCCF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3FCCF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x3FCABE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x3FCCFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3DF7FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3FCD0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3DF7FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3FCD140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3FCD150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3FCAB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x3FCD1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x18E8400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x3FCD1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x3FCD200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3FCD250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2D3B6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3FCABE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x3FCD280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3FCD300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x3FCAB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x3FCD310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x3FCD370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x3FCD3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3FCD3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x3DF7FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3FCD400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3FCD4C0; // [AUTO] verified against the current metadata dump
	}

	namespace motor_rowboat {
		constexpr std::uintptr_t fuelPerSec = 0x550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fuelStoragePrefab = 0x548; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t motorForceConstant = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x423B260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x423B400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x423B530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x423B670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x423B760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x423B7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x423BD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x423BF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x423BF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x423C0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x423C190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x423D000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x423D150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x423D190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x423D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x423D450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x423D620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x423D680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x423D6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x423D770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x423D820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x423DB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x423DB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x423DC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x423DEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x423DF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x423DF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x423DFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x423E000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x423E100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x423E3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x423E430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x423EB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x423EE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x423EFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x423F2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x423F320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x423F360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x423F3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x423F6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x423F7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x423F8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x423F930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x423F960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x423F9C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x423FB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x423FB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x423FC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4240610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4240670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x42407B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x42412F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4241790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4242380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4242D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4242EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4242FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4243020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4243730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x20223D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4244270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4244560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4244850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4244950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x42449C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x423DB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4244B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4245160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x4245240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4245E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4245ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4245FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x42461B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4246280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x4246340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x4246700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x42470E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x42479F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x145CF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x42484F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x4248A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x4248AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x4248BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x4248C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x4248D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x4248D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x4249320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x4249A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x424A530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x424A590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x424A5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x424A650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x424A740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x424A910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x424A930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x424AAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x424AB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x424ACB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x424AD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x424B350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x424B470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x424B4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x424B5C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x424B740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x424B8E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x424BAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x424C600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x424C7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x424C880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x424CA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x424CA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x424CA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x424CBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x424CD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x424CE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x424CE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x424CF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x145CF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x424D040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x424D110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x424D150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x424D1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x424D2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x424DD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x424DF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x424DFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x424DFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x424E010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x424E720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x424E890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x424E9D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x424ED30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x1592B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x424ED90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x1592B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x424EDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x424EEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x424F4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x424F580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x423DF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x424FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x424FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x4250040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x42501A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x4250D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x4250E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x4250F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x42510E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x42512B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x42515A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x4240610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x42515E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x4251690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x4251770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x4251830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x4251930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x42519F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x4251DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x202DA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x4252990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x4252A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x4252B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x4252BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x20223D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x4252CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x4252E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x4252F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x4253010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x42531D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x20223D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x4253AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x4253C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x4253CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x42542F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x4255050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x4255150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x4255190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x1592B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x4255330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x4255590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x4255680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x4245ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x42563F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x4256460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x4256660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x42573B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x4257E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x423DB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x4257EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x20241D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x4258080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x42580F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x42586D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x4258C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x4258C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x4258C80; // [AUTO] verified against the current metadata dump
	}

	namespace rhib {
		constexpr std::uintptr_t fuelPerSec = 0x550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t motorForceConstant = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x67056B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x67056D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x6705B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x6705B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x11E0780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x6705C10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x6705D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x6705E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x11E0780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x6705EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x6706570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x67065B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x67065F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x6706660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x6706B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x39E1410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x6706C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x6706D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x67073F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x67074B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x6707570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x6707A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x6707B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x6707B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x6707B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x67080E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x6708110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x6708220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x6708860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x6708970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x6708A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x6708AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x6709140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x146D290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x6709780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x6709800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x6709CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x6709D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x6709DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x670A260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x670A2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x670A3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x670A400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x670A4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x670A960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x1C65CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x670AED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x11E0560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x670AFE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x670B080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x670B6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x670B720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x670B7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x670B880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x670B8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x670BA00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x670BA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x670BBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x670BBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x670BC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x11E0780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x670C090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x670C150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x670C290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x65FC310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x670C3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x670C440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x670C580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x670C6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x670C710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x670CCF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x670CD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x670D3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x670D3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x67065F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x670D500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x670D9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x670DA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x670DAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x39E1410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x39E1410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x67065F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x670DB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x670E070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x5019D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x670E510; // [AUTO] verified against the current metadata dump
	}

	namespace tugboat {
		constexpr std::uintptr_t engineThrust = 0x438; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t waterClipping = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t engineStarted = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0xFFA900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0xFFA920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0xFFAA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0xFFAA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0xFFAAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xFFAAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0xFFADA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0xFFAE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0xFFAE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0xFFAE60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0xFFB300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0xFFB330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0xFFB450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xFFB580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xFFB5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0xFFB620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0xFFB7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0xFFB830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0xFFBC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0xFFC020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0xFFC290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0xFFC320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0xFFC3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0xFFC490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0xFFC720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0xFFC7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0xFFAAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0xFFCAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0xFFCAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0xFFCD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0xFFCDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0xFFD020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0xFFD0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0xFFD120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0xFFD3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0xFFD420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0xFFD460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0xFFD4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0xFFD4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0xFFD990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0xFFDA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0xFFDB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xFFDD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0xFFDD60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0xFFDDA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0xFFDE60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0xFFE0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0xFFA900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0xFFE150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0xFFE400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0xFFE450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0xFFE910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0xFFE950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0xFFEE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0xFFEEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0xFFEEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0xFFEF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0xFFEF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0xFFEF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0xFFF150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0xFFF160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0xFFADA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0xFFF280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0xFFF330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0xFFF610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0xFFF630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0xFFF650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0xFFB580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0xFFF670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0xFFF6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0xFFF970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0xFFFA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0xFFB580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0xFFFB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0xFFFC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0xFFFD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0xFFFE30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x10000C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x1000360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x1000420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x10008D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x1000930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x1000DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x10010A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x1001180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x10011A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x10012C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x1001300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x1001320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x1001660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x10016A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x1001B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x1001DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x1002090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x1002180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x10021E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x1002440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x1002480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x1002530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x1002540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x1002550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x1002670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x1002930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x1002960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x1002980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x1002AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0xFFB580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x1002AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0xFFADA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x1002B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x1002C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0xFFEEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x1002E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0xFFDD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x1002EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x1002FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x1003020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x1003270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x1003280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x10032C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x1003300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x10035C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0xFFA900; // [AUTO] verified against the current metadata dump
	}

	namespace kayak {
		constexpr std::uintptr_t oarForce = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t oarPaddleStroke = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x145CF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4C94C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x4C94CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4C94D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4C94E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4C95000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x4C954A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4C95560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x4C95630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4C956F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4C957E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4C95C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4C95630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4C95DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x4C95E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4C95E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x4C95F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4C954A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4C96180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4C96280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4C96490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4C96550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x4C966C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4C96B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4C96BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4C971C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4C972A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x4C973D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4C97510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4C975F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x4C97730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4C977B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x4C97A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4C97B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4C97BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4C97CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x4C97CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x4C97D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4C97DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x4C97E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4C98120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4C98260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4C98330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4C95E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4C98350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4C98440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x4C984A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x4C98600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4C98680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4C987C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4C98880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x4C98A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4C98C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4C98CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4C98DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4C98E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4C973D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4C98EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4C99000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4C94CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4C990F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4C99230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4C99440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4C99650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4C998E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x4C99A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x4C9A100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4C98260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4C9A1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x4C9A410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4C9A640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4C9ADB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4C9AF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x4C9B100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4C9B5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4C9B5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x4C9B650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x4C9B6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x4C98E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x4C9B770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x4C9B960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x4C9C020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x4C9C6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x4C9C880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x4C9CD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x4C98E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x4C9CFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x4C9D140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x4C9D330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x4C9D540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x4C9D570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x4C9DA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x4C9DAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x4C9DB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x4C95DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x4C9DBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x4C98E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x4C97A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x4C9DDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x4C9DE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x4C9DF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x4C9E020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x4C9E250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x4C9E8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x4C9E990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x4C9EBA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x4C9EC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x4C9ED20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x4C9F400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x4C98E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x4C9F8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x4C9FB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x4CA0330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x4CA03F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x4CA0430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x4CA0620; // [AUTO] verified against the current metadata dump
	}

	namespace submarine_duo {
		constexpr std::uintptr_t depthChangeSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t buoyancy = 0x468; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t oxygenMinutes = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x38F7560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x38F77E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x38F7CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x38F7D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x38F7DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x38F7DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x38F7E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x38F7E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x38F8340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x38F83A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x38F8450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x38F84F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x38F90C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x38F9120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x38F9240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x38F9D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x38F9D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x38FA020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x38FA530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x38FAA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x38FAF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x38FAFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x38FB070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x38FB180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x38FB1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x38FB750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x38FB800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x38FBD50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x38FBDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x38FC010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x38FC060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x38FC560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x38FCAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x38FCAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x38FCB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x38FD600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x38FE040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x38FE0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x38FE180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x38FE680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x38FE7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x38FE900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x38FEA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x38FEF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x38FF150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x38FF1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x38FB750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x38FFC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x38FFD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x39002D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3900500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x39005B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x39006F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x39007A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3900830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x3900950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x3900C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x3900CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x39011B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3901B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x3901B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3901DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3901E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x3901EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x38FCAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3901F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x3902480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x3902530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x3902780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x38F7CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x39027C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x3902810; // [AUTO] verified against the current metadata dump
	}

	namespace snowmobile {
		constexpr std::uintptr_t engineKW = 0x550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t badTerrainSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t offTopicSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t brakeForce = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x4B0A780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4B0AF80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x4B0AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4B0AFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4B0B080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4B0B0E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x4B0B0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x4B0B130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4B0B1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4B0B1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4B0B2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4B0B2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4B0B3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4B0B470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x11DFBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4B0B560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4B0B590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4B0B5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4B0B5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4B0B900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x4B0B970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x10E09F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4B0B9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4B0BA80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4B0BB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x4B0BB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4B0BCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4B0BCF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x4B0BD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x4B0BDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4B0BDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4B0BE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4B0C630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x4B0C700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x38C64C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4B0CA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x11DFBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4B0CB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4B0CB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4B0CBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4B0CC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4B0CC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2015A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4B0CC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4B0CD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4B0B5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x4B0CE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4B0D160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4B0D170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4B0D190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4B0B1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4B0D430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x195FB00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4B0D440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4B0E160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4B0E1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4B0E9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4B0EA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4B0EA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x38C64C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x195EDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x4B0EBC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4B0EC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4B0EC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x4B0EDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x11DFCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4B0EE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4B0AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4B0EF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4B0F050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x4B0F070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x4B0F0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x4B0F190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x4B0F200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x4B0F2E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x4B0F310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x4B0F3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x3E03690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x4B0F460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x4B0F4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x4B0F7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x4B0F9C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x4B0F9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x4B0FA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x4B0FA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x4B0FAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x4B0FB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x4B107F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x4B10820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x4B0D430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x4B109C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x4B0AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x4B10B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x4B10BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x4B11710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x4B117C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x4B0CB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x4B11890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x4B118C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x4B0B2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x4B118E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x4B125E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x4B126C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x4B12700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x4B12710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x4B12910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x4B12B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x4B12B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x3E03690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x4B12B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x4B12B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x38C64C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x4B12C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x4B12CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x4B12D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x4B12E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x4B12EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x4B131D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x4B12CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x4B132B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x195EDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x4B13550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x4B0BDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x4B13630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x4B14130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x4B14150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x4B14240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x4B148E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x4B149E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x4B14AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x4B14DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x4B14DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x4B151D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x4B15200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x4B15230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x4B15430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x4B154E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x4B0B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x4B0B080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x4B154F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x4B0B1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x4B15510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x4B15D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x4B15D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x4B15E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x4B15F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x4B15F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x4B0AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x4B16250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x4B16280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x4B17000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x4B17090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x4B17160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x4B17360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x4B0FAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x4B17410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x4B174A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x4B17580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x4B17660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x3E03690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x4B0CC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x4B18140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x4B18170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x4B18360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x238CB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x4B12B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x4B18390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x4B18450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x4B18470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x26F63A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x4B19170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x4B19190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x4B191A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x11DFCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x4B0B0F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x4B193D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x4B19400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x4B19460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x4B19D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x4B19D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x4B19E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x4B19E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x4B1A000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x195EDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x4B154E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x4B1A0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x11DFFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x4B0B1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x4B1A2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x4B1A380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x4B0B1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x4B1A390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x195EDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x4B1A480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x4B1A670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x4B1A680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x4B0AF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x4B1A850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x4B1A8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x18E14D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x3DFEB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x4B1A990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x4B1A9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x4B1A9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x4B1AAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x4B12700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x4B1AAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x4B0F9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x4B1AB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x4B0D430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x4B1AB70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x4B1AB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x4B1ABC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x4B1ABF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x4B1ACB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x4B0D160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x4B1B040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x4B1B530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x4B1C030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x4B1C040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x238CB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x4B1C130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x4B1C3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x4B1C400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x4B1C470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x4B1C4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x4B1C500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x4B1C530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x4B0B5D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x4B1C550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x11DF7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x4B1C5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x4B1C620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x4B1C690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x4B1C6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x4B1C6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x4B1C900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x4B1CB00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x4B1CC20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x4B1CC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x4B1CCE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x195FB00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x195EDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x238CB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x11DFBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x4B1CD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x4B1CD40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x195EDB0; // [AUTO] verified against the current metadata dump
	}

	namespace ridable_horse {
		constexpr std::uintptr_t currentSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t desiredRotation = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currentStamina = 0x67C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxStamina = 0x684; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t staminaCoreLossRatio = 0x688; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t runSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t walkSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t trotSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t roadSpeedBonus = 0x5EC; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t obstacleDetectionRadius = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currentRunState = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t desiredSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t turnSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t staminaSeconds = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t caloriesToDecaySeconds = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x62FE820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x62FECC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x62FECF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x62FEE60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x62FF020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x62FF030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x62FF090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x62FF2D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x480ADC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x11957F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x62FF900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x62FFAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x62FFC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x62FFCA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x62FFD40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x62FFD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x62FFF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4B0D160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x62FFFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x62FFFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x19653E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4809940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x6300090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x2015A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4C27620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x19653E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x63000C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x6300130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x6300160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x6300360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x6300550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x195DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x6300930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x6300950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x6300960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x6300970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x63009F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x6300A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2021D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x6300E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x19653E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x6300E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x6300EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x6300F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x6300F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x6300F90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4C12CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x195FB60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3BA5080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x6300E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x6300FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x63011F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x6301220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x6301280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x63012C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x6301570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x6301750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x38C6470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x6301780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x63018D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x6301AA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x6301C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x6301E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x6302230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x63022B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x63025C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x63027F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x39E1410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x6302850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x6302890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x63028B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x195DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x6302930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x6302B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x6302C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x6303160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x6303170; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x4C208F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x6303430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x6303490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x6303510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x6303520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x6303A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x6303AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x6303AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x6303B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x6303B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x6303D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x4809940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x6303F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x63045B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x63045C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x6303AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x63046F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x6304770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x63049E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x27A32E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x6305010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x6300950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x6305050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0xEC0DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x63050B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x6305110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x63051E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x6305220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x6305450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x6305650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x63056D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x6305730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x6305980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x6305B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x6305BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x2F0E810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x6305DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x63062C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x6306490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x63064D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x6308600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x22ED680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x6308630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x6308640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x4C14FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x6308850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x4594560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x6308860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x6308870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x6308910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x6308940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x2EFEE90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x2F3DC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x63089A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x63089E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x2F12FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x6308A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x6308A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x6308BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x6308BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x6308C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x6308CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x6308CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x6308E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x63092D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x6309750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x63098E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x6309AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x630BA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x62FF020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x630BA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x630BA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x195DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x63000C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x630BB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x630BB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x630BB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0xDB1C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x630BBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x630BBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x630BC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x630BCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x630C300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x195DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x630C430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x6302850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x630C4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x1C66530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x630C5C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x630C620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x630C690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x630C6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x630C780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x4C1F0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x630C970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x630CD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x630EEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x630F020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x630F060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x630F1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x630F2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x630F2D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x630F3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x630F760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x630F820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x630F880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0xEBF040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x630F8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x630F9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x630FAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x4C208F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x630FBA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x630FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x630FED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x6310050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x6310300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x6310530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x6310710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x480ADC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x63000C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x6310820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x195DC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x6310D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x63000C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x6310D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x15809B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x6310E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0xEC1850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x2F238D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x6310E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x6310F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x6311080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x63110C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x267F7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x6311160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x63112A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x6311390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x6311490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x63115E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x3E062F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x6311770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x6311990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x63119B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x6311A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x6311A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x1576CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x6311B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x6311BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x6311CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x27A32E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x6311D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x6311D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x6311ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x2A69CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x6311F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x4C14FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x6308850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x19653E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x6311FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x4594560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0xDB1C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x480B840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x6311FD0; // [AUTO] verified against the current metadata dump
	}

	namespace mlrs {
		constexpr std::uintptr_t rocketSpeed = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t targetAreaRadius = 0x46C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t firingDelay = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t rocketDamageRadius = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t rocketBaseHealth = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4E4FA20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4E4FA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4E4FAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x4E4FAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4E4FAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4E4FBF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x1812160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4E4FD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x22C59E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x4E4FDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3E12460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x4E50050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4E50060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x1FF8E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4E50330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4E50360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4E503E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x4E503E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4E503F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4E50460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4E50480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4C28800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3E03670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4E50540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x22C59E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4E505E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x4E50600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4E506D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4E50700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4E50820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2F36D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4C28800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x4E508D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4E50920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4E50AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4E50B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4E50B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4E50C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x4E50C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4E50C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4E50E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x4E50F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4E50F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4E50F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4E50F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4E51000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4E51050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4E51090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4E51140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x2A735B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4E4FAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4E51430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4E51460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x2EFAFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x4E50AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x4E50050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x4E515B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4591310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x3E01D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x4E51A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x4E51AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x4E51B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x4E51B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4E51C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x4E51CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x4E51CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x4E51B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x1812160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x4E51EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x2F1FB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x4E51F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x4E52010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x4E52090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x4E52190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x22CFE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x4E52240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x4E52270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x4E52300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x4E523F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x4E524A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x4E524C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x3E01D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x4E52810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x458D0C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x4E52860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x4E52910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x4E52AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x4E50050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x4E52BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x4E52BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x4E52EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x4E508D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x4E52F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x11DFBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x4C28800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x4E531F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x4E4FAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x4E532D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x4E51090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x4E53300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x4E53360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x4E535A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x2A735B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x4E50C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x4E53610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x4C28800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x4E537B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x4E50F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x4E538D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x4E53980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x4E503E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x4E539A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x4E53A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x4E53AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x4E53B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x4E53D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x4E53E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x4E50050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x4E54440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x4E54F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x4E50050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x4E54F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x4E54F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x4E54FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x4E503E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x4E50C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x22CFE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x4E51A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x1FF8E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x28085E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x4E54FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x2688A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x4E550B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x4E55120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x4E503E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x4E53AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x4E55140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x4E524A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x4E55400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x4E554B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x4E558E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x4E55920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x4E559C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x4591310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x1812160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x4E52AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x4E559E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x4E55A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x2380110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x4E55AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x4E55B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x4E55BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x4E55BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x22E8250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x2F06F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x4E55BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x4E55CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x4E55E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x4E55EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x3E01D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x4E55F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x1C6E800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x4E55FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x4E56000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x22C59E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x4E56030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x4E56080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x3E12460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x4E560C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x3E0EED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x4E561D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x4E564A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x1FF8E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x4E56570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x43B8140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x4E56650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x4E524A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x4E50AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x4E566C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x4E56B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x4E56C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x4E56E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x4E56E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x4E50C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x3E03670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x2380110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x4E56F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x4E56F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x4E56F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x4E50C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x4E57010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x4E57050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x4E57090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x4E570C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x4E570E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x4E572A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x4E57360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x4E573C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x1812160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x4E57410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x4E50F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x4E574C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x4E57510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x4E57560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x4E57570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x4E4FDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x4E58AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x4E58B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x4E58BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x4E58C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x4E58C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x4E58CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x4E58D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x4591310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x4E58E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x4E58E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x4E58EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x4E59010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x22C59E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x22CFE10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x4E590E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x4E59140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x4E5A7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x2380110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x4E5A7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x4E5A7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x4E5A8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x4E5A8F0; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // AI entities & damage
    // ------------------------------------------------------------------------
	namespace bradley_apc {
		constexpr std::uintptr_t viewDistance = 0x40C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t searchRange = 0x410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bulletDamage = 0x434; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t mainGunTarget = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t gunYaw = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t gunPitch = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t throttle = 0x48C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t maxCratesToSpawn = 0x588; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t patrolPath = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t leftTurret = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t topTurret = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t coaxGun = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t currentPath = 0x3C8; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t currentPathIndex = 0x3D0; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2516DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2516F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2517100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2517120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2518130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2518180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2518830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2518980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2519040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x25191E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2519680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2519780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2519F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x251A0C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x251A850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x251AFC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x251BF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x251C120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x251C140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x251C290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x251D280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x251D6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x251D880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x251E840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x251E860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x251EAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x251F190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x251F910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x251FAE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x251FF70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2520140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x25202D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x25203D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2521380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2521510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x25216E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2521880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x2521D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x25223E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2522A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x2522BE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2522DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2523250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2523410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x2523AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x2523EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x2523FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x25247A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x2524970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x2524E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x2524E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x2524FC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x25250C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x2525250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x25258A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x2525F60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x2526060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x25261F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x25266A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x2526920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x2526970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x2526B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2526FD0; // [AUTO] verified against the current metadata dump
	}

	namespace patrol_helicopter {
		constexpr std::uintptr_t bulletSpeed = 0x394; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bulletDamage = 0x398; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t engineSpeed = 0x434; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t spotlightTarget = 0x428; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t leftGun = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t rightGun = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t maxCratesToSpawn = 0x390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t numRockets = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t rocketDamageRadius = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3800A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3801C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x3802020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x3802D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3802F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x3803020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x38031F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x38039E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x38039F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3803D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3803E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3803F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x3803F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0xEC1850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3803F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x225D590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3804280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x11957F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3804650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0xFA7840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3804740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0xEBD3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3804910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3804980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2532C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3804CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3804E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3804EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3805380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3805B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x3805B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x3806020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3806110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3806120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x38062F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x38066A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x38066B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x38067A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x3806880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x3802F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x3806A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x3806C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x3806CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0xEC2620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x3806E80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x3807070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x3807120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x3807130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x38075D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x38077C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x38079B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x3807B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x3807D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x3808500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x38086D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x38087C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x38095A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x3809770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x3809940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x3809B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x3809B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x3809CB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x3809D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x3809DF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x3809EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0xEBE9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x380ACA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x380AE90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x380AF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x380B060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x380B250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x380B6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x380B8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0xEC0DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x380C070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x380C120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x380C920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x380CAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x38066B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x380CD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x380CE30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x380CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x380D2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x380D680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x380D6D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x380D7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x3803F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x380DFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x3803F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x380E000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x380ED20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x380EDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0xFA7840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0xEBD920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x38046A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x380EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x380EFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x380F0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x380F150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x380F1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0xFA4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0xEBD3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x380F660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x380F710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x3803010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0xFA4BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x380F940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x380FB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x380FC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x380FC50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x3810480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xEBD920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x3810530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x380F150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x3810720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0xEC2620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x38107D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x3810C70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x3810DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0xFA7840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x3810E40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x3811180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x3811570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x3811930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x3812130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x3800A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x3802D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0xEC19B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x3812220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x3802F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x3812500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x38126F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x3803F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x38095A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x38128E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x3804CC0; // [AUTO] verified against the current metadata dump
	}

	namespace damage_properties {
		constexpr std::uintptr_t fallback = 0x18; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bones = 0x20; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2A307E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2A308F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x2A30970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x2A309F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x2A30A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2A30970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2A30AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2A30B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2A30BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x94C980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2A30C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x2A30D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2A30DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2A30E50; // [AUTO] verified against the current metadata dump
	}

	namespace damage_type_entry {
		constexpr std::uintptr_t type = 0x10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t amount = 0x14; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x863580; // [AUTO] verified against the current metadata dump
	}

	namespace server_projectile {
		constexpr std::uintptr_t initialVelocity = 0x28; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t drag = 0x34; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t gravityModifier = 0x38; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t speed = 0x3C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t scanRange = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t radius = 0x5C; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x41EE010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x30ABE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x41EE110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x41EE240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x41EE330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x41EE430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x41EE540; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // World resources
    // ------------------------------------------------------------------------
	namespace resource_entity {
		constexpr std::uintptr_t startHealth = 0x208; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x64B56E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x64B5740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x64B57A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x64B5800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x10E09F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x64B5810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x64B5970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x64B59D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x64B5B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xD9D250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x64B5BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x64B5D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x64B5D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x64B5D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x64B5D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x64B5D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x64B56E0; // [AUTO] verified against the current metadata dump
	}

	namespace ore_resource_entity {
		constexpr std::uintptr_t bonusPrefab = 0x250; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t bonusAmount = 0x0; // [PENDING] member not resolved in the current dump
		constexpr std::uintptr_t useHotspotMinigame = 0x268; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x4BBFAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x4BBFF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x4BBFFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x4BC0010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x4BC01D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4BC0680; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x92F6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4BC0AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x4BC0CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4BC0E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4BC12E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x4BC1340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4BC1490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4BC16A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x875810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4BC1880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x4BC1D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x4BC1F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4BC2130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4BC25D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x92F2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4BC2630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x92EEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4BC29E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x4BC2DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4BC2F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4BC30E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x4BC1340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4BC32D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4BC3490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x4BC3610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x4BC37D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4BC39D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4BC3A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x4BBFFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x9469A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x4BC3A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x4BC3E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x4BC1340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4BBFFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4BC3FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4BC4480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x92EEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x4BBFFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4BC4920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x4BC3E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x4BC4AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4BC4CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4BC4D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4BC4D80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0xD7FE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4BC4DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4BC1340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4BC5280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4BC52C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x4BC52F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x92EFF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x4BC54C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4BC5690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x4BC56F0; // [AUTO] verified against the current metadata dump
	}

	namespace tree_entity {
		constexpr std::uintptr_t fallOnDied = 0x220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t hasBonusGame = 0x2D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t burnTime = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x61B4390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x61B45A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x61B50E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x61B5430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x61B5460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x61B6140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x61B65F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x61B69C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x61B7690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x61B76C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x61B76F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x61B7BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x61B8720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x61B93F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x61B9420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x61B94B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x61B76C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x61B9550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x61B9950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x61B9A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x61B9DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x61BA1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x61BA5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x61BAA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x61BACF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x61BAD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x61BB870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x61BBB10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x61BBFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x61BC1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x61BC1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x61BCC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x61BD980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x61BE500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x61B76C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x61BE870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x61BF3F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x61BF5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x61BF9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x10E09F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x61C0550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x61B93F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x61C10E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x61C1280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x61C1290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x61C1740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x61C17E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x61C1980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x61C2500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x61C2530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x61C25D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x61C2910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x61C3490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x61C3630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x61C3660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x61C3870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x61C4590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x61C4A10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x61C4B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x61C4B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x61C4EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x61C5350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x61C55F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x61C62C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x61C6E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x61C6E50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x61C7950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x61C7AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x61C7B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x61C7CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x61C87A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x61C8950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x61BB870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x61C8AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x61C8ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x61C8F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x61C9340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x61C9550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x61CA0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x61CA550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x61CB060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x61CBBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x61CBC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x61CBF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x61CC260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x61CC4E0; // [AUTO] verified against the current metadata dump
	}

	namespace collectible_entity {
		constexpr std::uintptr_t itemList = 0x210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t itemCount = 0x0; // [PENDING] member not resolved in the current dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3F9AE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x3F9B280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x3F9B380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x3F9B440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x3F9B8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x3F9B8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x3F9B920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x3F9B950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x3F9B980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x3F9BE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x3F9BE30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x3F9BF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x3F9BF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x3F9C020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x3F9C020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x3F9C100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x3F9C1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x3F9C2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x3F9C360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x3F9C440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x3F9C8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x3F9CD40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x3F9CD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x3F9CDA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x3F9CE60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x3F9CF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x3F9CF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x3F9D050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x3F9D070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x3F9D0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x3F9D0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x3F9D1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x3F9D200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x3F9D2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x3F9D3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x3F9D3D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x3F9D400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x3F9D4E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x3F9D960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x3F9DDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x3F9C100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x3F9DEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x3F9C020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x3F9DF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x3F9DF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x3F9E410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x3F9E4D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x3F9CD40; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Item modifiers
    // ------------------------------------------------------------------------
	namespace item_mod_entity {
		constexpr std::uintptr_t entityPrefab = 0x30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t defaultBoneToParent = 0x38; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x665A3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x665A6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x665A750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x665A830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x665AB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x665AC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x665AD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x665ADF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x665B110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x665B1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x665B510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x665B5F0; // [AUTO] verified against the current metadata dump
	}

	namespace item_mod_burnable {
		constexpr std::uintptr_t fuelAmount = 0x30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t byproductItem = 0x38; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t byproductAmount = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t byproductChance = 0x44; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x1E0E340; // [AUTO] verified against the current metadata dump
	}

	namespace item_mod_wearable {
		constexpr std::uintptr_t protectionProperties = 0x40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t armorProperties = 0x48; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t accuracyBonus = 0x64; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t eggVision = 0x6C; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t weight = 0x74; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x51CB4C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x51CB520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x51CB550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x51CB5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x51CB6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x51CB7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x51CB820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x51CB880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x51CB890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x51CBD60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x51CC070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x51CC240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x51CC450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x51CC5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x51CC6B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x51CC950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x51CCE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x51CB550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x51CCE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x51CCE90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x51CCF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x51CD1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x51CD1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x51CD3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x51CD460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x51CD4A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x51CD580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x51CD760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x51CD860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x51CCE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x51CE1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x51CE1E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x51CE220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x51CE2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x51CE450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x51CE500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x51CE560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x51CB820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x51CE5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x51CB880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x51CEED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x51CF3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x51CF3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x51CF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x51CCE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x51CF550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x51CF760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x51CFA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x51CFD10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x51CFD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x51D0010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x51CE2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x51CB880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x51D00A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x51D0870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x51D0A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x51CB520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x51D0AD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x51D0AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x51D0B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x51D0BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x51CB6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x51D0C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x51D0CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x51CB880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x51CF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x51D0EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x51D1140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x51D18C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x51D1950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x51D1E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x51CB520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x51D2300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x51D24B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x51D24E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x51D2800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x51D2880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x51D2A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x51D2AF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x51D2BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x51CE1A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x51D2C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x51D2CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x51CE560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x51D2DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x51D2F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x51D2FE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x51D3080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x51D31C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x51D18C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x51D3230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x51D3260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x51D3340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x51D35E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x51D3700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x51D3A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x51D2880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x51CF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x51D3BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x51D3C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x51D3CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x51D3D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x51D3DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x51D3E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x51CF3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x51D3EA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x51D41B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x51D4230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x51D4A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x51D4B50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x51D4B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x51D5180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x51D0B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x51D54A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x51D5790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x51D5C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x51D63D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x51D6490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x51D65E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x51D66A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x51D6700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x51D6760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x51CB7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x51D68B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x51D7060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x51D7300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x409EDA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x51D75A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x51CCE70; // [AUTO] verified against the current metadata dump
	}

	namespace item_mod_consumable {
		constexpr std::uintptr_t effects = 0x48; // [AUTO] verified against the current metadata dump

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x6020780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x6020780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x6020780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x6020780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x6020810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x6020830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x6020850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x6020830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x6020810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x6020810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x6020810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x60208E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x6020850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x6020830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x6020900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x6020A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x6020850; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Player hierarchy methods (dump.cs)
    // ------------------------------------------------------------------------
	namespace base_networkable_methods {

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x65D8B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x65D8B60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x65D8BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0xA54960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x65D8C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x65D8E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x65D9020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x65D9340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x65D93A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x65D94C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x65D97C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x65D97F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x65D9800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x65D9A40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x65D9CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x65D9CF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x65D9E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x9C0360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x65DA050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x65DA0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x65DA0E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x65DA3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x65DA660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x65DA880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x65DA9C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x65DAC60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x65DAC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x65DAEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x65DAED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x65DAF10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x65DB2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0xD80E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x65DB300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x65DB6D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x65DB930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x65DB990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x65DB9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x65DBB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x65DBD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x65DBEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x65DBF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x65DBFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x65DBFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x65DC060; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x65DC0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x65DC240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x65DC2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x65DC440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x65DC460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x65DC820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x65DC8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x252BD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x65DC910; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x65DC960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x65DCC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x65DD020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x65D9CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0xB52970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0xD7E540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x65DD0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x9C0360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x65DD100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x65DD400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x65D93A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x9C0360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x65DD460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x65DD4B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x65DD510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x65DD560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x65DD5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x65DD650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x65DD9D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x65DDD00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x65DDE00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0xB52970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x65DDE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x65DDEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x65DE140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0xA54960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x65DE3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x65DE520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x65DE8C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0xD7E540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x65DE920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x65DEB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0xD80C50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x65DEBD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x65DED20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0xB52980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x65DED80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x65DED90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x65DED80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x65DD560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x65DF150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x65DF1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x65DD560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0xB52970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x65DF210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x9C0370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0xA4F6E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x65DBFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x65DF260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0xA54960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0xB52970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x65DF2C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x65DF320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x65DBFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0xD7E540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x65DF380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x65DF3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x65DF530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x65DF590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x65DF5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x65DF7C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0xA54960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x65DF820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0xD81D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x65DF9A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x65DFA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x65DFA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x65DBFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x65DFC00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x65DED80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x65DDE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x65DFE50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x65DFEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x65DFEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x65E0410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x65E04A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x65E0500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x65E0550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x65D9320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x65E0670; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x65E06C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x65E0840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x65E09A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x65E0B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x65E0F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0xD80E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x65DC440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x65E0550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x65E0FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x65E0FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x65E1040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x65DBFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x65E1090; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0xB52970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x65E10F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x9C0350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x65DD510; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x65E1310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x1A3DF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x65E1370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x65E13D0; // [AUTO] verified against the current metadata dump
	}

	namespace base_entity_methods {

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x3D4C8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x5892A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x5892BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x5892F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x5892F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x5893100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x5893300; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x5893530; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x58937D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x5893920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x5893B40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x5893C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x5893C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x5893E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x5893E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x5893F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x58940D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x58941D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x58944C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x5894690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x5894740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x5894790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x58949C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x5894A20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x5894AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x5894B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x5894D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x5894D70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x58950C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x5896650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x58966C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x5893E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x5896710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x5896720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x5896830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x58968B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x58968E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x5896930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x5896960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x25338E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x58969B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x58969E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x5896BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x5896C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x5896DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x5897080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x5897220; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x5897260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x605B00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x5897290; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x58974A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x58974B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x58974C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x5897570; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x58975C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x5897620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x5897630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x58976A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x58976B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x5897860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x5897970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x2684380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x58979D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x5897BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x5897DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x5897DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x5897FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x58980A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x58982D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x5898360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x5898590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x5898750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x5898930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x5898970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x58989C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x5898A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x5898C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x5898E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x5898E70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x5899000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x5899030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x58990F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x58991B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x5897DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x5899380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x5899590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x5899770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x5899790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x5899950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x5899BD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x5899F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x1877C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x5899F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x589A150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x589A160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x589A360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x589A540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x589A750; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x589A930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x30440C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x589A990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x589AA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x589AAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0xA78CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x589AAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x589ADB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x589AFD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x589B1C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x5896710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x589B380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x589B590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x589B6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x589B720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x589BA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x589BC70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x589BE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x589C000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x589C040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x589C0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x589C2A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x589C420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x589C620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x589C6F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x1877C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x589C900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x589CAD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x589CCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x589CD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x589CDB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x589CEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x589CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x194B7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x589D110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x589D2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x589CEA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x589D590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x3D4C8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x589D620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x1E5D230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x589D860; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x589DA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x589DC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x589DCB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x1008950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x589DE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x589DE90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x589E3E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x589E5B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x589E5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x589E7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x589E830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x589EA40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x589EC90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x589ECC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x589EE90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x589C900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x589EEC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x589F0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x589F4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x589F720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x303D470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x589F930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x589F960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x589F990; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x7375A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x589F9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x589F9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x589FA10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x589FA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x589FE70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x58A0110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x58A0310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x58A04E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x58A0550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x58A0700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x58A0780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x58A07E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x58A0820; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x58A0900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0xFFE400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x589F9E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x58A0B30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x58A0B80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x58A0D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x58A0FB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x58A1160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x58A1190; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x1E5D230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x58A1330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x3BAC7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x58A1340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x58A1560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x58A1710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x58A18E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x58A1AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x58A1B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x58A1C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x58A1C80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x58A1CC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x58A1EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x58A20B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x58A22B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x58A2430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x58A25E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x1948E00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x58A2610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x58A2810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x58A2900; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x1008950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x58A2AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x58A2AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x3BA42A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x58A2B20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x58A3A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x58A3BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x58A3DB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x58A3DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x58A3F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x58A3F50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x58A4160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x58A4320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x58A4380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x58A4420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x58A44E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x58A45E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x58A4610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x58A4770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x58A4780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x58A4950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x58A4B70; // [AUTO] verified against the current metadata dump
	}

	namespace base_combat_entity_methods {

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x4924040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x49241F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x49246B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x4925280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x4925380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x4925420; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x4925490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x4925540; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x49255F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x4925A30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x4925BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x4925C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x4925C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x4925CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x4926260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x4926320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x4926350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x49263D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x4926490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x49268A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x4926E60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x4926ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x4927390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x4927550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x4927610; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x49281B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x213F050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x49285F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x4928630; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x4928690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x1AF9600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x4928A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x213F9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x4928AB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x4928DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x4928DE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x4928E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x213F050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x4928E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x4928E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x213EAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x4928ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x4928F40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x4928F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x4925C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x4928FA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x4928E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x4929030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x4929070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x49290C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x4929120; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x4929160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x4929D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x4929D30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x4929EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x4929F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x492A020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x492A070; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x4928E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x1877C00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x492AC40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x492AD20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x492AD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x4928E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x492AD90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x492AD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x4925C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x492AF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x492AF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x492AFB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x492B1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x492B7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x492B880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x492B8F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x492BCA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x492C160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x492C1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x492C210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x3BAB110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x3431B90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x492C620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x213EAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x492CAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x492CBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x492CBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x492CCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x492CD30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x492CD60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x492CE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x492CE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x492D010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x4928DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x492D050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x492D080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x492D0E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x492D1B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x492D5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x492DB50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x213EAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x492DBC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x492DCC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x49285F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x492DCE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x4925C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x492DDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x492DE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x492E0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x492E0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x492E110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x492E1D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x4925C20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x492E660; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x492E6C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x492E710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x492E770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x492E850; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x492EE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x492EF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x213EAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x21404B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x492B880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x213EAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x492EF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x2582EE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x1AF9600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x492F340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x492AD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x492F3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x492F430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x492F5F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x492F650; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x492AF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x492F810; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x492F870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x213EAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x492F8B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x492F8D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x492F930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x492F980; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x213EAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x492F340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x492F9F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x213EAC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x492FA30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x213F050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x213EAB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x492AF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x492FAF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x492FBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x21404B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x492FF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x4930050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x4928DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x4929D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x4930110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x492F340; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x4930150; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x4930240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x27A3380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x4930280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x492AD80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x49302F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x492AF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x4930490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x49290C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x49304E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x49305C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x4930BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x4928DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x213F9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x4931030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x492B880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x1879310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x492B880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x492E0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x4931080; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x49310A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x4931140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x4931460; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x213F9B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x4929D10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0xA70D90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x49314C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x49314E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x49320B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x49320D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x4932C90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x213F050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x4932CE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x4932D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0xC828A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x4932DA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x4932E10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x4932E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x492E0B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x4928DD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x4932D40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x4932EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x4932EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x4932FD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x257E360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x4933010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x49333F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x49334A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x9A9C40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x4931030; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x486F5A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x4933500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x4933950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x863580; // [AUTO] verified against the current metadata dump
	}

	namespace base_player_methods {

// method RVAs (call via game_base + rva)
		constexpr std::uintptr_t fn_0000 = 0x2216200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0001 = 0x2216430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0002 = 0x22166F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0003 = 0x22169C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0004 = 0x22169D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0005 = 0x2216E90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0006 = 0x2216F20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0007 = 0x2217000; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0008 = 0x2217010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0009 = 0x2217020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0010 = 0x2217520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0011 = 0x22179C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0012 = 0x2217A00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0013 = 0x2217BA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0014 = 0x2217BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0015 = 0x2217C60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0016 = 0x2217F30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0017 = 0x2218130; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0018 = 0x2218140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0019 = 0x2218200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0020 = 0x2218230; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0021 = 0x2218240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0022 = 0x2218260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0023 = 0x2218430; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0024 = 0x2218490; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0025 = 0x2218590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0026 = 0x2218780; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0027 = 0x2218C30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0028 = 0x2218F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0029 = 0x2219040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0030 = 0x2219100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0031 = 0x2219200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0032 = 0x2219410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0033 = 0x2219480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0034 = 0x2219600; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0035 = 0x2219700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0036 = 0x2219950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0037 = 0x22199B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0038 = 0x2219AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0039 = 0x2219B10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0040 = 0x2219C90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0041 = 0x2219EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0042 = 0x2219ED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0043 = 0x2219F10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0044 = 0x221A110; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0045 = 0x221A200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0046 = 0x221A270; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0047 = 0x221A280; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0048 = 0x221A2F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0049 = 0x221A3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0050 = 0x221A5E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0051 = 0x221A6A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0052 = 0x221A760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0053 = 0x221A7B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0054 = 0x221A880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0055 = 0x221B210; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0056 = 0x221B260; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0057 = 0x221B470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0058 = 0x221B8E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0059 = 0x221BB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0060 = 0x221BC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0061 = 0x221BCD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0062 = 0x221BD70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0063 = 0x221BF00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0064 = 0x221C3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0065 = 0x221C890; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0066 = 0x221C8A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0067 = 0x180CEE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0068 = 0x221CA70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0069 = 0x221CA90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0070 = 0x221CBB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0071 = 0x221CBF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0072 = 0x221CC10; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0073 = 0x221CEB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0074 = 0x221CED0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0075 = 0x221D360; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0076 = 0x221D400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0077 = 0x221D470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0078 = 0x221DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0079 = 0x221DB30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0080 = 0x221DCF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0081 = 0x221DDE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0082 = 0x221DE80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0083 = 0x221E310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0084 = 0x221E3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0085 = 0x221E3B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0086 = 0x221E450; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0087 = 0x221E7E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0088 = 0x221E830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0089 = 0x221ECF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0090 = 0x221EF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0091 = 0x2222590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0092 = 0x22225B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0093 = 0x22226A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0094 = 0x22227E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0095 = 0x22229E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0096 = 0x2222D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0097 = 0x2222E20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0098 = 0x2222F70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0099 = 0x2223010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0100 = 0x2223100; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0101 = 0x22231C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0102 = 0x2223240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0103 = 0x22232E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0104 = 0x22232F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0105 = 0x2223330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0106 = 0x2223350; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0107 = 0x2223640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0108 = 0x2223760; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0109 = 0x2223840; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0110 = 0x2223940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0111 = 0x2223A50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0112 = 0x2223BC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0113 = 0x2223EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0114 = 0x2224310; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0115 = 0x2224390; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0116 = 0x22243B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0117 = 0x22243C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0118 = 0x2224410; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0119 = 0x2224440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0120 = 0x2224550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0121 = 0x2224560; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0122 = 0x2224620; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0123 = 0x2224720; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0124 = 0x2224D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0125 = 0x2224D60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0126 = 0x2224F80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0127 = 0x2225880; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0128 = 0x2225920; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0129 = 0x2225940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0130 = 0x2225950; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0131 = 0x2225BF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0132 = 0x2225CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0133 = 0x2225F00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0134 = 0x2226040; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0135 = 0x2226140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0136 = 0x2226180; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0137 = 0x22261F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0138 = 0x2226200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0139 = 0x2226440; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0140 = 0x2226500; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0141 = 0x2226550; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0142 = 0x22266D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0143 = 0x2226730; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0144 = 0x2226740; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0145 = 0x2226870; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0146 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0147 = 0x2226A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0148 = 0x2226CD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0149 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0150 = 0x2226D00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0151 = 0x2226EB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0152 = 0x2227140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0153 = 0x2227200; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0154 = 0x22276C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0155 = 0x2227940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0156 = 0x2227A70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0157 = 0x2227A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0158 = 0x2227AE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0159 = 0x2227CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0160 = 0x2227D20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0161 = 0x2227DC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0162 = 0x22282C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0163 = 0x22282F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0164 = 0x22283A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0165 = 0x2228590; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0166 = 0x22285A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0167 = 0x21A64C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0168 = 0x22285D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0169 = 0x2228640; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0170 = 0x2228790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0171 = 0x863580; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0172 = 0x22287A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0173 = 0x2228940; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0174 = 0x2228960; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0175 = 0x2228970; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0176 = 0x2228A60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0177 = 0x2228A80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0178 = 0x2228A90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0179 = 0x2228AC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0180 = 0x2228B70; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0181 = 0x2228BB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0182 = 0x2228E30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0183 = 0x2228EF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0184 = 0x2228FF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0185 = 0x2229020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0186 = 0x2229240; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0187 = 0x2229470; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0188 = 0x2229520; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0189 = 0x2229EC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0190 = 0x222A1F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0191 = 0x222A2B0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0192 = 0x222A370; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0193 = 0x222A3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0194 = 0x222A690; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0195 = 0x222A700; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0196 = 0x222AB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0197 = 0x222ABB0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0198 = 0x222AC80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0199 = 0x222ACE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0200 = 0x222AE40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0201 = 0x222B140; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0202 = 0x222B160; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0203 = 0x222B3C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0204 = 0x222B400; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0205 = 0x222B480; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0206 = 0x222BA50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0207 = 0x222BDD0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0208 = 0x222BE20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0209 = 0x222BE30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0210 = 0x222BEF0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0211 = 0x222BF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0212 = 0x222C3A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0213 = 0x222C790; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0214 = 0x222CBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0215 = 0x222CDC0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0216 = 0x222D010; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0217 = 0x222D020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0218 = 0x222D0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0219 = 0x222D320; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0220 = 0x2227CA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0221 = 0x222D330; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0222 = 0x222DAA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0223 = 0x222DB00; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0224 = 0x222DB80; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0225 = 0x222DB90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0226 = 0x222DBA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0227 = 0x222DBE0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0228 = 0x2224D50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0229 = 0x222DC30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0230 = 0x222DF20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0231 = 0x222DF30; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0232 = 0x222DF90; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0233 = 0x222E020; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0234 = 0x222E050; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0235 = 0x221DB20; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0236 = 0x222E0A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0237 = 0x222E710; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0238 = 0x222E770; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0239 = 0x22179C0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0240 = 0x222E7A0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0241 = 0x222E7D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0242 = 0x222E7F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0243 = 0x222E830; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0244 = 0x222EB40; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0245 = 0x222ED50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0246 = 0x222EF50; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0247 = 0x222EF60; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0248 = 0x222EFA0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0249 = 0x222F0D0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0250 = 0x222F4F0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0251 = 0x22302E0; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0252 = 0x2230380; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0253 = 0x2230800; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0254 = 0x2230930; // [AUTO] verified against the current metadata dump
		constexpr std::uintptr_t fn_0255 = 0x2230980; // [AUTO] verified against the current metadata dump
	}

    // ------------------------------------------------------------------------
    // Encrypted class names (hash -> real name mapping)
    // ------------------------------------------------------------------------
	namespace class_names {
		constexpr std::uintptr_t ConsoleSystem_Command = 0xEF67B60; // [AUTO] hash=%1f7e60f4df037f369eb906847a5c0d03bbe0829a typeinfo=0xEF67B60
		constexpr std::uintptr_t unk_ValueType_1 = 0x0; // [PENDING] hash=%ac454e99301dfcec4de33b2a748df8eb049262e7 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_2 = 0x0; // [PENDING] hash=%63d941fa6a7a2addc90c67c37ac2f36490275554 typeinfo=0x0
		constexpr std::uintptr_t unk_JsonConverter_1_3 = 0x0; // [PENDING] hash=%a0f67fcdb26c7da3ad8a4ce950ee74cdff4ebcc6 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_4 = 0xEF953E8; // [AUTO] hash=%6d4fa63c6d5ea1701804711d0de00feb52e8f275 typeinfo=0xEF953E8
		constexpr std::uintptr_t unk_Object_5 = 0x0; // [PENDING] hash=%0b9522981640628224ed84beb56ab4eb980535bc typeinfo=0x0
		constexpr std::uintptr_t unk_Object_6 = 0xEF94498; // [AUTO] hash=%73dc79bfb5739e0b977975da72454d64f1e0e312 typeinfo=0xEF94498
		constexpr std::uintptr_t unk_Object_7 = 0xEF950F0; // [AUTO] hash=%0495196e8c4b831b084d9559df5d531ea8b0b4f4 typeinfo=0xEF950F0
		constexpr std::uintptr_t unk_Object_8 = 0x0; // [PENDING] hash=%a1c95343056249472757c913a64c83ad1c7e9751 typeinfo=0x0
		constexpr std::uintptr_t unk_class_9 = 0xEFD6DA8; // [AUTO] hash=%2a9fef1b49cb7d43dcbb2741c164646d3ff0b3d3 typeinfo=0xEFD6DA8
		constexpr std::uintptr_t unk_class_10 = 0x0; // [PENDING] hash=%132707d3529b3ded889651e521954dac878ca669 typeinfo=0x0
		constexpr std::uintptr_t unk_class_11 = 0x0; // [PENDING] hash=%dd54163fa5374895f4df90677fd3025641ba5822 typeinfo=0x0
		constexpr std::uintptr_t unk_class_12 = 0x0; // [PENDING] hash=%1e2ead95719cdd102c46fb75c56ac08d7e63527c typeinfo=0x0
		constexpr std::uintptr_t unk_class_13 = 0x0; // [PENDING] hash=%594aef19e869488075b35da7d30baaa9876adc88 typeinfo=0x0
		constexpr std::uintptr_t unk_class_14 = 0xEEA70F0; // [AUTO] hash=%9f8f52e0d85403507fcdca173e93d2aed1485c22 typeinfo=0xEEA70F0
		constexpr std::uintptr_t unk_ValueType_15 = 0x0; // [PENDING] hash=%675f8a75846c359b2481ca70ebcde651feabe4e9 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_16 = 0x0; // [PENDING] hash=%a96cfa34bfff323a988332a6ac080c7e69396b6f typeinfo=0x0
		constexpr std::uintptr_t unk_Object_17 = 0x0; // [PENDING] hash=%077529dac46fd6edd820bb0f14c384d66bb7598f typeinfo=0x0
		constexpr std::uintptr_t unk_class_18 = 0xEEBF930; // [AUTO] hash=%16854e293a207c1b7dec2574c54572d98d535d8b typeinfo=0xEEBF930
		constexpr std::uintptr_t unk_Object_19 = 0x0; // [PENDING] hash=%7ea25902a29ed438318d5982e20ee7fdbfd55b50 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_20 = 0x0; // [PENDING] hash=%d999956bb8e2a2962b89036c167920647662f971 typeinfo=0x0
		constexpr std::uintptr_t unk_ValueType_21 = 0x0; // [PENDING] hash=%a82bae19c531c9354f696083ff00aa1ca4e394f8 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_22 = 0xEFC0B68; // [AUTO] hash=%f02df4416d1809a1baa66b4cb7f1eade18b2c899 typeinfo=0xEFC0B68
		constexpr std::uintptr_t unk_Object_23 = 0xEF9C5D0; // [AUTO] hash=%803bd17cd1de1b6e6714391a9ca1337c34d23478 typeinfo=0xEF9C5D0
		constexpr std::uintptr_t unk_Object_24 = 0x0; // [PENDING] hash=%29becb404003337be4e4a0da577f49ffa327d0a6 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_25 = 0xEF9C5D8; // [AUTO] hash=%0c7ca90a15d7921d0e904bc530bef2d897550c5f typeinfo=0xEF9C5D8
		constexpr std::uintptr_t unk_Object_26 = 0x0; // [PENDING] hash=%a49a8868a493a5a0b7d0646af4952442336147a0 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_27 = 0xEFC0BF8; // [AUTO] hash=%d63c2d82226a1e39e773a63de656e0595770dd36 typeinfo=0xEFC0BF8
		constexpr std::uintptr_t unk_Object_28 = 0x0; // [PENDING] hash=%f5944960dff1e4521ae1b032dc86f6523abd978f typeinfo=0x0
		constexpr std::uintptr_t unk_Object_29 = 0x0; // [PENDING] hash=%938ff41278eda31e842204cc0cc3312267e2f04d typeinfo=0x0
		constexpr std::uintptr_t unk_Object_30 = 0x0; // [PENDING] hash=%79e92784482922eed4fe260688ee86af8557b465 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_31 = 0x0; // [PENDING] hash=%048d12363ff95c752cdb2527708e8cdf1974c442 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_32 = 0x0; // [PENDING] hash=%d4814f29e7c3d243edb73e61c5c0f48ac882d976 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_33 = 0x0; // [PENDING] hash=%803bd17cd1de1b6e6714391a9ca1337c34d23478 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_34 = 0x0; // [PENDING] hash=%29becb404003337be4e4a0da577f49ffa327d0a6 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_35 = 0xEFC0A08; // [AUTO] hash=%f71ae39412f9615efd51f0fe122c1c5e7c5ba083 typeinfo=0xEFC0A08
		constexpr std::uintptr_t unk_Object_36 = 0x0; // [PENDING] hash=%917fea4960a1b971f1136b9d08701c039d469364 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_37 = 0x0; // [PENDING] hash=%afcbd864dc95c9e534305e5519640fdd06ed1129 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_38 = 0x0; // [PENDING] hash=%4f0566575cd7762a2b98cb14a5ad0b1d27314345 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_39 = 0x0; // [PENDING] hash=%f58633b607930331df9387b8464c8e7bb133f32a typeinfo=0x0
		constexpr std::uintptr_t unk_Object_40 = 0x0; // [PENDING] hash=%59fecd75bdd78951f6a38ccbeeebd9b14410e6cf typeinfo=0x0
		constexpr std::uintptr_t unk_ValueType_41 = 0x0; // [PENDING] hash=%a25e8332e634ad01ee6f9faecc69f444fecd2fab typeinfo=0x0
		constexpr std::uintptr_t unk_Object_42 = 0x0; // [PENDING] hash=%87592bff9a67fda5e883301df1f838a12a09f4d8 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_43 = 0x0; // [PENDING] hash=%1084cd9f4248cff69b3e77cd16721ef45bf3dc8d typeinfo=0x0
		constexpr std::uintptr_t unk_class_44 = 0x0; // [PENDING] hash=%d98375bfd6e887515ce7726a3ef9af37ebd8832b typeinfo=0x0
		constexpr std::uintptr_t unk_Object_45 = 0xEFC09A8; // [AUTO] hash=%599c0a4c40d1be7dad99ba2f2bd093234ff99211 typeinfo=0xEFC09A8
		constexpr std::uintptr_t unk_Object_46 = 0x0; // [PENDING] hash=%9a00da0d35053a5b95bcedea3cc3928126dceb0a typeinfo=0x0
		constexpr std::uintptr_t unk_ValueType_47 = 0x0; // [PENDING] hash=%fda04d71e281a64e8f9cfe23610ba5ff8d5eb32e typeinfo=0x0
		constexpr std::uintptr_t unk_class_48 = 0x0; // [PENDING] hash=%3905b90f83e09b67031fbc2133642b9e63632e79 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_49 = 0x0; // [PENDING] hash=%0a997a46b9146af46c57498ab47a7f808eca7ebd typeinfo=0x0
		constexpr std::uintptr_t unk_Object_50 = 0x0; // [PENDING] hash=%8490d2d5d4eae10a0ba327cffb8ffe1f083cea1b typeinfo=0x0
		constexpr std::uintptr_t unk_Object_51 = 0xEF5D540; // [AUTO] hash=%5bd97ff8f5a127eb144b68efcc4a2f3c4382adba typeinfo=0xEF5D540
		constexpr std::uintptr_t unk_Object_52 = 0x0; // [PENDING] hash=%c2bd1311bab2d82e8fe305be951d5b6719a20ceb typeinfo=0x0
		constexpr std::uintptr_t unk_class_53 = 0x0; // [PENDING] hash=%ebe775116b5ea46a0329d8affd7febd24f397b8e typeinfo=0x0
		constexpr std::uintptr_t unk_class_54 = 0x0; // [PENDING] hash=%91d77f05331c7a25612daba98855f383e9a2ccc4 typeinfo=0x0
		constexpr std::uintptr_t unk_Object_55 = 0xEF0B9D0; // [AUTO] hash=%177dbe1130d9a7397ab44a116a4ef8aecfd9bd02 typeinfo=0xEF0B9D0
		constexpr std::uintptr_t unk_class_56 = 0x0; // [PENDING] hash=%6ac5a72746fd1ef5ece39a924b7ce5480a6c2a11 typeinfo=0x0
		constexpr std::uintptr_t unk_class_57 = 0x0; // [PENDING] hash=%5bfc11187975b96023403e2e204039cf8032038d typeinfo=0x0
		constexpr std::uintptr_t unk_class_58 = 0x0; // [PENDING] hash=%24faba2210f6aa162bd216ee8b97c8250c366c6c typeinfo=0x0
		constexpr std::uintptr_t unk_class_59 = 0x0; // [PENDING] hash=%73ced05699183f3815667fdb6d100ca15b038397 typeinfo=0x0
		constexpr std::uintptr_t unk_class_60 = 0x0; // [PENDING] hash=%d08d7a0fd085e262181116f0b4bbd8daf9619f5d typeinfo=0x0
		constexpr std::uintptr_t unk_class_61 = 0x0; // [PENDING] hash=%d25f3f2b60ff8a6b9035537f52d7fc3f8730c70d typeinfo=0x0
		constexpr std::uintptr_t unk_Object_62 = 0xEEFCFE0; // [AUTO] hash=%8d55fb920afef89b4cbebea7662016c7d191651d typeinfo=0xEEFCFE0
		constexpr std::uintptr_t unk_Object_63 = 0xEFB4E60; // [AUTO] hash=%e16260fe049c701c22eaa30c13b86d0c3c56fbd7 typeinfo=0xEFB4E60
	}

    // ------------------------------------------------------------------------
    // Decryption routines (lifted from the live image)
    // ------------------------------------------------------------------------
	namespace decryption {
		constexpr bool base_networkable_0_verified = true;
		inline std::uintptr_t base_networkable_0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue >> 27) | (uValue << 5);
				uValue -= 0x91539B4Cu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool base_networkable_1_verified = true;
		inline std::uintptr_t base_networkable_1(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool client_entities_verified = true;
		inline std::uintptr_t client_entities(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue >> 27) | (uValue << 5);
				uValue -= 0x91539B4Cu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool entity_list_verified = true;
		inline std::uintptr_t entity_list(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D8B00_verified = false;
		inline std::uintptr_t harvested_65D8B00(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0xBC95E924u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x56EC46D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D8B60_verified = false;
		inline std::uintptr_t harvested_65D8B60(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0xBC95E924u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x56EC46D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D8C20_verified = false;
		inline std::uintptr_t harvested_65D8C20(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DC8C0_verified = false;
		inline std::uintptr_t harvested_65DC8C0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D9340_verified = false;
		inline std::uintptr_t harvested_65D9340(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x156A08D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D9800_verified = false;
		inline std::uintptr_t harvested_65D9800(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x070F4209u;
				uValue = (uValue << 1) | (uValue >> 31);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F4330_verified = false;
		inline std::uintptr_t harvested_65F4330(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x28);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D9CA0_verified = false;
		inline std::uintptr_t harvested_65D9CA0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65D9E00_verified = false;
		inline std::uintptr_t harvested_65D9E00(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DA050_verified = false;
		inline std::uintptr_t harvested_65DA050(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_5CE1DE0_verified = false;
		inline std::uintptr_t harvested_5CE1DE0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DAC90_verified = false;
		inline std::uintptr_t harvested_65DAC90(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x06A9FD81u;
				uValue = (uValue << 4) | (uValue >> 28);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue -= 0x6954B04Cu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DB2A0_verified = false;
		inline std::uintptr_t harvested_65DB2A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x0F29EDD4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DB300_verified = false;
		inline std::uintptr_t harvested_65DB300(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 6) | (uValue >> 26);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DB930_verified = false;
		inline std::uintptr_t harvested_65DB930(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x7654C964u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0xCDC369D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DB9F0_verified = false;
		inline std::uintptr_t harvested_65DB9F0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x063E2A5Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0DBDC96Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DBB40_verified = false;
		inline std::uintptr_t harvested_65DBB40(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_1DB2C80_verified = false;
		inline std::uintptr_t harvested_1DB2C80(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue = (uValue << 28) | (uValue >> 4);
				uValue ^= 0x5CF73D13u;
				uValue = (uValue << 13) | (uValue >> 19);
				uValue ^= 0x3F947C77u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_388CD20_verified = false;
		inline std::uintptr_t harvested_388CD20(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x28);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue = (uValue << 28) | (uValue >> 4);
				uValue ^= 0x5CF73D13u;
				uValue = (uValue << 13) | (uValue >> 19);
				uValue ^= 0x3F947C77u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_4D2A400_verified = false;
		inline std::uintptr_t harvested_4D2A400(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0xD5F08A33u;
				uValue = (uValue << 20) | (uValue >> 12);
				uValue += 0x3F477C79u;
				uValue = (uValue << 10) | (uValue >> 22);
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_5144390_verified = false;
		inline std::uintptr_t harvested_5144390(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue = (uValue << 12) | (uValue >> 20);
				uValue -= 0x13B43000u;
				uValue = (uValue >> 20) | (uValue << 12);
				uValue ^= 0x5D11DE55u;
				uValue -= 0x1D9AB49Au;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DBEF0_verified = false;
		inline std::uintptr_t harvested_65DBEF0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x0F29EDD4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DBF50_verified = false;
		inline std::uintptr_t harvested_65DBF50(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DC060_verified = false;
		inline std::uintptr_t harvested_65DC060(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x10E4107Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x4697B4EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DC2F0_verified = false;
		inline std::uintptr_t harvested_65DC2F0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x10E4107Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x4697B4EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DC460_verified = false;
		inline std::uintptr_t harvested_65DC460(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x077D7DF1u;
				uValue = (uValue << 6) | (uValue >> 26);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DC910_verified = false;
		inline std::uintptr_t harvested_65DC910(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DCC70_verified = false;
		inline std::uintptr_t harvested_65DCC70(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue = (uValue << 4) | (uValue >> 28);
				uValue -= 0x60BE35BCu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD0B0_verified = false;
		inline std::uintptr_t harvested_65DD0B0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x5A293A4Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD400_verified = false;
		inline std::uintptr_t harvested_65DD400(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x45F67C24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x03CB73D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD460_verified = false;
		inline std::uintptr_t harvested_65DD460(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD4B0_verified = false;
		inline std::uintptr_t harvested_65DD4B0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x156A08D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD510_verified = false;
		inline std::uintptr_t harvested_65DD510(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD5F0_verified = false;
		inline std::uintptr_t harvested_65DD5F0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x75DC8964u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x3539BCD4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DD9D0_verified = false;
		inline std::uintptr_t harvested_65DD9D0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DE8C0_verified = false;
		inline std::uintptr_t harvested_65DE8C0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x29B4DF24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x574DB2D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DEBD0_verified = false;
		inline std::uintptr_t harvested_65DEBD0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x5A293A4Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DED90_verified = false;
		inline std::uintptr_t harvested_65DED90(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DF150_verified = false;
		inline std::uintptr_t harvested_65DF150(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x29B4DF24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x574DB2D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DF3E0_verified = false;
		inline std::uintptr_t harvested_65DF3E0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DF530_verified = false;
		inline std::uintptr_t harvested_65DF530(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x99BD5024u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x7F7A79D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DF590_verified = false;
		inline std::uintptr_t harvested_65DF590(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x2983260Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DF7C0_verified = false;
		inline std::uintptr_t harvested_65DF7C0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0xD0BDD024u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0xE21BEDD4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DFA40_verified = false;
		inline std::uintptr_t harvested_65DFA40(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DFC00_verified = false;
		inline std::uintptr_t harvested_65DFC00(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65DFE50_verified = false;
		inline std::uintptr_t harvested_65DFE50(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x02C9C99Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x05D014EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E04A0_verified = false;
		inline std::uintptr_t harvested_65E04A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x71F820D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E0500_verified = false;
		inline std::uintptr_t harvested_65E0500(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E0670_verified = false;
		inline std::uintptr_t harvested_65E0670(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x323F33EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E0B80_verified = false;
		inline std::uintptr_t harvested_65E0B80(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E0FA0_verified = false;
		inline std::uintptr_t harvested_65E0FA0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E0FF0_verified = false;
		inline std::uintptr_t harvested_65E0FF0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1040_verified = false;
		inline std::uintptr_t harvested_65E1040(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x02EC1347u;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0FEDC26Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1310_verified = false;
		inline std::uintptr_t harvested_65E1310(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x99BD5024u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x7F7A79D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1620_verified = false;
		inline std::uintptr_t harvested_65E1620(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C12AE1u;
				uValue = (uValue << 9) | (uValue >> 23);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1A40_verified = false;
		inline std::uintptr_t harvested_65E1A40(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x063E2A5Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0DBDC96Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1AF0_verified = false;
		inline std::uintptr_t harvested_65E1AF0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E1BD0_verified = false;
		inline std::uintptr_t harvested_65E1BD0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0xA2973D94u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E2300_verified = false;
		inline std::uintptr_t harvested_65E2300(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E32C0_verified = false;
		inline std::uintptr_t harvested_65E32C0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x06843389u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E3510_verified = false;
		inline std::uintptr_t harvested_65E3510(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E3940_verified = false;
		inline std::uintptr_t harvested_65E3940(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x71F820D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E39A0_verified = false;
		inline std::uintptr_t harvested_65E39A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E41B0_verified = false;
		inline std::uintptr_t harvested_65E41B0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x00DA3135u;
				uValue = (uValue << 9) | (uValue >> 23);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E4500_verified = false;
		inline std::uintptr_t harvested_65E4500(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x2983260Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E4C40_verified = false;
		inline std::uintptr_t harvested_65E4C40(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x4D68A124u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x6C0E09D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E4CA0_verified = false;
		inline std::uintptr_t harvested_65E4CA0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x323F33EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E52A0_verified = false;
		inline std::uintptr_t harvested_65E52A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x01A3F5F5u;
				uValue = (uValue << 8) | (uValue >> 24);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E5C70_verified = false;
		inline std::uintptr_t harvested_65E5C70(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x0106DB71u;
				uValue = (uValue << 9) | (uValue >> 23);
				uValue = (uValue >> 27) | (uValue << 5);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E5EA0_verified = false;
		inline std::uintptr_t harvested_65E5EA0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0AE159EFu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x000D46EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E61F0_verified = false;
		inline std::uintptr_t harvested_65E61F0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E62A0_verified = false;
		inline std::uintptr_t harvested_65E62A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0040A8DFu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x1882D36Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E6350_verified = false;
		inline std::uintptr_t harvested_65E6350(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x5A293A4Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65EA3E0_verified = false;
		inline std::uintptr_t harvested_65EA3E0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x10E4107Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x4697B4EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E75C0_verified = false;
		inline std::uintptr_t harvested_65E75C0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x91223D54u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E7680_verified = false;
		inline std::uintptr_t harvested_65E7680(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x6CB78A24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x0F9966D4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E76E0_verified = false;
		inline std::uintptr_t harvested_65E76E0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue << 5) | (uValue >> 27);
				uValue += 0x6EAC64B4u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E8090_verified = false;
		inline std::uintptr_t harvested_65E8090(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E8450_verified = false;
		inline std::uintptr_t harvested_65E8450(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E8FD0_verified = false;
		inline std::uintptr_t harvested_65E8FD0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0AE159EFu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x000D46EBu;
				uValue += 0xFFFFFC00u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E95F0_verified = false;
		inline std::uintptr_t harvested_65E95F0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E9CA0_verified = false;
		inline std::uintptr_t harvested_65E9CA0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x3B4AEB2Bu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x0A3AD81Fu;
				uValue ^= 0x91AF3D94u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65E9EB0_verified = false;
		inline std::uintptr_t harvested_65E9EB0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x58);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x3B4AEB2Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65EA390_verified = false;
		inline std::uintptr_t harvested_65EA390(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x267CFF4Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65EAB00_verified = false;
		inline std::uintptr_t harvested_65EAB00(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x078CA8EBu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65EB000_verified = false;
		inline std::uintptr_t harvested_65EB000(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x71F820D4u;
				uValue += 0x0A3AD81Fu;
				uValue ^= 0x9195BA24u;
				uValue -= 0x53840E4Bu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F4EE0_verified = false;
		inline std::uintptr_t harvested_65F4EE0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x0000000Cu;
				uValue = (uValue << 27) | (uValue >> 5);
				uValue -= 0x03C63355u;
				uValue += 0x91539B4Cu;
				uValue = (uValue << 27) | (uValue >> 5);
				uValue -= 0x03C63355u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F40E0_verified = false;
		inline std::uintptr_t harvested_65F40E0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x008A4BABu;
				uValue = (uValue << 25) | (uValue >> 7);
				uValue -= 0x0FE02568u;
				uValue ^= 0x62B68A42u;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F34A0_verified = false;
		inline std::uintptr_t harvested_65F34A0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue >> 25) | (uValue << 7);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F3280_verified = false;
		inline std::uintptr_t harvested_65F3280(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x20);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F3CE0_verified = false;
		inline std::uintptr_t harvested_65F3CE0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F4860_verified = false;
		inline std::uintptr_t harvested_65F4860(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x20);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F3D40_verified = false;
		inline std::uintptr_t harvested_65F3D40(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x20);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F42D0_verified = false;
		inline std::uintptr_t harvested_65F42D0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F4600_verified = false;
		inline std::uintptr_t harvested_65F4600(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool harvested_65F4AF0_verified = false;
		inline std::uintptr_t harvested_65F4AF0(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x28);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue ^= 0x62B68A42u;
				uValue += 0x0FE02568u;
				uValue = (uValue << 7) | (uValue >> 25);
				uValue ^= 0x008A4BABu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool local_player_verified = true;
		inline std::uintptr_t local_player(std::uint64_t uInput) {
			const std::uintptr_t uRaw = g_driver->read<std::uintptr_t>(uInput + 0x18);
			std::uint64_t uResult = 0;
			for (std::uint32_t iPart = 0; iPart < 2; ++iPart) {
				std::uint32_t uValue = static_cast<std::uint32_t>(uRaw >> (32u * iPart));
				uValue += 0x03C63355u;
				uValue = (uValue >> 27) | (uValue << 5);
				uValue -= 0x91539B4Cu;
				uResult |= static_cast<std::uint64_t>(uValue) << (32u * iPart);
			}

			return static_cast<std::uintptr_t>(uResult);
		}

		constexpr bool player_inventory_verified = false;
		inline std::uintptr_t player_inventory(std::uint64_t) {
			return 0;
		}

		constexpr bool player_eyes_verified = false;
		inline std::uintptr_t player_eyes(std::uint64_t) {
			return 0;
		}

		constexpr bool clActiveItem_verified = false;
		inline std::uintptr_t clActiveItem(std::uint64_t) {
			return 0;
		}

	}

	namespace bn_chain {
		inline std::uintptr_t holder_class(std::uintptr_t uGameBase) {
			if (!verified || !uGameBase || !g_driver)
				return 0;

			if (holder_rva)
				return g_driver->read<std::uintptr_t>(uGameBase + holder_rva);

			const auto uRoot = klass_ptrs::BaseNetworkable(uGameBase);
			if (!uRoot)
				return 0;

			const auto uNested = g_driver->read<std::uintptr_t>(uRoot + 0xA0);
			return uNested ? g_driver->read<std::uintptr_t>(uNested + holder_nested_index * sizeof(std::uintptr_t)) : 0;
		}

		template <typename ResolveHandle>
		inline std::uintptr_t get_list(std::uintptr_t uGameBase, ResolveHandle Resolve) {
			const auto uHolder = holder_class(uGameBase);
			if (!uHolder)
				return 0;

			const auto uStaticFields = g_driver->read<std::uintptr_t>(uHolder + static_fields);
			if (!uStaticFields)
				return 0;

			auto uWrapper = g_driver->read<std::uintptr_t>(uStaticFields + wrapper_class_ptr);
			if (!uWrapper)
				return 0;

			const auto uRealm = Resolve(decryption::base_networkable_0(uWrapper));
			if (!uRealm)
				return 0;

			uWrapper = g_driver->read<std::uintptr_t>(uRealm + collection_in_realm);
			if (!uWrapper)
				return 0;

			const auto uCollection = Resolve(decryption::base_networkable_1(uWrapper));
			return uCollection && entities ? g_driver->read<std::uintptr_t>(uCollection + entities) : uCollection;
		}
	}

    // BEGIN NPC ENTITY CATALOG
#define RUST_SDK_HAS_NPC_ENTITIES 1
	namespace npc_entities {
		enum class family {
			none,
			player_npc,
			legacy_npc,
			gen2_npc,
			other_npc
		};

		struct type_info {
			const char* name;
			const char* namespaze;
			const char* full_name;
			const char* parent;
			family group;
			unsigned int root_index;
		};

		inline constexpr type_info types[] = {
			{"ApartmentVendor", "", "ApartmentVendor", "NPCTalking", family::player_npc, 18},
			{"BanditGuard", "", "BanditGuard", "HumanNPC", family::player_npc, 18},
			{"BaseAnimalNPC", "", "BaseAnimalNPC", "BaseNpc", family::legacy_npc, 4},
			{"BaseFishNPC", "", "BaseFishNPC", "BaseNpc", family::legacy_npc, 4},
			{"BaseNpc", "", "BaseNpc", "BaseCombatEntity", family::legacy_npc, 4},
			{"BasePet", "", "BasePet", "NPCPlayer", family::player_npc, 18},
			{"BeeSwarmAI", "", "BeeSwarmAI", "BaseCombatEntity", family::other_npc, 6},
			{"BeeSwarmMaster", "", "BeeSwarmMaster", "BaseCombatEntity", family::other_npc, 7},
			{"BirdFlock", "", "BirdFlock", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"FarmableAnimal", "", "FarmableAnimal", "BaseCombatEntity", family::other_npc, 9},
			{"FrankensteinPet", "", "FrankensteinPet", "BasePet", family::player_npc, 18},
			{"GingerbreadNPC", "", "GingerbreadNPC", "HumanNPC", family::player_npc, 18},
			{"HumanNPC", "", "HumanNPC", "NPCPlayer", family::player_npc, 18},
			{"Jellyfish", "", "Jellyfish", "SwimmingNPC", family::gen2_npc, 23},
			{"LivestockVendor", "", "LivestockVendor", "NPCTalking", family::player_npc, 18},
			{"NPCApartmentSecurity", "", "NPCApartmentSecurity", "NPCTalking", family::player_npc, 18},
			{"NPCFarmAccess", "", "NPCFarmAccess", "NPCTalking", family::player_npc, 18},
			{"NPCMissionProvider", "", "NPCMissionProvider", "NPCTalking", family::player_npc, 18},
			{"NPCPlayer", "", "NPCPlayer", "BasePlayer", family::player_npc, 18},
			{"NPCShopKeeper", "", "NPCShopKeeper", "NPCPlayer", family::player_npc, 18},
			{"NPCSimpleMissionProvider", "", "NPCSimpleMissionProvider", "NPCTalking", family::player_npc, 18},
			{"NPCTalking", "", "NPCTalking", "NPCShopKeeper", family::player_npc, 18},
			{"RidableHorse", "", "RidableHorse", "BaseVehicle", family::other_npc, 22},
			{"BaseNPC2", "Rust.Ai.Gen2", "Rust.Ai.Gen2.BaseNPC2", "BaseCombatEntity", family::gen2_npc, 23},
			{"Bear", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Bear", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Boar", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Boar", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Chicken", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Chicken", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Cow", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Cow", "Rust.Ai.Gen2.LivestockAnimal", family::gen2_npc, 23},
			{"Crabs", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Crabs", "Rust.Ai.Gen2.CritterAnimal", family::gen2_npc, 23},
			{"CritterAnimal", "Rust.Ai.Gen2", "Rust.Ai.Gen2.CritterAnimal", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Crocodile", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Crocodile", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Frog", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Frog", "Rust.Ai.Gen2.CritterAnimal", family::gen2_npc, 23},
			{"LivestockAnimal", "Rust.Ai.Gen2", "Rust.Ai.Gen2.LivestockAnimal", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Panther", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Panther", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"PolarBear", "Rust.Ai.Gen2", "Rust.Ai.Gen2.PolarBear", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Rabbit", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Rabbit", "Rust.Ai.Gen2.CritterAnimal", family::gen2_npc, 23},
			{"ScientistNPC2", "Rust.Ai.Gen2", "Rust.Ai.Gen2.ScientistNPC2", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"SeagullGroup", "Rust.Ai.Gen2", "Rust.Ai.Gen2.SeagullGroup", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Sheep", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Sheep", "Rust.Ai.Gen2.LivestockAnimal", family::gen2_npc, 23},
			{"Squirrel", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Squirrel", "Rust.Ai.Gen2.CritterAnimal", family::gen2_npc, 23},
			{"Stag", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Stag", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Tiger", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Tiger", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"Wolf2", "Rust.Ai.Gen2", "Rust.Ai.Gen2.Wolf2", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"ScarecrowNPC", "", "ScarecrowNPC", "NPCPlayer", family::player_npc, 18},
			{"ScientistNPC", "", "ScientistNPC", "HumanNPC", family::player_npc, 18},
			{"SeaTurtle", "", "SeaTurtle", "SwimmingNPC", family::gen2_npc, 23},
			{"SimpleShark", "", "SimpleShark", "BaseCombatEntity", family::other_npc, 46},
			{"SwimmingNPC", "", "SwimmingNPC", "Rust.Ai.Gen2.BaseNPC2", family::gen2_npc, 23},
			{"TunnelDweller", "", "TunnelDweller", "HumanNPC", family::player_npc, 18},
			{"TutorialNPC", "", "TutorialNPC", "NPCMissionProvider", family::player_npc, 18},
			{"UnderwaterDweller", "", "UnderwaterDweller", "HumanNPC", family::player_npc, 18},
			{"VehicleVendor", "", "VehicleVendor", "NPCTalking", family::player_npc, 18},
			{"Zombie", "", "Zombie", "BaseAnimalNPC", family::legacy_npc, 4},
			{"", "", "", "", family::none, 0}
		};

		inline constexpr unsigned int type_count = sizeof(types) / sizeof(types[0]) - 1;
		constexpr std::uint32_t namespace_offset = 0x18;
		constexpr std::uint32_t class_self_offset = 0x78;
		constexpr std::uint32_t element_class_offset = 0x40;
		constexpr std::uint32_t capacity_offset = 0x18;
		constexpr std::uint32_t max_entity_count = 100000;
		constexpr std::uint64_t max_entity_capacity = 10000000;

		struct class_identity_t {
			std::array<char, 128> name{};
			std::array<char, 128> namespaze{};
			std::uintptr_t parent = 0;
		};

		struct entity_entry {
			std::uintptr_t entity = 0;
			std::uintptr_t runtime_class = 0;
			const type_info* type = nullptr;
			std::uint32_t prefab_id = 0;
		};

		struct entry {
			std::uintptr_t entity = 0;
			std::uintptr_t runtime_class = 0;
			const type_info* type = nullptr;
			std::uint32_t prefab_id = 0;
		};

		enum class scan_status {
			complete,
			unavailable,
			invalid_list,
			changed
		};

		struct scan_result {
			scan_status status = scan_status::unavailable;
			std::uint32_t scanned = 0;
			std::uint32_t matched = 0;
		};

		inline bool address_ok(std::uintptr_t uValue, std::size_t uSize = 1) {
			constexpr auto MAX_USER_ADDRESS = std::uintptr_t{0x0000800000000000};
			return uValue >= 0x10000 && uValue < MAX_USER_ADDRESS && uSize <= MAX_USER_ADDRESS - uValue;
		}

		inline bool pointer_ok(std::uintptr_t uValue) {
			return address_ok(uValue, sizeof(std::uintptr_t)) && !(uValue & (alignof(std::uintptr_t) - 1));
		}

		inline bool valid_class(std::uintptr_t uClass) {
			return g_driver && pointer_ok(uClass) && g_driver->read<std::uintptr_t>(uClass + class_self_offset) == uClass;
		}

		inline bool read_text(std::uintptr_t uAddress, std::array<char, 128>& aBuffer) {
			if (!g_driver || !address_ok(uAddress, aBuffer.size() - 1) ||
				!g_driver->read_memory(reinterpret_cast<void*>(uAddress), aBuffer.data(), aBuffer.size() - 1))
				return false;

			return std::find(aBuffer.begin(), aBuffer.end(), '\0') != aBuffer.end();
		}

		inline bool text_equal(const char* pLeft, const char* pRight) {
			while (*pLeft && *pLeft == *pRight) {
				++pLeft;
				++pRight;
			}

			return *pLeft == *pRight;
		}

		inline bool fake_name(const char* pName) {
			for (; *pName; ++pName) {
				const char* pCurrent = pName;
				const char* pMarker = "-fake-";
				while (*pCurrent && *pCurrent == *pMarker) {
					++pCurrent;
					++pMarker;
				}

				if (!*pMarker)
					return true;
			}

			return false;
		}

		inline bool class_identity(std::uintptr_t uClass, class_identity_t& rIdentity) {
			constexpr auto uLayoutStart = klass_layout::name_ptr;
			constexpr auto uLayoutEnd = class_self_offset + sizeof(std::uintptr_t);

			std::array<std::uint8_t, uLayoutEnd - uLayoutStart> aLayout{};
			if (!g_driver || !pointer_ok(uClass) ||
				!g_driver->read_memory(reinterpret_cast<void*>(uClass + uLayoutStart), aLayout.data(), aLayout.size()))
				return false;

			std::uintptr_t uSelf = 0;
			std::uintptr_t uName = 0;
			std::uintptr_t uNamespace = 0;
			std::memcpy(&uName, aLayout.data() + klass_layout::name_ptr - uLayoutStart, sizeof(uName));
			std::memcpy(&uNamespace, aLayout.data() + namespace_offset - uLayoutStart, sizeof(uNamespace));
			std::memcpy(&rIdentity.parent, aLayout.data() + klass_layout::parent_off - uLayoutStart, sizeof(rIdentity.parent));
			std::memcpy(&uSelf, aLayout.data() + class_self_offset - uLayoutStart, sizeof(uSelf));
			if (uSelf != uClass || !read_text(uName, rIdentity.name))
				return false;

			return !uNamespace || read_text(uNamespace, rIdentity.namespaze);
		}

		inline bool class_identity(std::uintptr_t uClass, char (&aName)[128], char (&aNamespace)[128]) {
			class_identity_t identity;
			if (!class_identity(uClass, identity))
				return false;

			std::memcpy(aName, identity.name.data(), identity.name.size());
			std::memcpy(aNamespace, identity.namespaze.data(), identity.namespaze.size());
			return true;
		}

		inline const type_info* classify_class_checked(std::uintptr_t uClass, std::uintptr_t uExpectedRoot, bool& rValid) {
			const type_info* pNearest = nullptr;
			bool bRootSeen = false;
			rValid = false;

			for (unsigned int iDepth = 0; uClass && iDepth < 32; ++iDepth) {
				class_identity_t identity;
				if (!class_identity(uClass, identity) || fake_name(identity.name.data()))
					return nullptr;

				if (identity.namespaze[0] == '\0' && text_equal(identity.name.data(), "BaseNetworkable")) {
					rValid = !uExpectedRoot || uClass == uExpectedRoot;
					return rValid && bRootSeen ? pNearest : nullptr;
				}

				for (unsigned int iType = 0; iType < type_count; ++iType) {
					if (!text_equal(identity.name.data(), types[iType].name) ||
						!text_equal(identity.namespaze.data(), types[iType].namespaze))
						continue;

					if (!pNearest)
						pNearest = &types[iType];
					if (iType == pNearest->root_index)
						bRootSeen = true;
					break;
				}

				uClass = identity.parent;
			}

			return nullptr;
		}

		inline const type_info* classify_class(std::uintptr_t uClass, std::uintptr_t uExpectedRoot = 0) {
			bool bValid = false;
			return classify_class_checked(uClass, uExpectedRoot, bValid);
		}

		inline const type_info* classify(std::uintptr_t uEntity) {
			return g_driver && pointer_ok(uEntity) ? classify_class(g_driver->read<std::uintptr_t>(uEntity)) : nullptr;
		}

		inline bool read_list_state(std::uintptr_t uList, std::uintptr_t& rArray, std::uint32_t& rCount) {
			std::array<std::uint8_t, 0x20> aState{};
			if (!g_driver || !pointer_ok(uList) ||
				!g_driver->read_memory(reinterpret_cast<void*>(uList), aState.data(), aState.size()))
				return false;

			if (bn_chain::bufferlist_items + sizeof(rArray) > aState.size() ||
				bn_chain::bufferlist_count + sizeof(rCount) > aState.size())
				return false;

			std::memcpy(&rArray, aState.data() + bn_chain::bufferlist_items, sizeof(rArray));
			std::memcpy(&rCount, aState.data() + bn_chain::bufferlist_count, sizeof(rCount));
			return true;
		}

		template <typename ResolveHandle, typename Visit>
		inline scan_result for_each_entity(std::uintptr_t uGameBase, ResolveHandle Resolve, Visit VisitEntity) {
			if (!g_driver || !bn_chain::verified)
				return {};

			const auto uList = bn_chain::get_list(uGameBase, Resolve);
			if (!pointer_ok(uList))
				return {};

			std::uintptr_t uArray = 0;
			std::uint32_t uCount = 0;
			if (!read_list_state(uList, uArray, uCount) || !pointer_ok(uArray) || uCount > max_entity_count)
				return {scan_status::invalid_list};

			const auto uCapacity = g_driver->read<std::uint64_t>(uArray + capacity_offset);
			if (uCount > uCapacity || uCapacity > max_entity_capacity)
				return {scan_status::invalid_list};

			std::vector<std::uintptr_t> aEntities(uCount);
			const auto uDataSize = static_cast<std::size_t>(uCount) * sizeof(std::uintptr_t);
			if (uDataSize && !g_driver->read_memory(reinterpret_cast<void*>(uArray + bn_chain::arr_data), aEntities.data(), uDataSize))
				return {scan_status::changed};

			const auto uArrayClass = g_driver->read<std::uintptr_t>(uArray);
			if (!valid_class(uArrayClass))
				return {scan_status::invalid_list};

			const auto uRoot = g_driver->read<std::uintptr_t>(uArrayClass + element_class_offset);
			class_identity_t rootIdentity;
			if (!class_identity(uRoot, rootIdentity) || rootIdentity.namespaze[0] != '\0' ||
				!text_equal(rootIdentity.name.data(), "BaseNetworkable"))
				return {scan_status::invalid_list};

			struct cached_type_t {
				std::uintptr_t m_uClass = 0;
				const type_info* m_pType = nullptr;
			};

			std::array<cached_type_t, 256> aClassCache{};
			std::size_t uCachedClasses = 0;
			std::vector<entity_entry> aEntries;
			aEntries.reserve(uCount);

			scan_result result{scan_status::complete};
			for (const auto uEntity : aEntities) {
				++result.scanned;
				if (!uEntity)
					continue;
				if (!pointer_ok(uEntity))
					return {scan_status::changed, result.scanned};

				constexpr std::size_t uEntityHeaderSize = base_networkable::prefabID + sizeof(std::uint32_t) > sizeof(std::uintptr_t) ?
					base_networkable::prefabID + sizeof(std::uint32_t) : sizeof(std::uintptr_t);
				std::array<std::uint8_t, uEntityHeaderSize> aEntityHeader{};
				if (!g_driver->read_memory(reinterpret_cast<void*>(uEntity), aEntityHeader.data(), aEntityHeader.size()))
					return {scan_status::changed, result.scanned};

				std::uintptr_t uRuntimeClass = 0;
				std::uint32_t uPrefabId = 0;
				std::memcpy(&uRuntimeClass, aEntityHeader.data(), sizeof(uRuntimeClass));
				if (base_networkable::prefabID)
					std::memcpy(&uPrefabId, aEntityHeader.data() + base_networkable::prefabID, sizeof(uPrefabId));
				if (!pointer_ok(uRuntimeClass))
					return {scan_status::changed, result.scanned};

				const type_info* pType = nullptr;
				std::size_t iClass = 0;
				for (; iClass < uCachedClasses; ++iClass) {
					if (aClassCache[iClass].m_uClass == uRuntimeClass) {
						pType = aClassCache[iClass].m_pType;
						break;
					}
				}

				if (iClass == uCachedClasses) {
					bool bClassValid = false;
					pType = classify_class_checked(uRuntimeClass, uRoot, bClassValid);
					if (!bClassValid)
						return {scan_status::changed, result.scanned};
					if (uCachedClasses < aClassCache.size())
						aClassCache[uCachedClasses++] = {uRuntimeClass, pType};
				}

				aEntries.push_back({uEntity, uRuntimeClass, pType, uPrefabId});
			}

			std::uintptr_t uCurrentArray = 0;
			std::uint32_t uCurrentCount = 0;
			if (!read_list_state(uList, uCurrentArray, uCurrentCount) || uCurrentArray != uArray || uCurrentCount != uCount)
				return {scan_status::changed, result.scanned};

			result.matched = static_cast<std::uint32_t>(aEntries.size());
			for (const auto& rEntry : aEntries)
				VisitEntity(rEntry);

			if (!read_list_state(uList, uCurrentArray, uCurrentCount) || uCurrentArray != uArray || uCurrentCount != uCount)
				result.status = scan_status::changed;

			return result;
		}

		template <typename ResolveHandle, typename Visit>
		inline scan_result for_each(std::uintptr_t uGameBase, ResolveHandle Resolve, Visit VisitNpc) {
			std::uint32_t uMatched = 0;
			auto result = for_each_entity(uGameBase, Resolve, [&](const entity_entry& rEntity) {
				if (!rEntity.type)
					return;

				VisitNpc(entry{rEntity.entity, rEntity.runtime_class, rEntity.type, rEntity.prefab_id});
				++uMatched;
			});
			result.matched = uMatched;
			return result;
		}
	}
    // END NPC ENTITY CATALOG
}
