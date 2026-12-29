#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/T/TESModel.h"

namespace RE
{
	class TESModelPSA : public TESModel
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESModelPSA;

		~TESModelPSA() override;  // 00
	};
	static_assert(sizeof(TESModelPSA) == 0x28);
}
