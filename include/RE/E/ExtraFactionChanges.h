#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/B/BSTArray.h"
#include "RE/E/ExtraDataTypes.h"
#include "RE/F/FactionRank.h"

namespace RE
{
	class TESFaction;

	class ExtraFactionChanges : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraFactionChanges;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kFactionChanges;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraFactionChanges();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;  // 01 - { return kFactionChanges; }

		// members
		BSTArray<FACTION_RANK> factionChanges;      // 10
		TESFaction*            crimeFaction;        // 28
		bool                   removeCrimeFaction;  // 30
		std::uint8_t           pad31;               // 31
		std::uint16_t          pad32;               // 32
		std::uint32_t          pad34;               // 34
	};
	static_assert(sizeof(ExtraFactionChanges) == 0x38);
}
