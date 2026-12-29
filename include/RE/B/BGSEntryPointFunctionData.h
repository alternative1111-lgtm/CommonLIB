#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/F/FormTypes.h"

namespace RE
{
	class TESFile;

	class BGSEntryPointFunctionData
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSEntryPointFunctionData;

		enum class FunctionType
		{
			kInvalid = 0,
			kOneValue = 1,
			kTwoValue = 2,
			kLeveledList = 3,
			kActivateChoice = 4,
			kSpellItem = 5,
			kBooleanGraphVariable = 6,
			kText = 7
		};

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BGSEntryPointFunctionData();  // 00

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual FunctionType GetType() const = 0;                   // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                       LoadFunctionData(TESFile* a_mod) = 0;  // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       ResolveForms(TESFile* a_mod);          // 03 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       Unk_04(void);                          // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       Unk_05(void);                          // 05 - { return 0xFFFF; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       SetPerk(BGSPerk* a_perk);              // 06 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BGSPerk*                   GetPerk();                             // 07 - { return 0; }
	};
	static_assert(sizeof(BGSEntryPointFunctionData) == 0x8);
}
