#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/T/TESModel.h"

namespace RE
{
	class TESModelRDT : public TESModel
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESModelRDT;

		~TESModelRDT() override;  // 00
	};
	static_assert(sizeof(TESModelRDT) == 0x28);
}
