#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/B/BSTList.h"
#include "RE/E/ExtraDataTypes.h"

namespace RE
{
	struct REF_ACTIVATE_DATA;

	class ExtraActivateRefChildren : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraActivateRefChildren;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kActivateRefChildren;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraActivateRefChildren();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;  // 01 - { return kActivateRefChildren; }

		// members
		BSSimpleList<REF_ACTIVATE_DATA*> children;               // 10
		float                            activateChildrenTimer;  // 20
		std::uint32_t                    pad24;                  // 24
	};
	static_assert(sizeof(ExtraActivateRefChildren) == 0x28);
}
