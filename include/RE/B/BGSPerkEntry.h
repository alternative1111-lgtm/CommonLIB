#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BGSEntryPoint.h"
#include "RE/F/FormTypes.h"

namespace RE
{
	class Actor;
	class BGSEntryPointFunctionData;
	class TESFile;

	enum class PERK_ENTRY_TYPE
	{
		kQuest = 0,
		kAbility = 1,
		kEntryPoint = 2
	};

	class BGSPerkEntry
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSPerkEntry;

		using EntryPoint = BGSEntryPoint::ENTRY_POINT;

		struct Header  // PRKE
		{
		public:
			// members
			std::uint8_t  rank;      // 0
			std::uint8_t  priority;  // 1
			std::uint16_t unk2;      // 2
			std::uint32_t unk4;      // 4
		};
		static_assert(sizeof(Header) == 0x8);

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                CheckConditionFilters(std::uint32_t a_numArgs, void* a_args);  // 00 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual EntryPoint          GetFunction();                                                 // 01 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual void* GetFunctionData() const;                                       // 02 - { return 0; }

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BGSPerkEntry();  // 03

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual PERK_ENTRY_TYPE GetType() const = 0;                  // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          ClearData();                          // 05 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          InitItem(TESFile* a_owner);           // 06 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                          Load(TESFile* a_file);                // 07 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          SetParent(BGSPerk* a_parent);         // 08 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint16_t   GetID() const;                        // 09 - { return 0xFFFF; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          ApplyPerkEntry(Actor* a_actor) = 0;   // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          RemovePerkEntry(Actor* a_actor) = 0;  // 0B

		[[nodiscard]] std::uint8_t GetRank() const;
		[[nodiscard]] std::uint8_t GetPriority() const;

		// members
		Header header;  // 08 - PRKE
	};
	static_assert(sizeof(BGSPerkEntry) == 0x10);
}
