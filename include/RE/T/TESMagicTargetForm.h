#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class TESMagicTargetForm
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESMagicTargetForm;
	};
	static_assert(sizeof(TESMagicTargetForm) == 0x1);
}
