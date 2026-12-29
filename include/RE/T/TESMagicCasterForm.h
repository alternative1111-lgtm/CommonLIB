#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class TESMagicCasterForm
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESMagicCasterForm;
	};
	static_assert(sizeof(TESMagicCasterForm) == 0x1);
}
