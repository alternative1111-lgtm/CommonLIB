#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"

namespace RE
{
	class TESLevItem;

	class ExtraLeveledItemBase : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraLeveledItemBase;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kLeveledItemBase;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraLeveledItemBase();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;                             // 01 - { return kLeveledItemBase; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool          IsNotEqual(const BSExtraData* a_rhs) const override;  // 02 - { return levItem != a_rhs->levItem; }

		// members
		TESLevItem* levItem;  // 10
	};
	static_assert(sizeof(ExtraLeveledItemBase) == 0x18);
}
