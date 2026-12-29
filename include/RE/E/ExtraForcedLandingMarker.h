#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/E/ExtraDataTypes.h"

namespace RE
{
	class ExtraForcedLandingMarker : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraForcedLandingMarker;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kForcedLandingMarker;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraForcedLandingMarker();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;                             // 01 - { return kForcedLandingMarker; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool          IsNotEqual(const BSExtraData* a_rhs) const override;  // 02 - { return landingMarker != a_rhs->landingMarker; }

		// members
		ObjectRefHandle landingMarker;  // 10
		std::uint32_t   pad14;          // 14
	};
	static_assert(sizeof(ExtraForcedLandingMarker) == 0x18);
}
