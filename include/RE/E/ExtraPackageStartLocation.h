#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class TESForm;

	struct WORLD_LOCATION
	{
		TESForm* locationForm;  // 00
		NiPoint3 locPt;         // 08
		float    zRot;          // 14
	};
	static_assert(sizeof(WORLD_LOCATION) == 0x18);

	class ExtraPackageStartLocation : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraPackageStartLocation;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kPackageStartLocation;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraPackageStartLocation();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;                             // 01 - { return kPackageStartLocation; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool          IsNotEqual(const BSExtraData* a_rhs) const override;  // 02

		// members
		WORLD_LOCATION worldLoc;  // 10
	};
	static_assert(sizeof(ExtraPackageStartLocation) == 0x28);
}
