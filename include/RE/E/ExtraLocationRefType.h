#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"

namespace RE
{
	class BGSLocationRefType;

	class ExtraLocationRefType : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraLocationRefType;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kLocationRefType;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraLocationRefType();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;                             // 01 - { return kLocationRefType; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool          IsNotEqual(const BSExtraData* a_rhs) const override;  // 02 - { return locRefType != a_rhs->locRefType; }

		// members
		BGSLocationRefType* locRefType;  // 10
	};
	static_assert(sizeof(ExtraLocationRefType) == 0x18);
}
