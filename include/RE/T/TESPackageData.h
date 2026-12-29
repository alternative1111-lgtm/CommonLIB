#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class TESForm;

	class TESPackageData
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESPackageData;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~TESPackageData();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Copy(TESPackageData* a_package, TESForm* a_form);  // 01 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool Compare(TESPackageData* a_package);                // 02 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void InitItem(TESForm* a_form);                         // 03 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void SaveGame(BGSSaveFormBuffer* a_buf);                // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void LoadGame(BGSLoadFormBuffer* a_buf);                // 05 - { return; }
	};
	static_assert(sizeof(TESPackageData) == 0x8);
}
