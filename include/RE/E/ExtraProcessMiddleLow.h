#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"

namespace RE
{
	class ExtraProcessMiddleLow : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraProcessMiddleLow;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kProcessMiddleLow;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraProcessMiddleLow();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;  // 01 - { return kProcessMiddleLow; }

		// members
		std::uint32_t refCount;  // 10
		std::uint32_t pad14;     // 14
	};
	static_assert(sizeof(ExtraProcessMiddleLow) == 0x18);
}
