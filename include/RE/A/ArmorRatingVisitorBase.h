#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/I/InventoryChanges.h"

namespace RE
{
	class ArmorRatingVisitorBase : public InventoryChanges::IItemChangeVisitor
	{
	public:
		inline static constexpr auto RTTI = RTTI___ArmorRatingVisitorBase;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ArmorRatingVisitorBase();  // 00

		// override (InventoryChanges::IItemChangeVisitor)
		bool Visit(InventoryEntryData* a_entryData) override;  // 01

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool HaveNotVisitedArmor(TESObjectARMO* a_armor);  // 04 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void VisitArmor(TESObjectARMO* a_armor);           // 05 - { return; }

		// members
		Actor* actor;             // 08
		float  armorSum;          // 10
		float  armorPerks;        // 14
		float  lightArmorRating;  // 18
		float  heavyArmorRating;  // 1C
	};
	static_assert(sizeof(ArmorRatingVisitorBase) == 0x20);
}
