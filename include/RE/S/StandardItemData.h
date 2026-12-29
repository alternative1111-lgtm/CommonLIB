#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class InventoryEntryData;

	class StandardItemData
	{
	public:
		inline static constexpr auto RTTI = RTTI_StandardItemData;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~StandardItemData();  // 00

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual const char*   GetName();        // 01 - { return objDesc->GenerateName(); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t GetCount();       // 02 - { return objDesc->GetCount(); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t GetEquipState();  // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t GetFilterFlag();  // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t GetFavorite();    // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool          GetEnabled();     // 06 - { return true; }

		// members
		InventoryEntryData* objDesc;  // 08
		RefHandle           owner;    // 10
		std::uint32_t       pad14;    // 14
	};
	static_assert(sizeof(StandardItemData) == 0x18);
}
