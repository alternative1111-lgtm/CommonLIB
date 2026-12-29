#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class BSOcclusionShape;

	class ExtraOcclusionShape : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraOcclusionShape;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kOcclusionShape;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraOcclusionShape();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;  // 01 - { return kOcclusionShape; }

		// members
		NiPointer<BSOcclusionShape> shape;  // 10
	};
	static_assert(sizeof(ExtraOcclusionShape) == 0x18);
}
